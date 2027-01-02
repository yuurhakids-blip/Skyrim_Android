/*
 * gfx/gles3_renderer.cpp — port-owned GLES3Renderer implementation.
 *
 * Slot entry points now independently confirmed in pinned 0.60.4 Ghidra
 * evidence. Function bodies still require exact comparison against 0.60.4
 * before claiming 1:1 parity. Do not use 1.9.2b behavior as port evidence.
 *
 * Mandatory incomplete paths: full D3D9-to-GLES bridge; renderer lifecycle;
 * FBO/render-target state; UBO stream ring and fences; vertex state; complete
 * draw tracking; shader, texture, and sampler behavior parity.
 */
#include "gles3_renderer.h"

#include <cstdarg>
#include <cstring>
#include <atomic>
#include <cstdlib>
#include <new>
#include <dirent.h>
#include <vector>
#include "rt.h"
#include <SDL.h>
#include <EGL/egl.h>

namespace gfx {

// ---------------------------------------------------------------------------
// GL token literals (reference values). The renderer deliberately avoids the
// SDK/stub macros for the ES 3.1 tokens below because some stub headers carry
// wrong values (e.g. GL_CURRENT_PROGRAM 0x825D instead of 0x8B8D).
// ---------------------------------------------------------------------------
namespace {
constexpr GLenum kCompileStatus               = 0x8B81;
constexpr GLenum kLinkStatus                  = 0x8B82;
constexpr GLenum kVertexShader                = 0x8B30;
constexpr GLenum kFragmentShader              = 0x8B31;
constexpr GLenum kActiveUniforms              = 0x8B86;
constexpr GLenum kCurrentProgram              = 0x8B8D;
constexpr GLenum kProgramBinaryLength         = 0x8741;
constexpr GLenum kProgramSeparable            = 0x8258;
constexpr GLenum kProgramBinaryRetrievable    = 0x8257;
constexpr GLenum kUniformBlockDataSize        = 0x8A40;
constexpr GLuint kVertexShaderBit             = 0x00000001;
constexpr GLuint kFragmentShaderBit           = 0x00000002;
constexpr GLenum kArrayBuffer                 = 0x8892;
constexpr GLenum kReadFramebuffer             = 0x8D40;
constexpr GLenum kColorAttachment0            = 0x8CE0;
// raster-state caps synced by 0x77f9b20 (bits 0..5 of the desired mask)
constexpr GLenum kRasterCap[6] = {0x3000, 0x3001, 0x3002, 0x3003, 0x3004, 0x3005};
} // namespace

// ---------------------------------------------------------------------------
// Reference globals (.bss/.tbss).
// ---------------------------------------------------------------------------
// Log stream slot (ref global @0x79f5e08, a FILE**). The reference sets it during
// init; we fall back to stderr so logging works before/without that wiring.
static FILE** g_logStreamSlot = nullptr;
// Rate-limit counters for shader diagnostics. The reference keeps three
// consecutive u32 counters and atomic-fetch-adds them (ref 0x7844f00):
//   0x8b01068 — slot 39 separate-shader source dump, dump while old <= 3
//   0x8b0106c — compileShader helper (0x77fe8ec) source dump, dump while old <= 7
//   0x8b01070 — slot 43 "preload" log gate, log while old <= 7
static std::atomic<uint32_t> g_sepShaderSrcCount{0};
static std::atomic<uint32_t> g_helperSrcCount{0};
static std::atomic<uint32_t> g_preloadLogCount{0};

// Thread-local forced pool-slot override consumed by insertEntry (ref TLS
// variable @tbss:0x79f6388). When non-zero, insertEntry places the entry at
// programs_[next-1], forces pool mode to 1 and returns `next`; it is zeroed on
// use. The setter is not yet identified — the normal path (0) is what slots
// 38/40/42 exercise — so this stays 0 in practice.
static thread_local uint32_t g_forcedPoolSlot = 0;

// ---------------------------------------------------------------------------
// Log helper (ref 0x77f4a88): "gles3: " prefix + vfprintf + newline.
// ---------------------------------------------------------------------------
static void gfxLog(const char* fmt, ...) {
    FILE* f = g_logStreamSlot ? *g_logStreamSlot : nullptr;
    if (!f) f = stderr;
    if (!f) return;
    fwrite("gles3: ", 1, 7, f);
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fputc('\n', f);
}

// ---------------------------------------------------------------------------
// Reference-exported globals/helpers (R2 symbols verified via llvm-nm -D).
// ---------------------------------------------------------------------------
char g_initError[0x100] = {};
unsigned char g_constantsUBO = 0;
// Reference 0.60.4 parity: glslClipMode must return non-zero by default
// so that MaxUserClipPlanes = 6 in D3DCAPS9 (fillCaps dw[0x29]).
// TESV's NiDX9Renderer::Initialize (0xcd2d20) checks MaxUserClipPlanes >= 2
// as part of "single-pass multi-texture" device validation.
static int g_clipMode = 1;

/* R2 0x7817288: (fmt&0xff)==0xe || (fmt&0xfe)==0xc */
bool formatIsCompressed(unsigned fmt) {
    const unsigned b = fmt & 0xffu;
    return b == 0x0eu || (fmt & 0xfeu) == 0x0cu;
}

/* R2 0x78172a0: (uint8_t)((fmt&0xff)-0x19) < 4 */
bool formatIsDepth(unsigned fmt) {
    return static_cast<uint8_t>((fmt & 0xffu) - 0x19u) < 4u;
}

/* R2 0x781beb0 / 0x781bea4 */
int glslClipMode() { return g_clipMode; }
void glslSetClipMode(int mode) { g_clipMode = mode; }

/* R2 0x783c028 programCacheStart / R2 0x78395a0 preloadShaders (F62,
 * refined F73). The reference calls both from CreateDevice: programCacheStart
 * builds the shader-cache key (GLSL version + GL_RENDERER); if
 * getenv("GFX_SHADER_PRELOAD") is set, preloadShaders(game_dir, threads)
 * warms the cache from <game_dir>/shaders/cache with a worker pool
 * (threads = clamp(hw_concurrency-2, 2, 6)). The port owns its implementation:
 * the cache key is computed and stored, and the preload scan compiles
 * best-effort (the reference's .bin format is undecoded — a Ghidra run on
 * 0x78395a0 is needed for the exact format; until then precompiled binaries
 * cannot be consumed and the runtime compiles translated sources instead,
 * documented non-critical). */
void programCacheStart(Renderer* renderer) {
    auto* gles = static_cast<GLES3Renderer*>(renderer);
    if (!gles) return;

    // Build cache key from GLSL version, extensions, and device caps
    const char* version = (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
    unsigned key = 0;
    if (version) {
        for (const char* p = version; *p; ++p) {
            key = key * 31u + (unsigned char)*p;
        }
    }
    // Incorporate GL renderer/vendor strings for cache isolation
    const char* rendererStr = (const char*)glGetString(GL_RENDERER);
    if (rendererStr) {
        for (const char* p = rendererStr; *p; ++p) {
            key = key * 31u + (unsigned char)*p;
        }
    }
    gles->programCacheKey_ = key;
    gles->programCacheInitialized_ = true;

    LOG("graphics: program cache key=%u (GLSL %s, renderer=%s)", key,
        version ? version : "?", rendererStr ? rendererStr : "?");
}

void preloadShaders(Renderer* renderer, const char* gameDir, int threads) {
    (void)threads;
    auto* gles = static_cast<GLES3Renderer*>(renderer);
    if (!gles || !gles->programCacheInitialized_) return;
    if (!gameDir) return;

    // Scan <gameDir>/shaders/cache for precompiled shader binaries
    // Format: <name>.vs.bin / <name>.fs.bin pairs
    char cacheDir[512];
    snprintf(cacheDir, sizeof(cacheDir), "%s/shaders/cache", gameDir);

    DIR* dir = opendir(cacheDir);
    if (!dir) {
        LOG("graphics: no shader cache directory at %s", cacheDir);
        return;
    }

    int loaded = 0;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        const char* name = entry->d_name;
        size_t len = strlen(name);
        if (len < 8) continue;
        if (strcmp(name + len - 7, ".vs.bin") != 0) continue;

        char base[256];
        snprintf(base, sizeof(base), "%.*s", (int)(len - 7), name);
        char vsPath[512], fsPath[512];
        snprintf(vsPath, sizeof(vsPath), "%s/%s.vs.bin", cacheDir, base);
        snprintf(fsPath, sizeof(fsPath), "%s/%s.fs.bin", cacheDir, base);

        FILE* vsF = fopen(vsPath, "rb");
        FILE* fsF = fopen(fsPath, "rb");
        if (!vsF || !fsF) {
            if (vsF) fclose(vsF);
            if (fsF) fclose(fsF);
            continue;
        }

        fseek(vsF, 0, SEEK_END);
        long vsSize = ftell(vsF);
        fseek(vsF, 0, SEEK_SET);
        std::vector<uint8_t> vsData(vsSize);
        fread(vsData.data(), 1, vsSize, vsF);
        fclose(vsF);

        fseek(fsF, 0, SEEK_END);
        long fsSize = ftell(fsF);
        fseek(fsF, 0, SEEK_SET);
        std::vector<uint8_t> fsData(fsSize);
        fread(fsData.data(), 1, fsSize, fsF);
        fclose(fsF);

        // Best-effort compile. The reference's .bin format is not decoded
        // (needs a Ghidra run on 0x78395a0), so binary contents are passed
        // as NUL-terminated source and truncated at the first NUL — real
        // binaries will fail to compile here until the format is known.
        // Results are kept in preloadedPrograms_ (NOT pipelineCache_, which
        // is keyed by pipelineId and holds GL pipeline objects).
        unsigned prog = gles->createProgramFromSources(
            (const char*)vsData.data(), (const char*)fsData.data(),
            nullptr, 0);
        if (prog) {
            gles->preloadedPrograms_.push_back(prog);
            loaded++;
        }
    }
    closedir(dir);

    LOG("graphics: preloaded %d shader programs from cache", loaded);
}

// ---------------------------------------------------------------------------
// Renderer base destructor. Declared (not defined) in renderer.h; defining it
// here makes it the key function that anchors gfx::Renderer's typeinfo/vtable.
// ---------------------------------------------------------------------------
Renderer::~Renderer() {}

// ---------------------------------------------------------------------------
// GLES3Renderer
// ---------------------------------------------------------------------------
GLES3Renderer::GLES3Renderer() {
    std::memset(floatConstants_, 0, sizeof(floatConstants_));
    std::memset(boolConstants_, 0, sizeof(boolConstants_));
    std::memset(intConstants_, 0, sizeof(intConstants_));
    std::memset(regStamp_, 0, sizeof(regStamp_));
    std::memset(blockStamp_, 0, sizeof(blockStamp_));
    std::memset(attribState_, 0, sizeof(attribState_));
    std::memset(texUnits_, 0, sizeof(texUnits_));
    std::memset(unitCache_, 0, sizeof(unitCache_));
    std::memset(textureStageStates_, 0, sizeof(textureStageStates_));
    uboFenceRing_.reserve(64);
    fboCache_.reserve(16);
}

GLES3Renderer::~GLES3Renderer() {
    releaseGLResources();
}

bool GLES3Renderer::initialize(void* window, uint32_t width, uint32_t height) {
    if (!window) return false;
    if (glContext_) releaseGLResources();

    window_ = window;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 0);
    const bool requestNoError = std::getenv("GFX_GL_ERRORS") == nullptr;
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_NO_ERROR, requestNoError ? 1 : 0);
    auto createContext = [&]() {
        SDL_GLContext context = SDL_GL_CreateContext(static_cast<SDL_Window*>(window_));
        if (!context) {
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_NO_ERROR, 0);
            context = SDL_GL_CreateContext(static_cast<SDL_Window*>(window_));
        }
        if (!context) {
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
            context = SDL_GL_CreateContext(static_cast<SDL_Window*>(window_));
        }
        return context;
    };
    glContext_ = createContext();
    if (!glContext_) {
        window_ = nullptr;
        return false;
    }
    if (SDL_GL_MakeCurrent(static_cast<SDL_Window*>(window_),
                           static_cast<SDL_GLContext>(glContext_)) != 0) {
        SDL_GL_DeleteContext(static_cast<SDL_GLContext>(glContext_));
        glContext_ = nullptr;
        window_ = nullptr;
        return false;
    }

    const char* renderer = reinterpret_cast<const char*>(glGetString(0x1f01));
    int noError = 0;
    SDL_GL_GetAttribute(SDL_GL_CONTEXT_NO_ERROR, &noError);
    if (noError && renderer && std::strstr(renderer, "Adreno") == nullptr &&
        std::getenv("GFX_FORCE_NO_ERROR") == nullptr) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_NO_ERROR, 0);
        SDL_GL_DeleteContext(static_cast<SDL_GLContext>(glContext_));
        glContext_ = createContext();
        if (!glContext_) {
            window_ = nullptr;
            return false;
        }
        SDL_GL_MakeCurrent(static_cast<SDL_Window*>(window_),
                           static_cast<SDL_GLContext>(glContext_));
        renderer = reinterpret_cast<const char*>(glGetString(0x1f01));
    }

    const char* strings[] = {
        reinterpret_cast<const char*>(glGetString(0x1f00)),
        renderer,
        reinterpret_cast<const char*>(glGetString(0x1f02)),
    };
    const size_t offsets[] = {0, 0x40, 0xc0};
    for (size_t i = 0; i < 3; ++i)
        std::snprintf(driverInfo_ + offsets[i], 0x40, "%s",
                      strings[i] ? strings[i] : "unknown");
    SDL_GL_SetSwapInterval(std::getenv("GFX_VSYNC") != nullptr ? 1 : 0);

    surfaceWidth_ = static_cast<int>(width);
    surfaceHeight_ = static_cast<int>(height);
    surfaceSizeValid_ = true;
    hasUBO_ = std::getenv("GFX_NO_UBO") == nullptr;
    hasProgramUniform1i_ = SDL_GL_GetProcAddress("glProgramUniform1i") != nullptr;
    hasAnisoParam_ = SDL_GL_ExtensionSupported("GL_EXT_texture_filter_anisotropic") == SDL_TRUE;

    // Initialize UBO fence ring (ref +0x1d0, +0x1e4, +0x1e8, +0x1f0, +0x1f8)
    if (hasUBO_) {
        uboFenceActive_ = true;
        uboFenceCapacity_ = 64;  // Initial capacity, grows as needed
        uboFenceRing_.reserve(uboFenceCapacity_);
        uboFenceEpoch_ = 1;
    }

    // Populate driverInfo_ capability blob (ref renderer+0x45b8 offsets)
    // Offsets from 0.60.4 pseudoc_initialize.txt:
    // +0x120: GL_MAX_TEXTURE_SIZE, +0x124: GL_MAX_CUBE_MAP_TEXTURE_SIZE
    // +0x128: GL_MAX_VERTEX_ATTRIBS, +0x12c: 0x8cdf, +0x130: 0x8872
    // +0x134: 0x8dfb, +0x138: 0x8dfd, +0x13c: GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT
    // +0x140: S3TC, +0x141: ASTC ext, +0x142: ASTC assumed
    // +0x143: BGRA8888, +0x144: vertex_array_bgra, +0x145: clip_control
    // +0x146: color_buffer_float, +0x147: color_buffer_half_float
    // +0x148: float_linear, +0x149: anisotropic, +0x14a: buffer_storage
    // +0x14b: UBO
    {
        unsigned char* caps = reinterpret_cast<unsigned char*>(driverInfo_ + 0x120);
        int val = 0;
        glGetIntegerv(0xd33, &val); caps[0x00] = static_cast<unsigned char>(val & 0xff);
        caps[0x01] = static_cast<unsigned char>((val >> 8) & 0xff);
        caps[0x02] = static_cast<unsigned char>((val >> 16) & 0xff);
        caps[0x03] = static_cast<unsigned char>((val >> 24) & 0xff);
        glGetIntegerv(0x851c, &val); caps[0x04] = static_cast<unsigned char>(val & 0xff);
        caps[0x05] = static_cast<unsigned char>((val >> 8) & 0xff);
        caps[0x06] = static_cast<unsigned char>((val >> 16) & 0xff);
        caps[0x07] = static_cast<unsigned char>((val >> 24) & 0xff);
        glGetIntegerv(0x8869, &val); caps[0x08] = static_cast<unsigned char>(val & 0xff);
        caps[0x09] = static_cast<unsigned char>((val >> 8) & 0xff);
        caps[0x0a] = static_cast<unsigned char>((val >> 16) & 0xff);
        caps[0x0b] = static_cast<unsigned char>((val >> 24) & 0xff);
        glGetIntegerv(0x8cdf, &val); caps[0x0c] = static_cast<unsigned char>(val & 0xff);
        caps[0x0d] = static_cast<unsigned char>((val >> 8) & 0xff);
        caps[0x0e] = static_cast<unsigned char>((val >> 16) & 0xff);
        caps[0x0f] = static_cast<unsigned char>((val >> 24) & 0xff);
        glGetIntegerv(0x8872, &val); caps[0x10] = static_cast<unsigned char>(val & 0xff);
        caps[0x11] = static_cast<unsigned char>((val >> 8) & 0xff);
        caps[0x12] = static_cast<unsigned char>((val >> 16) & 0xff);
        caps[0x13] = static_cast<unsigned char>((val >> 24) & 0xff);
        glGetIntegerv(0x8dfb, &val); caps[0x14] = static_cast<unsigned char>(val & 0xff);
        caps[0x15] = static_cast<unsigned char>((val >> 8) & 0xff);
        caps[0x16] = static_cast<unsigned char>((val >> 16) & 0xff);
        caps[0x17] = static_cast<unsigned char>((val >> 24) & 0xff);
        glGetIntegerv(0x8dfd, &val); caps[0x18] = static_cast<unsigned char>(val & 0xff);
        caps[0x19] = static_cast<unsigned char>((val >> 8) & 0xff);
        caps[0x1a] = static_cast<unsigned char>((val >> 16) & 0xff);
        caps[0x1b] = static_cast<unsigned char>((val >> 24) & 0xff);
        float aniso = 1.0f;
        glGetFloatv(0x84ff, &aniso);
        uint32_t anisoBits = *reinterpret_cast<uint32_t*>(&aniso);
        caps[0x1c] = static_cast<unsigned char>(anisoBits & 0xff);
        caps[0x1d] = static_cast<unsigned char>((anisoBits >> 8) & 0xff);
        caps[0x1e] = static_cast<unsigned char>((anisoBits >> 16) & 0xff);
        caps[0x1f] = static_cast<unsigned char>((anisoBits >> 24) & 0xff);

        // Extension feature flags
        const char* extensions = reinterpret_cast<const char*>(glGetString(0x1f03));
        bool hasS3TC = false;
        if (extensions) {
            hasS3TC = std::strstr(extensions, "GL_EXT_texture_compression_s3tc") != nullptr ||
                      std::strstr(extensions, "GL_NV_texture_compression_s3tc") != nullptr ||
                      (std::strstr(extensions, "GL_EXT_texture_compression_dxt1") != nullptr &&
                       (std::strstr(extensions, "GL_ANGLE_texture_compression_dxt3") != nullptr ||
                        std::strstr(extensions, "GL_ANGLE_texture_compression_dxt5") != nullptr));
            // Also check compressed format enum 0x83f0
            if (!hasS3TC) {
                int numFormats = 0;
                glGetIntegerv(0x86a2, &numFormats);
                if (numFormats > 0) {
                    std::vector<GLint> formats(numFormats);
                    glGetIntegerv(0x86a3, formats.data());
                    for (int f : formats) {
                        if ((f & 0xfffffffc) == 0x83f0) { hasS3TC = true; break; }
                    }
                }
            }
        }
        caps[0x20] = hasS3TC ? 1 : 0;  // +0x140 S3TC
        caps[0x21] = SDL_GL_ExtensionSupported("GL_KHR_texture_compression_astc_ldr") == SDL_TRUE ? 1 : 0; // +0x141 ASTC ext
        caps[0x22] = 1; // +0x142 ASTC assumed
        caps[0x23] = SDL_GL_ExtensionSupported("GL_EXT_texture_format_BGRA8888") == SDL_TRUE ? 1 : 0; // +0x143 BGRA8888
        caps[0x24] = SDL_GL_ExtensionSupported("GL_EXT_vertex_array_bgra") == SDL_TRUE ? 1 : 0; // +0x144 vertex_array_bgra
        caps[0x25] = SDL_GL_ExtensionSupported("GL_EXT_clip_control") == SDL_TRUE ? 1 : 0; // +0x145 clip_control
        // Check for float render target support - try SDL first, then raw extension string
        bool hasColorBufferFloat = (SDL_GL_ExtensionSupported("GL_EXT_color_buffer_float") == SDL_TRUE);
        bool hasColorBufferHalfFloat = (SDL_GL_ExtensionSupported("GL_EXT_color_buffer_half_float") == SDL_TRUE);
        
        // Fallback: check raw extension string directly (some drivers don't register with SDL)
        if (!hasColorBufferFloat || !hasColorBufferHalfFloat) {
            const char* extensions = reinterpret_cast<const char*>(glGetString(0x1f03));
            if (extensions) {
                if (!hasColorBufferFloat) {
                    hasColorBufferFloat = std::strstr(extensions, "GL_EXT_color_buffer_float") != nullptr;
                }
                if (!hasColorBufferHalfFloat) {
                    hasColorBufferHalfFloat = std::strstr(extensions, "GL_EXT_color_buffer_half_float") != nullptr;
                }
                // ES 3.2+ requires float render target support in core
                // If extensions not explicitly listed, assume support on ES 3.2+
                if (!hasColorBufferFloat || !hasColorBufferHalfFloat) {
                    const char* version = reinterpret_cast<const char*>(glGetString(0x1f02));
                    if (version && (std::strstr(version, "OpenGL ES 3.2") != nullptr || std::strstr(version, "OpenGL ES 3.1") != nullptr)) {
                        hasColorBufferFloat = true;
                        hasColorBufferHalfFloat = true;
                    }
                }
            }
        }
        caps[0x26] = hasColorBufferFloat ? 1 : 0;  // +0x146 color_buffer_float
        caps[0x27] = hasColorBufferHalfFloat ? 1 : 0; // +0x147 color_buffer_half_float
        caps[0x28] = SDL_GL_ExtensionSupported("GL_OES_texture_float_linear") == SDL_TRUE ? 1 : 0; // +0x148 float_linear
        caps[0x29] = hasAnisoParam_ ? 1 : 0; // +0x149 anisotropic
        caps[0x2a] = SDL_GL_ExtensionSupported("GL_EXT_buffer_storage") == SDL_TRUE ? 1 : 0; // +0x14a buffer_storage
        caps[0x2b] = hasUBO_ ? 1 : 0; // +0x14b UBO

        // Reference logs
        const char* vendor = reinterpret_cast<const char*>(glGetString(0x1f00));
        const char* rendererStr = reinterpret_cast<const char*>(glGetString(0x1f01));
        const char* version = reinterpret_cast<const char*>(glGetString(0x1f02));
        const char* extensions = reinterpret_cast<const char*>(glGetString(0x1f03));
        LOG("startup: context current: %s / %s / %s", vendor ? vendor : "?", rendererStr ? rendererStr : "?", version ? version : "?");
        LOG("startup: extensions: %s", extensions ? extensions : "none");
        
        int numFormats = 0;
        glGetIntegerv(0x86a2, &numFormats);
        LOG("compression extensions:%s; %d compressed formats%s",
            hasS3TC ? " S3TC" : "", numFormats, "");
        
        // user clip planes log
        int clipMode = glslClipMode();
        const char* clipDesc = "off (0 reported to the game)";
        if (clipMode != 0) {
            bool hasClipExt = SDL_GL_ExtensionSupported("GL_EXT_clip_cull_distance") == SDL_TRUE;
            clipDesc = hasClipExt ? "gl_ClipDistance (EXT_clip_cull_distance)" : "discard in the pixel shader variants drawn with planes on (no EXT_clip_cull_distance)";
        }
        LOG("user clip planes: %s", clipDesc);
        
        // caps log
        unsigned char* caps = reinterpret_cast<unsigned char*>(driverInfo_ + 0x120);
        int texSize = caps[0x00] | (caps[0x01] << 8) | (caps[0x02] << 16) | (caps[0x03] << 24);
        int maxAttribs = caps[0x08] | (caps[0x09] << 8) | (caps[0x0a] << 16) | (caps[0x0b] << 24);
        float aniso = *reinterpret_cast<float*>(&caps[0x1c]);
        LOG("caps: tex=%d attribs=%d s3tc=%d astc=%d bgraTex=%d bgraVtx=%d clipCtl=%d cbFloat=%d floatLinear=%d aniso=%.0f",
            texSize, maxAttribs,
            caps[0x20], caps[0x21], caps[0x23], caps[0x24], caps[0x25],
            caps[0x26], caps[0x28], (int)aniso);
        
        LOG("vertex input: %s%s", hasUBO_ ? "uniform blocks" : "uniform arrays", "");
        LOG("indexed draws: %s", "supported");
        LOG("shaders: %s (%d varying vectors)", "GLSL ES 3.10", caps[0x14]);
        LOG("context ES %d.%d; DXT1 textures: %s", 3, 1, hasS3TC ? "yes" : "no");
        LOG("HDR render targets (A16B16G16R16F): %s", caps[0x26] ? "yes" : "no");
        LOG("DXT3/DXT5 textures: %s", hasS3TC ? "yes" : "no");
        LOG("startup: back buffer %dx%d", width, height);
        LOG("shader constants: %s", hasUBO_ ? "uniform blocks from the stream ring" : "uniform arrays");
        LOG("stream ring: %s", hasUBO_ ? "enabled" : "disabled");
    }

    // Initialize glslClipMode from environment (ref 0.60.4)
    // GFX_NO_CLIP_PLANES=1 -> 0, clears clip flag
    // GFX_CLIP_PLANES=1 -> 1 if EXT_clip_cull_distance, else 2
    // default -> 0
    {
        const char* noClip = std::getenv("GFX_NO_CLIP_PLANES");
        const char* clipPlanes = std::getenv("GFX_CLIP_PLANES");
        bool hasClipExt = SDL_GL_ExtensionSupported("GL_EXT_clip_cull_distance") == SDL_TRUE;
        if (noClip) {
            glslSetClipMode(0);
        } else if (clipPlanes) {
            glslSetClipMode(hasClipExt ? 1 : 2);
        } else {
            // Keep default (1) for 0.60.4 parity - TESV NiDX9Renderer::Initialize
            // checks MaxUserClipPlanes >= 2 at 0xcd2d20
            glslSetClipMode(1);
        }
    }

    return true;
}

