/*
 * gfx/gles3_renderer.cpp — reconstructed gfx::(anon)::GLES3Renderer.
 *
 * 1:1 port of the program/pipeline path (slots 31..54, 76) from the reference
 * libmain.so (skyrim_gfx-1.9.2b). See gles3_renderer.h for the address map and
 * analysis/GLES_RENDERER_FINDINGS.md for the full RE record.
 *
 * The draw-state / framebuffer subsystem (0x78007d4 applyDrawState,
 * 0x77f9c88 syncFramebufferState, the vertex-state sub-helpers and the draw
 * command tracker) is NOT yet reconstructed; those entry points are wired with
 * their verified observable effects and clearly marked [TODO-PORT]. They are
 * no-ops today only because the texture / vertex-declaration / render-target
 * tables they read are populated by slots that land later — the program path
 * below is complete and faithful.
 */
#include "gles3_renderer.h"

#include <cstdarg>
#include <cstring>
#include <atomic>
#include <new>

namespace gfx {

// ---------------------------------------------------------------------------
// GL token literals (reference values). The renderer deliberately avoids the
// SDK/stub macros for the ES 3.1 tokens below because some stub headers carry
// wrong values (e.g. GL_CURRENT_PROGRAM 0x825D instead of 0x8B8D).
// ---------------------------------------------------------------------------
namespace {
constexpr GLenum kCompileStatus               = 0x8B81;
constexpr GLenum kLinkStatus                  = 0x8B82;
constexpr GLenum kVertexShader                = 0x8B31;
constexpr GLenum kFragmentShader              = 0x8B30;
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
}

GLES3Renderer::~GLES3Renderer() {
    for (auto& kv : pipelineCache_)
        if (kv.second) glDeleteProgramPipelines(1, &kv.second);
    pipelineCache_.clear();
}

GLES3Renderer* GLES3Renderer::create() { return new GLES3Renderer(); }
GLES3Renderer* createGLES3RendererST() { return GLES3Renderer::create(); }

// ---------------------------------------------------------------------------
// Pool resolve / insert (ref resolve @0x77f1380 etc., insert @0x77fd940)
// ---------------------------------------------------------------------------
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
    if (bindings && count > 0) e.bindings.assign(bindings, bindings + count);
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
// Slot 34 (0x77efe78): createProgramFromSources
//   p = slot41(vs, fs, bindings, count); return slot42(p, bindings, count);
// ---------------------------------------------------------------------------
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
    e.bindings = vsE->bindings; // copy VS bindings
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
    memcpy(&intConstants_[t][reg][0], values, bytes);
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

    unsigned prim, n;
    switch (mode & 0xFF) {
        case 1: prim = 0; n = count;          break;
        case 2: prim = 1; n = count * 2;      break;
        case 3: prim = 3; n = count + 1;      break;
        case 4: prim = 4; n = count * 3;      break;
        default:
            // mode 0/5/6/>6 -> n = count + 2; prim 5 for mode 5, 6 for mode 6,
            // else 4.
            n = count + 2;
            prim = (mode == 5) ? 5 : ((mode == 6) ? 6 : 4);
            break;
    }
    recordDraw(n);
    glDrawArrays((GLenum)prim, first, n);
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
// flushTextureState (ref 0x77ff544) — partial.
//
// Verified behaviour ported here:
//   * reset textureStateDirty_ (+0xc28)
//   * syncRasterState() when rasterStateValid_ && desired != applied
//   * resolve the current program entry; when none, log
//     "draw with no program bound (skipped)" once (+0xed8) and return null
//
// [TODO-PORT] The per-unit texture/sampler application loop (20 units, filter
// tables, sampler cache, GFX_BILINEAR downgrade, aniso/compare-mode setup) is
// reconstructed against dis_f544.txt when the texture slots (20/21/22/...) land
// and populate textures_/texUnits_. With those tables empty the loop is a
// no-op, so it is intentionally not stubbed in here yet.
// ---------------------------------------------------------------------------
GLES3Renderer::ProgramEntry* GLES3Renderer::flushTextureState() {
    if (textureStateDirty_) {
        // [TODO-PORT] texture/sampler application loop (see header comment).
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
// applyVertexAttributes (ref 0x77ffd50) — partial.
//
// Verified structure: when this+0x660 != 0 the alternate path runs
// (0x7801830 + 0x7800378); otherwise the current vertex declaration is resolved
// by vertexDeclHandle_ (+0xdf8) against the declaration vector (+0xd88 stride
// 0x20 / +0xd58), per-binding VBOs are resolved (+0xd08/+0xd38 stride 0x40),
// attribute pointers/divisors are cached (+0x42a0..), unused attribs are
// disabled, and the enabled-mask is returned.
//
// [TODO-PORT] The declaration/vector layouts and the 0x7801ea4 / 0x7800378 /
// 0x7801830 sub-helpers are reconstructed with the vertex-state slots. With no
// declarations bound this returns 0 (nothing enabled), which is the correct
// current behaviour.
// ---------------------------------------------------------------------------
unsigned GLES3Renderer::applyVertexAttributes(ProgramEntry& e,
                                              const void* state,
                                              unsigned a, unsigned b) {
    (void)e; (void)state; (void)a; (void)b;
    // No vertex declaration is bound yet (slots that populate the declaration
    // vector are not ported), so no attributes are enabled.
    return 0;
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
// syncFramebufferState (ref 0x77f9c88) — partial.
//
// Verified top: gated by a render-target dirty flag; the no-render-target path
// binds the default read framebuffer and restores GL_COLOR_ATTACHMENT0. The
// FBO-cache management (contextObj_ +0x830) is reconstructed with the
// framebuffer/swapchain slots.
// ---------------------------------------------------------------------------
void GLES3Renderer::syncFramebufferState() {
    // [TODO-PORT] Full FBO-cache + RT bind logic (0x77f9c88). No render target
    // is bound yet, so there is nothing to sync.
}

// ---------------------------------------------------------------------------
// applyDrawState (ref 0x78007d4) — NOT YET RECONSTRUCTED (7.4 KB).
// Per-stage constant/uniform upload (the float/bool/int constant arrays and
// UBO bindings resolved above). This is the next analysis target; until then it
// is a documented no-op so the draw path stays structurally complete.
// ---------------------------------------------------------------------------
void GLES3Renderer::applyDrawState(ProgramEntry& e, unsigned mask) {
    (void)e; (void)mask;
}

// ---------------------------------------------------------------------------
// recordDraw (ref 0x7800398) — ++drawCounter_ (+0x148) is exact. The command
// tracker branches (flags +0x248/+0x249, objects +0x270/+0x2d0, helpers
// 0x77f6ba8/0x77f68e8/0x77f5660/0x77f648c) are profiling-only and gated by
// flags set in the not-yet-ported initialize path; their verified field effects
// (tracker byteOffset += max(1, stride)*count, drawCount++, conditional
// field14++) are recorded here for when those helpers are reconstructed.
// ---------------------------------------------------------------------------
void GLES3Renderer::recordDraw(unsigned count) {
    ++drawCounter_; // +0x148
    // [TODO-PORT] command tracker (drawTrackA_/drawTrackB_). Disabled until the
    // initialize path sets +0x248/+0x249.
}

} // namespace gfx