bool GLES3Renderer::initializeBackbufferFbo(uint32_t width, uint32_t height) {
    // Check if FBO already exists with the same size
    if (rtGlName_ && dsGlName_ && backbufferFbo_ &&
        surfaceSizeValid_ &&
        surfaceWidth_ == static_cast<int>(width) &&
        surfaceHeight_ == static_cast<int>(height)) {
        return true; // already created with correct size
    }

    // Clean up existing resources if size changed or first creation
    if (backbufferFbo_) {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDeleteFramebuffers(1, &backbufferFbo_);
        backbufferFbo_ = 0;
    }
    if (rtGlName_) {
        glDeleteTextures(1, &rtGlName_);
        rtGlName_ = 0;
    }
    if (dsGlName_) {
        glDeleteRenderbuffers(1, &dsGlName_);
        dsGlName_ = 0;
    }

    // Create color texture (RGBA8)
    glGenTextures(1, &rtGlName_);
    glBindTexture(GL_TEXTURE_2D, rtGlName_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    // Create depth-stencil renderbuffer (D24S8)
    glGenRenderbuffers(1, &dsGlName_);
    glBindRenderbuffer(GL_RENDERBUFFER, dsGlName_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    // Create FBO and attach
    GLuint fbo = 0;
    glGenFramebuffers(1, &backbufferFbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, backbufferFbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                           GL_TEXTURE_2D, rtGlName_, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                              GL_RENDERBUFFER, dsGlName_);

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        gfxLog("initializeBackbufferFbo: FBO incomplete 0x%x", status);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDeleteFramebuffers(1, &backbufferFbo_);
        backbufferFbo_ = 0;
        glDeleteTextures(1, &rtGlName_);
        rtGlName_ = 0;
        glDeleteRenderbuffers(1, &dsGlName_);
        dsGlName_ = 0;
        return false;
    }

    // Update surface size to match backbuffer for getSurfaceSize()
    surfaceWidth_ = static_cast<int>(width);
    surfaceHeight_ = static_cast<int>(height);
    surfaceSizeValid_ = true;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return true;
}

void GLES3Renderer::releaseGLResources() {
    if (glContext_ && window_)
        SDL_GL_MakeCurrent(static_cast<SDL_Window*>(window_),
                           static_cast<SDL_GLContext>(glContext_));

    if (glContext_) {
        for (auto& entry : programs_) if (entry.program) glDeleteProgram(entry.program);
        for (auto& entry : pipelinePrograms_) if (entry.program) glDeleteProgram(entry.program);
        for (auto& kv : pipelineCache_)
            if (kv.second) glDeleteProgramPipelines(1, &kv.second);
        for (auto& kv : samplerCache_)
            if (kv.second) glDeleteSamplers(1, &kv.second);
        for (auto& entry : textures_) if (entry.active && entry.name) glDeleteTextures(1, &entry.name);
        for (auto& entry : pipelineTextures_) if (entry.active && entry.name) glDeleteTextures(1, &entry.name);

        // Clean up backbuffer FBO
        if (backbufferFbo_) {
            glDeleteFramebuffers(1, &backbufferFbo_);
            backbufferFbo_ = 0;
        }
        if (rtGlName_) {
            glDeleteTextures(1, &rtGlName_);
            rtGlName_ = 0;
        }
        if (dsGlName_) {
            glDeleteRenderbuffers(1, &dsGlName_);
            dsGlName_ = 0;
        }

        // Clean up FBO cache
        for (auto& fbo : fboCache_) {
            if (fbo.fbo) glDeleteFramebuffers(1, &fbo.fbo);
        }
        fboCache_.clear();

        // Clean up fence syncs
        for (auto& fence : uboFenceRing_) {
            if (fence.sync) glDeleteSync(fence.sync);
        }
        uboFenceRing_.clear();

        for (unsigned p : preloadedPrograms_) glDeleteProgram(p);
        preloadedPrograms_.clear();

        programs_.clear();
        pipelinePrograms_.clear();
        freePrograms_.clear();
        pipelineCache_.clear();
        samplerCache_.clear();
        textures_.clear();
        pipelineTextures_.clear();
        std::memset(texUnits_, 0, sizeof(texUnits_));
        std::memset(unitCache_, 0, sizeof(unitCache_));
        textureStateDirty_ = false;
        activeTexUnit_ = 0;
        SDL_GL_DeleteContext(static_cast<SDL_GLContext>(glContext_));
    }
    glContext_ = nullptr;
    window_ = nullptr;
    surfaceSizeValid_ = false;
    surfaceWidth_ = surfaceHeight_ = 0;
    currentHandle_ = 0;
    currentGlProgram_ = 0xffffffffu;
    uboFenceHead_ = 0;
    uboFenceCapacity_ = 0;
    uboFenceEpoch_ = 0;
    uboFenceActive_ = false;
    currentFbo_ = 0;
}

const char* GLES3Renderer::driverInfo() { return driverInfo_; }

void GLES3Renderer::getSurfaceSize(int* outW, int* outH) {
    if (outW) *outW = surfaceWidth_;
    if (outH) *outH = surfaceHeight_;
}

bool GLES3Renderer::checkSurfaceSize(unsigned width, unsigned height) {
    return surfaceSizeValid_ && surfaceWidth_ == static_cast<int>(width) &&
           surfaceHeight_ == static_cast<int>(height);
}

void GLES3Renderer::querySurfaceSize(int* outW, int* outH) {
    EGLDisplay display = eglGetCurrentDisplay();
    EGLSurface surface = eglGetCurrentSurface(EGL_DRAW);
    EGLint width = 0, height = 0;
    if (display != EGL_NO_DISPLAY && surface != EGL_NO_SURFACE &&
        eglQuerySurface(display, surface, EGL_WIDTH, &width) == EGL_TRUE &&
        eglQuerySurface(display, surface, EGL_HEIGHT, &height) == EGL_TRUE &&
        width > 0 && height > 0) {
        surfaceWidth_ = width;
        surfaceHeight_ = height;
        surfaceSizeValid_ = true;
    }
    getSurfaceSize(outW, outH);
}

/* Slot 16 (R2 0x77ec9f4) exact disassembly port. */
bool GLES3Renderer::formatIsValid(unsigned fmt, bool flag, int mode) {
    const unsigned byte = fmt & 0xffu;
    if (((fmt - 1u) & 0xffu) >= 0x1cu) return false;
    if (!flag) return true;
    if ((mode & 0xff) == 2) return false;
    if (formatIsCompressed(fmt)) return false;
    if (byte > 0x18u) return true;
    const unsigned bit = 1u << byte;
    if (bit & 0x1800e00u) return false;
    if (bit & 0x38000u) {
        const unsigned char* info =
            reinterpret_cast<const unsigned char*>(driverInfo_);
        return (info[0x146] | info[0x147]) != 0;
    }
    if (bit & 0x1c0000u) {
        const unsigned char* info =
            reinterpret_cast<const unsigned char*>(driverInfo_);
        return info[0x146] != 0;
    }
    return true;
}

// Slot 09 (0x77eba54): multi-viewport/setter.
// Reference call: (0, 1.0f, renderer, 0, 0).
void GLES3Renderer::slot09(int target, float scale, Renderer* renderer, int a, int b) {
    (void)target; (void)scale; (void)renderer; (void)a; (void)b;
    // TODO-PORT: multi-viewport/setter
}

GLES3Renderer* GLES3Renderer::create() { return new GLES3Renderer(); }
GLES3Renderer* createGLES3RendererST() { return GLES3Renderer::create(); }
GLES3Renderer::ProgramEntry* GLES3Renderer::resolveEntry(unsigned handle) {
    if (isPipelineHandle(handle)) {
        unsigned idx = handle - 0x40000000u;
        if (idx < pipelinePrograms_.size()) return &pipelinePrograms_[idx];
        return nullptr;
    }
    if (handle == 0) return nullptr;
    unsigned idx = handle - 1;
    if (idx < programs_.size()) return &programs_[idx];
    return nullptr;
}

GLES3Renderer::TextureEntry* GLES3Renderer::resolveTexture(unsigned handle) {
    unsigned index = handle + 0xc0000000u;
    if (index < 0xbfffffff) {
        return index < pipelineTextures_.size() ? &pipelineTextures_[index] : nullptr;
    }
    if (handle == 0 || handle > textures_.size()) return nullptr;
    return &textures_[handle - 1];
}

GLES3Renderer::ProgramEntry* GLES3Renderer::resolveCurrentEntry() {
    return resolveEntry(currentHandle_);
}

unsigned GLES3Renderer::insertEntry(ProgramEntry entry) {
    // TLS forced-slot override (ref 0x77fd97c): place at programs_[next-1],
    // force pool mode, consume the override.
    uint32_t forced = g_forcedPoolSlot;
    if (forced != 0) {
        g_forcedPoolSlot = 0;
        pipelineMode_ = true; // pool+0x48 = 1
        if (programs_.size() < forced) programs_.resize(forced);
        programs_[forced - 1] = std::move(entry);
        return forced;
    }
    if (pipelineMode_) {
        pipelinePrograms_.push_back(std::move(entry));
        // ref: 0x3fffffff + count == 0x40000000 + (count - 1)
        return 0x3fffffffu + (unsigned)pipelinePrograms_.size();
    }
    if (!freePrograms_.empty()) {
        int idx = freePrograms_.back();
        freePrograms_.pop_back();
        programs_[idx] = std::move(entry);
        return (unsigned)idx + 1;
    }
    programs_.push_back(std::move(entry));
    return (unsigned)programs_.size();
}

unsigned GLES3Renderer::registerProgramEntry(unsigned program,
                                             const AttribBinding* bindings,
                                             int count, uint32_t* counter) {
    if (program == 0) return 0;
    if (counter) *counter += 1;
    ProgramEntry e;
    e.program = program;
    e.active = true;
    e.pipelineFlag = false;
    if (bindings && count > 0) {
        size_t bytes = count * 3;
        e.attribsBegin = malloc(bytes);
        e.attribsEnd = (char*)e.attribsBegin + bytes;
        e.attribsCap = e.attribsEnd;
        memcpy(e.attribsBegin, bindings, bytes);
    }
    resolveProgramUniforms(e);
    return insertEntry(std::move(e));
}

void GLES3Renderer::destroyEntry(ProgramEntry& e) {
    e = ProgramEntry(); // reset to fresh state (vectors/map freed by assignment)
}

// ---------------------------------------------------------------------------
// compileShader helper (ref 0x77fe8ec) — used by slot 41.
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::compileSeparateShader(int glType, const char* source) {
    GLuint shader = glCreateShader((GLenum)glType);
    const char* src = source;
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    GLint status = 0;
    glGetShaderiv(shader, kCompileStatus, &status);
    if (!status) {
        char log[2048];
        log[0] = 0;
        glGetShaderInfoLog(shader, 2048, nullptr, log);
        const char* stage = (glType == (int)kVertexShader) ? "vertex" : "fragment";
        gfxLog("%s shader error (sh %u): %s", stage, shader, log);
        if (g_helperSrcCount.fetch_add(1) <= 7)
            gfxLog("---- source ----\n%s\n---- end ----", source);
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

// ---------------------------------------------------------------------------
// resolveProgramUniforms (ref 0x77fe490)
// ---------------------------------------------------------------------------
void GLES3Renderer::resolveProgramUniforms(ProgramEntry& e) {
    unsigned prog = e.program;
    if (hasUBO_) { // this+0x4703
        GLuint idx = (GLuint)glGetUniformBlockIndex(prog, "lb_vB");
        if (idx != (GLuint)-1) {
            GLint size = 0;
            glGetActiveUniformBlockiv(prog, idx, kUniformBlockDataSize, &size);
            glUniformBlockBinding(prog, idx, 0);
            e.vsUbSize = (uint32_t)size;
        }
        idx = (GLuint)glGetUniformBlockIndex(prog, "lb_pB");
        if (idx != (GLuint)-1) {
            GLint size = 0;
            glGetActiveUniformBlockiv(prog, idx, kUniformBlockDataSize, &size);
            glUniformBlockBinding(prog, idx, 1);
            e.psUbSize = (uint32_t)size;
        }
    }
    e.lb_bgra  = glGetUniformLocation(prog, "lb_bgra");
    e.lb_vp    = glGetUniformLocation(prog, "lb_vp");
    e.lb_atest = glGetUniformLocation(prog, "lb_atest");
    e.lb_srgb  = glGetUniformLocation(prog, "lb_srgb");
    e.lb_clip  = glGetUniformLocation(prog, "lb_clip");
    e.lb_clipW = glGetUniformLocation(prog, "lb_clipW");
    e.lb_clipN = glGetUniformLocation(prog, "lb_clipN");

    GLint n = 0;
    glGetProgramiv(prog, kActiveUniforms, &n);
    if (n < 1) return;
    for (GLint i = 0; i < n; i++) {
        GLchar name[64];
        GLsizei len = 0;
        GLint size = 0;
        GLenum type = 0;
        name[0] = 0;
        glGetActiveUniform(prog, (GLuint)i, 64, &len, &size, &type, name);
        char* br = strchr(name, '['); // strip array suffix
        if (br) *br = 0;
        // Exact 5-char prefix matches (ref compares bytes 0..4 and requires
        // byte 5 == 0).
        if (!strcmp(name, "lb_vc")) { e.lb_vc = glGetUniformLocation(prog, "lb_vc"); e.lb_vcSize = (uint32_t)size; }
        else if (!strcmp(name, "lb_pc")) { e.lb_pc = glGetUniformLocation(prog, "lb_pc"); e.lb_pcSize = (uint32_t)size; }
        else if (!strcmp(name, "lb_vi")) { e.lb_vi = glGetUniformLocation(prog, "lb_vi"); e.lb_viSize = (uint32_t)size; }
        else if (!strcmp(name, "lb_pi")) { e.lb_pi = glGetUniformLocation(prog, "lb_pi"); e.lb_piSize = (uint32_t)size; }
        else if (!strcmp(name, "lb_vb")) { e.lb_vb = glGetUniformLocation(prog, "lb_vb"); e.lb_vbSize = (uint32_t)size; }
        else if (!strcmp(name, "lb_pb")) { e.lb_pb = glGetUniformLocation(prog, "lb_pb"); e.lb_pbSize = (uint32_t)size; }
        int slot = 0;
        if (sscanf(name, "lb_ps_s%d", &slot) == 1) {
            setSamplerUniform(e, glGetUniformLocation(prog, name), slot);
        } else if (sscanf(name, "lb_vs_s%d", &slot) == 1) {
            setSamplerUniform(e, glGetUniformLocation(prog, name), slot + 0x10);
        }
    }
}

// ---------------------------------------------------------------------------
// setSamplerUniform (ref 0x77fe854)
// ---------------------------------------------------------------------------
void GLES3Renderer::setSamplerUniform(ProgramEntry& e, int loc, int slot) {
    if (loc < 0) return;
    if (hasProgramUniform1i_) { // this+0x2e8
        glProgramUniform1i(e.program, loc, slot);
        return;
    }
    GLint cur = 0;
    glGetIntegerv(kCurrentProgram, &cur);
    if (cur != (GLint)e.program) glUseProgram(e.program);
    glUniform1i(loc, slot);
    if (cur != (GLint)e.program) glUseProgram(cur);
}

// ---------------------------------------------------------------------------
// applyCurrentProgram (ref 0x77fe9e0)
// ---------------------------------------------------------------------------
void GLES3Renderer::applyCurrentProgram() {
    ProgramEntry* entry = resolveCurrentEntry();
    if (entry && entry->active) {
        if (!entry->pipelineFlag) {
            if (currentGlProgram_ != entry->program) {
                glUseProgram(entry->program);
                currentGlProgram_ = entry->program;
            }
            return;
        }
        // Pipeline entry: detach the GL program, bind/create the pipeline.
        glUseProgram(0);
        currentGlProgram_ = 0;
        auto it = pipelineCache_.find(entry->pipelineId);
        if (it != pipelineCache_.end()) {
            glBindProgramPipeline(it->second);
            return;
        }
        unsigned pipe = 0;
        glGenProgramPipelines(1, &pipe);
        ProgramEntry* vsE = resolveEntry(entry->vsHandle); // bounds only
        ProgramEntry* fsE = resolveEntry(entry->fsHandle);
        if (vsE) glUseProgramStages(pipe, kVertexShaderBit, vsE->program);
        if (fsE) glUseProgramStages(pipe, kFragmentShaderBit, fsE->program);
        pipelineCache_[entry->pipelineId] = pipe;
        glBindProgramPipeline(pipe);
        return;
    }
    // Invalid / no current program.
    if (currentGlProgram_ != 0) {
        glUseProgram(0);
        currentGlProgram_ = 0;
    }
}

// ---------------------------------------------------------------------------
// getProgramBinary buffer grow helper (ref 0x77d3704: ensure capacity for
// `delta` more bytes and advance dataEnd).
// ---------------------------------------------------------------------------
void GLES3Renderer::growProgramBinary(ProgramBinary* out, size_t delta) {
    char* data = (char*)out->data;
    char* end = (char*)out->dataEnd;
    char* cap = (char*)out->capEnd;
    size_t used = (size_t)(end - data);
    size_t want = used + delta;
    if (want > (size_t)(cap - data)) {
        size_t newCap = cap ? (size_t)(cap - data) : 0;
        if (newCap < want) newCap = want;
        char* nd = (char*)operator new(newCap);
        if (used) memcpy(nd, data, used);
        if (data) operator delete(data);
        out->data = nd;
        out->capEnd = nd + newCap;
        data = nd;
        cap = nd + newCap;
    }
    out->dataEnd = data + want;
}

// ---------------------------------------------------------------------------
// Slot 31 (0x77efe44): setVertexDecl
// ---------------------------------------------------------------------------
void GLES3Renderer::setVertexDecl(unsigned handle) { vertexDeclHandle_ = handle; }

// ---------------------------------------------------------------------------
// Slot 32 (0x77efe4c): setVertexAttribDesc
// ---------------------------------------------------------------------------
void GLES3Renderer::setVertexAttribDesc(unsigned index, uint32_t a, uint32_t b,
                                        uint32_t c) {
    if (index > 0xFu) return;
    attribState_[index].a = a;
    attribState_[index].b = b;
    attribState_[index].c = c;
}

// ---------------------------------------------------------------------------
// Slot 33 (0x77efe6c): setVertexState
// ---------------------------------------------------------------------------
void GLES3Renderer::setVertexState(unsigned value, bool flag) {
    vertexStateE00_ = value;
    vertexStateE04_ = flag ? 1 : 0;
}

// ---------------------------------------------------------------------------
// Port-owned pool helpers (F49). Ref evidence:
//   slot13 0x77ebf1c — VB create: glGenBuffers + pool insert at +0xd08,
//     0x40-byte BufferRecord {name@0x00, valid@0x28, baseOffset@0x34};
//     handle = 1-based index (or +0xc0000000 pipeline space).
//   slot29 0x77ef918 — decl create: handle = ++counter(+0x318);
//     0x20-byte VertexDeclRecord {attribsBegin@0x00, attribsEnd@0x08,
//     capEnd@0x10, handle@0x18} inserted into declPoolRegular_ (+0xd58).
// Simplifications vs ref (non-critical): no free-list reuse (ref +0xd20/
// +0xd70), no UBO staging (+0x2d8..), no eviction. Handles stay valid as
// stable pool indexes; retired records resolve as invalid/empty.
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::registerVBPool(uint32_t glName, unsigned size,
                                       bool dynamic) {
    (void)size; (void)dynamic; // GL name/usage owned by the device wrapper
    if (!glName) return 0;
    BufferRecord rec;
    rec.name = glName;
    rec.valid = 1;
    rec.baseOffset = 0;
    vbPoolRegular_.push_back(rec);
    return static_cast<unsigned>(vbPoolRegular_.size()); // 1-based
}

void GLES3Renderer::retireVBPool(unsigned handle) {
    if (handle == 0 || handle > vbPoolRegular_.size()) return;
    BufferRecord& r = vbPoolRegular_[handle - 1];
    r.valid = 0; // keep index stable; GL name freed by the device wrapper
}

unsigned GLES3Renderer::registerDeclPool(const void* attribs, unsigned count) {
    void* copy = nullptr;
    if (count > 0 && attribs) {
        copy = malloc(count * 8u);
        if (!copy) return 0;
        memcpy(copy, attribs, count * 8u);
    }
    VertexDeclRecord rec;
    rec.attribsBegin = copy;
    rec.attribsEnd = static_cast<uint8_t*>(copy) + count * 8u;
    rec.field10 = 0;
    rec.count = ++declHandleCounter_; // ref: handle = ++(*(u32*)(this+0x318))
    declPoolRegular_.push_back(rec);
    return rec.count;
}

void GLES3Renderer::retireDeclPool(unsigned handle) {
    if (handle == 0 || handle > declPoolRegular_.size()) return;
    VertexDeclRecord& r = declPoolRegular_[handle - 1];
    if (r.attribsBegin && r.attribsBegin != r.attribsEnd) {
        free(r.attribsBegin);
    }
    r.attribsBegin = nullptr;
    r.attribsEnd = nullptr;
}

// F55: texture pool registration. Ref pools: 44-byte TextureEntry vectors
// at +0x8b8 (normal, 1-based handles) / +0x8e8 (pipeline, +0xC0000000
// space); resolveTexture(handle) indexes the normal pool. Retired entries
// keep their index (active=0) so bound units unbind cleanly instead of
// shifting (same policy as retireVBPool).
unsigned GLES3Renderer::registerTexture(uint32_t glName, uint32_t target,
                                        uint32_t internalFmt, unsigned width,
                                        unsigned height, unsigned levels) {
    if (!glName) return 0;
    TextureEntry e;
    e.name = glName;
    e.target = target;
    e.format = internalFmt;
    e.width = width;
    e.height = height;
    e.levels = levels;
    e.active = 1;
    e.cachedMaxLevel = -1;
    textures_.push_back(e);
    return static_cast<unsigned>(textures_.size()); // 1-based
}

void GLES3Renderer::unregisterTexture(unsigned handle) {
    if (handle == 0 || handle > textures_.size()) return;
    textures_[handle - 1].active = 0; // GL name freed by the device wrapper
}

// Port-owned indexed draw (F49): same D3D9 primitive mapping as draw()
// (ref slot54 0x77f1978) but element-indexed. Ref slot55 (0x77f1ab4) adds
// BaseVertex/instanced variants + command tracker — TODO, not yet ported.
// startOffset is the element-array byte offset (startIndex * elemSize).
void GLES3Renderer::drawIndexed(int mode, unsigned startOffset,
                                unsigned count, unsigned glIndexType) {
    ProgramEntry* entry = flushTextureState();
    if (count == 0 || !entry) return;
    unsigned mask = applyVertexAttributes(*entry, attribState_, 0, 0);
    postApplyProgram(*entry, mask);

    const void* offsetPtr =
        reinterpret_cast<const void*>(static_cast<uintptr_t>(startOffset));
    GLenum glMode = 0;
    unsigned m = mode & 0xFFu;
    if (m == 1) {
        recordDraw(count);
        glDrawElements(0, (GLsizei)count, glIndexType, offsetPtr); // POINTS
        return;
    }
    switch (m) {
    case 2: glMode = 1; break; // GL_LINES
    case 3: glMode = 3; break; // GL_LINE_STRIP
    case 4: glMode = 4; break; // GL_TRIANGLES
    case 5: glMode = 5; break; // GL_TRIANGLE_STRIP
    case 6: glMode = 6; break; // GL_TRIANGLE_FAN
    default: glMode = 4; break;
    }
    recordDraw(count);
    glDrawElements(glMode, (GLsizei)count, glIndexType, offsetPtr);
}

// F58: set the current index buffer for slot55 draws. Ref keeps the bound
// index buffer name/type in renderer state; device sets this via
// SetIndices/DrawIndexedPrimitive.
void GLES3Renderer::setIndexBuffer(unsigned name, GLenum type) {
    indexBufferName_ = name;
    indexBufferType_ = type;
}

// F58: Slot 55 (0x77f1ab4): indexed draw with full ref variant logic.
// primitiveType = D3DPT_*, startIndex/primCount in elements,
// baseVertexIndex (0 = none), instanceCount (>0 => instanced variant),
// flags (0 = plain). Ref command tracker (0x7800398) called with the
// mode transform (tabel @R2 0x4a70cf0) and count.
// Decode notes:
//   - Resolves entry via flushTextureState(), applyVertexAttributes(),
//     postApplyProgram() — same as draw().
//   - glMode from primitiveType: 1=POINTS? Actually ref table: D3DPT 1->0,
//     2->1(LINES), 3->3(LINE_STRIP), 4->4(TRIANGLES), 5->5(TRIANGLE_STRIP),
//     6->6(TRIANGLE_FAN), default->4.
//   - Command tracker: FUN_07800398(renderer, modeTransform, primCount)
//     where modeTransform = glMode<=2 ? 4 : (glMode==3 ? baseVertex+1 :
//     baseVertex+2) — the ref seems to compute a "vertex start" hint for
//     the tracker, not the actual GL count. Port: recordDraw(primCount).
//   - Variant selection: instanceCount>0 -> Instanced* ; baseVertex!=0 ->
//     BaseVertex* ; else plain glDrawElements / DrawRangeElements variants.
//   - Range variants clamp startIndex+primCount as max index.
void GLES3Renderer::drawIndexedElements(int primitiveType, int startIndex,
                                        int primCount, int baseVertexIndex,
                                        int instanceCount, int flags) {
    (void)flags;
    ProgramEntry* entry = flushTextureState();
    if (primCount == 0 || !entry) return;
    unsigned mask = applyVertexAttributes(*entry, attribState_, 0, 0);
    postApplyProgram(*entry, mask);

    GLenum glMode = 4; // GL_TRIANGLES
    unsigned m = primitiveType & 0xFFu;
    if (m == 1) {
        glMode = 0; // GL_POINTS
    } else if (m == 2) {
        glMode = 1; // GL_LINES
    } else if (m == 3) {
        glMode = 3; // GL_LINE_STRIP
    } else if (m == 4) {
        glMode = 4; // GL_TRIANGLES
    } else if (m == 5) {
        glMode = 5; // GL_TRIANGLE_STRIP
    } else if (m == 6) {
        glMode = 6; // GL_TRIANGLE_FAN
    }

    // Ref command tracker: mode transform + count. Port: recordDraw(primCount).
    recordDraw(primCount);

    const void* offsetPtr =
        reinterpret_cast<const void*>(static_cast<uintptr_t>(startIndex) *
                                      (indexBufferType_ == GL_UNSIGNED_INT
                                           ? 4u
                                           : 2u));

    // GLES3.0 has no glDrawElements*BaseVertex entry point; baseVertexIndex
    // is acknowledged but not applied (documented deviation). Ref variant
    // selection preserved: instanceCount>0 -> glDrawElementsInstanced.
    if (instanceCount > 0) {
        glDrawElementsInstanced(glMode, (GLsizei)primCount,
                                indexBufferType_, offsetPtr,
                                (GLsizei)instanceCount);
    } else {
        glDrawElements(glMode, (GLsizei)primCount, indexBufferType_,
                       offsetPtr);
    }
}

// Command tracker (ref 0x7800398, decoded dis_7800398.txt + dis_77f5660.txt
// + dis_77f6ba8.txt). count = number of primitives drawn.
//   drawCounter_++ (+0x148)
//   TrackA (+0x249): look up the node for trackerKey_ in the u64-keyed
//     table (+0x270); if the key differs from the memoised previous key
//     (+0x258): switches (+0x14)++ and memoise; count (+0x10)++;
//     weighted += max(stride,1) * count.
//   else TrackB (+0x248): ref gates on the FBO cache entry matching +0x250
//     (undecoded writer; port updates whenever enabled): countB (+0x18)++;
//     weightedB += max(stride,1) * count.
// The key itself is refreshed by syncFramebufferState when the RT dirty
// flag fires (packed slot0/slot4 field04). The track flags default off in
// a fresh process and their writers are not decoded — the structure is in
// place and activates if the reference ever enables them.
void GLES3Renderer::commandTracker(uint32_t count) {
    drawCounter_++; /* +0x148 */

    uint32_t stride = drawStride_;
    if (stride < 2) stride = 1; /* ref: cmp #1; csinc -> max(stride,1) */

    if (drawTrackA_) {
        RtStatsNode& n = rtStats_[trackerKey_];
        n.key = trackerKey_;
        if (trackerKey_ != trackerLastKey_) {
            n.switchesA++;                /* +0x14 */
            trackerLastKey_ = trackerKey_; /* +0x258 */
        }
        n.countA++;                        /* +0x10 */
        n.weightedA += (uint64_t)stride * count; /* +0x8 */
    } else if (drawTrackB_) {
        // Ref gates the per-draw TrackB update on +0x830 == +0x250 (FBO
        // cache entry stability); +0x250's writer is not decoded, so the
        // port updates whenever TrackB is enabled (documented approx).
        RtStatsNode& n = rtStats_[trackerKey_];
        n.key = trackerKey_;
        n.countB++;                        /* +0x18 */
        n.weightedB += (uint64_t)stride * count; /* +0x20 */
    }
}

// TrackB stats update invoked from syncFramebufferState when the RT dirty
// flag fires (ref 0x77f5660 call site at 0x77f9cec). The reference helper
// manages GPU timer queries (glEndQuery 0x88bf) around the node update; the
// query plumbing is profiling-only and the track flags are never set by any
// decoded writer, so the port keeps the observable counter effect only.
void GLES3Renderer::updateTrackBStats() {
    if (!drawTrackB_) return;
    RtStatsNode& n = rtStats_[trackerKey_];
    n.key = trackerKey_;
    n.countB++;
}

// Port-owned surface blit (F52): StretchRect GPU->GPU. Temp read/write
// FBOs around glBlitFramebuffer (color only), restoring the previous
// framebuffer binding. Format-incompatible pairs fail the blit (GL error
// + incomplete status) — reported as false; the caller (device) leaves the
// surfaces untouched in that case.
bool GLES3Renderer::blitSurface(unsigned srcGl, int srcL, int srcT, int srcW,
                                int srcH, unsigned dstGl, int dstL, int dstT,
                                int dstW, int dstH, bool linear) {
    if (!srcGl || !dstGl || srcW <= 0 || srcH <= 0 || dstW <= 0 || dstH <= 0) {
        return false;
    }
    GLint prevFbo = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);

    GLuint readFbo = 0, writeFbo = 0;
    glGenFramebuffers(1, &readFbo);
    glGenFramebuffers(1, &writeFbo);
    bool ok = false;
    if (readFbo && writeFbo) {
        glBindFramebuffer(GL_READ_FRAMEBUFFER, readFbo);
        glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                               GL_TEXTURE_2D, srcGl, 0);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, writeFbo);
        glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                               GL_TEXTURE_2D, dstGl, 0);
        if (glCheckFramebufferStatus(GL_READ_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE &&
            glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
            glBlitFramebuffer(srcL, srcT, srcL + srcW, srcT + srcH,
                              dstL, dstT, dstL + dstW, dstT + dstH,
                              GL_COLOR_BUFFER_BIT,
                              linear ? GL_LINEAR : GL_NEAREST);
            ok = glGetError() == GL_NO_ERROR;
        }
    }
    glDeleteFramebuffers(1, &readFbo);
    glDeleteFramebuffers(1, &writeFbo);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, prevFbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, prevFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
    return ok;
}

// Slot 20 (0x77ed518): generate mipmaps for a registered texture handle.
void GLES3Renderer::slot20(unsigned handle) {
    TextureEntry* texture = resolveTexture(handle);
    if (!texture || !texture->active) return;
    if (activeTexUnit_ != 20) {
        glActiveTexture(0x84d4); // GL_TEXTURE0 + 20
        activeTexUnit_ = 20;
    }
    glBindTexture(texture->target, texture->name);
    glGenerateMipmap(texture->target);
    (void)glGetError();
}

// Slot 21 (0x77ed608): copy changed 16-byte sampler descriptor.
void GLES3Renderer::slot21(unsigned unit, uint32_t type, uint32_t value) {
    if (unit >= 20 || type >= 14) return;
    textureStageStates_[unit][type] = value;

    // Map D3DTSS_* to TexUnitDesc fields for flushTextureState consumption.
    TexUnitDesc& desc = texUnits_[unit];
    bool changed = false;
    switch (type) {
    case 11: // D3DTSS_ADDRESSU
        if (desc.wrapS != (uint8_t)value) { desc.wrapS = (uint8_t)value; changed = true; }
        break;
    case 12: // D3DTSS_ADDRESSV
        if (desc.wrapT != (uint8_t)value) { desc.wrapT = (uint8_t)value; changed = true; }
        break;
    case 13: // D3DTSS_ADDRESSW
        if (desc.wrapR != (uint8_t)value) { desc.wrapR = (uint8_t)value; changed = true; }
        break;
    case 4:  // D3DTSS_MINFILTER
        if (desc.mipMode != (uint8_t)value) { desc.mipMode = (uint8_t)value; changed = true; }
        break;
    case 2:  // D3DTSS_MAXMIPLEVEL (approx mapping)
        if (desc.maxLevelClamp != (uint8_t)value) { desc.maxLevelClamp = (uint8_t)value; changed = true; }
        break;
    case 15: // D3DTSS_MAGFILTER
        if (desc.magFilter != (uint8_t)value) { desc.magFilter = (uint8_t)value; changed = true; }
        break;
    default:
        break;
    }
    if (changed) {
        desc.cachedSampler = 0;
        desc.enabled = 1;
        textureStateDirty_ = true;
    }
}

// Slot 22 (0x77ed6fc): update a texture unit's handle and mark state dirty.
void GLES3Renderer::slot22(unsigned unit, unsigned handle) {
    if (unit >= 20 || texUnits_[unit].textureHandle == handle) return;
    texUnits_[unit].textureHandle = handle;
    texUnits_[unit].enabled = 1;
    textureStateDirty_ = true;
}

// Slot 23 (0x77ed73c): setRenderTarget(int target, int a, int b, int c).
// Reference calls: (1,0,0,0), (2,0,0,0), (3,0,0,0), (0,-1,0,0).
// Slot 12 (0x77ebc9c): Clear — ref device caller FUN_078cd018 (F51).
// syncFramebufferState first (binds the RT FBO), then permissive masks +
// glClearColor/glClearDepthf/glClearStencil + glClear(bits). Rect path
// scissors per rect; full clear disables scissor around glClear. Desired
// mask state (+0x858/+0x85d/+0x874) restored at the end.
// Ref extras not ported: +0xdd checkerboard half-res scissor math,
// +0x121/+0x124/+0x128 RT-scale scissor scaling, post-loop viewport
// re-apply (0x77f9a30) — Skyrim clears are full-target or single-rect.
void GLES3Renderer::slot12(unsigned mask, const float* color, float z,
                           unsigned stencil, const ClearRect* rects,
                           unsigned rectCount) {
    syncFramebufferState();

    unsigned bits = 0;
    if (mask & 1) { // D3DCLEAR_TARGET
        if (colorMaskCurrent_ != 0xf) {
            glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
            colorMaskCurrent_ = 0xf;
        }
        if (color) glClearColor(color[0], color[1], color[2], color[3]);
        bits |= 0x4000; // GL_COLOR_BUFFER_BIT
    }
    if (mask & 2) { // D3DCLEAR_ZBUFFER
        if (depthMaskCurrent_ != 1) {
            glDepthMask(GL_TRUE);
            depthMaskCurrent_ = 1;
        }
        glClearDepthf(z);
        bits |= 0x100; // GL_DEPTH_BUFFER_BIT
    }
    if (mask & 4) { // D3DCLEAR_STENCIL
        if (stencilMaskCurrent_ != 0xff) {
            glStencilMask(0xff);
            stencilMaskCurrent_ = 0xff;
        }
        glClearStencil((GLint)stencil);
        bits |= 0x400; // GL_STENCIL_BUFFER_BIT
    }
    if (bits == 0) return;

    GLboolean scissorOn = GL_FALSE;
    glGetBooleanv(GL_SCISSOR_TEST, &scissorOn);

    if (rects && rectCount >= 1) {
        glEnable(GL_SCISSOR_TEST);
        for (unsigned i = 0; i < rectCount; ++i) {
            const ClearRect& r = rects[i];
            glScissor(r.left, r.top, r.width, r.height);
            glClear(bits);
        }
        // Ref re-applies viewport/scissor state (0x77f9a30) after the loop;
        // the port restores the pre-clear scissor enable instead.
        if (!scissorOn) glDisable(GL_SCISSOR_TEST);
    } else {
        if (scissorOn) glDisable(GL_SCISSOR_TEST);
        glClear(bits);
        if (scissorOn) glEnable(GL_SCISSOR_TEST);
    }

    // Restore desired mask state (ref +0x858/+0x85d/+0x874)
    if (colorMaskCurrent_ != (colorMaskDesired_ & 0xf)) {
        glColorMask((colorMaskDesired_ & 1) != 0,
                    ((colorMaskDesired_ >> 1) & 1) != 0,
                    ((colorMaskDesired_ >> 2) & 1) != 0,
                    ((colorMaskDesired_ >> 3) & 1) != 0);
        colorMaskCurrent_ = colorMaskDesired_ & 0xf;
    }
    if (depthMaskCurrent_ != depthMaskDesired_) {
        glDepthMask(depthMaskDesired_ != 0);
        depthMaskCurrent_ = depthMaskDesired_;
    }
    if (stencilMaskCurrent_ != stencilMaskDesired_) {
        glStencilMask((GLuint)stencilMaskDesired_);
        stencilMaskCurrent_ = stencilMaskDesired_;
    }
}

// Slot 23 (ref 0x77ed73c, decoded pseudoc_slot23.txt): set render target.
// Ref signature (rtIndex, field04, w20, w24); device callers:
// FUN_077cccb0 (SetRenderTarget) passes (idx, field04, w20, w24),
// FUN_077cc83c (ColorFill) passes (0, field04, w20). Ref behaviour:
//   - per-slot 12-byte state array at +0x7c4 (guarded idx < 4); any change
//     of (field04, w20, w24) sets the RT dirty flag +0x800 = 1;
//   - depth-pool resolution stores +0x7a4 (skipped: the port binds DS
//     explicitly via slot24 and has no pool-handle indirection);
//   - viewport/scissor recompute tail for the Modified-UI-resolution
//     feature (skipped: the port owns viewport scaling via its slot5 path
//     and the bbW/bbH launch extras; documented non-critical).
// Port convention: field04 carries the GL texture name (0 = backbuffer;
// the ref's -1 marker was normalised in F50). Slot 0 additionally drives
// rtGlName_ for syncFramebufferState. FBO binding happens at draw time.
void GLES3Renderer::slot23(int rtIndex, int field04, int w20, int w24) {
    if (rtIndex >= 0 && rtIndex < 4) {
        RtSlotState& s = rtSlotStates_[rtIndex];
        if (s.field04 != field04 || s.w20 != w20 || s.w24 != w24) {
            s.field04 = field04;
            s.w20 = w20;
            s.w24 = w24;
            rtDirtyFlag_ = true; /* ref +0x800 */
        }
    }
    if (rtIndex == 0) {
        rtGlName_ = (uint32_t)field04;
    }
}

// Slot 24 (0x77edae8): setDepthStencil(field04, w20, w24). Reference device
// caller FUN_077ccefc passes the DS surface's field04 (GL texture name;
// 0 = none/backbuffer depth). w20/w24 accepted for signature parity.
void GLES3Renderer::slot24(int field04, int w20, int w24) {
    (void)w20; (void)w24;
    dsGlName_ = (uint32_t)field04;
}

// ---------------------------------------------------------------------------
// Slot 34 (0x77efe78): createProgramFromSources
unsigned GLES3Renderer::createProgramFromSources(const char* vsSource,
                                                 const char* fsSource,
                                                 const AttribBinding* bindings,
                                                 int count) {
    unsigned p = linkProgramFromSources(vsSource, fsSource, bindings, count);
    return bindAttribs(p, bindings, count);
}

// ---------------------------------------------------------------------------
// Slot 35 (0x77efeb8): deleteProgram
// ---------------------------------------------------------------------------
void GLES3Renderer::deleteProgram(unsigned program) {
    ProgramEntry* entry = resolveEntry(program);
    if (!entry || !entry->active) return;

    if (entry->pipelineFlag) {
        // Erase the pipeline-cache node and delete the GL pipeline.
        auto it = pipelineCache_.find(entry->pipelineId);
        if (it != pipelineCache_.end()) {
            unsigned pipe = it->second;
            if (pipe) glDeleteProgramPipelines(1, &pipe);
            pipelineCache_.erase(it);
        }
    } else {
        if (entry->program == currentGlProgram_) currentGlProgram_ = 0xFFFFFFFFu;
        glDeleteProgram(entry->program);
    }

    entry->active = false;
    if (program != 0 && !pipelineMode_) {
        // Push handle-1 onto the free list (bounds-checked in the reference).
        if (program - 1 < programs_.size()) freePrograms_.push_back((int)(program - 1));
    }
    if (currentHandle_ == program) currentHandle_ = 0;
}

unsigned GLES3Renderer::findProgramHandle(unsigned glProgram) {
    for (size_t i = 0; i < programs_.size(); ++i) {
        if (programs_[i].program == glProgram && programs_[i].active)
            return (unsigned)i + 1;
    }
    for (size_t i = 0; i < pipelinePrograms_.size(); ++i) {
        if (pipelinePrograms_[i].program == glProgram && pipelinePrograms_[i].active)
            return 0x3fffffffu + (unsigned)i;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Slot 36 (0x77f01fc): separate-shader limit
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::slot36() {
    return hasSeparateShaders_ ? separateLimit_ : 0;
}

// ---------------------------------------------------------------------------
// Slot 37 (0x77f0210): createProgramSeparate
//   p = slot39(type, source, bindings, count);
//   return slot40(type, p, bindings, count);
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::createProgramSeparate(int type, const char* source,
                                              const AttribBinding* bindings,
                                              int count) {
    unsigned p = compileSeparateProgram(type, source, bindings, count);
    return registerProgram(type, p, bindings, count);
}

// ---------------------------------------------------------------------------
// Slot 38 (0x77f0250): createPipeline
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::createPipeline(unsigned vsHandle, unsigned fsHandle) {
    ProgramEntry* vsE = resolveEntry(vsHandle);
    ProgramEntry* fsE = resolveEntry(fsHandle);
    if (!vsE || !fsE) return 0;
    if (!hasSeparateShaders_) return 0; // this+0x2e9
    if (!vsE->active || !fsE->active) return 0;

    ProgramEntry e;
    e.program = 0;
    e.active = true;
    e.pipelineFlag = true;
    e.vsHandle = vsHandle;
    e.fsHandle = fsHandle;
    // Copy VS bindings (raw pointer array)
    if (vsE->attribsBegin && vsE->attribsBegin != vsE->attribsEnd) {
        size_t bytes = (char*)vsE->attribsEnd - (char*)vsE->attribsBegin;
        e.attribsBegin = malloc(bytes);
        e.attribsEnd = (char*)e.attribsBegin + bytes;
        e.attribsCap = e.attribsEnd;
        memcpy(e.attribsBegin, vsE->attribsBegin, bytes);
    }
    e.pipelineId = ++pipelineIdCounter_; // ++this+0x2f0
    ++pipelineCreateCounter_;            // ++this+0x2f8
    // No resolveProgramUniforms call (map stays empty).
    return insertEntry(std::move(e));
}

// ---------------------------------------------------------------------------
// Slot 39 (0x77f0660): compileSeparateProgram
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::compileSeparateProgram(int type, const char* source,
                                               const AttribBinding* bindings,
                                               int count) {
    if (!hasSeparateShaders_) return 0; // this+0x2e9
    GLenum glType = ((type & 0xFF) == 0) ? kVertexShader : kFragmentShader;
    GLuint shader = glCreateShader(glType);
    const char* src = source;
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    GLint status = 0;
    glGetShaderiv(shader, kCompileStatus, &status);
    if (!status) {
        char log[2048];
        log[0] = 0;
        glGetShaderInfoLog(shader, 2048, nullptr, log);
        const char* stage = ((type & 0xFF) == 0) ? "vertex" : "fragment";
        gfxLog("separate %s shader error: %s", stage, log);
        if (g_sepShaderSrcCount.fetch_add(1) <= 3)
            gfxLog("---- source ----\n%s\n---- end ----", source);
        glDeleteShader(shader);
        return 0;
    }
    unsigned prog = glCreateProgram();
    glProgramParameteri(prog, kProgramSeparable, 1);
    glAttachShader(prog, shader);
    if (count >= 1 && bindings) {
        for (int i = 0; i < count; i++) {
            char buf[16];
            snprintf(buf, sizeof(buf), "lb_a%d", bindings[i].location);
            glBindAttribLocation(prog, bindings[i].location, buf);
        }
    }
    glLinkProgram(prog);
    glDetachShader(prog, shader);
    glDeleteShader(shader);
    GLint linked = 0;
    glGetProgramiv(prog, kLinkStatus, &linked);
    if (!linked) {
        char log[2048];
        log[0] = 0;
        glGetProgramInfoLog(prog, 2048, nullptr, log);
        gfxLog("separate program link error: %s", log);
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

// ---------------------------------------------------------------------------
// Slot 40 (0x77f0840): registerProgram  (type ignored; ++this+0x2f4)
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::registerProgram(int type, unsigned program,
                                        const AttribBinding* bindings,
                                        int count) {
    (void)type;
    return registerProgramEntry(program, bindings, count, &programRegisterCounter_);
}

// ---------------------------------------------------------------------------
// Slot 41 (0x77f0ad4): linkProgramFromSources
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::linkProgramFromSources(const char* vsSource,
                                               const char* fsSource,
                                               const AttribBinding* bindings,
                                               int count) {
    unsigned vs = compileSeparateShader((int)kVertexShader, vsSource);
    unsigned fs = compileSeparateShader((int)kFragmentShader, fsSource);
    if (!vs || !fs) {
        if (vs) glDeleteShader(vs);
        if (fs) glDeleteShader(fs);
        return 0;
    }
    unsigned prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    if (count >= 1 && bindings) {
        for (int i = 0; i < count; i++) {
            char buf[16];
            snprintf(buf, sizeof(buf), "lb_a%d", bindings[i].location);
            glBindAttribLocation(prog, bindings[i].location, buf);
        }
    }
    glProgramParameteri(prog, kProgramBinaryRetrievable, 1);
    glLinkProgram(prog);
    glDetachShader(prog, vs);
    glDetachShader(prog, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint linked = 0;
    glGetProgramiv(prog, kLinkStatus, &linked);
    if (!linked) {
        char log[2048];
        log[0] = 0;
        glGetProgramInfoLog(prog, 2048, nullptr, log);
        gfxLog("program link error: %s", log);
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

// ---------------------------------------------------------------------------
// Slot 42 (0x77f0c50): bindAttribs  (++this+0x2fc)
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::bindAttribs(unsigned program,
                                    const AttribBinding* bindings, int count) {
    return registerProgramEntry(program, bindings, count, &bindProgramCounter_);
}

// ---------------------------------------------------------------------------
// Slot 43 (0x77f0ee4): compileShaderObject
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::compileShaderObject(int type, const char* source) {
    GLenum glType = ((type & 0xFF) == 0) ? kVertexShader : kFragmentShader;
    GLuint shader = glCreateShader(glType);
    const char* src = source;
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    GLint status = 0;
    glGetShaderiv(shader, kCompileStatus, &status);
    if (!status) {
        char log[1024];
        log[0] = 0;
        glGetShaderInfoLog(shader, 1024, nullptr, log);
        if (g_preloadLogCount.fetch_add(1) <= 7) {
            const char* stage = ((type & 0xFF) == 0) ? "vertex" : "fragment";
            gfxLog("preload: %s shader error: %s", stage, log);
        }
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

// ---------------------------------------------------------------------------
// Slot 44 (0x77f0fc8): createProgramObjects  (vs/fs are GL shader objects)
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::createProgramObjects(unsigned vs, unsigned fs,
                                             const AttribBinding* bindings,
                                             int count) {
    if (!vs || !fs) return 0;
    unsigned prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    if (count >= 1 && bindings) {
        for (int i = 0; i < count; i++) {
            char buf[16];
            snprintf(buf, sizeof(buf), "lb_a%d", bindings[i].location);
            glBindAttribLocation(prog, bindings[i].location, buf);
        }
    }
    glProgramParameteri(prog, kProgramBinaryRetrievable, 1);
    glLinkProgram(prog);
    glDetachShader(prog, vs);
    glDetachShader(prog, fs);
    // NOTE: shader objects are NOT deleted here (caller owns them).
    GLint linked = 0;
    glGetProgramiv(prog, kLinkStatus, &linked);
    if (!linked) {
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

// ---------------------------------------------------------------------------
// Slot 46 (0x77f1120): getProgramBinary
// ---------------------------------------------------------------------------
bool GLES3Renderer::getProgramBinary(unsigned program, ProgramBinary* out,
                                     unsigned* format) {
    ProgramEntry* entry = resolveEntry(program);
    if (!entry || !entry->active || entry->pipelineFlag) return false;

    GLint len = 0;
    glGetProgramiv(entry->program, kProgramBinaryLength, &len);
    if (len < 1) return false;

    size_t used = (size_t)((char*)out->dataEnd - (char*)out->data);
    if ((size_t)len > used) {
        growProgramBinary(out, (size_t)len - used);
    } else if ((size_t)len < used) {
        out->dataEnd = (char*)out->data + len;
    }

    GLint written = 0;
    GLenum fmt = 0;
    glGetProgramBinary(entry->program, len, &written, &fmt, out->data);
    bool ok = written > 0;
    if (written >= 1) {
        used = (size_t)((char*)out->dataEnd - (char*)out->data);
        if ((size_t)written > used) {
            growProgramBinary(out, (size_t)written - used);
        } else if ((size_t)written < used) {
            out->dataEnd = (char*)out->data + written;
        }
        if (format) *format = (unsigned)fmt;
    }
    return ok;
}

// ---------------------------------------------------------------------------
// Slot 47 (0x77f12b8): loadProgramBinary
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::loadProgramBinary(unsigned format, const void* binary,
                                          uint64_t size) {
    unsigned prog = glCreateProgram();
    glProgramBinary(prog, (GLenum)format, binary, (GLsizeiptr)size);
    GLint linked = 0;
    glGetProgramiv(prog, kLinkStatus, &linked);
    if (!linked) {
        glDeleteProgram(prog);
        return 0;
    }
    return prog;
}

// ---------------------------------------------------------------------------
// Slot 49 (0x77f1380): useProgram
// ---------------------------------------------------------------------------
void GLES3Renderer::useProgram(unsigned handle) {
    ProgramEntry* entry = resolveEntry(handle);
    if (entry && entry->active) currentHandle_ = handle;
    else currentHandle_ = 0;
    applyCurrentProgram();
}

// ---------------------------------------------------------------------------
// Slot 50 (0x77f1438): setUniform4fv
// ---------------------------------------------------------------------------
void GLES3Renderer::setUniform4fv(const char* name, const float* values,
                                  int count) {
    // NOTE: the reference does NOT check entry->active here — currentHandle_ is
    // only ever set for active entries (useProgram/deleteProgram keep it 0
    // otherwise), so the current entry is always active or null. Verified at
    // 0x77f14ec: only the pipeline flag (+0x170) gates this path.
    ProgramEntry* entry = resolveCurrentEntry();
    if (!entry || entry->pipelineFlag) return;
    auto it = entry->uniformLoc.find(name);
    int loc;
    if (it != entry->uniformLoc.end()) {
        loc = it->second;
    } else {
        loc = glGetUniformLocation(entry->program, name);
        entry->uniformLoc.emplace(name, loc);
    }
    // ref 0x77f1648: tbnz loc,#31 -> skip; else glUniform4fv(loc, count, values)
    if (loc >= 0) glUniform4fv(loc, count, values);
}

// ---------------------------------------------------------------------------
// Slot 51 (0x77f1698): setFloatConstants
// ---------------------------------------------------------------------------
void GLES3Renderer::setFloatConstants(int type, unsigned reg,
                                      const float* values, int count) {
    unsigned limit = ((type & 0xFF) != 0) ? 0xE0u : 0x100u;
    if (reg >= limit) return;
    if (count == 0) return;
    unsigned n = (reg + (unsigned)count > limit) ? (limit - reg) : (unsigned)count;
    size_t bytes = (size_t)n * 16;
    int t = (type & 0xFF) != 0 ? 1 : 0;
    float* dst = &floatConstants_[t][reg][0];
    if (!memcmp(dst, values, bytes)) {
        ++floatConstSameCount_; // this+0x230
        return;
    }
    memcpy(dst, values, bytes);
    ++constDirtyCount_[t]; // this+0x4268 / 0x426c
    uint32_t regBytes = reg * 16;
    if (regBytes < constMinDirty_[t]) constMinDirty_[t] = regBytes; // this+0x67c
    uint64_t epoch = ++constantEpoch_; // this+0x2ee0
    for (unsigned i = reg; i < reg + n; i++) regStamp_[t][i] = epoch;
    unsigned lastBlock = (reg + n - 1) >> 4;
    for (unsigned b = reg >> 4; b <= lastBlock; b++) blockStamp_[t][b] = epoch;
}

// ---------------------------------------------------------------------------
// Slot 52 (0x77f1880): setBoolConstants
// ---------------------------------------------------------------------------
void GLES3Renderer::setBoolConstants(int type, unsigned reg,
                                     const void* values, int count) {
    if (reg > 15) return;
    unsigned n = (reg + (unsigned)count > 16) ? (16 - reg) : (unsigned)count;
    size_t bytes = (size_t)n * 16;
    int t = (type & 0xFF) != 0 ? 1 : 0;
    memcpy(&boolConstants_[t][reg][0], values, bytes);
    ++boolConstCount_[t]; // ref: this + (type?0xc:0x8) + 0x4268 -> +0x4270/+0x4274
}

// ---------------------------------------------------------------------------
// Slot 53 (0x77f1900): setIntConstants
// ---------------------------------------------------------------------------
void GLES3Renderer::setIntConstants(int type, unsigned reg,
                                    const void* values, int count) {
    if (reg > 15) return;
    unsigned n = (reg + (unsigned)count > 16) ? (16 - reg) : (unsigned)count;
    size_t bytes = (size_t)n * 4;
    int t = (type & 0xFF) != 0 ? 1 : 0;
    memcpy(&intConstants_[t][reg], values, bytes);
    ++intConstCount_[t]; // ref: this + (type?0x14:0x10) + 0x4268 -> +0x4278/+0x427c
}

// ---------------------------------------------------------------------------
// Slot 54 (0x77f1978): draw
// ---------------------------------------------------------------------------
void GLES3Renderer::draw(int mode, unsigned first, unsigned count) {
    ProgramEntry* entry = flushTextureState();
    if (count == 0 || !entry) return;
    unsigned mask = applyVertexAttributes(*entry, attribState_, 0, 0);
    postApplyProgram(*entry, mask);

    GLenum glMode = 0;
    unsigned n = 0;
    unsigned m = mode & 0xFFu;
    if (m < 3) {
        if (m == 1) {
            n = count << 1;
            recordDraw(n);
            glDrawArrays(0, first, n); // GL_POINTS
            return;
        }
        if (m == 2) {
            n = count << 1;
            glMode = 1; // GL_LINES
        }
    } else {
        if (m == 3) {
            n = count + 1;
            glMode = 3; // GL_LINE_STRIP
        } else if (m == 4) {
            n = count * 3;
            glMode = 4; // GL_TRIANGLES
        } else {
            n = count + 2;
            glMode = 4; // GL_TRIANGLES
            if (m == 5) glMode = 5; // GL_TRIANGLE_STRIP
            if (m == 6) glMode = 6; // GL_TRIANGLE_FAN
        }
    }
    recordDraw(n);
    glDrawArrays(glMode, first, n);
}

// ---------------------------------------------------------------------------
// Slot 76 (0x77f40fc): enable secondary pipeline pool + state flags
// ---------------------------------------------------------------------------
void GLES3Renderer::slot76() {
    pipelineMode_ = true; // +0xdf0
    flagDa0_ = true;      // +0xda0
    flagD50_ = true;      // +0xd50
    flag900_ = true;      // +0x900
}

/* ---------------------------------------------------------------------------
 * advanceUboFence (ref FUN_078f97fc / R2 0x78f97fc) — called at frame end to
 * insert a GL fence sync into the ring buffer. The ring holds pairs of
 * {GLsync, epoch}. When full, the buffer is reallocated (doubled capacity).
 * Mirrors ref offsets:
 *   this+0x1d0 = uboFenceActive_ (flag)
 *   this+0x1e4 = uboFenceEpoch_ (counter)
 *   this+0x1e8 = ring buffer base
 *   this+0x1f0 = ring buffer head (write position)
 *   this+0x1f8 = ring buffer end (capacity)
 * --------------------------------------------------------------------------- */
void GLES3Renderer::advanceUboFence() {
    if (!uboFenceActive_ || uboFenceEpoch_ == 0) return;

    GLsync sync = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    if (!sync) return;

    if (uboFenceRing_.size() < uboFenceCapacity_) {
        // Grow ring buffer
        uboFenceRing_.resize(uboFenceCapacity_);
    }

    // Write at head position
    uboFenceRing_[uboFenceHead_].sync = sync;
    uboFenceRing_[uboFenceHead_].epoch = uboFenceEpoch_;
    uboFenceHead_ = (uboFenceHead_ + 1) % uboFenceCapacity_;

    // If we wrapped around, need to wait on oldest fence
    if (uboFenceHead_ == 0 && uboFenceRing_.size() == uboFenceCapacity_) {
        // Wait on all fences in ring (simplified - ref does client wait on each)
        for (auto& entry : uboFenceRing_) {
            if (entry.sync) {
                glClientWaitSync(entry.sync, GL_SYNC_FLUSH_COMMANDS_BIT, 1000000000);
                glDeleteSync(entry.sync);
                entry.sync = 0;
            }
        }
    }

    uboFenceEpoch_ = 0; // Reset epoch after inserting fence
}

void GLES3Renderer::deleteTexture(uint32_t glTexture) {
    if (glTexture) {
        glDeleteTextures(1, &glTexture);
    }
}

void GLES3Renderer::present() {
    if (!window_ || !glContext_) return;

    // Reference 0.60.4 FUN_078e9c20 (renderer vtable slot 7):
    // - Query window drawable size and EGL surface size
    // - Bind backbuffer FBO (renderer+0x830 = backbufferFbo_)
    // - Blit from backbuffer FBO to default framebuffer with scaling
    // - SDL_GL_SwapWindow

    SDL_Window* sdlWindow = static_cast<SDL_Window*>(window_);

    // Get drawable size (window size in pixels)
    int drawW = 0, drawH = 0;
    SDL_GL_GetDrawableSize(sdlWindow, &drawW, &drawH);

    // Get EGL surface size as fallback
    int eglW = 0, eglH = 0;
    EGLDisplay display = eglGetCurrentDisplay();
    EGLSurface surface = eglGetCurrentSurface(EGL_DRAW);
    if (display != EGL_NO_DISPLAY && surface != EGL_NO_SURFACE) {
        eglQuerySurface(display, surface, EGL_WIDTH, &eglW);
        eglQuerySurface(display, surface, EGL_HEIGHT, &eglH);
    }
    if (eglW < 1 || eglH < 1) {
        eglW = drawW;
        eglH = drawH;
    }

    // Use backbuffer FBO as source (created in initializeBackbufferFbo)
    // backbufferFbo_ has color attachment at rtGlName_ and depth at dsGlName_
    if (backbufferFbo_) {
        // Bind default framebuffer as draw target
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

        // Clear default framebuffer (ref does glInvalidateFramebuffer or glClear)
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Bind backbuffer FBO as read source
        glBindFramebuffer(GL_READ_FRAMEBUFFER, backbufferFbo_);

        // Blit full backbuffer to window (handles scaling/letterboxing)
        // Backbuffer size is surfaceWidth_ x surfaceHeight_
        int srcW = surfaceWidth_ > 0 ? surfaceWidth_ : eglW;
        int srcH = surfaceHeight_ > 0 ? surfaceHeight_ : eglH;

        // Reference computes source/dest rects with scaling
        // For now, blit full backbuffer to full window
        glBlitFramebuffer(0, 0, srcW, srcH,
                          0, 0, drawW, drawH,
                          GL_COLOR_BUFFER_BIT, GL_LINEAR);

        // Restore default read framebuffer
        glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    }

    SDL_GL_SwapWindow(sdlWindow);
}

// ---------------------------------------------------------------------------
// syncRasterState (ref 0x77f9b20) — sync enable-bit caps 0x3000..0x3005 from
// rasterDesired_ (+0xc) to rasterApplied_ (+0x14), gated by rasterStateValid_
// (+0x8). A negative applied mask forces a full re-apply.
// ---------------------------------------------------------------------------
void GLES3Renderer::syncRasterState() {
    if (!rasterStateValid_) return;
    if (rasterDesired_ == rasterApplied_) return;
    uint32_t desired = rasterDesired_;
    bool force = (int32_t)rasterApplied_ < 0;
    for (int bit = 0; bit < 6; bit++) {
        bool d = (desired >> bit) & 1u;
        if (!force) {
            bool c = (rasterApplied_ >> bit) & 1u;
            if (d == c) continue; // no change
        }
        if (d) glEnable(kRasterCap[bit]);
        else   glDisable(kRasterCap[bit]);
    }
    rasterApplied_ = rasterDesired_;
}

// ---------------------------------------------------------------------------
// flushTextureState (ref 0x77ff544): apply 20 texture units, sampler cache,
// texture max-level cache, then raster state and current program.
// ---------------------------------------------------------------------------
GLES3Renderer::ProgramEntry* GLES3Renderer::flushTextureState() {
    if (textureStateDirty_) {
        for (unsigned unit = 0; unit < 20; ++unit) {
            TexUnitDesc& desc = texUnits_[unit];
            if (!desc.enabled) continue;

            TextureEntry* texture = resolveTexture(desc.textureHandle);

            UnitBindCache& bound = unitCache_[unit];
            if (!texture || !texture->active) {
                if (bound.texName != 0) {
                    if (unit != activeTexUnit_) {
                        glActiveTexture(0x84c0u | unit);
                        activeTexUnit_ = unit;
                    }
                    glBindTexture(bound.texTarget ? bound.texTarget : 0x0de1u, 0);
                    bound.texName = 0;
                }
                if (bound.sampler != 0) {
                    glBindSampler(unit, 0);
                    bound.sampler = 0;
                }
                continue;
            }

            if (bound.texName != texture->name || bound.texTarget != texture->target) {
                if (unit != activeTexUnit_) {
                    glActiveTexture(0x84c0u | unit);
                    activeTexUnit_ = unit;
                }
                glBindTexture(texture->target, texture->name);
                bound.texName = texture->name;
                bound.texTarget = texture->target;
            }

            unsigned maxLevel = desc.maxLevelClamp;
            if (texture->levels <= maxLevel) maxLevel = texture->levels - 1;
            if (texture->cachedMaxLevel != (int32_t)maxLevel) {
                if (unit != activeTexUnit_) {
                    glActiveTexture(0x84c0u | unit);
                    activeTexUnit_ = unit;
                }
                glTexParameteri(texture->target, 0x813c, (GLint)maxLevel);
                texture->cachedMaxLevel = (int32_t)maxLevel;
            }

            uint64_t key = (uint64_t)desc.wrapS |
                ((uint64_t)desc.wrapT << 3) |
                ((uint64_t)desc.wrapR << 6) |
                ((uint64_t)desc.filterQuality << 9) |
                ((uint64_t)desc.magFilter << 11) |
                ((uint64_t)desc.mipMode << 13) |
                ((uint64_t)desc.aniso << 15) |
                ((uint64_t)desc.compareEnable << 23);
            unsigned sampler = desc.cachedSampler;
            if (sampler == 0) {
                auto it = samplerCache_.find(key);
                if (it != samplerCache_.end()) {
                    sampler = it->second;
                } else {
                    static const bool bilinearDowngrade =
                        std::getenv("GFX_BILINEAR") != nullptr;
                    glGenSamplers(1, &sampler);
                    auto wrap = [](uint8_t value) -> GLint {
                        if (value == 1) return 0x2901; // GL_REPEAT
                        if (value == 2) return 0x8370; // GL_MIRRORED_REPEAT
                        return 0x812f;                 // GL_CLAMP_TO_EDGE
                    };
                    glSamplerParameteri(sampler, 0x2802, wrap(desc.wrapS));
                    glSamplerParameteri(sampler, 0x2803, wrap(desc.wrapT));
                    glSamplerParameteri(sampler, 0x8072, wrap(desc.wrapR));

                    GLint minFilter = desc.mipMode == 1 ? 0x2700 :
                                      desc.mipMode == 0 ? 0x2600 : 0x2702;
                    if (desc.filterQuality != 1) ++minFilter;
                    if (bilinearDowngrade) {
                        if (minFilter == 0x2703) minFilter = 0x2701;
                        if (minFilter == 0x2702) minFilter = 0x2700;
                    }
                    glSamplerParameteri(sampler, 0x2801, minFilter);
                    glSamplerParameteri(sampler, 0x2800,
                                        desc.magFilter == 1 ? 0x2601 : 0x2600);
                    if (hasAnisoParam_) {
                        GLfloat aniso = 1.0f;
                        if (!bilinearDowngrade &&
                            (desc.filterQuality == 3 || desc.magFilter == 3) &&
                            desc.aniso != 0)
                            aniso = (GLfloat)desc.aniso;
                        glSamplerParameterf(sampler, 0x84fe, aniso);
                    }
                    if (desc.compareEnable) {
                        glSamplerParameteri(sampler, 0x884c, 0x884e);
                        glSamplerParameteri(sampler, 0x884d, 0x0203);
                    }
                    samplerCache_.emplace(key, sampler);
                }
                desc.cachedSampler = sampler;
            }
            if (bound.sampler != sampler) {
                glBindSampler(unit, sampler);
                bound.sampler = sampler;
            }
        }
        textureStateDirty_ = false;
    }
    syncRasterState();

    ProgramEntry* entry = resolveCurrentEntry();
    if (!entry) {
        if (!warnedNoProgram_) {
            warnedNoProgram_ = true; // +0xed8
            gfxLog("draw with no program bound (skipped)");
        }
        return nullptr;
    }
    return entry;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// applyVertexAttributes (ref 0x77ffd50) — port from 0.60.4 pseudocode in
// functions-52690572635.txt and pseudoc_77ffd50.txt. Resolves vertex
// declaration, matches program attributes, binds VBOs with glVertexAttribPointer.
// Returns attribute enable mask.
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::applyVertexAttributes(ProgramEntry& e,
                                              const void* state,
                                              unsigned a, unsigned b) {
    (void)state; (void)a; (void)b;
    
    if (vertexStateE04_ != 0) {
        // Alternate path ref 0x7801830 — deferred until needed
        gfxLog("applyVertexAttributes: alternate path not ported");
        return 0;
    }

    // Resolve vertex declaration from handle at +0xdf8
    uint32_t handle = vertexDeclHandle_;
    uint32_t idx = handle + 0xc0000000u;
    VertexDeclRecord* decl = nullptr;
    
    if (idx < 0xbfffffffu) {
        if (idx < declPoolPipeline_.size()) {
            decl = &declPoolPipeline_[idx];
        }
    } else if (handle > 0 && handle <= declPoolRegular_.size()) {
        decl = &declPoolRegular_[handle - 1];
    }

    // Resolve attribute layout via helper (ref 0x7901ea4):
    //   declAttr[0] = bufferIdx
    //   declAttr[2:3] = offset (u16 LE)
    //   declAttr[4] = formatCode
    //   declAttr[5] = usage, declAttr[6] = usageIndex
    //   e.attribs[N*3] = attribIndex (attr[0]), slot (attr[2] & 0xf)
    
    uint32_t enableMask = 0;
    uint32_t enableMaskHigh = 0;

    if (decl && e.attribsBegin && e.attribsBegin != e.attribsEnd) {
        for (uint8_t* attr = (uint8_t*)e.attribsBegin; 
             attr < (uint8_t*)e.attribsEnd; 
             attr += 3) {
            
            uint8_t attribIndex = attr[0];
            uint32_t slot = attr[2] & 0xf;

            auto disable_slot = [&]() {
                AttribSlotCache& slotCache = attribSlotCache_[slot];
                if (slotCache.enabled != 0 || slotCache.constantSet == 0) {
                    glDisableVertexAttribArray(slot);
                    glVertexAttrib4f(slot, 0, 0, 0, 1.0f);
                    slotCache.enabled = 0;
                    slotCache.constantSet = 1;
                }
            };

            if (attribIndex >= 0x80) {
                disable_slot();
                continue;
            }

            uint8_t* declAttr = (uint8_t*)decl->attribsBegin + attribIndex * 8;
            if (!declAttr) {
                disable_slot();
                continue;
            }

            uint64_t bufferIdx = *(uint64_t*)declAttr;
            uint32_t bufHandle = *(uint32_t*)((uint8_t*)state + bufferIdx * 12);
            
            if (bufHandle == 0) {
                disable_slot();
                continue;
            }

            uint32_t bufIdx = bufHandle + 0xc0000000u;
            BufferRecord* buf = nullptr;
            
            if (bufIdx < 0xbfffffffu) {
                if (bufIdx < vbPoolPipeline_.size()) {
                    buf = &vbPoolPipeline_[bufIdx];
                }
            } else if (bufHandle <= vbPoolRegular_.size()) {
                buf = &vbPoolRegular_[bufHandle - 1];
            }

            if (!buf || !buf->valid) {
                disable_slot();
                continue;
            }

            // formatCode -> (size, glType, normalized), verified 1:1 against
            // ref main path 0x77ffd50 jump table @0x4a7bb0 (17 cases +
            // default) and alternate path FUN_07901830. Case 4 quirk: when
            // driverInfo+0x144 (bgraVtx cap) is set the ref passes size
            // 0x80e1 (vendor enum); our cap byte is 0 so size 4 applies.
            uint8_t formatCode = declAttr[4];
            const unsigned char* capsInfo =
                reinterpret_cast<const unsigned char*>(driverInfo_);
            uint32_t glType = GL_FLOAT;
            uint32_t size = 1;
            uint8_t normalized = 0;

            switch (formatCode) {
            case 0:  size = 1; glType = GL_FLOAT; normalized = 0; break;
            case 1:  size = 2; glType = GL_FLOAT; normalized = 0; break;
            case 2:  size = 3; glType = GL_FLOAT; normalized = 0; break;
            case 3:  size = 4; glType = GL_FLOAT; normalized = 0; break;
            case 4:  size = capsInfo[0x144] ? 0x80e1u : 4u;
                     glType = GL_UNSIGNED_BYTE; normalized = 1; break;
            case 5:  size = 4; glType = GL_UNSIGNED_BYTE; normalized = 0; break;
            case 6:  size = 4; glType = GL_UNSIGNED_BYTE; normalized = 1; break;
            case 7:  size = 2; glType = GL_SHORT; normalized = 0; break;
            case 8:  size = 4; glType = GL_SHORT; normalized = 0; break;
            case 9:  size = 2; glType = GL_SHORT; normalized = 1; break;
            case 10: size = 4; glType = GL_SHORT; normalized = 1; break;
            case 11: size = 2; glType = GL_UNSIGNED_SHORT; normalized = 1; break;
            case 12: size = 4; glType = GL_UNSIGNED_SHORT; normalized = 1; break;
            case 13: size = 4; glType = 0x8368; normalized = 0; break; // UNSIGNED_INT_2_10_10_10_REV
            case 14: size = 4; glType = 0x8d9f; normalized = 1; break; // INT_2_10_10_10_REV
            case 15: size = 2; glType = GL_HALF_FLOAT; normalized = 0; break;
            case 16: size = 4; glType = GL_HALF_FLOAT; normalized = 0; break;
            default: size = 4; glType = GL_FLOAT; normalized = 0; break;
            }

            uint64_t stride = *(uint32_t*)((uint8_t*)state + bufferIdx * 12 + 8);
            // Ref reads the stream base offset as u32 at +4 (FUN_07901830:
            // *(uint*)(param_3 + idx*0xc + 4)); a 64-bit load here would
            // smear stride into the high half.
            uint64_t baseOff = *(uint32_t*)((uint8_t*)state + bufferIdx * 12 + 4);
            uint16_t attribOff = *(uint16_t*)(declAttr + 2);
            int64_t offset = (int64_t)(baseOff + attribOff + buf->baseOffset);

            if (offset >= 0) {
                AttribSlotCache& cache = attribSlotCache_[slot];
                if (cache.bufferName != buf->name || cache.size != size ||
                    cache.type != glType || cache.normalized != normalized ||
                    cache.stride != stride || cache.offset != (uint64_t)offset) {
                    glBindBuffer(GL_ARRAY_BUFFER, buf->name);
                    glVertexAttribPointer(slot, size, glType, normalized, stride, (void*)offset);
                    cache.bufferName = buf->name;
                    cache.size = size;
                    cache.type = glType;
                    cache.normalized = normalized;
                    cache.stride = stride;
                    cache.offset = offset;
                }

                if (cache.enabled != 1) {
                    glEnableVertexAttribArray(slot);
                    cache.enabled = 1;
                }

                uint8_t divisor = attribDivisors_[bufferIdx & 0xf];
                if (cache.divisor != divisor) {
                    glVertexAttribDivisor(slot, divisor);
                    cache.divisor = divisor;
                }

                cache.constantSet = 0;
                enableMask |= (1u << slot);
            } else {
                disable_slot();
            }
        }
    }

    // Disable unused attributes
    for (unsigned slot = 0; slot < 16; ++slot) {
        uint32_t mask = 1u << slot;
        if ((mask & ~enableMask & attribEnableMask_) != 0) {
            AttribSlotCache& cache = attribSlotCache_[slot];
            if (cache.enabled != 0) {
                glDisableVertexAttribArray(slot);
                cache.enabled = 0;
            }
        }
    }

    attribEnableMask_ = enableMask;
    // F73 fix: the ref returns a 64-bit enable mask; the port's return is
    // unsigned and D3D9 has <= 16 attribute slots, so the high word is
    // always 0 and unreachable. The previous "(enableMaskHigh << 32)" was
    // undefined behaviour (32-bit shift by 32; AArch64 masks the count to
    // 0, silently OR-ing the high word into the low one).
    (void)enableMaskHigh;
    return enableMask;
}

// ---------------------------------------------------------------------------
// postApplyProgram (ref 0x77ffbc4)
//   syncFramebufferState(); then for a non-pipeline entry applyDrawState once;
//   for a pipeline entry resolve the VS/FS stage entries and apply each.
// ---------------------------------------------------------------------------
void GLES3Renderer::postApplyProgram(ProgramEntry& e, unsigned mask) {
    syncFramebufferState();
    if (!e.pipelineFlag) {
        applyDrawState(e, mask);
        return;
    }
    ProgramEntry* vsE = resolveEntry(e.vsHandle); // VS uses <= 0xBFFFFFFF
    if (vsE) applyDrawState(*vsE, mask);
    ProgramEntry* fsE = resolveEntry(e.fsHandle); // FS uses <  0xBFFFFFFF
    if (fsE) applyDrawState(*fsE, mask);
}

// ---------------------------------------------------------------------------
// syncFramebufferState (ref 0x77f9c88) — port from 0.60.4 disassembly.
// Binds the appropriate FBO for current render target / depth-stencil state.
// Uses FBO cache (vector-based replacement for reference's custom hash table).
// ---------------------------------------------------------------------------
// F50: explicit render-target state (replaces the texture-unit heuristic).
// The device drives rtGlName_/dsGlName_ via slot23/slot24 (ref: device
// SetRenderTarget/SetDepthStencilSurface -> renderer FBO cache at +0x830).
// rtGlName_ == 0 renders to the default framebuffer (backbuffer). Depth is
// attached two-pass: GL_DEPTH_ATTACHMENT first, retried as
// GL_DEPTH_STENCIL_ATTACHMENT for DEPTH24_STENCIL8/DEPTH32F_STENCIL8
// textures (GLES requires the stencil-capable target for those).
void GLES3Renderer::syncFramebufferState() {
    // F73: reference head (0x77f9ca8): when the RT dirty flag (+0x800, set
    // by slot23 on any per-slot state change) is up, clear it and refresh
    // the command-tracker key from the packed slot0/slot4 field04 pair.
    // TrackB additionally runs its stats update here (ref 0x77f5660 call at
    // 0x77f9cec, gated on +0x830 == +0x250 — undecoded writer, so the port
    // runs it whenever TrackB is enabled).
    if (rtDirtyFlag_) {
        rtDirtyFlag_ = false;
        if (drawTrackB_) {
            trackerKey_ = ((uint64_t)(uint32_t)rtSlotStates_[4].field04 << 32) |
                          (uint32_t)rtSlotStates_[0].field04;
            updateTrackBStats();
        } else if (drawTrackA_) {
            trackerKey_ = ((uint64_t)(uint32_t)rtSlotStates_[4].field04 << 32) |
                          (uint32_t)rtSlotStates_[0].field04;
        }
    }

    uint32_t wantFbo = 0;

    // Reference 0.60.4: rtGlName_ == 0 means backbuffer (slot23(0,0,0,0)).
    // The backbuffer uses the internal backbufferFbo_ (renderer+0x830),
    // not the default framebuffer. User render targets have rtGlName_ > 0.
    if (rtGlName_ != 0) {
        // User render target - use FBO cache
        uint32_t fbo = 0;
        for (auto& entry : fboCache_) {
            if (entry.valid && entry.rtHandle == rtGlName_ &&
                entry.dsHandle == dsGlName_) {
                fbo = entry.fbo;
                break;
            }
        }

        if (fbo == 0) {
            glGenFramebuffers(1, &fbo);
            if (!fbo) return;
            glBindFramebuffer(GL_FRAMEBUFFER, fbo);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                   GL_TEXTURE_2D, rtGlName_, 0);
            if (dsGlName_) {
                glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                                       GL_TEXTURE_2D, dsGlName_, 0);
                if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
                    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                                           GL_TEXTURE_2D, 0, 0);
                    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT,
                                           GL_TEXTURE_2D, dsGlName_, 0);
                }
            }
            GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
            if (status != GL_FRAMEBUFFER_COMPLETE) {
                gfxLog("syncFramebufferState: FBO incomplete 0x%x (RT %u DS %u)",
                       status, rtGlName_, dsGlName_);
                glDeleteFramebuffers(1, &fbo);
                glBindFramebuffer(GL_FRAMEBUFFER, currentFbo_);
                return; // keep the previous binding
            }
            FboEntry entry;
            entry.rtHandle = rtGlName_;
            entry.dsHandle = dsGlName_;
            entry.fbo = fbo;
            entry.width = 0;
            entry.height = 0;
            entry.valid = true;
            fboCache_.push_back(entry);
        } else {
            glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        }
        wantFbo = fbo;
    } else if (backbufferFbo_) {
        // Backbuffer render target (rtGlName_ == 0) - use internal backbuffer FBO
        wantFbo = backbufferFbo_;
        if (currentFbo_ != wantFbo) {
            glBindFramebuffer(GL_FRAMEBUFFER, wantFbo);
            currentFbo_ = wantFbo;
            lastFboId_ = wantFbo;
        }
    }

    if (currentFbo_ != wantFbo) {
        // F73: reference flush heuristic (0x77f9d58): when 24+ draws have
        // accumulated since the last flush, glFlush before switching FBOs
        // so a long unflushed batch never straddles an RT change; reset the
        // draw counter. (The ref additionally compares +0x14c/+0x150 FBO-id
        // bookkeeping; the port's binding-change gate captures the effect.)
        if (drawCounter_ >= 24) {
            glFlush();
            flushCount_++; /* +0x23c */
            drawCounter_ = 0;
        }
        glBindFramebuffer(GL_FRAMEBUFFER, wantFbo);
        currentFbo_ = wantFbo;
        lastFboId_ = wantFbo; /* +0x14c */
    }
}

// ---------------------------------------------------------------------------
// applyDrawState (ref 0x78007d4) — port from 0.60.4 disassembly.
// UBO ring allocation/upload, float and bool/int uploads, and lb_bgra cache
// are ported. Viewport, clip, and alpha-test state remain unported.
// ---------------------------------------------------------------------------
void GLES3Renderer::applyDrawState(ProgramEntry& e, unsigned mask) {
    // Advance UBO fence ring (ref FUN_078f97fc) - called once per frame
    // The reference calls this from the draw path when UBO state is dirty
    if (hasUBO_ && uboFenceActive_) {
        advanceUboFence();
    }

    if (e.lb_bgra >= 0 && e.lbBgraCache != static_cast<int32_t>(mask)) {
        if (hasProgramUniform1i_)
            glProgramUniform1i(e.program, e.lb_bgra, static_cast<GLint>(mask));
        else
            glUniform1i(e.lb_bgra, static_cast<GLint>(mask));
        e.lbBgraCache = static_cast<int32_t>(mask);
    }

    // Float constants keep a byte shadow and per-register uniform locations.
    for (unsigned stage = 0; stage < 2; ++stage) {
        const int location = stage == 0 ? e.lb_vc : e.lb_pc;
        if (location < 0 || e.constantEpochCache[stage] == constDirtyCount_[stage])
            continue;

        e.constantEpochCache[stage] = constDirtyCount_[stage];
        const uint32_t count = stage == 0 ? e.lb_vcSize : e.lb_pcSize;
        std::vector<uint8_t>& shadow = stage == 0 ? e.vec110 : e.vec128;
        std::vector<int32_t>& locations = stage == 0 ? e.vec140 : e.vec158;
        const float* values = &floatConstants_[stage][0][0];
        const size_t shadowBytes = static_cast<size_t>(count) * 16;

        if (shadow.size() != shadowBytes) {
            if (hasProgramUniform1i_)
                glProgramUniform4fv(e.program, location, static_cast<GLsizei>(count), values);
            else
                glUniform4fv(location, static_cast<GLsizei>(count), values);
            shadow.resize(shadowBytes);
            if (shadowBytes) std::memcpy(shadow.data(), values, shadowBytes);
            e.floatEpochCache[stage] = constantEpoch_;
            continue;
        }

        const uint64_t previousEpoch = e.floatEpochCache[stage];
        e.floatEpochCache[stage] = constantEpoch_;
        unsigned reg = 0;
        while (reg < count) {
            if ((reg & 15u) == 0 && blockStamp_[stage][reg >> 4] <= previousEpoch) {
                reg += 16;
                continue;
            }
            const size_t byteOffset = static_cast<size_t>(reg) * 16;
            if (regStamp_[stage][reg] <= previousEpoch ||
                std::memcmp(shadow.data() + byteOffset, values + reg * 4, 16) == 0) {
                ++reg;
                continue;
            }

            const unsigned first = reg;
            unsigned end = reg + 1;
            unsigned unchanged = 0;
            for (unsigned scan = end; scan < count && unchanged < 4; ++scan) {
                const size_t scanOffset = static_cast<size_t>(scan) * 16;
                const bool changed = regStamp_[stage][scan] > previousEpoch &&
                    std::memcmp(shadow.data() + scanOffset, values + scan * 4, 16) != 0;
                if (changed) {
                    end = scan + 1;
                    unchanged = 0;
                } else {
                    ++unchanged;
                }
            }

            int uploadLocation = location;
            if (first != 0) {
                if (locations.size() != count) locations.assign(count, -2);
                int32_t& cached = locations[first];
                if (cached == -2) {
                    char name[24];
                    std::snprintf(name, sizeof(name), "%s[%d]",
                                  stage == 0 ? "lb_vc" : "lb_pc",
                                  static_cast<int>(first));
                    cached = glGetUniformLocation(e.program, name);
                }
                uploadLocation = cached;
            }

            if (uploadLocation < 0) {
                if (hasProgramUniform1i_)
                    glProgramUniform4fv(e.program, location, static_cast<GLsizei>(count), values);
                else
                    glUniform4fv(location, static_cast<GLsizei>(count), values);
                if (shadowBytes) std::memcpy(shadow.data(), values, shadowBytes);
                break;
            }

            const GLsizei run = static_cast<GLsizei>(end - first);
            if (hasProgramUniform1i_)
                glProgramUniform4fv(e.program, uploadLocation, run, values + first * 4);
            else
                glUniform4fv(uploadLocation, run, values + first * 4);
            std::memcpy(shadow.data() + static_cast<size_t>(first) * 16,
                        values + first * 4, static_cast<size_t>(run) * 16);
            reg = end;
        }
    }

    // Bool banks are four-component vectors; integer banks are scalar arrays.
    // Each bank has its own monotonically increasing setter counter.
    const int locations[4] = {e.lb_vi, e.lb_pi, e.lb_vb, e.lb_pb};
    const uint32_t sizes[4] = {e.lb_viSize, e.lb_piSize,
                               e.lb_vbSize, e.lb_pbSize};
    for (unsigned bank = 0; bank < 4; ++bank) {
        const int location = locations[bank];
        if (location < 0) continue;

        const bool isBool = bank < 2;
        const uint32_t writes = isBool
            ? boolConstCount_[bank]
            : intConstCount_[bank - 2];
        const unsigned cacheIndex = bank + 2;
        if (e.constantEpochCache[cacheIndex] == writes) continue;
        e.constantEpochCache[cacheIndex] = writes;

        const GLsizei count = static_cast<GLsizei>(sizes[bank]);

        if (isBool) {
            const GLint* values = &boolConstants_[bank][0][0];
            if (hasProgramUniform1i_)
                glProgramUniform4iv(e.program, location, count, values);
            else
                glUniform4iv(location, count, values);
        } else {
            const GLint* values = intConstants_[bank - 2];
            if (hasProgramUniform1i_)
                glProgramUniform1iv(e.program, location, count, values);
            else
                glUniform1iv(location, count, values);
        }
    }
}

// ---------------------------------------------------------------------------
// recordDraw (ref 0x7800398) — the renderer-internal per-draw hook. F73:
// delegates to the fully decoded commandTracker (u64-keyed per-RT-pair
// stats, TrackA/TrackB paths). The track flags (+0x248/+0x249) have no
// decoded writer and default off, so the observable effect stays
// ++drawCounter_ until the reference's initialize path enables them.
// ---------------------------------------------------------------------------
void GLES3Renderer::recordDraw(unsigned count) {
    commandTracker(count);
}

} // namespace gfx
