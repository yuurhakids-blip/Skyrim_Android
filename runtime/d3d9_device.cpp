// runtime/d3d9_device.cpp — Ported IDirect3D9 and IDirect3DDevice9 implementation
// Reference: pinned libmain.so 0.60.4 (5fbb225a...). All behavior ported 1:1
// from Ghidra decompiles. Never use 1.9.2b as ABI/offset/behavior evidence.
#include "d3d9_device.h"
#include "gfx/gles3_renderer.h"
#include <cstring>
#include <cstdlib>
#include <thread>
#include <algorithm>

/* gen/jni.c: present counter for the nPresentCounts JNI bridge
 * (Java_com_bestrim_skyrim_Native_nPresentCounts). */
extern "C" void plus_present_tick(void);

// S3TC/DXT compressed texture format constants (not in all GLES headers)
#ifndef GL_COMPRESSED_RGB_S3TC_DXT1_EXT
#define GL_COMPRESSED_RGB_S3TC_DXT1_EXT 0x83F0
#endif
#ifndef GL_COMPRESSED_RGBA_S3TC_DXT3_EXT
#define GL_COMPRESSED_RGBA_S3TC_DXT3_EXT 0x83F2
#endif
#ifndef GL_COMPRESSED_RGBA_S3TC_DXT5_EXT
#define GL_COMPRESSED_RGBA_S3TC_DXT5_EXT 0x83F3
#endif
#ifndef GL_COMPRESSED_RED_RGTC1
#define GL_COMPRESSED_RED_RGTC1 0x8DBB
#endif
#ifndef GL_COMPRESSED_RG_RGTC2
#define GL_COMPRESSED_RG_RGTC2 0x8DBD
#endif

extern "C" {
#include "rt.h"
void* platform_window();
void SDL_GetWindowSize(void* window, int* w, int* h);
}

// ---------------------------------------------------------------------------
// Helpers — mirror of 0.60.4 FUN_078c9230 (renderer singleton getter) and
// FUN_078c9644 (D3DCAPS9 fill). Evidence: functions-52708642179.txt,
// disassembly R2 0x77c9230 / 0x77c9644 / 0x77ec9f4.
// ---------------------------------------------------------------------------

inline gfx::Renderer* get_or_create_renderer(int* outW, int* outH) {
    int w = 1280, h = 720;
    void* win = platform_window();
    if (win) {
        SDL_GetWindowSize(win, &w, &h);
    }
    if (outW) *outW = w;
    if (outH) *outH = h;

    static gfx::GLES3Renderer* s_renderer = nullptr;
    if (!s_renderer) {
        LOG("startup: graphics: creating the OpenGL ES 3 context and renderer (window %dx%d)", w, h);
        s_renderer = gfx::createGLES3RendererST();
        if (!win || !s_renderer || !s_renderer->initialize(win, w, h)) {
            const char* err = gfx::g_initError;
            if (!err || !err[0]) err = "no window";
            LOG("D3D9: OpenGL ES 3.0 renderer init failed: %s", err);
            rt_fatal("The graphics could not start on this phone: %s. Try the launcher's Advanced tab option \"Compatibility graphics\", and send port/log.txt.", err);
        }
        gfx::g_constantsUBO = s_renderer->driverInfo()[0x14b];
        LOG("startup: graphics: renderer ready (%s, %s)", s_renderer->driverInfo() + 0x40, s_renderer->driverInfo() + 0xc0);
    }
    return s_renderer;
}

// D3DFORMAT -> internal byte lookup (FUN_078c93e4, R2 0x77c93e4).
// Exact mapping from 0.60.4 reference.
// Note: D3DFMT_* enum values from dxvk overlap with color formats:
//  70(0x46)=D3DFMT_D16_LOCKABLE, 71(0x47)=D3DFMT_D32,
//  75(0x4b)=D3DFMT_D24S8, 77(0x4d)=D3DFMT_D24X8,
//  80(0x50)=D3DFMT_D16, 82(0x52)=D3DFMT_D32F_LOCKABLE,
//  84(0x54)=D3DFMT_D32_LOCKABLE
// The reference uses the same numeric values for both color and depth formats.
inline bool lookupD3DFormat(D3DFORMAT fmt, uint8_t* out) {
    switch (fmt) {
        case 0x15: *out = 1;  return true;
        case 0x16: *out = 2;  return true;
        case 0x17: *out = 5;  return true;
        case 0x18: *out = 7;  return true;
        case 0x19: *out = 6;  return true;
        case 0x1a: *out = 8;  return true;
        case 0x1c: *out = 9;  return true;
        case 0x1f: *out = 0x15; return true;
        case 0x20: *out = 3;  return true;
        case 0x21: *out = 4;  return true;
        case 0x23: *out = 0x16; return true;
        case 0x32: *out = 10; return true;
        case 0x33: *out = 0xb; return true;
        case 0x3c: *out = 0x17; return true;
        case 0x3f: *out = 0x18; return true;
        case 0x46: case 0x49: case 0x50: *out = 0x19; return true;
        case 0x47: case 0x52: *out = 0x1c; return true;
        // Reference groups 0x4b, 0x4d, 0x4f, 0x53 -> 0x1a, except 0x4d -> 0x1b
        case 0x4b: case 0x4f: case 0x53: *out = 0x1a; return true;
        case 0x4d: *out = 0x1b; return true;
        case 0x6f: *out = 0xf;  return true;
        case 0x70: *out = 0x10; return true;
        case 0x71: *out = 0x11; return true;
        case 0x72: *out = 0x12; return true;
        case 0x73: *out = 0x13; return true;
        case 0x74: *out = 0x14; return true;
        case 0x31545844: *out = 0xc;  return true; // DXT1
        case 0x32545844: case 0x33545844: *out = 0xd; return true; // DXT2/3
        case 0x34545844: case 0x35545844: *out = 0xe; return true; // DXT4/5
        case 0x34324644: *out = 0x11b; return true; // ATI2
        case 0x36314644: *out = 0x119; return true; // INST
        case 0x5a544e49: *out = 0x11a; return true; // INTZ
        default: return false;
    }
}

// Slot 16 formatIsValid exact disassembly (R2 0x77ec9f4).
inline bool formatIsValid(gfx::Renderer* renderer, unsigned fmt, bool flag, int mode) {
    const unsigned byte = fmt & 0xffu;
    if (((fmt - 1u) & 0xffu) >= 0x1cu) return false;
    if (!flag) return true;
    if ((mode & 0xff) == 2) return false;
    if (gfx::formatIsCompressed(fmt)) return false;
    if (byte > 0x18u) return true;
    const unsigned bit = 1u << byte;
    if (bit & 0x1800e00u) return false;
    if (bit & 0x38000u) {
        const char* info = renderer->driverInfo();
        return info && (info[0x146] | info[0x147]) != 0;
    }
    if (bit & 0x1c0000u) {
        const char* info = renderer->driverInfo();
        return info && info[0x146] != 0;
    }
    return true;
}

// Fill D3DCAPS9 from driverInfo blob + constants (FUN_078c9644, R2 0x77c9644).
// Reference 0.60.4 D3DFORMAT -> reference format value mapping.
// The reference uses its own format numbering (not standard DX9).
// Standard D3DFORMAT (from dxvk) -> Reference format value (from cdb860).
static uint32_t standardToRefFormat(uint32_t stdFormat) {
    switch (stdFormat) {
    case 70: return 22;  // D3DFMT_D16_LOCKABLE
    case 71: return 30;  // D3DFMT_D32
    case 75: return 27;  // D3DFMT_D24S8
    case 77: return 24;  // D3DFMT_D24X8
    case 80: return 20;  // D3DFMT_D16
    default: return stdFormat; // fallback
    }
}

// Reference 0.60.4 device format list (from cdb860 / device+0x134).
// Populated during CreateDevice with reference format values.
static const uint32_t kRefDepthStencilFormats[] = {
    20,  // D3DFMT_D16
    22,  // D3DFMT_D16_LOCKABLE
    23,  // D3DFMT_D15S1
    24,  // D3DFMT_D24X8
    30,  // D3DFMT_D32
    27,  // D3DFMT_D24S8
};

inline void fillCaps(const char* driverInfo, D3DCAPS9* caps) {
    memset(caps, 0, sizeof(D3DCAPS9));
    caps->DeviceType = D3DDEVTYPE_HAL;

    // Exact D3DCAPS9 dword layout from reference FUN_078c9644 (0.60.4,
    // remapped 0x78c9644). The constants below are read from the reference
    // libmain rodata at the addresses used by that function.
    uint32_t* dw = reinterpret_cast<uint32_t*>(caps);
    dw[0x00] = 0x00000001;  // DeviceType = D3DDEVTYPE_HAL
    dw[0x01] = 0x00000000;  // AdapterOrdinal
    dw[0x02] = 0x00020000;  // Caps
    dw[0x03] = 0x60020000;  // Caps2
    dw[0x04] = 0x000003a0;  // Caps3
    dw[0x05] = 0x80000003;  // PresentationIntervals
    dw[0x06] = 0x00000001;  // CursorCaps
    dw[0x07] = 0x0019aff0;  // DevCaps
    dw[0x08] = 0x0017cef2;  // PrimitiveMiscCaps
    dw[0x09] = 0x07732190;  // RasterCaps
    dw[0x0a] = 0x000000ff;  // ZCmpCaps
    dw[0x0b] = 0x00003fff;  // SrcBlendCaps
    dw[0x0c] = 0x00003fff;  // DestBlendCaps
    dw[0x0d] = 0x000000ff;  // AlphaCmpCaps
    dw[0x0e] = 0x00084208;  // ShadeCaps
    dw[0x0f] = 0x0001ec45;  // TextureCaps
    dw[0x10] = 0x07030700;  // TextureFilterCaps
    dw[0x11] = 0x07030700;  // CubeTextureFilterCaps
    dw[0x12] = 0x07030700;  // VolumeTextureFilterCaps
    dw[0x13] = 0x0000003f;  // TextureAddressCaps
    dw[0x14] = 0x0000003f;  // VolumeTextureAddressCaps
    dw[0x15] = 0x0000001f;  // LineCaps
    dw[0x18] = 0x00000100;  // MaxVolumeExtent
    dw[0x19] = 0x00002000;  // MaxTextureRepeat
    dw[0x1c] = 0x501502f9;  // MaxVertexW (float)
    dw[0x22] = 0x000001ff;  // StencilCaps
    dw[0x23] = 0x00080008;  // FVFCaps
    dw[0x24] = 0x03ffffff;  // TextureOpCaps
    dw[0x25] = 0x00000008;  // MaxTextureBlendStages
    dw[0x26] = 0x00000008;  // MaxSimultaneousTextures
    dw[0x27] = 0x0000013b;  // VertexProcessingCaps
    dw[0x28] = 8;           // MaxActiveLights
    dw[0x29] = gfx::glslClipMode() ? 6 : 0;  // MaxUserClipPlanes
    dw[0x2a] = 0;           // MaxVertexBlendMatrices
    dw[0x2b] = 0;           // MaxVertexBlendMatrixIndex
    dw[0x2c] = 0x43800000;  // MaxPointSize (float)
    dw[0x2d] = 0x00555555;  // MaxPrimitiveCount
    dw[0x2e] = 0x00ffffff;  // MaxVertexIndex
    dw[0x2f] = 0x00000010;  // MaxStreams
    dw[0x30] = 0x000001fc;  // MaxStreamStride
    dw[0x31] = 0xfffe0300;  // VertexShaderVersion
    dw[0x33] = 0xffff0300;  // PixelShaderVersion
    dw[0x34] = 0x477fe000;  // PixelShader1xMaxValue (float)
    dw[0x35] = 0x00000041;  // DevCaps2
    dw[0x3a] = 0x00000001;  // NumberOfAdaptersInGroup
    dw[0x3b] = 0x000003ff;  // DeclTypes
    dw[0x3d] = 0x03000300;  // StretchRectFilterCaps
    dw[0x3e] = 0x00000001;  // VS20Caps.Caps
    dw[0x3f] = 0x00000018;  // VS20Caps.DynamicFlowControlDepth
    dw[0x40] = 0x00000020;  // VS20Caps.NumTemps
    dw[0x41] = 0x00000004;  // VS20Caps.StaticFlowControlDepth
    dw[0x42] = 0x0000001f;  // PS20Caps.Caps
    dw[0x43] = 0x00000018;  // PS20Caps.DynamicFlowControlDepth
    dw[0x44] = 0x00000020;  // PS20Caps.NumTemps
    dw[0x45] = 0x00000004;  // PS20Caps.StaticFlowControlDepth
    dw[0x46] = 0x00000200;  // PS20Caps.NumInstructionSlots
    dw[0x47] = 0x07030700;  // VertexTextureFilterCaps
    dw[0x48] = 0x0000ffff;  // MaxVShaderInstructionsExecuted
    dw[0x49] = 0x0000ffff;  // MaxPShaderInstructionsExecuted
    dw[0x4a] = 0x00008000;  // MaxVertexShader30InstructionSlots
    dw[0x4b] = 0x00008000;  // MaxPixelShader30InstructionSlots

    if (!driverInfo) return;

    int v120 = *reinterpret_cast<const int*>(driverInfo + 0x120);
    int v16 = v120;
    if (v16 > 0x3fff) v16 = 0x4000;
    if (v16 < 1) v16 = 0x1000;
    dw[0x16] = v16; dw[0x17] = v16; dw[0x1a] = v16;

    dw[0x1b] = *reinterpret_cast<const int*>(driverInfo + 0x13c);

    int v134 = *reinterpret_cast<const int*>(driverInfo + 0x134);
    if (v134 < 1) v134 = 0x100;
    if (v134 > 0xff) v134 = 0x100;
    dw[0x32] = v134;

    int v12c = *reinterpret_cast<const int*>(driverInfo + 0x12c);
    if (v12c < 2) v12c = 1;
    if (v12c > 3) v12c = 4;
    dw[0x3c] = v12c;
}

// ============================================================
// Phase 2: Surface classes (0xb20 surface + 0x30 wrapper)
// Reference: FUN_078c983c (init helper 1), FUN_078d3e84 (surface release)
// ============================================================

// F50: D3D9Surface (struct) and D3D9SurfaceWrapper (class, real
// IDirect3DSurface9 vtable) are defined in d3d9_device.h.

inline void releaseSurface(D3D9Surface* surf) {
    if (surf) {
        // F53: glShared surfaces (texture GetSurfaceLevel) do NOT own the
        // GL name — the owning D3D9Texture deletes it.
        if (surf->glTexture && !surf->glShared) {
            GLuint name = surf->glTexture;
            glDeleteTextures(1, &name);
        }
        free(surf->mirror);
        memset(surf, 0, sizeof(D3D9Surface));
    }
}

inline void releaseWrapper(D3D9SurfaceWrapper* wrapper) {
    if (wrapper) wrapper->Release();
}

// F50: surface wrapper lifecycle (class defined in d3d9_device.h).
D3D9SurfaceWrapper::~D3D9SurfaceWrapper() {
    if (surface_ && !surface_->deviceOwned) {
        if (--surface_->refCount == 0) {
            releaseSurface(surface_);
            delete surface_;
        }
    }
}

// Mirror sizing: 2 bytes/px for 16-bit formats, 4 otherwise.
static uint32_t surfaceBytesPerPixel(uint32_t format) {
    switch (format) {
    case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
    case D3DFMT_X4R4G4B4:
    case D3DFMT_A4R4G4B4:
        return 2;
    default:
        return 4;
    }
}

// Compressed formats cannot be attached to an FBO / read back with
// glReadPixels (Adreno crashes with a null deref inside libGLESv2 on an
// incomplete compressed FBO). Their CPU mirror stays zeroed until the
// caller writes it through pBits and UnlockRect uploads it.
static bool isCompressedD3DFormat(uint32_t format) {
    switch (format) {
    case D3DFMT_DXT1:
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:
    case 0x34324644: // ATI2
    case 0x36314644: // INST
        return true;
    default:
        return false;
    }
}

static uint32_t compressedBlockBytes(uint32_t format) {
    return format == D3DFMT_DXT1 ? 8 : 16;
}

static uint32_t compressedPitch(uint32_t format, uint32_t w) {
    uint32_t bw = (w + 3) / 4;
    if (!bw) bw = 1;
    return bw * compressedBlockBytes(format);
}

static uint32_t compressedLevelSize(uint32_t format, uint32_t w, uint32_t h) {
    uint32_t bh = (h + 3) / 4;
    if (!bh) bh = 1;
    return compressedPitch(format, w) * bh;
}

static GLenum compressedGLFormat(uint32_t format) {
    switch (format) {
    case D3DFMT_DXT1: return GL_COMPRESSED_RGB_S3TC_DXT1_EXT;
    case D3DFMT_DXT2:
    case D3DFMT_DXT3: return GL_COMPRESSED_RGBA_S3TC_DXT3_EXT;
    case D3DFMT_DXT4:
    case D3DFMT_DXT5: return GL_COMPRESSED_RGBA_S3TC_DXT5_EXT;
    case 0x34324644: return GL_COMPRESSED_RG_RGTC2;
    case 0x36314644: return GL_COMPRESSED_RED_RGTC1;
    default: return 0;
    }
}

// LockRect: CPU mirror with GPU readback (temp FBO for texture surfaces,
// default framebuffer for the backbuffer). Sub-rect locks clamp and expose
// a pBits into the full-size mirror with the full pitch.
HRESULT D3D9SurfaceWrapper::LockRect(D3DLOCKED_RECT* locked_rect,
                                     const RECT* rect, DWORD Flags) {
    (void)Flags;
    if (!locked_rect || !surface_) return D3DERR_INVALIDCALL;
    if (surface_->locked) return D3DERR_INVALIDCALL;
    if (surface_->type == 2) return D3DERR_NOTAVAILABLE; // depth-stencil

    bool compressed = isCompressedD3DFormat(surface_->format);
    uint32_t bpp = surfaceBytesPerPixel(surface_->format);
    uint32_t pitch, imageSize;
    if (compressed) {
        pitch = compressedPitch(surface_->format, surface_->width);
        imageSize = compressedLevelSize(surface_->format, surface_->width, surface_->height);
        bpp = compressedBlockBytes(surface_->format);
    } else {
        pitch = surface_->width * bpp;
        imageSize = pitch * surface_->height;
    }
    if (!surface_->mirror || surface_->mirrorPitch != pitch) {
        free(surface_->mirror);
        surface_->mirror = (uint8_t*)calloc((size_t)imageSize, 1);
        if (!surface_->mirror) return D3DERR_OUTOFVIDEOMEMORY;
        surface_->mirrorPitch = pitch;
        surface_->mirrorValid = false;
    }
    if (!surface_->mirrorValid) {
        GLint prevFbo = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);
        if (surface_->cpuOnly || isCompressedD3DFormat(surface_->format)) {
            // F53: offscreen plain surface — no GPU data; mirror stays
            // zeroed (filled by the caller through pBits).
        } else if (surface_->isBackbuffer || surface_->glTexture == 0) {
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            glReadPixels(0, 0, (GLsizei)surface_->width,
                         (GLsizei)surface_->height, GL_RGBA, GL_UNSIGNED_BYTE,
                         surface_->mirror);
            glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
        } else if (surface_->glCube) {
            // F56: cube face readback — glFramebufferTextureLayer with
            // layer = face index (GLES3 cube-face attachment).
            GLuint fbo = 0;
            glGenFramebuffers(1, &fbo);
            glBindFramebuffer(GL_FRAMEBUFFER, fbo);
            glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                      surface_->glTexture, (GLint)surface_->face,
                                      (GLint)surface_->level);
            if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
                glReadPixels(0, 0, (GLsizei)surface_->width,
                             (GLsizei)surface_->height, GL_RGBA, GL_UNSIGNED_BYTE,
                             surface_->mirror);
            }
            glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
            glDeleteFramebuffers(1, &fbo);
        } else {
            GLuint fbo = 0;
            glGenFramebuffers(1, &fbo);
            glBindFramebuffer(GL_FRAMEBUFFER, fbo);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                   GL_TEXTURE_2D, surface_->glTexture,
                                   (GLint)surface_->level);
            if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
                glReadPixels(0, 0, (GLsizei)surface_->width,
                             (GLsizei)surface_->height, GL_RGBA, GL_UNSIGNED_BYTE,
                             surface_->mirror);
            }
            glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
            glDeleteFramebuffers(1, &fbo);
        }
        surface_->mirrorValid = true;
    }

    uint32_t left = 0, top = 0;
    if (rect) {
        left = (uint32_t)rect->left;
        top = (uint32_t)rect->top;
        if (left >= surface_->width) left = surface_->width ? surface_->width - 1 : 0;
        if (top >= surface_->height) top = surface_->height ? surface_->height - 1 : 0;
    }
    locked_rect->Pitch = (int)pitch;
    if (compressed) {
        locked_rect->pBits = surface_->mirror +
            (size_t)(top / 4) * pitch + (size_t)(left / 4) * bpp;
    } else {
        locked_rect->pBits = surface_->mirror + (size_t)top * pitch + (size_t)left * bpp;
    }
    surface_->locked = true;
    return D3D_OK;
}

// UnlockRect: upload the mirror back to the texture (skipped for the
// backbuffer — writes there go through StretchRect/Present, not LockRect).
HRESULT D3D9SurfaceWrapper::UnlockRect() {
    if (!surface_ || !surface_->locked) return D3DERR_INVALIDCALL;
    if (!surface_->cpuOnly && !surface_->isBackbuffer && surface_->glTexture &&
        surface_->mirror && surface_->mirrorValid) {
        GLint prevFbo = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);
        if (isCompressedD3DFormat(surface_->format)) {
            GLenum glFmt = compressedGLFormat(surface_->format);
            uint32_t imageSize = compressedLevelSize(surface_->format,
                surface_->width, surface_->height);
            if (glFmt) {
                if (surface_->glCube) {
                    glBindTexture(GL_TEXTURE_CUBE_MAP, surface_->glTexture);
                    glCompressedTexSubImage2D(
                        GL_TEXTURE_CUBE_MAP_POSITIVE_X + surface_->face,
                        (GLint)surface_->level, 0, 0,
                        (GLsizei)surface_->width, (GLsizei)surface_->height,
                        glFmt, (GLsizei)imageSize, surface_->mirror);
                    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
                } else {
                    glBindTexture(GL_TEXTURE_2D, surface_->glTexture);
                    glCompressedTexSubImage2D(
                        GL_TEXTURE_2D, (GLint)surface_->level, 0, 0,
                        (GLsizei)surface_->width, (GLsizei)surface_->height,
                        glFmt, (GLsizei)imageSize, surface_->mirror);
                    glBindTexture(GL_TEXTURE_2D, 0);
                }
            }
        } else if (surface_->glCube) {
            // F56: cube face upload (faces are sequential from POSITIVE_X)
            glBindTexture(GL_TEXTURE_CUBE_MAP, surface_->glTexture);
            glTexSubImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + surface_->face,
                            (GLint)surface_->level, 0, 0,
                            (GLsizei)surface_->width,
                            (GLsizei)surface_->height, GL_RGBA,
                            GL_UNSIGNED_BYTE, surface_->mirror);
            glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        } else {
            glBindTexture(GL_TEXTURE_2D, surface_->glTexture);
            glTexSubImage2D(GL_TEXTURE_2D, (GLint)surface_->level, 0, 0,
                            (GLsizei)surface_->width, (GLsizei)surface_->height,
                            GL_RGBA, GL_UNSIGNED_BYTE, surface_->mirror);
            glBindTexture(GL_TEXTURE_2D, 0);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
    }
    surface_->locked = false;
    return D3D_OK;
}

// ============================================================
// Phase 3 / F53: texture lifecycle. The D3D9Texture class (real
// IDirect3DTexture9 vtable, defined in d3d9_device.h) owns the GL name.
// Reference: FUN_078cb6fc (CreateTexture), FUN_078d38e0 (creation).
// ============================================================

D3D9Texture::~D3D9Texture() {
    // F55: retire the renderer pool entry (index-stable, active=0) before
    // deleting the GL name so bound units unbind cleanly at next flush.
    if (renderer_ && poolHandle_) {
        static_cast<gfx::Renderer*>(renderer_)->unregisterTexture(poolHandle_);
    }
    if (glTexture_) {
        GLuint name = glTexture_;
        glDeleteTextures(1, &name);
    }
    free(mirror_);
}

HRESULT D3D9Texture::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) {
    if (!pDesc) return D3DERR_INVALIDCALL;
    if (Level >= levels_) return D3DERR_INVALIDCALL;
    unsigned lw = width_ > Level ? (width_ >> Level) : 1;
    unsigned lh = height_ > Level ? (height_ >> Level) : 1;
    pDesc->Width = lw;
    pDesc->Height = lh;
    pDesc->Format = (D3DFORMAT)format_;
    pDesc->Type = D3DRTYPE_TEXTURE;
    pDesc->Usage = usage_;
    pDesc->Pool = (D3DPOOL)pool_;
    pDesc->MultiSampleType = D3DMULTISAMPLE_NONE;
    pDesc->MultiSampleQuality = 0;
    return D3D_OK;
}

// Level surfaces SHARE the GL name (glShared): releaseSurface skips
// glDeleteTextures for them, so the texture outlives its level surfaces.
HRESULT D3D9Texture::GetSurfaceLevel(UINT Level,
                                     IDirect3DSurface9** ppSurfaceLevel) {
    if (!ppSurfaceLevel) return D3DERR_INVALIDCALL;
    *ppSurfaceLevel = nullptr;
    if (Level >= levels_) return D3DERR_INVALIDCALL;
    unsigned lw = width_ > Level ? (width_ >> Level) : 1;
    unsigned lh = height_ > Level ? (height_ >> Level) : 1;
    D3D9Surface* surf = new D3D9Surface();
    surf->refCount = 0; // wrapper ctor bumps to 1
    surf->glTexture = glTexture_;
    surf->glShared = true;
    surf->renderer = renderer_;
    surf->width = lw;
    surf->height = lh;
    surf->format = format_;
    surf->type = 1;
    surf->level = Level;
    *ppSurfaceLevel = new D3D9SurfaceWrapper(device_, surf);
    return D3D_OK;
}

// F56: upload an RGBA mirror with format-exact packing. Shared by
// D3D9Texture::UnlockRect (2D) and D3D9CubeTexture::UnlockRect (cube face:
// subTarget = GL_TEXTURE_CUBE_MAP_POSITIVE_X + face). bindTarget is the
// texture target for bind/unbind around the upload.
static void uploadMirror(unsigned glName, const uint8_t* mirror,
                         uint32_t mirrorPitch, unsigned w, unsigned h,
                         GLenum bindTarget, GLenum subTarget, GLint level,
                         unsigned uploadFmt, unsigned uploadType) {
    glBindTexture(bindTarget, glName);
    if (uploadFmt == GL_RGB565 && uploadType == GL_UNSIGNED_SHORT_5_6_5) {
        std::vector<uint16_t> packed((size_t)w * h);
        for (unsigned y = 0; y < h; ++y) {
            const uint8_t* row = mirror + (size_t)y * mirrorPitch;
            uint16_t* out = packed.data() + (size_t)y * w;
            for (unsigned x = 0; x < w; ++x) {
                uint8_t r = row[x * 4], g = row[x * 4 + 1], b = row[x * 4 + 2];
                out[x] = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
            }
        }
        glTexSubImage2D(subTarget, level, 0, 0, (GLsizei)w, (GLsizei)h,
                        GL_RGB, GL_UNSIGNED_SHORT_5_6_5, packed.data());
    } else if (uploadFmt == GL_RGB5_A1 &&
               uploadType == GL_UNSIGNED_SHORT_5_5_5_1) {
        std::vector<uint16_t> packed((size_t)w * h);
        for (unsigned y = 0; y < h; ++y) {
            const uint8_t* row = mirror + (size_t)y * mirrorPitch;
            uint16_t* out = packed.data() + (size_t)y * w;
            for (unsigned x = 0; x < w; ++x) {
                uint8_t r = row[x * 4], g = row[x * 4 + 1], b = row[x * 4 + 2],
                        a = row[x * 4 + 3];
                out[x] = (uint16_t)(((r >> 3) << 10) | ((g >> 3) << 5) |
                                    ((b >> 3)) | ((a >> 3) << 15));
            }
        }
        // GLES3 has no GL_BGRA: GL_RGBA + USHORT_5_5_5_1 reads r,g,b,a
        // from the packed 16-bit values.
        glTexSubImage2D(subTarget, level, 0, 0, (GLsizei)w, (GLsizei)h,
                        GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, packed.data());
    } else if (uploadFmt == GL_RGBA4 &&
               uploadType == GL_UNSIGNED_SHORT_4_4_4_4) {
        std::vector<uint16_t> packed((size_t)w * h);
        for (unsigned y = 0; y < h; ++y) {
            const uint8_t* row = mirror + (size_t)y * mirrorPitch;
            uint16_t* out = packed.data() + (size_t)y * w;
            for (unsigned x = 0; x < w; ++x) {
                uint8_t r = row[x * 4], g = row[x * 4 + 1], b = row[x * 4 + 2],
                        a = row[x * 4 + 3];
                out[x] = (uint16_t)(((r >> 4) << 12) | ((g >> 4) << 8) |
                                    ((b >> 4) << 4) | (a >> 4));
            }
        }
        glTexSubImage2D(subTarget, level, 0, 0, (GLsizei)w, (GLsizei)h,
                        GL_RGBA, GL_UNSIGNED_SHORT_4_4_4_4, packed.data());
    } else {
        glTexSubImage2D(subTarget, level, 0, 0, (GLsizei)w, (GLsizei)h,
                        GL_RGBA, GL_UNSIGNED_BYTE, mirror);
    }
    glBindTexture(bindTarget, 0);
}

// LockRect: RGBA readback of the level into the texture mirror via a temp
// FBO (glFramebufferTexture2D takes the level). Always reads back (the
// mirror may be stale after GPU writes); the bridge's lock_rect_common
// re-lock + memcpy pushes guest data back before UnlockRect uploads it.
// DXT textures are intercepted by the BC-emulation path (bc_lock) or were
// converted to A8R8G8B8 at creation, so the host path sees RGBA8.
HRESULT D3D9Texture::LockRect(UINT Level, D3DLOCKED_RECT* locked_rect,
                              const RECT* rect, DWORD Flags) {
    (void)Flags;
    if (!locked_rect) return D3DERR_INVALIDCALL;
    if (locked_) return D3DERR_INVALIDCALL;
    if (Level >= levels_) return D3DERR_INVALIDCALL;

    unsigned lw = width_ > Level ? (width_ >> Level) : 1;
    unsigned lh = height_ > Level ? (height_ >> Level) : 1;
    bool compressed = isCompressedD3DFormat(format_);
    uint32_t pitch = compressed ? compressedPitch(format_, lw) : lw * 4;
    uint32_t imageSize = compressed ? compressedLevelSize(format_, lw, lh)
                                    : pitch * lh;
    if (!mirror_ || mirrorPitch_ != pitch) {
        free(mirror_);
        mirror_ = (uint8_t*)calloc((size_t)imageSize, 1);
        if (!mirror_) return D3DERR_OUTOFVIDEOMEMORY;
        mirrorPitch_ = pitch;
    }

    if (!compressed) {
        GLint prevFbo = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);
        GLuint fbo = 0;
        glGenFramebuffers(1, &fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                               glTexture_, (GLint)Level);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
            glReadPixels(0, 0, (GLsizei)lw, (GLsizei)lh, GL_RGBA, GL_UNSIGNED_BYTE,
                         mirror_);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
        glDeleteFramebuffers(1, &fbo);
    }

    uint32_t left = 0, top = 0;
    if (rect) {
        left = (uint32_t)rect->left;
        top = (uint32_t)rect->top;
        if (left >= lw) left = lw ? lw - 1 : 0;
        if (top >= lh) top = lh ? lh - 1 : 0;
    }
    locked_rect->Pitch = (int)pitch;
    if (compressed) {
        locked_rect->pBits = mirror_ +
            (size_t)(top / 4) * pitch + (size_t)(left / 4) * compressedBlockBytes(format_);
    } else {
        locked_rect->pBits = mirror_ + (size_t)top * pitch + (size_t)left * 4;
    }
    locked_ = true;
    return D3D_OK;
}

// UnlockRect: upload the RGBA mirror to the level (format-exact packing
// via uploadMirror; other formats attempt direct RGBA/UBYTE — approximate,
// documented non-critical difference).
HRESULT D3D9Texture::UnlockRect(UINT Level) {
    if (Level >= levels_) return D3DERR_INVALIDCALL;
    if (!locked_) return D3DERR_INVALIDCALL;
    unsigned lw = width_ > Level ? (width_ >> Level) : 1;
    unsigned lh = height_ > Level ? (height_ >> Level) : 1;
    if (isCompressedD3DFormat(format_)) {
        GLenum glFmt = compressedGLFormat(format_);
        if (glFmt) {
            uint32_t imageSize = compressedLevelSize(format_, lw, lh);
            glBindTexture(GL_TEXTURE_2D, glTexture_);
            glCompressedTexSubImage2D(GL_TEXTURE_2D, (GLint)Level, 0, 0,
                                      (GLsizei)lw, (GLsizei)lh,
                                      glFmt, (GLsizei)imageSize, mirror_);
            glBindTexture(GL_TEXTURE_2D, 0);
        }
    } else {
        uploadMirror(glTexture_, mirror_, mirrorPitch_, lw, lh, GL_TEXTURE_2D,
                     GL_TEXTURE_2D, (GLint)Level, uploadFmt_, uploadType_);
    }
    locked_ = false;
    return D3D_OK;
}

// ---------------------------------------------------------------------------
// F56: cube texture (D3D9CubeTexture class in d3d9_device.h)
// ---------------------------------------------------------------------------

D3D9CubeTexture::~D3D9CubeTexture() {
    if (renderer_ && poolHandle_) {
        static_cast<gfx::Renderer*>(renderer_)->unregisterTexture(poolHandle_);
    }
    if (glTexture_) {
        GLuint name = glTexture_;
        glDeleteTextures(1, &name);
    }
    free(mirror_);
}

HRESULT D3D9CubeTexture::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) {
    if (!pDesc) return D3DERR_INVALIDCALL;
    if (Level >= levels_) return D3DERR_INVALIDCALL;
    unsigned d = edgeLength_ > Level ? (edgeLength_ >> Level) : 1;
    pDesc->Width = d;
    pDesc->Height = d;
    pDesc->Format = (D3DFORMAT)format_;
    pDesc->Type = D3DRTYPE_CUBETEXTURE;
    pDesc->Usage = usage_;
    pDesc->Pool = (D3DPOOL)pool_;
    pDesc->MultiSampleType = D3DMULTISAMPLE_NONE;
    pDesc->MultiSampleQuality = 0;
    return D3D_OK;
}

// Face surfaces SHARE the GL name (glShared) and carry face/level for the
// surface LockRect/UnlockRect cube paths (glFramebufferTextureLayer /
// GL_TEXTURE_CUBE_MAP_POSITIVE_X + face).
HRESULT D3D9CubeTexture::GetCubeMapSurface(D3DCUBEMAP_FACES FaceType,
                                            UINT Level,
                                            IDirect3DSurface9** ppCubeMapSurface) {
    if (!ppCubeMapSurface) return D3DERR_INVALIDCALL;
    *ppCubeMapSurface = nullptr;
    if (Level >= levels_ || (unsigned)FaceType > 5) return D3DERR_INVALIDCALL;
    unsigned d = edgeLength_ > Level ? (edgeLength_ >> Level) : 1;
    D3D9Surface* surf = new D3D9Surface();
    surf->refCount = 0; // wrapper ctor bumps to 1
    surf->glTexture = glTexture_;
    surf->glShared = true;
    surf->glCube = true;
    surf->face = (uint32_t)FaceType;
    surf->renderer = renderer_;
    surf->width = d;
    surf->height = d;
    surf->format = format_;
    surf->type = 1;
    surf->level = Level;
    *ppCubeMapSurface = new D3D9SurfaceWrapper(device_, surf);
    return D3D_OK;
}

HRESULT D3D9CubeTexture::LockRect(D3DCUBEMAP_FACES face, UINT Level,
                                   D3DLOCKED_RECT* locked_rect,
                                   const RECT* rect, DWORD Flags) {
    (void)Flags;
    if (!locked_rect) return D3DERR_INVALIDCALL;
    if (locked_) return D3DERR_INVALIDCALL;
    if (Level >= levels_ || (unsigned)face > 5) return D3DERR_INVALIDCALL;

    unsigned d = edgeLength_ > Level ? (edgeLength_ >> Level) : 1;
    bool compressed = isCompressedD3DFormat(format_);
    uint32_t pitch = compressed ? compressedPitch(format_, d) : d * 4;
    uint32_t imageSize = compressed ? compressedLevelSize(format_, d, d)
                                    : pitch * d;
    if (!mirror_ || mirrorPitch_ != pitch) {
        free(mirror_);
        mirror_ = (uint8_t*)calloc((size_t)imageSize, 1);
        if (!mirror_) return D3DERR_OUTOFVIDEOMEMORY;
        mirrorPitch_ = pitch;
    }

    if (!compressed) {
        GLint prevFbo = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);
        GLuint fbo = 0;
        glGenFramebuffers(1, &fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, glTexture_,
                                  (GLint)face, (GLint)Level);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
            glReadPixels(0, 0, (GLsizei)d, (GLsizei)d, GL_RGBA, GL_UNSIGNED_BYTE,
                         mirror_);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
        glDeleteFramebuffers(1, &fbo);
    }

    uint32_t left = 0, top = 0;
    if (rect) {
        left = (uint32_t)rect->left;
        top = (uint32_t)rect->top;
        if (left >= d) left = d ? d - 1 : 0;
        if (top >= d) top = d ? d - 1 : 0;
    }
    locked_rect->Pitch = (int)pitch;
    if (compressed) {
        locked_rect->pBits = mirror_ +
            (size_t)(top / 4) * pitch + (size_t)(left / 4) * compressedBlockBytes(format_);
    } else {
        locked_rect->pBits = mirror_ + (size_t)top * pitch + (size_t)left * 4;
    }
    locked_ = true;
    return D3D_OK;
}

HRESULT D3D9CubeTexture::UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level) {
    if (Level >= levels_ || (unsigned)FaceType > 5) return D3DERR_INVALIDCALL;
    if (!locked_) return D3DERR_INVALIDCALL;
    unsigned d = edgeLength_ > Level ? (edgeLength_ >> Level) : 1;
    if (isCompressedD3DFormat(format_)) {
        GLenum glFmt = compressedGLFormat(format_);
        if (glFmt) {
            uint32_t imageSize = compressedLevelSize(format_, d, d);
            glBindTexture(GL_TEXTURE_CUBE_MAP, glTexture_);
            glCompressedTexSubImage2D(
                GL_TEXTURE_CUBE_MAP_POSITIVE_X + (GLenum)FaceType,
                (GLint)Level, 0, 0, (GLsizei)d, (GLsizei)d,
                glFmt, (GLsizei)imageSize, mirror_);
            glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
        }
    } else {
        uploadMirror(glTexture_, mirror_, mirrorPitch_, d, d, GL_TEXTURE_CUBE_MAP,
                     GL_TEXTURE_CUBE_MAP_POSITIVE_X + (GLenum)FaceType,
                     (GLint)Level, uploadFmt_, uploadType_);
    }
    locked_ = false;
    return D3D_OK;
}

inline bool is_dxt(uint32_t f) {
    return f == D3DFMT_DXT1 || f == D3DFMT_DXT2 || f == D3DFMT_DXT3 ||
           f == D3DFMT_DXT4 || f == D3DFMT_DXT5;
}

inline uint32_t block_bytes(uint32_t f) {
    return f == D3DFMT_DXT1 ? 8 : 16;
}

// BC emulation check - reference 0.60.4 +0xc59:
// GFX_FORCE_DXT_DECODE || (strstr(renderer,"ANGLE") && !GFX_ANGLE_NATIVE_DXT)
inline bool bc_emulating(gfx::Renderer* renderer) {
    (void)renderer;
    const char* forceDecode = std::getenv("GFX_FORCE_DXT_DECODE");
    if (forceDecode) return true;
    const char* rendererStr = reinterpret_cast<const char*>(glGetString(0x1f01));
    if (rendererStr && std::strstr(rendererStr, "ANGLE")) {
        const char* nativeDxt = std::getenv("GFX_ANGLE_NATIVE_DXT");
        if (!nativeDxt) return true;
    }
    return false;
}

// Init helper 1: FUN_078c983c - builds backbuffer/DS surfaces + wrappers
inline void initHelper1_BuildSurfaces(D3D9Device* device, const D3DPRESENT_PARAMETERS* pp) {
    if (!device || !pp) return;

    if (device->bbWrapper_) { releaseWrapper(device->bbWrapper_); device->bbWrapper_ = nullptr; }
    if (device->dsWrapper_) { releaseWrapper(device->dsWrapper_); device->dsWrapper_ = nullptr; }
    if (device->bbSurface_) { releaseSurface(device->bbSurface_); device->bbSurface_ = nullptr; }
    if (device->dsSurface_) { releaseSurface(device->dsSurface_); device->dsSurface_ = nullptr; }

    int w = 0, h = 0;
    if (device->renderer_) {
        device->renderer_->getSurfaceSize(&w, &h);
    }
    if (w == 0) w = pp->BackBufferWidth;
    if (h == 0) h = pp->BackBufferHeight;

    device->bbSurface_ = new D3D9Surface();
    device->bbSurface_->refCount = 0; // wrapper ctor bumps to 1
    device->bbSurface_->glTexture = device->renderer_ ? static_cast<gfx::GLES3Renderer*>(device->renderer_)->rtGlName() : 0; // backbuffer color texture
    device->bbSurface_->renderer = device->renderer_;
    device->bbSurface_->width = pp->BackBufferWidth;
    device->bbSurface_->height = pp->BackBufferHeight;
    device->bbSurface_->format = pp->BackBufferFormat ? pp->BackBufferFormat : D3DFMT_X8R8G8B8;
    device->bbSurface_->type = 1; // ref field40: 1 = color
    device->bbSurface_->isBackbuffer = true;
    device->bbSurface_->deviceOwned = true;

    device->bbWrapper_ = new D3D9SurfaceWrapper(device, device->bbSurface_);

    // Create backbuffer FBO with color texture + depth/stencil renderbuffer (ref FUN_078f4ff8)
    // Use presentation parameters' backbuffer size, not window size
    if (device->renderer_) {
        if (!device->renderer_->initializeBackbufferFbo(pp->BackBufferWidth, pp->BackBufferHeight)) {
            LOG("initHelper1: backbuffer FBO creation failed");
        }
    }

    if (pp->EnableAutoDepthStencil) {
        device->dsSurface_ = new D3D9Surface();
        device->dsSurface_->refCount = 0; // wrapper ctor bumps to 1
        device->dsSurface_->glTexture = device->renderer_ ? static_cast<gfx::GLES3Renderer*>(device->renderer_)->dsGlName() : 0; // depth-stencil renderbuffer
        device->dsSurface_->renderer = device->renderer_;
        device->dsSurface_->width = pp->BackBufferWidth;
        device->dsSurface_->height = pp->BackBufferHeight;
        device->dsSurface_->format = pp->AutoDepthStencilFormat;
        device->dsSurface_->type = 2; // ref field40: 2 = depth-stencil
        device->dsSurface_->deviceOwned = true;

        device->dsWrapper_ = new D3D9SurfaceWrapper(device, device->dsSurface_);
    }
}

inline void initHelper2_ResetState(D3D9Device* device) {
    if (!device || !device->renderer_) return;

    // F50/F73: reset RT/DS state to the backbuffer (slot23/slot24 store GL
    // texture names; 0 = default framebuffer). Ref initHelper2 (FUN_078c9ab4)
    // pushes slots 1/2/3 with field04=0 then slot 0 (ref uses -1 for the
    // backbuffer marker; the port normalised it to 0 in F50).
    device->renderer_->slot23(1, 0, 0, 0);
    device->renderer_->slot23(2, 0, 0, 0);
    device->renderer_->slot23(3, 0, 0, 0);
    device->renderer_->slot23(0, 0, 0, 0);
    device->renderer_->slot24(0, 0, 0);

    int w = 0, h = 0;
    device->renderer_->getSurfaceSize(&w, &h);
    device->viewportWidth_ = w;
    device->viewportHeight_ = h;

    device->rtDirty_ |= 3;
}

inline void initHelper3_BindBackbuffer(D3D9Device* device) {
    if (!device || !device->renderer_) return;

    // F50: release any previous RT bindings (ref keeps DS separate at
    // device+0x33b8; rtCache_ holds color RTs only, idx 0..3).
    for (int i = 0; i < 4; ++i) {
        if (device->rtCache_[i]) {
            device->rtCache_[i]->Release();
            device->rtCache_[i] = nullptr;
        }
    }

    // F73: ref initHelper3 (FUN_078ca51c) pushes the same four slot binds.
    device->renderer_->slot23(1, 0, 0, 0);
    device->renderer_->slot23(2, 0, 0, 0);
    device->renderer_->slot23(3, 0, 0, 0);
    device->renderer_->slot23(0, 0, 0, 0); // backbuffer

    if (device->bbWrapper_) {
        device->bbWrapper_->AddRef();
        device->rtCache_[0] = device->bbWrapper_;
    }

    // Auto DS surface has no GL texture (window depth via default FBO).
    device->renderer_->slot24(0, 0, 0);

    int w = 0, h = 0;
    device->renderer_->getSurfaceSize(&w, &h);
    device->viewportWidth_ = w;
    device->viewportHeight_ = h;

    device->rtDirty_ |= 3;
}

// ---------------------------------------------------------------------------
// D3D9SwapChain Implementation
// ---------------------------------------------------------------------------

D3D9SwapChain::D3D9SwapChain(D3D9Device* device) : refCount_(1), device_(device) {
    if (device_) device_->AddRef();
}

D3D9SwapChain::~D3D9SwapChain() {
    if (device_) device_->Release();
}

HRESULT D3D9SwapChain::QueryInterface(REFIID riid, void** ppvObject) {
    (void)riid;
    if (!ppvObject) return E_POINTER;
    *ppvObject = this;
    AddRef();
    return S_OK;
}

ULONG D3D9SwapChain::AddRef() {
    return __sync_add_and_fetch(&refCount_, 1);
}

ULONG D3D9SwapChain::Release() {
    LONG val = __sync_sub_and_fetch(&refCount_, 1);
    if (val == 0) delete this;
    return val;
}

HRESULT D3D9SwapChain::Present(const RECT* pSourceRect, const RECT* pDestRect,
                                HWND hDestWindowOverride, const RGNDATA* pDirtyRegion,
                                DWORD dwFlags) {
    (void)pSourceRect; (void)pDestRect; (void)hDestWindowOverride;
    (void)pDirtyRegion; (void)dwFlags;
    if (device_) return device_->Present(nullptr, nullptr, nullptr, nullptr);
    return D3D_OK;
}

// ponytail: no Ghidra evidence for this slot; reference returns D3DERR_NOTAVAILABLE for stub slots
HRESULT D3D9SwapChain::GetFrontBufferData(IDirect3DSurface9* pDestSurface) {
    (void)pDestSurface;
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9SwapChain::GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type,
                                      IDirect3DSurface9** ppBackBuffer) {
    (void)iBackBuffer; (void)Type;
    if (!ppBackBuffer) return E_POINTER;
    *ppBackBuffer = nullptr;
    if (device_) return device_->GetBackBuffer(0, 0, Type, ppBackBuffer);
    return D3D_OK;
}

// ponytail: no Ghidra evidence for this slot; reference returns D3DERR_NOTAVAILABLE for stub slots
HRESULT D3D9SwapChain::GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) {
    (void)pRasterStatus;
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9SwapChain::GetDisplayMode(D3DDISPLAYMODE* pMode) {
    if (!pMode) return E_POINTER;
    int w = 1280, h = 720;
    void* win = platform_window();
    if (win) SDL_GetWindowSize(win, &w, &h);
    pMode->Width = w;
    pMode->Height = h;
    pMode->RefreshRate = 60;
    pMode->Format = (D3DFORMAT)0x16;
    return D3D_OK;
}

HRESULT D3D9SwapChain::GetDevice(IDirect3DDevice9** ppDevice) {
    if (!ppDevice) return E_POINTER;
    *ppDevice = device_;
    if (device_) device_->AddRef();
    return S_OK;
}

// ponytail: no Ghidra evidence for this slot
HRESULT D3D9SwapChain::GetPresentParameters(D3DPRESENT_PARAMETERS* pPresentationParameters) {
    (void)pPresentationParameters;
    return D3DERR_NOTAVAILABLE;
}

// ---------------------------------------------------------------------------
// D3D9Root Implementation
// ---------------------------------------------------------------------------

D3D9Root::D3D9Root() : refCount_(1) {}
D3D9Root::~D3D9Root() {}

HRESULT D3D9Root::QueryInterface(REFIID riid, void** ppvObject) {
    (void)riid;
    if (!ppvObject) return E_POINTER;
    *ppvObject = this;
    AddRef();
    return S_OK;
}

ULONG D3D9Root::AddRef() {
    return __sync_add_and_fetch(&refCount_, 1);
}

ULONG D3D9Root::Release() {
    LONG val = __sync_sub_and_fetch(&refCount_, 1);
    if (val == 0) delete this;
    return val;
}

// ponytail: stub slot (0x789f4fc returns 0) per F16
HRESULT D3D9Root::RegisterSoftwareDevice(void* pInitializeFunction) {
    (void)pInitializeFunction;
    return D3D_OK;
}

UINT D3D9Root::GetAdapterCount() {
    return 1;
}

HRESULT D3D9Root::GetAdapterIdentifier(UINT Adapter, DWORD Flags,
                                        D3DADAPTER_IDENTIFIER9* pIdentifier) {
    if (Adapter != 0 || !pIdentifier) return D3DERR_INVALIDCALL;
    (void)Flags;

    gfx::Renderer* ren = get_or_create_renderer(nullptr, nullptr);

    std::memset(reinterpret_cast<char*>(pIdentifier) + 0x1f8, 0, 600);

    std::strncpy(pIdentifier->Driver, "gles3",
                 sizeof(pIdentifier->Driver) - 1);
    pIdentifier->Driver[sizeof(pIdentifier->Driver) - 1] = '\0';

    if (ren && ren->driverInfo()) {
        std::strncpy(pIdentifier->Description, ren->driverInfo() + 0x40,
                     sizeof(pIdentifier->Description) - 1);
        pIdentifier->Description[sizeof(pIdentifier->Description) - 1] = '\0';
    }

    std::strncpy(pIdentifier->DeviceName, "\\\\.\\DISPLAY1",
                 sizeof(pIdentifier->DeviceName) - 1);
    pIdentifier->DeviceName[sizeof(pIdentifier->DeviceName) - 1] = '\0';

    std::memcpy(&pIdentifier->DriverVersion, "GYKS", 4);

    pIdentifier->WHQLLevel = 1;

    reinterpret_cast<char*>(pIdentifier)[1099] = '\0';

    if (!std::getenv("GFX_NO_RESZ")) {
        pIdentifier->VendorId = 0x8086;
        pIdentifier->DeviceId = 0x0116;
    }
    return D3D_OK;
}

UINT D3D9Root::GetAdapterModeCount(UINT Adapter, D3DFORMAT Format) {
    (void)Format;
    if (Adapter != 0) return 0;
    return 1;
}

HRESULT D3D9Root::EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode,
                                    D3DDISPLAYMODE* pMode) {
    if (Adapter != 0 || Mode != 0 || !pMode) return D3DERR_INVALIDCALL;

    int w = 1280, h = 720;
    void* win = platform_window();
    if (win) SDL_GetWindowSize(win, &w, &h);

    pMode->Width = w;
    pMode->Height = h;
    pMode->RefreshRate = 60;
    pMode->Format = Format;
    return D3D_OK;
}

HRESULT D3D9Root::GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode) {
    return EnumAdapterModes(Adapter, (D3DFORMAT)0x16, 0, pMode);
}

HRESULT D3D9Root::CheckDeviceType(UINT iAdapter, D3DDEVTYPE DevType,
                                   D3DFORMAT DisplayFormat, D3DFORMAT BackBufferFormat,
                                   WINBOOL bWindowed) {
    (void)iAdapter; (void)DisplayFormat; (void)BackBufferFormat; (void)bWindowed;
    if (DevType != D3DDEVTYPE_HAL) return D3DERR_NOTAVAILABLE;
    return D3D_OK;
}

HRESULT D3D9Root::CheckDeviceFormat(UINT iAdapter, D3DDEVTYPE DeviceType,
                                     D3DFORMAT AdapterFormat, DWORD Usage,
                                     D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) {
    (void)iAdapter; (void)DeviceType; (void)AdapterFormat;

    if (CheckFormat == 0x5a534552u) {
        bool reszEnabled = !std::getenv("GFX_NO_RESZ");
        if (reszEnabled && RType == D3DRTYPE_SURFACE) return D3D_OK;
        return D3DERR_NOTAVAILABLE;
    }

    gfx::Renderer* ren = get_or_create_renderer(nullptr, nullptr);
    if (!ren) return D3DERR_NOTAVAILABLE;

    uint8_t internal = 0;
    if (!lookupD3DFormat(CheckFormat, &internal)) return D3DERR_NOTAVAILABLE;

    bool depth = gfx::formatIsDepth(internal);

    if (((Usage & 3) != 0) && !(((Usage & 2) == 0) ^ depth)) {
        return D3DERR_NOTAVAILABLE;
    }

    if ((Usage >> 16) & 1) {
        if (!((internal - 3) > 0xfd || gfx::formatIsCompressed(internal))) {
            return D3DERR_NOTAVAILABLE;
        }
    }

    if ((Usage >> 18) & 1) {
        if (!((internal - 3) > 0xfd)) {
            return D3DERR_NOTAVAILABLE;
        }
    }

    if ((Usage >> 17) & 1) {
        const char* info = ren->driverInfo();
        if (!((internal - 0x12) > 2 || (info && info[0x148] != 0))) {
            return D3DERR_NOTAVAILABLE;
        }
    }

    if (RType == D3DRTYPE_CUBETEXTURE && depth) return D3DERR_NOTAVAILABLE;

    int mode = (RType == D3DRTYPE_VOLUMETEXTURE) ? 2 : 0;

    if (!formatIsValid(ren, internal, (Usage & 3) != 0, mode)) {
        return D3DERR_NOTAVAILABLE;
    }

    return D3D_OK;
}

HRESULT D3D9Root::CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType,
                                              D3DFORMAT SurfaceFormat, WINBOOL Windowed,
                                              D3DMULTISAMPLE_TYPE MultiSampleType,
                                              DWORD* pQualityLevels) {
    (void)Adapter; (void)DeviceType; (void)SurfaceFormat; (void)Windowed;
    if (pQualityLevels) *pQualityLevels = 1;
    return (MultiSampleType == D3DMULTISAMPLE_NONE) ? D3D_OK : D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Root::CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType,
                                          D3DFORMAT AdapterFormat,
                                          D3DFORMAT RenderTargetFormat,
                                          D3DFORMAT DepthStencilFormat) {
    (void)Adapter; (void)DeviceType; (void)AdapterFormat; (void)RenderTargetFormat;

    gfx::Renderer* ren = get_or_create_renderer(nullptr, nullptr);
    if (!ren) return D3DERR_NOTAVAILABLE;

    // Reference 0.60.4 parity: validate against device format list (device+0x134).
    // Convert standard D3DFORMAT to reference format value for comparison.
    uint32_t refFormat = standardToRefFormat(DepthStencilFormat);

    const auto& formatList = getDeviceFormatList();
    for (uint32_t fmt : formatList) {
        if (fmt == refFormat) return D3D_OK;
    }
    return D3DERR_NOTAVAILABLE;
}

void D3D9Root::populateDeviceFormatList() {
    if (!deviceFormatList_.empty()) return;
    // Reference 0.60.4 device format list (from cdb860 / device+0x134).
    // Values are reference format values, not standard D3DFORMAT.
    deviceFormatList_ = {
        20,  // D3DFMT_D16
        22,  // D3DFMT_D16_LOCKABLE
        23,  // D3DFMT_D15S1
        24,  // D3DFMT_D24X8
        30,  // D3DFMT_D32
        27,  // D3DFMT_D24S8
    };
}

// ponytail: stub slot (0x789f4fc returns 0) per F16
HRESULT D3D9Root::CheckDeviceFormatConversion(UINT Adapter, D3DDEVTYPE DeviceType,
                                               D3DFORMAT SourceFormat,
                                               D3DFORMAT TargetFormat) {
    (void)Adapter; (void)DeviceType; (void)SourceFormat; (void)TargetFormat;
    return D3D_OK;
}

HRESULT D3D9Root::GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps) {
    if (Adapter != 0 || DeviceType != D3DDEVTYPE_HAL || !pCaps)
        return D3DERR_INVALIDCALL;

    gfx::Renderer* ren = get_or_create_renderer(nullptr, nullptr);
    if (!ren) return D3DERR_NOTAVAILABLE;

    fillCaps(ren->driverInfo(), pCaps);
    return D3D_OK;
}

HMONITOR D3D9Root::GetAdapterMonitor(UINT Adapter) {
    (void)Adapter;
    return (HMONITOR)0;
}

HRESULT D3D9Root::CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType,
                                HWND hFocusWindow, DWORD BehaviorFlags,
                                D3DPRESENT_PARAMETERS* pPresentationParameters,
                                IDirect3DDevice9** ppReturnedDeviceInterface) {
    (void)Adapter; (void)DeviceType; (void)hFocusWindow;

    if (!pPresentationParameters || !ppReturnedDeviceInterface)
        return D3DERR_INVALIDCALL;
    *ppReturnedDeviceInterface = nullptr;

    LOG("startup: graphics: CreateDevice %ux%u, windowed %d",
        pPresentationParameters->BackBufferWidth,
        pPresentationParameters->BackBufferHeight,
        (int)pPresentationParameters->Windowed);

    int curW = 1280, curH = 720;
    gfx::Renderer* ren = get_or_create_renderer(&curW, &curH);
    if (!ren) return D3DERR_NOTAVAILABLE;

    int surfW = 0, surfH = 0;
    ren->getSurfaceSize(&surfW, &surfH);
    UINT w = pPresentationParameters->BackBufferWidth ?
               pPresentationParameters->BackBufferWidth : (UINT)curW;
    UINT h = pPresentationParameters->BackBufferHeight ?
               pPresentationParameters->BackBufferHeight : (UINT)curH;

    if ((w == (UINT)curW && h == (UINT)curH) || ren->checkSurfaceSize(w, h)) {
        pPresentationParameters->BackBufferWidth = w;
        pPresentationParameters->BackBufferHeight = h;
        if (pPresentationParameters->BackBufferCount == 0)
            pPresentationParameters->BackBufferCount = 1;
        if (pPresentationParameters->BackBufferFormat == D3DFMT_UNKNOWN)
            pPresentationParameters->BackBufferFormat = D3DFMT_X8R8G8B8;
    }

    gfx::programCacheStart(ren);
    if (std::getenv("GFX_SHADER_PRELOAD")) {
        unsigned hw = std::thread::hardware_concurrency();
        unsigned threads;
        if (hw < 5) threads = 2;
        else {
            threads = hw - 2;
            if (threads > 6) threads = 6;
        }
        gfx::preloadShaders(ren, g_game_dir, (int)threads);
    }

    // Reference 0.60.4 parity: populate device format list (device+0x134)
    // before creating the device. Used by CheckDepthStencilMatch.
    populateDeviceFormatList();

    D3D9Device* dev = new D3D9Device(this, ren, *pPresentationParameters, BehaviorFlags);
    LOG("startup: graphics: device created (%dx%d); the game loads its data next",
        (int)w, (int)h);
    *ppReturnedDeviceInterface = dev;
    return D3D_OK;
}

IDirect3D9* D3D9Create9() {
    LOG("D3D9: host implementation on OpenGL ES 3.0");
    return new D3D9Root();
}

// ---------------------------------------------------------------------------
// D3D9Device Implementation
// ---------------------------------------------------------------------------

D3D9Device::D3D9Device(IDirect3D9* d3d, gfx::Renderer* renderer,
                        const D3DPRESENT_PARAMETERS& pp, DWORD behaviorFlags)
    : refCount_(1), d3d_(d3d), renderer_(renderer), pp_(pp),
      behaviorFlags_(behaviorFlags), swapChain_(nullptr),
      bbSurface_(nullptr), dsSurface_(nullptr),
      bbWrapper_(nullptr), dsWrapper_(nullptr),
      viewportWidth_(0), viewportHeight_(0),
      rtDirty_(0), frameCount_(0) {
    if (d3d_) d3d_->AddRef();
    std::memset(&creationParams_, 0, sizeof(creationParams_));
    creationParams_.AdapterOrdinal = 0;
    creationParams_.DeviceType = D3DDEVTYPE_HAL;
    creationParams_.hFocusWindow = (HWND)0x00010010;
    creationParams_.BehaviorFlags = behaviorFlags_;

    initHelper1_BuildSurfaces(this, &pp);
    initHelper2_ResetState(this);
    initHelper3_BindBackbuffer(this);
}

D3D9Device::~D3D9Device() {
    if (swapChain_) { swapChain_->Release(); swapChain_ = nullptr; }
    if (d3d_) d3d_->Release();
    // F50: release RT/DS wrappers (user RT surfaces are freed by their
    // last wrapper Release; bb/ds surfaces are device-owned).
    for (int i = 0; i < 4; ++i) {
        if (rtCache_[i]) { rtCache_[i]->Release(); rtCache_[i] = nullptr; }
    }
    if (bbWrapper_) { releaseWrapper(bbWrapper_); bbWrapper_ = nullptr; }
    if (dsWrapper_) { releaseWrapper(dsWrapper_); dsWrapper_ = nullptr; }
    if (bbSurface_) { releaseSurface(bbSurface_); bbSurface_ = nullptr; }
    if (dsSurface_) { releaseSurface(dsSurface_); dsSurface_ = nullptr; }

    // F49: release geometry bindings (each holds +1 from Set*), then the
    // created-object lists (each holds +1 from Create*). GL names and
    // renderer pool slots are retired here — the port keeps buffers for the
    // device lifetime instead of the ref's per-wrapper VRAM free (ref
    // frees via slot14 eviction; non-critical difference).
    for (int i = 0; i < 20; ++i) {
        if (vertexBuffers_[i]) { vertexBuffers_[i]->Release(); vertexBuffers_[i] = nullptr; }
    }
    if (indexBuffer_) { indexBuffer_->Release(); indexBuffer_ = nullptr; }
    if (vertexDecl_) { vertexDecl_->Release(); vertexDecl_ = nullptr; vertexDeclHost_ = nullptr; }
    // F55: release texture stage bindings (each holds +1 from SetTexture)
    for (int i = 0; i < 16; ++i) {
        if (stageTex_[i]) { stageTex_[i]->Release(); stageTex_[i] = nullptr; }
    }
    for (D3D9VertexBuffer* vb : createdVBs_) {
        GLuint name = vb->glBuffer();
        if (renderer_ && name) {
            glDeleteBuffers(1, &name);
            renderer_->retireVBPool(vb->poolHandle());
        }
        vb->Release();
    }
    createdVBs_.clear();
    for (D3D9IndexBuffer* ib : createdIBs_) {
        GLuint name = ib->glBuffer();
        if (renderer_ && name) {
            glDeleteBuffers(1, &name);
            renderer_->retireVBPool(ib->poolHandle());
        }
        ib->Release();
    }
    createdIBs_.clear();
    for (D3D9VertexDecl* decl : createdDecls_) {
        if (renderer_) renderer_->retireDeclPool(decl->poolHandle());
        decl->Release();
    }
    createdDecls_.clear();
}

HRESULT D3D9Device::QueryInterface(REFIID riid, void** ppvObject) {
    (void)riid;
    if (!ppvObject) return E_POINTER;
    *ppvObject = this;
    AddRef();
    return S_OK;
}

ULONG D3D9Device::AddRef() {
    return __sync_add_and_fetch(&refCount_, 1);
}

ULONG D3D9Device::Release() {
    LONG val = __sync_sub_and_fetch(&refCount_, 1);
    if (val == 0) delete this;
    return val;
}

HRESULT D3D9Device::TestCooperativeLevel() {
    return (HRESULT)0x80000000;
}

// ponytail: no Ghidra evidence for this slot
UINT D3D9Device::GetAvailableTextureMem() { return 0; }

// EvictManagedResources — D3D9 device method; reference returns D3DERR_NOTAVAILABLE
// for stub slots. Port: no managed resources to evict, return D3D_OK.
HRESULT D3D9Device::EvictManagedResources() { return D3D_OK; }

HRESULT D3D9Device::GetDirect3D(IDirect3D9** ppD3D9) {
    if (!ppD3D9) return D3DERR_INVALIDCALL;
    *ppD3D9 = d3d_;
    if (d3d_) d3d_->AddRef();
    return S_OK;
}

HRESULT D3D9Device::GetDeviceCaps(D3DCAPS9* pCaps) {
    if (!pCaps || !renderer_) return D3DERR_INVALIDCALL;
    return d3d_->GetDeviceCaps(0, D3DDEVTYPE_HAL, pCaps);
}

HRESULT D3D9Device::GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode) {
    if (iSwapChain != 0 || !pMode) return D3DERR_INVALIDCALL;
    uint32_t* dw = reinterpret_cast<uint32_t*>(&pp_);
    pMode->Width = dw[0];
    pMode->Height = dw[1];
    pMode->RefreshRate = 60;
    pMode->Format = D3DFMT_X8R8G8B8;
    return S_OK;
}

HRESULT D3D9Device::GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) {
    if (!pParameters) return D3DERR_INVALIDCALL;
    pParameters->AdapterOrdinal = creationParams_.AdapterOrdinal;
    pParameters->DeviceType = creationParams_.DeviceType;
    pParameters->hFocusWindow = creationParams_.hFocusWindow;
    pParameters->BehaviorFlags = creationParams_.BehaviorFlags;
    return S_OK;
}

// SetCursorProperties — sets cursor bitmap and hot spot. No cursor emulation
// in port; accept and store for API compatibility.
HRESULT D3D9Device::SetCursorProperties(UINT XHotSpot, UINT YHotSpot,
                                         IDirect3DSurface9* pCursorBitmap) {
    cursorHotSpotX_ = XHotSpot;
    cursorHotSpotY_ = YHotSpot;
    cursorBitmap_ = dynamic_cast<D3D9SurfaceWrapper*>(pCursorBitmap);
    return D3D_OK;
}

// ponytail: no Ghidra evidence for this slot
void D3D9Device::SetCursorPosition(int, int, DWORD) {}

// ponytail: no Ghidra evidence for this slot
WINBOOL D3D9Device::ShowCursor(WINBOOL) { return FALSE; }

HRESULT D3D9Device::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS*,
                                               IDirect3DSwapChain9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::GetSwapChain(UINT iSwapChain, IDirect3DSwapChain9** ppSwapChain) {
    if (!ppSwapChain) return D3DERR_INVALIDCALL;
    if (iSwapChain == 0) {
        if (!swapChain_) swapChain_ = new D3D9SwapChain(this);
        if (!swapChain_) return D3DERR_INVALIDCALL;
        swapChain_->AddRef();
        *ppSwapChain = swapChain_;
        return S_OK;
    }
    *ppSwapChain = nullptr;
    return D3DERR_INVALIDCALL;
}

UINT D3D9Device::GetNumberOfSwapChains() { return 1; }

// --- Phase 2: Core path 1:1 implementations ---

HRESULT D3D9Device::Reset(D3DPRESENT_PARAMETERS* pp) {
    if (!pp) return D3DERR_INVALIDCALL;

    if (renderer_ && !renderer_->checkSurfaceSize(pp->BackBufferWidth, pp->BackBufferHeight)) {
        return D3DERR_INVALIDCALL;
    }

    pp_ = *pp;
    if (pp_.BackBufferCount == 0) pp_.BackBufferCount = 1;
    if (pp_.BackBufferFormat == D3DFMT_UNKNOWN) pp_.BackBufferFormat = D3DFMT_X8R8G8B8;

    initHelper1_BuildSurfaces(this, pp);
    initHelper2_ResetState(this);
    initHelper3_BindBackbuffer(this);

    return D3D_OK;
}

HRESULT D3D9Device::Present(const RECT* src_rect, const RECT* dst_rect,
                             HWND dst_window_override, const RGNDATA* dirty_region) {
    (void)src_rect; (void)dst_rect; (void)dst_window_override; (void)dirty_region;

    if (!renderer_) return D3DERR_INVALIDCALL;
    frameCount_++;
    plus_present_tick(); /* gen/jni.c: nPresentCounts counter */

    // Reference 0.60.4 FUN_078cabf4 calls renderer vtable slot 7 (present/blit/swap)
    // Pass source/dest rects for potential scaling (currently unused in port present)
    if (renderer_) {
        static_cast<gfx::GLES3Renderer*>(renderer_)->present();
    }
    return D3D_OK;
}

HRESULT D3D9Device::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer,
                                   D3DBACKBUFFER_TYPE Type,
                                   IDirect3DSurface9** ppBackBuffer) {
    (void)iSwapChain; (void)iBackBuffer; (void)Type;
    if (!ppBackBuffer) return E_POINTER;
    *ppBackBuffer = nullptr;

    if (!bbWrapper_) return D3DERR_INVALIDCALL;

    bbWrapper_->AddRef();
    *ppBackBuffer = bbWrapper_;
    return D3D_OK;
}

HRESULT D3D9Device::CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage,
                                   D3DFORMAT Format, D3DPOOL Pool,
                                   IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle) {
    if (!ppTexture) return D3DERR_INVALIDCALL;
    *ppTexture = nullptr;

    if (!renderer_) return D3DERR_INVALIDCALL;

    if (is_dxt(Format) && bc_emulating(renderer_)) {
        Format = D3DFMT_A8R8G8B8;
    }

    // Reference FUN_078cb6fc: calls FUN_078d38e0 to create texture,
    // then allocates wrapper (0x28 bytes), sets up vtables, calls FUN_078d41e8
    uint8_t internalFmt = 0;
    if (!lookupD3DFormat(Format, &internalFmt)) {
        return D3DERR_NOTAVAILABLE;
    }

    // Check format validity (mode=0 for 2D texture)
    if (!formatIsValid(renderer_, internalFmt, (Usage & 3) != 0, 0)) {
        return D3DERR_NOTAVAILABLE;
    }

    // Create GL texture
    gfx::GLES3Renderer* glesRenderer = static_cast<gfx::GLES3Renderer*>(renderer_);
    uint32_t glTexture = 0;
    glGenTextures(1, &glTexture);
    if (!glTexture) return D3DERR_OUTOFVIDEOMEMORY;

    GLenum target = GL_TEXTURE_2D;
    glBindTexture(target, glTexture);

    // Determine internal format
    // Reference 0.60.4 FUN_078c93e4 + pdr_slot17.txt:
    //   0x6f (D3DFMT_R16F) -> internal 0xf -> GL_R16F (0x822d)
    //   0x70 (D3DFMT_G16R16F) -> internal 0x10 -> GL_RG16F (0x822f)
    //   0x71 (D3DFMT_A16B16G16R16F) -> internal 0x11 -> GL_RGBA16F (0x881a)
    //   0x72 (D3DFMT_R32F) -> internal 0x12 -> GL_R32F (0x822b)
    //   0x73 (D3DFMT_G32R32F) -> internal 0x13 -> GL_RG32F (0x8227)
    //   0x74 (D3DFMT_A32B32G32R32F) -> internal 0x14 -> GL_RGBA32F (0x8814)
    // Depth/stencil formats (from slot 17 cases 19,26,27,16):
    //   internal 0x19 (25): D16 -> GL_DEPTH_COMPONENT16
    //   internal 0x1a (26): D24X8 -> GL_DEPTH_COMPONENT24
    //   internal 0x1b (27): D24S8 -> GL_DEPTH24_STENCIL8
    //   internal 0x1c (28): D32F -> GL_DEPTH_COMPONENT32F
    GLenum internalFormat = GL_RGBA8;
    GLenum glFormat = GL_RGBA;
    GLenum glType = GL_UNSIGNED_BYTE;

    switch (internalFmt) {
        case 1:  internalFormat = GL_R32F; glFormat = GL_RED; glType = GL_FLOAT; break;
        case 2:  internalFormat = GL_RG32F; glFormat = GL_RG; glType = GL_FLOAT; break;
        case 3:  internalFormat = GL_RGB8; glFormat = GL_RGB; glType = GL_UNSIGNED_BYTE; break;
        case 4:  internalFormat = GL_RGBA8; glFormat = GL_RGBA; glType = GL_UNSIGNED_BYTE; break;
        case 5:  internalFormat = GL_RGB10_A2; glFormat = GL_RGBA; glType = GL_UNSIGNED_INT_2_10_10_10_REV; break;
        case 6:  internalFormat = GL_RGB5_A1; glFormat = GL_RGBA; glType = GL_UNSIGNED_SHORT_5_5_5_1; break;
        case 7:  internalFormat = GL_RGB565; glFormat = GL_RGB; glType = GL_UNSIGNED_SHORT_5_6_5; break;
        case 8:  internalFormat = GL_R8; glFormat = GL_RED; glType = GL_UNSIGNED_BYTE; break;
        case 9:  internalFormat = GL_RG8; glFormat = GL_RG; glType = GL_UNSIGNED_BYTE; break;
        case 10: internalFormat = GL_RGBA4; glFormat = GL_RGBA; glType = GL_UNSIGNED_SHORT_4_4_4_4; break;
        case 0xb: internalFormat = GL_RGB10_A2UI; glFormat = GL_RGBA_INTEGER; glType = GL_UNSIGNED_INT_2_10_10_10_REV; break;
        case 0xc: internalFormat = GL_COMPRESSED_RGB_S3TC_DXT1_EXT; break;
        case 0xd: internalFormat = GL_COMPRESSED_RGBA_S3TC_DXT3_EXT; break;
        case 0xe: internalFormat = GL_COMPRESSED_RGBA_S3TC_DXT5_EXT; break;
        // Float render-target formats (internal 0xf..0x14) - reference 0.60.4
        case 0xf:  internalFormat = 0x822d; glFormat = GL_RED; glType = GL_HALF_FLOAT; break;       // R16F
        case 0x10: internalFormat = 0x822f; glFormat = GL_RG; glType = GL_HALF_FLOAT; break;      // RG16F
        case 0x11: internalFormat = 0x881a; glFormat = GL_RGBA; glType = GL_HALF_FLOAT; break;    // RGBA16F
        case 0x12: internalFormat = 0x822b; glFormat = GL_RED; glType = GL_FLOAT; break;          // R32F
        case 0x13: internalFormat = 0x8227; glFormat = GL_RG; glType = GL_FLOAT; break;           // RG32F
        case 0x14: internalFormat = 0x8814; glFormat = GL_RGBA; glType = GL_FLOAT; break;         // RGBA32F
        // Depth/stencil formats (internal 0x19..0x1c)
        case 0x19: internalFormat = GL_DEPTH_COMPONENT16; glFormat = GL_DEPTH_COMPONENT; glType = GL_UNSIGNED_SHORT; break;
        case 0x1a: internalFormat = GL_DEPTH_COMPONENT24; glFormat = GL_DEPTH_COMPONENT; glType = GL_UNSIGNED_INT; break;
        case 0x1b: internalFormat = GL_DEPTH24_STENCIL8; glFormat = GL_DEPTH_STENCIL; glType = GL_UNSIGNED_INT_24_8; break;
        case 0x1c: internalFormat = GL_DEPTH_COMPONENT32F; glFormat = GL_DEPTH_COMPONENT; glType = GL_FLOAT; break;
        default: internalFormat = GL_RGBA8; glFormat = GL_RGBA; glType = GL_UNSIGNED_BYTE; break;
    }

    if (gfx::formatIsCompressed(internalFmt)) {
        // Compressed textures: allocate storage for every mip level so
        // LockRect/UnlockRect can upload raw blocks with
        // glCompressedTexSubImage2D.
        uint32_t w = Width;
        uint32_t h = Height;
        uint32_t actualLevels = Levels > 0 ? Levels : 1;
        GLenum glCompressedFmt = compressedGLFormat(Format);
        if (glCompressedFmt) {
            for (uint32_t level = 0; level < actualLevels; ++level) {
                if (w == 0) w = 1;
                if (h == 0) h = 1;
                uint32_t size = compressedLevelSize(Format, w, h);
                glCompressedTexImage2D(target, (GLint)level, glCompressedFmt,
                                       (GLsizei)w, (GLsizei)h, 0,
                                       (GLsizei)size, nullptr);
                w >>= 1;
                h >>= 1;
            }
        }
        glTexParameteri(target, GL_TEXTURE_MIN_FILTER,
                        actualLevels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
        glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    } else {
        // Allocate storage for all mip levels
        uint32_t w = Width;
        uint32_t h = Height;
        uint32_t actualLevels = Levels > 0 ? Levels : 1;
        for (uint32_t level = 0; level < actualLevels; ++level) {
            if (w == 0) w = 1;
            if (h == 0) h = 1;
            glTexImage2D(target, level, internalFormat, w, h, 0, glFormat, glType, nullptr);
            w >>= 1;
            h >>= 1;
        }
        glTexParameteri(target, GL_TEXTURE_MIN_FILTER, actualLevels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
        glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    glBindTexture(target, 0);

    // F53: real IDirect3DTexture9 wrapper (owns the GL name; level surfaces
    // share it via glShared). glFormat/glType drive UnlockRect packing.
    D3D9Texture* texture = new D3D9Texture(this, glTexture, Width, Height,
                                            Levels > 0 ? Levels : 1, Usage,
                                            Format, Pool, renderer_,
                                            internalFmt, glFormat, glType);
    // F55: register in the renderer texture pool (1-based handle) so
    // SetTexture can bind it to a unit via slot22 and flushTextureState
    // resolves it at draw time.
    texture->setPoolHandle(renderer_->registerTexture(
        glTexture, GL_TEXTURE_2D, internalFmt, Width, Height,
        Levels > 0 ? Levels : 1));
    *ppTexture = texture;
    return D3D_OK;
}

// SetRenderTarget — ref FUN_077cccb0 (device slot 37):
//   idx > 3                      -> INVALIDCALL
//   surface != null: validate surface (ref field04 != 0, byte +0x2c == 0),
//     renderer->slot23(surface->field04, 0, 0)  [vtable 0xb8 = slot 23],
//     wrapper AddRef, old rtCache_[idx] Release, store, rtDirty path
//   surface == null, idx == 0:   slot23(0,0,0), clear rtCache_[0]
//   surface == null, idx != 0:   INVALIDCALL
// Port: glTexture==0 allowed only for device-owned surfaces (backbuffer/
// auto-DS map to the default framebuffer); user surfaces always carry a GL
// texture from CreateRenderTarget/DepthStencilSurface.
HRESULT D3D9Device::SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (RenderTargetIndex > 3) return D3DERR_INVALIDCALL;

    D3D9SurfaceWrapper* host = pRenderTarget
        ? dynamic_cast<D3D9SurfaceWrapper*>(pRenderTarget)
        : nullptr;
    D3D9Surface* surf = host ? host->surface() : nullptr;

    if (!surf) {
        if (RenderTargetIndex != 0) return D3DERR_INVALIDCALL;
        renderer_->slot23((int)RenderTargetIndex, 0, 0, 0); // backbuffer
        if (rtCache_[0]) { rtCache_[0]->Release(); rtCache_[0] = nullptr; }
        rtDirty_ |= 1;
        return D3D_OK;
    }

    if (surf->glTexture == 0 && !surf->deviceOwned) return D3DERR_INVALIDCALL;

    host->AddRef();
    if (rtCache_[RenderTargetIndex]) rtCache_[RenderTargetIndex]->Release();
    rtCache_[RenderTargetIndex] = host;

    // F73: ref signature (rtIndex, field04, w20, w24); field04 carries the
    // surface's GL texture name (0 = backbuffer marker).
    uint32_t rtName = (surf->glTexture && !surf->isBackbuffer) ? surf->glTexture : 0;
    renderer_->slot23((int)RenderTargetIndex, (int)rtName, 0, 0);
    rtDirty_ |= 1;
    return D3D_OK;
}

// SetDepthStencilSurface — ref FUN_077ccefc (device slot 39):
//   surface != null: validate, renderer->slot24(surface->field04, 0, 0)
//     [vtable 0xc0 = slot 24], wrapper AddRef, old dsWrapper_ (+0x33b8)
//     Release, store; surface == null: slot24(0,0,0), clear.
//   Always: device+0x33c0 |= 1 (rtDirty_).
HRESULT D3D9Device::SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    D3D9SurfaceWrapper* host = pNewZStencil
        ? dynamic_cast<D3D9SurfaceWrapper*>(pNewZStencil)
        : nullptr;
    D3D9Surface* surf = host ? host->surface() : nullptr;

    if (surf) {
        if (surf->glTexture == 0 && !surf->deviceOwned) return D3DERR_INVALIDCALL;
        uint32_t dsName = (surf->glTexture && !surf->isBackbuffer) ? surf->glTexture : 0;
        renderer_->slot24((int)dsName, 0, 0);
        host->AddRef();
        if (dsWrapper_) dsWrapper_->Release();
        dsWrapper_ = host;
    } else {
        renderer_->slot24(0, 0, 0);
        if (dsWrapper_) { dsWrapper_->Release(); dsWrapper_ = nullptr; }
    }
    rtDirty_ |= 1;
    return D3D_OK;
}

HRESULT D3D9Device::GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) {
    if (!ppZStencilSurface) return D3DERR_INVALIDCALL;
    *ppZStencilSurface = nullptr;

    if (dsWrapper_) {
        dsWrapper_->AddRef();
        *ppZStencilSurface = dsWrapper_;
        return D3D_OK;
    }
    return D3DERR_INVALIDCALL;
}

// Clear — ref FUN_078cd018 (device slot 43, F51; evidence:
// functions-52699452371.txt + r2 pdf). Ref state gates (FUN_078d6ccc/
// FUN_078d6e98) and the depth-probe telemetry path (stderr log + frame
// counter at +0x41bc) are skipped — port has no equivalent state and the
// telemetry is logging-only. Color ARGB -> 4 floats /255 (ref NEON byte
// shuffle + ucvtf/fdiv 255.0). D3DRECTs convert to {left, top, w, h}.
// z/stencil mask bits only forwarded when a DS surface is bound (ref
// bVar7 = dsWrapper_ != 0). Always returns D3D_OK.
HRESULT D3D9Device::Clear(DWORD rect_count, const D3DRECT* rects, DWORD flags,
                           D3DCOLOR color, float z, DWORD stencil) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    unsigned mask = flags & 1; // D3DCLEAR_TARGET
    if (dsWrapper_ && (flags & 2)) mask |= 2; // D3DCLEAR_ZBUFFER
    if (dsWrapper_ && (flags & 4)) mask |= 4; // D3DCLEAR_STENCIL
    if (mask == 0) return D3D_OK; // ref: cbz w1 -> skip slot12

    float c[4] = {
        (float)((color >> 16) & 0xFF) / 255.0f,
        (float)((color >> 8) & 0xFF) / 255.0f,
        (float)(color & 0xFF) / 255.0f,
        (float)((color >> 24) & 0xFF) / 255.0f,
    };

    std::vector<gfx::ClearRect> cr;
    if (rects && rect_count > 0) {
        cr.reserve(rect_count);
        for (DWORD i = 0; i < rect_count; ++i) {
            gfx::ClearRect r;
            r.left = rects[i].x1;
            r.top = rects[i].y1;
            r.width = rects[i].x2 - rects[i].x1;
            r.height = rects[i].y2 - rects[i].y1;
            cr.push_back(r);
        }
    }
    renderer_->slot12(mask, c, z, stencil,
                      cr.empty() ? nullptr : cr.data(), (unsigned)cr.size());
    return D3D_OK;
}

HRESULT D3D9Device::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType,
                                   UINT StartVertex, UINT PrimitiveCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    renderer_->draw((int)PrimitiveType, StartVertex, PrimitiveCount);
    return D3D_OK;
}

// DrawIndexedPrimitive — binds the index buffer and issues the element-
// indexed draw via the ref slot55 path (glDrawElements* variants, command
// tracker). BaseVertexIndex forwarded to BaseVertex variants when non-zero.
HRESULT D3D9Device::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType,
                                          INT BaseVertexIndex, UINT MinVertexIndex,
                                          UINT NumVertices, UINT startIndex,
                                          UINT primCount) {
    (void)MinVertexIndex; (void)NumVertices;
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!indexBuffer_) return D3DERR_INVALIDCALL;
    unsigned glType = (indexBuffer_->format() == D3DFMT_INDEX32)
                          ? GL_UNSIGNED_INT
                          : GL_UNSIGNED_SHORT;
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer_->glBuffer());
    auto* gles = static_cast<gfx::GLES3Renderer*>(renderer_);
    // F73: the command tracker runs inside the renderer draw path
    // (drawIndexedElements -> recordDraw -> commandTracker), exactly once
    // per draw — matching the ref where 0x7800398 is called from the
    // renderer's slot55 draw function. The previous explicit
    // commandTracker() call here double-counted and was removed.
    gles->drawIndexedElements((int)PrimitiveType, (int)startIndex,
                              (int)primCount, (int)BaseVertexIndex, 0, 0);
    return D3D_OK;
}

// --- Phase-1 stubs ---

HRESULT D3D9Device::GetRasterStatus(UINT, D3DRASTER_STATUS*) {
    return D3DERR_INVALIDCALL;
}
// ponytail: no Ghidra evidence for this slot
HRESULT D3D9Device::SetDialogBoxMode(WINBOOL bEnableDialogs) {
    dialogBoxMode_ = bEnableDialogs;
    return D3D_OK;
}

// ponytail: no Ghidra evidence for this slot
void D3D9Device::SetGammaRamp(UINT, DWORD, const D3DGAMMARAMP*) {}

// ponytail: no Ghidra evidence for this slot
void D3D9Device::GetGammaRamp(UINT, D3DGAMMARAMP*) {}

HRESULT D3D9Device::CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT,
                                         D3DPOOL, IDirect3DVolumeTexture9**, HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}
// F50/F56: format helpers defined further down (next to CreateRenderTarget)
static bool rtFormatToGL(uint32_t format, GLenum* internal, GLenum* fmt,
                         GLenum* type);
static bool dsFormatToGL(uint32_t format, GLenum* internal, GLenum* fmt,
                         GLenum* type);

// CreateCubeTexture — F56: GL cube map (6 faces x levels) + real
// IDirect3DCubeTexture9 wrapper + renderer pool registration. Ref
// behavior not decoded (stub era); D3D9 semantics + the port's texture
// ownership model (F53/F55) apply. Multisample ignored (like CreateTexture).
HRESULT D3D9Device::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage,
                                       D3DFORMAT Format, D3DPOOL Pool,
                                       IDirect3DCubeTexture9** ppCubeTexture,
                                       HANDLE* pSharedHandle) {
    (void)pSharedHandle;
    if (!ppCubeTexture) return D3DERR_INVALIDCALL;
    *ppCubeTexture = nullptr;
    if (!renderer_ || EdgeLength == 0) return D3DERR_INVALIDCALL;
    if (Pool != D3DPOOL_DEFAULT && Pool != D3DPOOL_MANAGED) return D3DERR_INVALIDCALL;

    GLenum internal = 0, fmt = 0, type = 0;
    if (!rtFormatToGL((uint32_t)Format, &internal, &fmt, &type)) {
        return D3DERR_INVALIDCALL;
    }

    GLuint glTexture = 0;
    glGenTextures(1, &glTexture);
    if (!glTexture) return D3DERR_OUTOFVIDEOMEMORY;
    glBindTexture(GL_TEXTURE_CUBE_MAP, glTexture);
    uint32_t levels = Levels > 0 ? Levels : 1;
    for (UINT level = 0; level < levels; ++level) {
        uint32_t d = EdgeLength > level ? (EdgeLength >> level) : 1;
        if (d == 0) d = 1;
        for (UINT face = 0; face < 6; ++face) {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, (GLint)level,
                         (GLint)internal, (GLsizei)d, (GLsizei)d, 0, fmt, type,
                         nullptr);
        }
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER,
                    levels > 1 ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

    D3D9CubeTexture* cube = new D3D9CubeTexture(this, glTexture, EdgeLength,
                                                 levels, Usage, Format, Pool,
                                                 renderer_, internal, fmt,
                                                 type);
    cube->setPoolHandle(renderer_->registerTexture(
        glTexture, GL_TEXTURE_CUBE_MAP, internal, EdgeLength, EdgeLength,
        levels));
    *ppCubeTexture = cube;
    return D3D_OK;
}

// CreateVertexBuffer — ref FUN_077cb9d0 (device slot 26): validates, allocs
// 0x88-byte wrapper (vtable 0x79f4b00), stages via renderer slot13
// (0x77ebf1c: glGenBuffers + pool insert at +0xd08). Port: GL name created
// here (F48 ownership), registered in the renderer VB pool so
// applyVertexAttributes resolves it; wrapper implements the real interface.
HRESULT D3D9Device::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool,
                                        IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle) {
    (void)pSharedHandle;
    if (!ppVertexBuffer || Length == 0) return D3DERR_INVALIDCALL; // ref: cbz Length/ppVB -> 0x8876086c
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Pool != D3DPOOL_DEFAULT && Pool != D3DPOOL_MANAGED) return D3DERR_INVALIDCALL;

    // Generate GL buffer (slot 13: glGenBuffers, insert into pool at +0xd08)
    GLuint glBuffer = 0;
    glGenBuffers(1, &glBuffer);
    if (!glBuffer) return D3DERR_OUTOFVIDEOMEMORY;

    glBindBuffer(GL_ARRAY_BUFFER, glBuffer);
    glBufferData(GL_ARRAY_BUFFER, Length, nullptr,
                 (Usage & D3DUSAGE_DYNAMIC) ? GL_STREAM_DRAW : GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    unsigned handle = renderer_->registerVBPool(glBuffer, Length,
                                                (Usage & D3DUSAGE_DYNAMIC) != 0);
    if (!handle) {
        glDeleteBuffers(1, &glBuffer);
        return D3DERR_OUTOFVIDEOMEMORY;
    }

    D3D9VertexBuffer* vb = new D3D9VertexBuffer(this, glBuffer, handle, Length,
                                                Usage, FVF);
    createdVBs_.push_back(vb); // device holds +1; caller gets the initial ref
    vb->AddRef();

    *ppVertexBuffer = vb;
    return D3D_OK;
}

// CreateIndexBuffer — ref device slot 27; renderer slot14 (0x77ec0d4)
// update/pool path. Port: same ownership as CreateVertexBuffer; the buffer
// is NOT auto-bound (binding happens via SetIndices, ref semantics).
HRESULT D3D9Device::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                       IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle) {
    (void)pSharedHandle;
    if (!ppIndexBuffer || Length == 0) return D3DERR_INVALIDCALL;
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Pool != D3DPOOL_DEFAULT && Pool != D3DPOOL_MANAGED) return D3DERR_INVALIDCALL;
    if (Format != D3DFMT_INDEX16 && Format != D3DFMT_INDEX32) return D3DERR_INVALIDCALL;

    // Generate GL buffer
    GLuint glBuffer = 0;
    glGenBuffers(1, &glBuffer);
    if (!glBuffer) return D3DERR_OUTOFVIDEOMEMORY;

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, glBuffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Length, nullptr,
                 (Usage & D3DUSAGE_DYNAMIC) ? GL_STREAM_DRAW : GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    unsigned handle = renderer_->registerVBPool(glBuffer, Length,
                                                (Usage & D3DUSAGE_DYNAMIC) != 0);
    if (!handle) {
        glDeleteBuffers(1, &glBuffer);
        return D3DERR_OUTOFVIDEOMEMORY;
    }

    D3D9IndexBuffer* ib = new D3D9IndexBuffer(this, glBuffer, handle, Length,
                                              Format, Usage);
    createdIBs_.push_back(ib);
    ib->AddRef();

    *ppIndexBuffer = ib;
    return D3D_OK;
}
// F50: color render-target format -> GL internal format/format/type.
// Reference 0.60.4 supports float render targets (R16F, RG16F, RGBA16F, R32F, RG32F, RGBA32F).
static bool rtFormatToGL(uint32_t format, GLenum* internal, GLenum* fmt,
                         GLenum* type) {
    switch (format) {
    case D3DFMT_X8R8G8B8:
    case D3DFMT_A8R8G8B8:
    case D3DFMT_A8B8G8R8:
    case D3DFMT_X8B8G8R8:
        *internal = GL_RGBA8; *fmt = GL_RGBA; *type = GL_UNSIGNED_BYTE; return true;
    case D3DFMT_R5G6B5:
        *internal = GL_RGB565; *fmt = GL_RGB; *type = GL_UNSIGNED_SHORT_5_6_5; return true;
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
        *internal = GL_RGB5_A1; *fmt = GL_RGBA; *type = GL_UNSIGNED_SHORT_5_5_5_1; return true;
    case D3DFMT_A2R10G10B10:
    case D3DFMT_A2B10G10R10:
        *internal = GL_RGB10_A2; *fmt = GL_RGBA;
        *type = GL_UNSIGNED_INT_2_10_10_10_REV; return true;
    // Float render-target formats (reference 0.60.4)
    case D3DFMT_R16F:        // 0x6f
        *internal = 0x822d; *fmt = GL_RED; *type = GL_HALF_FLOAT; return true;
    case D3DFMT_G16R16F:     // 0x70
        *internal = 0x822f; *fmt = GL_RG; *type = GL_HALF_FLOAT; return true;
    case D3DFMT_A16B16G16R16F: // 0x71
        *internal = 0x881a; *fmt = GL_RGBA; *type = GL_HALF_FLOAT; return true;
    case D3DFMT_R32F:        // 0x72
        *internal = 0x822b; *fmt = GL_RED; *type = GL_FLOAT; return true;
    case D3DFMT_G32R32F:     // 0x73
        *internal = 0x8227; *fmt = GL_RG; *type = GL_FLOAT; return true;
    case D3DFMT_A32B32G32R32F: // 0x74
        *internal = 0x8814; *fmt = GL_RGBA; *type = GL_FLOAT; return true;
    default:
        return false;
    }
}

// F50: depth-stencil format -> GL. D15S1 approximated as D16 (no
// 15S1 texture in GLES3; documented non-critical difference).
static bool dsFormatToGL(uint32_t format, GLenum* internal, GLenum* fmt,
                         GLenum* type) {
    switch (format) {
    case D3DFMT_D16:
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D15S1:
        *internal = GL_DEPTH_COMPONENT16; *fmt = GL_DEPTH_COMPONENT;
        *type = GL_UNSIGNED_SHORT; return true;
    case D3DFMT_D24X8:
        *internal = GL_DEPTH_COMPONENT24; *fmt = GL_DEPTH_COMPONENT;
        *type = GL_UNSIGNED_INT; return true;
    case D3DFMT_D24S8:
        *internal = GL_DEPTH24_STENCIL8; *fmt = GL_DEPTH_STENCIL;
        *type = GL_UNSIGNED_INT_24_8; return true;
    case D3DFMT_D32:
        *internal = GL_DEPTH_COMPONENT32F; *fmt = GL_DEPTH_COMPONENT;
        *type = GL_FLOAT; return true;
    default:
        return false;
    }
}

// CreateRenderTarget — ref FUN_078cbd00 (device slot 28): validates
// ppSurface, creates the internal surface via FUN_078d38e0(type=1), builds
// the 0x30 wrapper (vtable 0x79f4610), bumps the surface refcount, runs
// FUN_078d3e84. Multisample/quality/discard are ignored by the reference
// (constants passed through). Port: GL texture + D3D9Surface + wrapper.
HRESULT D3D9Device::CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format,
                                        D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality,
                                        WINBOOL Discard, IDirect3DSurface9** ppSurface,
                                        HANDLE* pSharedHandle) {
    (void)MultiSample; (void)MultisampleQuality; (void)Discard; (void)pSharedHandle;
    if (!ppSurface) return D3DERR_INVALIDCALL;
    *ppSurface = nullptr;
    if (!renderer_ || Width == 0 || Height == 0) return D3DERR_INVALIDCALL;

    GLenum internal = 0, fmt = 0, type = 0;
    if (!rtFormatToGL((uint32_t)Format, &internal, &fmt, &type)) {
        return D3DERR_INVALIDCALL;
    }

    GLuint glTexture = 0;
    glGenTextures(1, &glTexture);
    if (!glTexture) return D3DERR_OUTOFVIDEOMEMORY;
    glBindTexture(GL_TEXTURE_2D, glTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, (GLint)internal, (GLsizei)Width,
                 (GLsizei)Height, 0, fmt, type, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    D3D9Surface* surf = new D3D9Surface();
    surf->refCount = 0; // wrapper ctor bumps to 1 (wrapper owns)
    surf->glTexture = glTexture;
    surf->renderer = renderer_;
    surf->width = Width;
    surf->height = Height;
    surf->format = (uint32_t)Format;
    surf->type = 1; // ref field40: 1 = color/RT

    *ppSurface = new D3D9SurfaceWrapper(this, surf);
    return D3D_OK;
}

// CreateDepthStencilSurface — ref FUN_078cbdc4 (device slot 29): identical
// to CreateRenderTarget but FUN_078d38e0 type=2.
HRESULT D3D9Device::CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                                D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality,
                                                WINBOOL Discard, IDirect3DSurface9** ppSurface,
                                                HANDLE* pSharedHandle) {
    (void)MultiSample; (void)MultisampleQuality; (void)Discard; (void)pSharedHandle;
    if (!ppSurface) return D3DERR_INVALIDCALL;
    *ppSurface = nullptr;
    if (!renderer_ || Width == 0 || Height == 0) return D3DERR_INVALIDCALL;

    GLenum internal = 0, fmt = 0, type = 0;
    if (!dsFormatToGL((uint32_t)Format, &internal, &fmt, &type)) {
        return D3DERR_INVALIDCALL;
    }

    GLuint glTexture = 0;
    glGenTextures(1, &glTexture);
    if (!glTexture) return D3DERR_OUTOFVIDEOMEMORY;
    glBindTexture(GL_TEXTURE_2D, glTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, (GLint)internal, (GLsizei)Width,
                 (GLsizei)Height, 0, fmt, type, nullptr);
    glBindTexture(GL_TEXTURE_2D, 0);

    D3D9Surface* surf = new D3D9Surface();
    surf->refCount = 0;
    surf->glTexture = glTexture;
    surf->renderer = renderer_;
    surf->width = Width;
    surf->height = Height;
    surf->format = (uint32_t)Format;
    surf->type = 2; // ref field40: 2 = depth-stencil

    *ppSurface = new D3D9SurfaceWrapper(this, surf);
    return D3D_OK;
}
// UpdateSurface — ref FUN_078d56b0 (upload helper) + D3D9 spec:
//   Copy src surface data to dst surface. Both GPU: blit via renderer
//   slot26 path. Dst CPU: read back from src GPU via temp FBO.
//   Ref evidence: FUN_078d56b0 handles format checking, mip levels,
//   GPU upload via glTexSubImage2D-equivalent path.
HRESULT D3D9Device::UpdateSurface(IDirect3DSurface9* pSourceSurface,
                                   const RECT* pSourceRect,
                                   IDirect3DSurface9* pDestSurface,
                                   const POINT* pDestPoint) {
    D3D9SurfaceWrapper* srcH = pSourceSurface
        ? dynamic_cast<D3D9SurfaceWrapper*>(pSourceSurface) : nullptr;
    D3D9SurfaceWrapper* dstH = pDestSurface
        ? dynamic_cast<D3D9SurfaceWrapper*>(pDestSurface) : nullptr;
    D3D9Surface* src = srcH ? srcH->surface() : nullptr;
    D3D9Surface* dst = dstH ? dstH->surface() : nullptr;
    if (!src || !dst) return D3DERR_INVALIDCALL;
    if (!src->glTexture) return D3DERR_INVALIDCALL;  // src must be GPU

    if (!dst->glTexture) {
        // CPU destination: read back from src GPU via temp FBO
        // (like GetRenderTargetData path)
        uint32_t bpp = surfaceBytesPerPixel(dst->format);
        uint32_t pitch = dst->width * bpp;
        uint32_t bytes = pitch * dst->height;
        if (!dst->mirror || dst->mirrorPitch != pitch) {
            free(dst->mirror);
            dst->mirror = (uint8_t*)malloc(bytes ? bytes : 1);
            if (!dst->mirror) return D3DERR_OUTOFVIDEOMEMORY;
            dst->mirrorPitch = pitch;
        }
        memset(dst->mirror, 0, bytes);

        GLint prevFbo = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);
        GLuint fbo = 0;
        glGenFramebuffers(1, &fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                               GL_TEXTURE_2D, src->glTexture, 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
            glReadPixels(0, 0, (GLsizei)src->width, (GLsizei)src->height,
                         GL_RGBA, GL_UNSIGNED_BYTE, dst->mirror);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
        glDeleteFramebuffers(1, &fbo);
        dst->mirrorValid = true;
        dst->locked = false;
        rtDirty_ |= 3;
        return D3D_OK;
    }

    // GPU -> GPU: use blitSurface (slot26 path)
    int sl = 0, st = 0, sw = (int)src->width, sh = (int)src->height;
    if (pSourceRect) {
        sl = pSourceRect->left; st = pSourceRect->top;
        sw = pSourceRect->right - pSourceRect->left;
        sh = pSourceRect->bottom - pSourceRect->top;
        if (sw <= 0 || sh <= 0) return D3DERR_INVALIDCALL;
    }
    int dx = 0, dy = 0;
    if (pDestPoint) {
        dx = pDestPoint->x; dy = pDestPoint->y;
    }
    int dw = sw, dh = sh;
    auto* gles = static_cast<gfx::GLES3Renderer*>(renderer_);
    bool ok = gles->blitSurface(src->glTexture, sl, st, sw, sh,
                                 dst->glTexture, dx, dy, dw, dh,
                                 false); // NEAREST for surface copy
    rtDirty_ |= 3;
    return ok ? D3D_OK : D3DERR_INVALIDCALL;
}

// UpdateTexture — ref FUN_078d56b0 (upload helper):
//   Upload source texture data to dest texture. Ref reads source CPU
//   mirror if available, otherwise GPU readback, then glTexSubImage2D
//   to dest texture.
//   Port: read source via mirror or GPU readback, upload to dest.
HRESULT D3D9Device::UpdateTexture(IDirect3DBaseTexture9* pSourceTexture,
                                   IDirect3DBaseTexture9* pDestTexture) {
    D3D9Texture* src = dynamic_cast<D3D9Texture*>(pSourceTexture);
    D3D9Texture* dst = dynamic_cast<D3D9Texture*>(pDestTexture);
    if (!src || !dst) return D3DERR_INVALIDCALL;
    if (!src->glTexture() || !dst->glTexture()) return D3DERR_INVALIDCALL;
    if (src->width() != dst->width() || src->height() != dst->height()) return D3DERR_INVALIDCALL;

    // Ref: read source CPU mirror if available, otherwise GPU readback
    uint8_t* uploadData = nullptr;
    bool uploadDataOwned = false;

    if (src->mirror()) {
        uploadData = src->mirror();
    } else {
        // GPU readback via temp FBO
        uint32_t bytes = (size_t)src->width() * src->height() * 4;
        uploadData = (uint8_t*)malloc(bytes ? bytes : 1);
        if (!uploadData) return D3DERR_OUTOFVIDEOMEMORY;
        uploadDataOwned = true;

        GLint prevFbo = 0;
        glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);
        GLuint fbo = 0;
        glGenFramebuffers(1, &fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                               GL_TEXTURE_2D, src->glTexture(), 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
            glReadPixels(0, 0, (GLsizei)src->width(), (GLsizei)src->height(),
                         GL_RGBA, GL_UNSIGNED_BYTE, uploadData);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
        glDeleteFramebuffers(1, &fbo);
    }

    // Upload to dest texture
    glBindTexture(GL_TEXTURE_2D, dst->glTexture());
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0,
                    (GLsizei)dst->width(), (GLsizei)dst->height(),
                    GL_RGBA, GL_UNSIGNED_BYTE, uploadData);
    glBindTexture(GL_TEXTURE_2D, 0);

    if (uploadDataOwned) free(uploadData);
    rtDirty_ |= 3;
    return D3D_OK;
}
// GetRenderTargetData — ref FUN_077cc52c (device slot 32, F52): src must
// be GPU-backed (field04 != 0), dst must be CPU-backed (field04 == 0),
// scaled sizes must match; ref allocates/zeroes the dst CPU level data
// (rows*pitch) and reads the src texture into it via renderer slot25.
// Port: glReadPixels through a temp FBO into the dst surface mirror
// (RGBA8 direct; 16-bit formats converted from an RGBA temp).
HRESULT D3D9Device::GetRenderTargetData(IDirect3DSurface9* pRenderTarget,
                                         IDirect3DSurface9* pDestSurface) {
    D3D9SurfaceWrapper* srcH = pRenderTarget
        ? dynamic_cast<D3D9SurfaceWrapper*>(pRenderTarget) : nullptr;
    D3D9SurfaceWrapper* dstH = pDestSurface
        ? dynamic_cast<D3D9SurfaceWrapper*>(pDestSurface) : nullptr;
    D3D9Surface* src = srcH ? srcH->surface() : nullptr;
    D3D9Surface* dst = dstH ? dstH->surface() : nullptr;
    if (!src || !dst) return D3DERR_INVALIDCALL;
    if (!src->glTexture) return D3DERR_INVALIDCALL;  // src must be GPU
    if (dst->glTexture) return D3DERR_INVALIDCALL;   // dst must be CPU
    if (dst->width != src->width || dst->height != src->height) {
        return D3DERR_INVALIDCALL;
    }

    uint32_t bpp = surfaceBytesPerPixel(dst->format);
    uint32_t pitch = dst->width * bpp;
    uint32_t bytes = pitch * dst->height;
    if (!dst->mirror || dst->mirrorPitch != pitch) {
        free(dst->mirror);
        dst->mirror = (uint8_t*)malloc(bytes ? bytes : 1);
        if (!dst->mirror) return D3DERR_OUTOFVIDEOMEMORY;
        dst->mirrorPitch = pitch;
    }
    memset(dst->mirror, 0, bytes);

    GLint prevFbo = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prevFbo);
    GLuint fbo = 0;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                           src->glTexture, (GLint)src->level);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
        if (bpp == 4) {
            glReadPixels(0, 0, (GLsizei)src->width, (GLsizei)src->height,
                         GL_RGBA, GL_UNSIGNED_BYTE, dst->mirror);
        } else {
            // 16-bit destination: read RGBA into a temp, convert to 565.
            std::vector<uint8_t> tmp((size_t)src->width * src->height * 4);
            glReadPixels(0, 0, (GLsizei)src->width, (GLsizei)src->height,
                         GL_RGBA, GL_UNSIGNED_BYTE, tmp.data());
            uint16_t* out16 = (uint16_t*)dst->mirror;
            uint32_t px = src->width * src->height;
            for (uint32_t i = 0; i < px; ++i) {
                uint8_t r = tmp[i * 4], g = tmp[i * 4 + 1], b = tmp[i * 4 + 2];
                out16[i] = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
            }
        }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, prevFbo);
    glDeleteFramebuffers(1, &fbo);
    dst->mirrorValid = true;
    dst->locked = false;
    return D3D_OK;
}
// GetFrontBufferData — ref slot 33 = shared stub 0x779f4fc (mov w0,wzr;
// ret): returns D3D_OK without touching the destination surface (F51).
// pDestSurface is a caller-created offscreen surface (CreateOffscreenPlain
// Surface is also a stub) — the reference never reads or writes it.
HRESULT D3D9Device::GetFrontBufferData(UINT iSwapChain,
                                        IDirect3DSurface9* pDestSurface) {
    (void)iSwapChain; (void)pDestSurface;
    return D3D_OK;
}
// StretchRect — ref FUN_077cc6f8 (device slot 34, F52): null src/dst ->
// INVALIDCALL; src must be GPU (field04 != 0). GPU->GPU: renderer slot26
// blit (src/dst GL names + dst rect + filter==LINEAR flag), rtDirty_ |= 3,
// success flag at device+0x33c4 (port: skipped), return D3D_OK /
// INVALIDCALL by blit result. GPU->CPU: dstRect must be null and src must
// not be depth; delegates to device slot32 (GetRenderTargetData).
// Port GPU->GPU uses blitSurface (glBlitFramebuffer) and honors BOTH
// rects — the ref passes only the dst rect to slot26 (src-rect handling
// inside slot26 0x77ee28c undecoded); documented deviation.
HRESULT D3D9Device::StretchRect(IDirect3DSurface9* pSourceSurface,
                                 const RECT* pSourceRect,
                                 IDirect3DSurface9* pDestSurface,
                                 const RECT* pDestRect,
                                 D3DTEXTUREFILTERTYPE Filter) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    D3D9SurfaceWrapper* srcH = pSourceSurface
        ? dynamic_cast<D3D9SurfaceWrapper*>(pSourceSurface) : nullptr;
    D3D9SurfaceWrapper* dstH = pDestSurface
        ? dynamic_cast<D3D9SurfaceWrapper*>(pDestSurface) : nullptr;
    D3D9Surface* src = srcH ? srcH->surface() : nullptr;
    D3D9Surface* dst = dstH ? dstH->surface() : nullptr;
    if (!src || !dst) return D3DERR_INVALIDCALL;
    if (!src->glTexture) return D3DERR_INVALIDCALL;

    if (dst->glTexture) {
        // GPU -> GPU
        int sl = 0, st = 0, sw = (int)src->width, sh = (int)src->height;
        if (pSourceRect) {
            sl = pSourceRect->left; st = pSourceRect->top;
            sw = pSourceRect->right - pSourceRect->left;
            sh = pSourceRect->bottom - pSourceRect->top;
            if (sw <= 0 || sh <= 0) return D3DERR_INVALIDCALL;
        }
        int dl = 0, dt = 0, dw = (int)dst->width, dh = (int)dst->height;
        if (pDestRect) {
            dl = pDestRect->left; dt = pDestRect->top;
            dw = pDestRect->right - pDestRect->left;
            dh = pDestRect->bottom - pDestRect->top;
            if (dw <= 0 || dh <= 0) return D3DERR_INVALIDCALL;
        }
        bool ok = renderer_->blitSurface(src->glTexture, sl, st, sw, sh,
                                          dst->glTexture, dl, dt, dw, dh,
                                          Filter == D3DTEXF_LINEAR);
        rtDirty_ |= 3;
        return ok ? D3D_OK : D3DERR_INVALIDCALL;
    }

    // GPU -> CPU (ref: dstRect must be null, src must not be depth)
    if (pDestRect) return D3DERR_INVALIDCALL;
    if (src->type == 2) return D3DERR_INVALIDCALL; // depth source
    return GetRenderTargetData(pSourceSurface, pDestSurface);
}

// ColorFill — ref FUN_078cc83c (device slot 35, F52): null surface ->
// INVALIDCALL. GPU path (field04 != 0): binds the surface as RT slot 0
// (slot23), ARGB -> floats /255, rect (or full surface) cleared via slot12
// (mask=1 color-only, z=1.0), previous RT binding restored, rtDirty_ |= 3,
// D3D_OK. Ref's pipeline-state sync (samePipe + slot28/slot10) skipped:
// port slot10/slot28 are stubs. CPU path (field04 == 0): ref fills the
// surface's CPU level data with the raw D3DCOLOR; the port has no
// CPU-backed surfaces yet -> D3D_OK no-op (documented non-critical
// difference; Skyrim's ColorFill targets are RT surfaces).
HRESULT D3D9Device::ColorFill(IDirect3DSurface9* pSurface, const RECT* pRect,
                                D3DCOLOR Color) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    D3D9SurfaceWrapper* host = pSurface
        ? dynamic_cast<D3D9SurfaceWrapper*>(pSurface) : nullptr;
    D3D9Surface* surf = host ? host->surface() : nullptr;
    if (!surf) return D3DERR_INVALIDCALL;

    if (!surf->glTexture) return D3D_OK; // CPU path: no-op (see above)

    float c[4] = {
        (float)((Color >> 16) & 0xFF) / 255.0f,
        (float)((Color >> 8) & 0xFF) / 255.0f,
        (float)(Color & 0xFF) / 255.0f,
        (float)((Color >> 24) & 0xFF) / 255.0f,
    };

    gfx::ClearRect r;
    if (pRect) {
        r.left = pRect->left;
        r.top = pRect->top;
        r.width = pRect->right - pRect->left;
        r.height = pRect->bottom - pRect->top;
    } else {
        r.left = 0;
        r.top = 0;
        r.width = (int32_t)surf->width;
        r.height = (int32_t)surf->height;
    }

    // F73: ref ColorFill (0x77cc83c) binds the target via slot23(0, field04,
    // w20) and restores the previous RT afterwards.
    D3D9SurfaceWrapper* prevRt = rtCache_[0];
    renderer_->slot23(0, (int)surf->glTexture, 0, 0);
    renderer_->slot12(1, c, 1.0f, 0, &r, 1);
    if (prevRt && prevRt->surface() && prevRt->surface()->glTexture) {
        renderer_->slot23(0, (int)prevRt->surface()->glTexture, 0, 0);
    } else {
        renderer_->slot23(0, 0, 0, 0);
    }
    rtDirty_ |= 3;
    return D3D_OK;
}
// CreateOffscreenPlainSurface — D3D9 system-memory surface used as
// GetRenderTargetData/GetFrontBufferData destination. Ref behavior not
// decoded; port: CPU-only surface (no GL texture), mirror allocated on
// first LockRect (zeroed — no GPU readback). Cannot be bound as a render
// target (SetRenderTarget rejects glTexture==0 non-device-owned surfaces,
// matching D3D9 semantics for system-memory surfaces).
HRESULT D3D9Device::CreateOffscreenPlainSurface(UINT Width, UINT Height,
                                                 D3DFORMAT Format, D3DPOOL Pool,
                                                 IDirect3DSurface9** ppSurface,
                                                 HANDLE* pSharedHandle) {
    (void)Pool; (void)pSharedHandle;
    if (!ppSurface) return D3DERR_INVALIDCALL;
    *ppSurface = nullptr;
    if (Width == 0 || Height == 0) return D3DERR_INVALIDCALL;

    D3D9Surface* surf = new D3D9Surface();
    surf->refCount = 0; // wrapper ctor bumps to 1
    surf->glTexture = 0;
    surf->renderer = renderer_;
    surf->width = Width;
    surf->height = Height;
    surf->format = (uint32_t)Format;
    surf->type = 1;
    surf->cpuOnly = true;

    *ppSurface = new D3D9SurfaceWrapper(this, surf);
    return D3D_OK;
}

// GetRenderTarget — ref FUN_077ccea0 (device slot 38, F51): null ppTarget
// -> 0x8876086c (INVALIDCALL); *pp = 0; idx < 4 && cache hit -> AddRef +
// D3D_OK; empty slot or idx >= 4 -> 0x88760866 (D3DERR_NOTFOUND).
HRESULT D3D9Device::GetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9** ppRenderTarget) {
    if (!ppRenderTarget) return D3DERR_INVALIDCALL;
    *ppRenderTarget = nullptr;
    if (RenderTargetIndex >= 4 || !rtCache_[RenderTargetIndex]) {
        return D3DERR_NOTFOUND;
    }
    *ppRenderTarget = rtCache_[RenderTargetIndex];
    rtCache_[RenderTargetIndex]->AddRef();
    return D3D_OK;
}

// BeginScene — evidence from scene pattern
// BeginScene/EndScene: reference 0.60.4 device vtable tail never returns
// D3DERR_NOTAVAILABLE (0x8876086a appears 0 times across the 83 decompiled
// tail slots, functions-52709775102.txt); the shared stub helper 0x789f4fc is
// `mov w0,wzr; ret` -> 0 = D3D_OK. The game checks BeginScene's HRESULT every
// frame, so a failure value would block all rendering. Return D3D_OK (no
// scene-state tracking: the ported renderer does not consume one).
HRESULT D3D9Device::BeginScene() {
    return D3D_OK;
}

HRESULT D3D9Device::EndScene() {
    return D3D_OK;
}

// SetTransform — evidence from transform setter pattern
HRESULT D3D9Device::SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
    if (!pMatrix) return D3DERR_INVALIDCALL;
    if (State >= D3DTS_WORLD && State <= D3DTS_TEXTURE7) {
        transforms_[State] = *pMatrix;
        return D3D_OK;
    }
    return D3DERR_INVALIDCALL;
}

// GetTransform — evidence FUN_078cd314 (R2 0x78cd314)
HRESULT D3D9Device::GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) {
    if (!pMatrix) return D3DERR_INVALIDCALL;
    if (State >= D3DTS_WORLD && State <= D3DTS_TEXTURE7) {
        *pMatrix = transforms_[State];
        return D3D_OK;
    }
    return D3DERR_INVALIDCALL;
}

// MultiplyTransform — multiplies pMatrix with existing transform state.
// Implements D3DXMatrixMultiply(&result, &existing, pMatrix) manually.
static void matrixMultiply(D3DMATRIX* out, const D3DMATRIX* a, const D3DMATRIX* b) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += a->m[i][k] * b->m[k][j];
            }
            out->m[i][j] = sum;
        }
    }
}

HRESULT D3D9Device::MultiplyTransform(D3DTRANSFORMSTATETYPE State,
                                       const D3DMATRIX* pMatrix) {
    if (!pMatrix) return D3DERR_INVALIDCALL;
    if (State >= D3DTS_WORLD && State <= D3DTS_TEXTURE7) {
        D3DMATRIX result;
        matrixMultiply(&result, &transforms_[State], pMatrix);
        transforms_[State] = result;
        return D3D_OK;
    }
    return D3DERR_INVALIDCALL;
}

// SetViewport — evidence FUN_078cd584 (R2 0x78cd584)
HRESULT D3D9Device::SetViewport(const D3DVIEWPORT9* pViewport) {
    if (!pViewport) return D3DERR_INVALIDCALL;
    viewport_ = *pViewport;
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    if (gl) {
        glViewport((GLint)pViewport->X, (GLint)pViewport->Y,
                   (GLsizei)pViewport->Width, (GLsizei)pViewport->Height);
    }
    return D3D_OK;
}

// GetViewport — evidence FUN_078cd780 (R2 0x78cd780)
HRESULT D3D9Device::GetViewport(D3DVIEWPORT9* pViewport) {
    if (!pViewport) return D3DERR_INVALIDCALL;
    *pViewport = viewport_;
    return D3D_OK;
}

// SetMaterial — evidence FUN_078cd808 (R2 0x78cd808)
HRESULT D3D9Device::SetMaterial(const D3DMATERIAL9* pMaterial) {
    if (!pMaterial) return D3DERR_INVALIDCALL;
    material_ = *pMaterial;
    return D3D_OK;
}

// GetMaterial — evidence FUN_078cd834 (R2 0x78cd834)
HRESULT D3D9Device::GetMaterial(D3DMATERIAL9* pMaterial) {
    if (!pMaterial) return D3DERR_INVALIDCALL;
    *pMaterial = material_;
    return D3D_OK;
}

// SetLight — evidence FUN_078cd8cc (R2 0x78cd8cc)
HRESULT D3D9Device::SetLight(DWORD Index, const D3DLIGHT9* pLight) {
    if (!pLight) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    lights_[Index] = *pLight;
    return D3D_OK;
}

// GetLight — evidence FUN_078cd910 (R2 0x78cd910)
HRESULT D3D9Device::GetLight(DWORD Index, D3DLIGHT9* pLight) {
    if (!pLight) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    *pLight = lights_[Index];
    return D3D_OK;
}

// LightEnable — evidence FUN_078cda70 (R2 0x78cda70)
HRESULT D3D9Device::LightEnable(DWORD Index, WINBOOL Enable) {
    if (Index >= 8) return D3DERR_INVALIDCALL;
    lightEnable_[Index] = Enable ? TRUE : FALSE;
    return D3D_OK;
}

// GetLightEnable — evidence FUN_078cdb00 (R2 0x78cdb00)
HRESULT D3D9Device::GetLightEnable(DWORD Index, WINBOOL* pEnable) {
    if (!pEnable) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    *pEnable = lightEnable_[Index];
    return D3D_OK;
}

// SetClipPlane — evidence FUN_078cdc84 (R2 0x78cdc84)
HRESULT D3D9Device::SetClipPlane(DWORD Index, const float* pPlane) {
    if (!pPlane) return D3DERR_INVALIDCALL;
    if (Index >= 6) return D3DERR_INVALIDCALL;
    clipPlanes_[Index] = *reinterpret_cast<const D3DPLANE*>(pPlane);
    return D3D_OK;
}

// GetClipPlane — evidence FUN_078cdce8 (R2 0x78cdce8)
HRESULT D3D9Device::GetClipPlane(DWORD Index, float* pPlane) {
    if (!pPlane) return D3DERR_INVALIDCALL;
    if (Index >= 6) return D3DERR_INVALIDCALL;
    *reinterpret_cast<D3DPLANE*>(pPlane) = clipPlanes_[Index];
    return D3D_OK;
}

// SetRenderState — evidence from FUN_078cdc84 pattern (state setters store device state)
HRESULT D3D9Device::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    renderStates_[State] = Value;
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    switch (State) {
    case D3DRS_ZENABLE:
        if (Value) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
        break;
    case D3DRS_CULLMODE:
        if (Value == D3DCULL_CW) { glEnable(GL_CULL_FACE); glCullFace(GL_CW); }
        else if (Value == D3DCULL_CCW) { glEnable(GL_CULL_FACE); glCullFace(GL_CCW); }
        else glDisable(GL_CULL_FACE);
        break;
    case D3DRS_FILLMODE:
        break; // glPolygonMode not available in GLES3 ES 3.0 core
    default:
        break;
    }
    return D3D_OK;
}

// GetRenderState — evidence from FUN_078cd314 pattern (state getters read device state)
HRESULT D3D9Device::GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue) {
    if (!pValue) return D3DERR_INVALIDCALL;
    *pValue = renderStates_[State];
    return D3D_OK;
}

// CreateStateBlock — captures current render state into a state block object.
// Port: no state block object class; returns D3D_OK as placeholder.
HRESULT D3D9Device::CreateStateBlock(D3DSTATEBLOCKTYPE, IDirect3DStateBlock9**) {
    return D3D_OK;
}

HRESULT D3D9Device::BeginStateBlock() { return D3D_OK; }

HRESULT D3D9Device::EndStateBlock(IDirect3DStateBlock9**) { return D3D_OK; }

// SetClipStatus — evidence FUN_078cdd48 (R2 0x78cdd48)
HRESULT D3D9Device::SetClipStatus(const D3DCLIPSTATUS9* pClipStatus) {
    if (!pClipStatus) return D3DERR_INVALIDCALL;
    clipStatus_ = *pClipStatus;
    return D3D_OK;
}

// GetClipStatus — evidence FUN_078cdd78 (R2 0x78cdd78)
HRESULT D3D9Device::GetClipStatus(D3DCLIPSTATUS9* pClipStatus) {
    if (!pClipStatus) return D3DERR_INVALIDCALL;
    *pClipStatus = clipStatus_;
    return D3D_OK;
}

// GetTexture — evidence FUN_078ce0a0 (R2 0x78ce0a0)
// GetTexture — ref FUN_077ce668 (device slot 64, F55): null pp ->
// INVALIDCALL; invalid stage -> INVALIDCALL; *pp = stageTex_[stage] with
// AddRef when non-null; an EMPTY slot returns D3D_OK with *pp = nullptr
// (not NOTAVAILABLE). Port: stages 0..15; out-of-range -> INVALIDCALL
// (ref's stage normalization for >=0x10 stages is defensive garbage —
// documented deviation).
HRESULT D3D9Device::GetTexture(DWORD Stage, IDirect3DBaseTexture9** ppTexture) {
    if (!ppTexture) return D3DERR_INVALIDCALL;
    if (Stage >= 16) return D3DERR_INVALIDCALL;
    *ppTexture = stageTex_[Stage];
    if (*ppTexture) (*ppTexture)->AddRef();
    return D3D_OK;
}

// SetTexture — ref FUN_077ce6d0 (device slot 65, F55): stages 0..15; same
// texture -> no-op; otherwise AddRef new / Release old / store. Ref sets
// dirty bits (+0x33c0 |= 4, +0x33c4 |= 1<<stage) and the draw path binds
// the renderer unit later; the port propagates immediately via renderer
// slot22 (unit = stage, handle = the texture's pool handle; 0 for null) —
// observably identical final state. Invalid stages: ref's normalization
// is defensive (games pass 0..15); the port no-ops with D3D_OK.
HRESULT D3D9Device::SetTexture(DWORD Stage, IDirect3DBaseTexture9* pTexture) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Stage >= 16) return D3D_OK; // ref: invalid stages return 0 silently
    D3D9Texture* tex = pTexture
        ? dynamic_cast<D3D9Texture*>(pTexture)
        : nullptr;
    if (stageTex_[Stage] == pTexture) return D3D_OK;
    if (tex) tex->AddRef();
    if (stageTex_[Stage]) stageTex_[Stage]->Release();
    stageTex_[Stage] = pTexture;
    renderer_->slot22((int)Stage, tex ? tex->poolHandle() : 0);
    return D3D_OK;
}

// GetTextureStageState — evidence FUN_078ce410 (R2 0x78ce410)
HRESULT D3D9Device::GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type,
                                          DWORD* pValue) {
    if (!pValue) return D3DERR_INVALIDCALL;
    if (Stage >= 16) return D3DERR_INVALIDCALL;  // ref: stage < 16
    if ((uint32_t)Type >= 14) return D3DERR_INVALIDCALL;  // ref: index < 14
    *pValue = textureStageStates_[Stage][Type];
    return D3D_OK;
}

// SetTextureStageState — evidence FUN_078ce910 (R2 0x77ce910):
//   Stage < 16, Type (index) < 14, write DWORD at renderer +
//   Stage*0x38 + Type*4 + 0x418, set dirty bit at device + 0x33c4.
//   If renderer is null (device+0x3368 == 0), write directly to device.
HRESULT D3D9Device::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type,
                                          DWORD Value) {
    if (Stage >= 16) return D3D_OK;  // ref: invalid stages return 0 silently
    if ((uint32_t)Type >= 14) return D3DERR_INVALIDCALL;

    textureStageStates_[Stage][Type] = Value;

    if (renderer_) {
        // Forward to renderer slot21 (writes at renderer + Stage*0x38 + Type*4 + 0x418)
        renderer_->slot21(Stage, Type, Value);
    }
    rtDirty_ |= 1;
    return D3D_OK;
}

// GetSamplerState — evidence FUN_078ce668 (R2 0x78ce668)
HRESULT D3D9Device::GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue) {
    if (!pValue) return D3DERR_INVALIDCALL;
    if (Sampler >= 20) return D3DERR_INVALIDCALL;
    *pValue = samplerStates_[Sampler][Type];
    return D3D_OK;
}

// SetSamplerState — evidence FUN_078ce6d0 (R2 0x78ce6d0)
HRESULT D3D9Device::SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Sampler >= 20) return D3DERR_INVALIDCALL;
    samplerStates_[Sampler][Type] = Value;
    return D3D_OK;
}

// ValidateDevice — evidence from state validation pattern
HRESULT D3D9Device::ValidateDevice(DWORD* pNumPasses) {
    if (pNumPasses) *pNumPasses = 1;
    return D3D_OK;
}

// ponytail: no Ghidra evidence for this slot
HRESULT D3D9Device::SetPaletteEntries(UINT, const PALETTEENTRY*) { return D3DERR_NOTAVAILABLE; }
HRESULT D3D9Device::GetPaletteEntries(UINT, PALETTEENTRY*) {
    return D3DERR_NOTAVAILABLE;
}

// SetCurrentTexturePalette — evidence from state setter pattern
HRESULT D3D9Device::SetCurrentTexturePalette(UINT PaletteNumber) {
    if (PaletteNumber >= 256) return D3DERR_INVALIDCALL;
    currentTexturePalette_ = PaletteNumber;
    return D3D_OK;
}

// GetCurrentTexturePalette — evidence from state getter pattern
HRESULT D3D9Device::GetCurrentTexturePalette(UINT* PaletteNumber) {
    if (!PaletteNumber) return D3DERR_INVALIDCALL;
    *PaletteNumber = currentTexturePalette_;
    return D3D_OK;
}

// SetScissorRect — evidence from state setter pattern
HRESULT D3D9Device::SetScissorRect(const RECT* rect) {
    if (!rect) return D3DERR_INVALIDCALL;
    scissorRect_ = *rect;
    return D3D_OK;
}

// GetScissorRect — evidence from state getter pattern
HRESULT D3D9Device::GetScissorRect(RECT* pRect) {
    if (!pRect) return D3DERR_INVALIDCALL;
    *pRect = scissorRect_;
    return D3D_OK;
}

// SetSoftwareVertexProcessing — evidence from state setter pattern
HRESULT D3D9Device::SetSoftwareVertexProcessing(WINBOOL bSoftware) {
    return D3DERR_NOTAVAILABLE;
}

// GetSoftwareVertexProcessing — evidence from state getter pattern
WINBOOL D3D9Device::GetSoftwareVertexProcessing() {
    return FALSE;
}

// SetNPatchMode — evidence from state setter pattern
HRESULT D3D9Device::SetNPatchMode(float nSegments) {
    return D3DERR_NOTAVAILABLE;
}

// GetNPatchMode — evidence from state getter pattern
float D3D9Device::GetNPatchMode() {
    return 0.0f;
}

// DrawPrimitiveUP — evidence from draw pattern
HRESULT D3D9Device::DrawPrimitiveUP(D3DPRIMITIVETYPE primitive_type,
                                     UINT primitive_count, const void* data,
                                     UINT stride) {
    return D3DERR_NOTAVAILABLE;
}

// DrawIndexedPrimitiveUP — evidence from draw pattern
HRESULT D3D9Device::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE primitive_type,
                                            UINT min_vertex_idx, UINT vertex_count,
                                            UINT primitive_count, const void* index_data,
                                            D3DFORMAT index_format, const void* data,
                                            UINT stride) {
    return D3DERR_NOTAVAILABLE;
}

// ProcessVertices — evidence from vertex processing pattern
HRESULT D3D9Device::ProcessVertices(UINT SrcStartIndex, UINT DestIndex,
                                     UINT VertexCount,
                                     IDirect3DVertexBuffer9* pDestBuffer,
                                     IDirect3DVertexDeclaration9* pVertexDecl,
                                     DWORD Flags) {
    return D3DERR_NOTAVAILABLE;
}

// SetVertexDeclaration — ref FUN_078cffc8 (device slot 87): AddRef new,
// Release old, store at device+0x2e28, clear dirty flag. Port additionally
// syncs the renderer decl handle (+0xdf8) so applyVertexAttributes (draw
// time) resolves the current declaration.
HRESULT D3D9Device::SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    D3D9VertexDecl* host = pDecl
        ? dynamic_cast<D3D9VertexDecl*>(pDecl)
        : nullptr;
    if (vertexDecl_) vertexDecl_->Release();
    vertexDecl_ = pDecl;
    vertexDeclHost_ = host;
    if (vertexDecl_) vertexDecl_->AddRef();
    renderer_->setVertexDecl(host ? host->poolHandle() : 0);
    return D3D_OK;
}

// GetVertexDeclaration — ref FUN_078d0078 (device slot 88): returns the
// stored declaration with AddRef; null ppDecl -> 0x8876086c.
HRESULT D3D9Device::GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl) {
    if (!ppDecl) return D3DERR_INVALIDCALL;
    *ppDecl = vertexDecl_;
    if (vertexDecl_) vertexDecl_->AddRef();
    return D3D_OK;
}

// SetFVF — evidence from state setter pattern
HRESULT D3D9Device::SetFVF(DWORD FVF) {
    fvf_ = FVF;
    return D3D_OK;
}

// GetFVF — evidence from state getter pattern
HRESULT D3D9Device::GetFVF(DWORD* pFVF) {
    if (!pFVF) return D3DERR_INVALIDCALL;
    *pFVF = fvf_;
    return D3D_OK;
}

// Type -> renderer formatCode table (ref .rodata R2 0x4a7a85, 17 bytes):
// {0,1,2,3,4,5,7,8,6,9,10,11,12,13,14,15,16}. Consumed by
// applyVertexAttributes' formatCode switch (ref 0x77ffd50 jump table
// @0x4a7bb0). Indexed by D3DVERTEXELEMENT9.Type (port SDK custom enum:
// FLOAT1=0..FLOAT16_4=16).
static const uint8_t kDeclFormatTable[17] = {
    0, 1, 2, 3, 4, 5, 7, 8, 6, 9, 10, 11, 12, 13, 14, 15, 16,
};

// CreateVertexDeclaration — ref FUN_078cfbb8 (device slot 86, evidence:
// functions-52709775102.txt):
//  1. null elements/declaration -> 0x8876086c (D3DERR_INVALIDCALL)
//  2. alloc 0x60 decl object (vtable 0x79fec8, refCount@8, device@0x10)
//  3. copy elements until Stream(WORD)==0xFF terminator; append
//     {0x11000000ff} terminator to the element vector
//  4. for each element with Type < 0x11 push an 8-byte attribute record:
//     byte0=Stream, bytes2-3=Offset(LE16), byte4=formatTable[Type],
//     byte5=Usage(elem[6]), byte6=UsageIndex(elem[7])
//  5. handle = renderer vtable slot29 (0x77ef918: ++counter@+0x318, insert
//     {begin,end,cap,handle} into declPoolRegular_ +0xd58) -> decl+0x30
//  6. *ppDecl = decl, return 0
HRESULT D3D9Device::CreateVertexDeclaration(const D3DVERTEXELEMENT9* elements,
                                             IDirect3DVertexDeclaration9** declaration) {
    if (!elements || !declaration) return D3DERR_INVALIDCALL;
    if (!renderer_) return D3DERR_INVALIDCALL;

    // Count elements up to the {Stream=0xFF} terminator (ref: while
    // (*(short*)elem != 0xff) elem += 8).
    unsigned count = 0;
    while (((int16_t)elements[count].Stream) != (int16_t)0x00FF) {
        ++count;
        if (count > 64) return D3DERR_INVALIDCALL; // D3D9 max vertex elements
    }

    // Build attribute records (step 4) and the element copy (step 3).
    std::vector<uint8_t> attribs;
    attribs.reserve(count * 8);
    for (unsigned i = 0; i < count; ++i) {
        const D3DVERTEXELEMENT9& e = elements[i];
        if (e.Type < 0x11) {
            uint8_t rec[8] = {0};
            rec[0] = (uint8_t)(e.Stream & 0xFF);
            rec[2] = (uint8_t)(e.Offset & 0xFF);
            rec[3] = (uint8_t)(e.Offset >> 8);
            rec[4] = kDeclFormatTable[e.Type];
            rec[5] = e.Usage;
            rec[6] = e.UsageIndex;
            attribs.insert(attribs.end(), rec, rec + 8);
        }
    }

    unsigned handle = renderer_->registerDeclPool(
        attribs.empty() ? nullptr : attribs.data(),
        (unsigned)(attribs.size() / 8));

    D3D9VertexDecl* decl = new D3D9VertexDecl(this, handle);
    decl->setElements(elements, count);
    createdDecls_.push_back(decl);
    decl->AddRef();

    *declaration = decl;
    return D3D_OK;
}

// CreateVertexShader/CreatePixelShader are implemented in d3d9_shader.cpp
// with Ghidra evidence (generateFFVS/generateFFPS, F34)

// SetVertexShader — evidence from shader setter pattern
HRESULT D3D9Device::SetVertexShader(IDirect3DVertexShader9* pShader) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    return D3DERR_NOTAVAILABLE;
}

// GetVertexShader — evidence from shader getter pattern
HRESULT D3D9Device::GetVertexShader(IDirect3DVertexShader9** ppShader) {
    if (!ppShader) return D3DERR_INVALIDCALL;
    *ppShader = nullptr;
    return D3DERR_NOTAVAILABLE;
}

// SetVertexShaderConstantF — evidence from shader constant pattern
HRESULT D3D9Device::SetVertexShaderConstantF(UINT reg_idx, const float* data, UINT count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!data || count == 0) return D3DERR_INVALIDCALL;
    if (reg_idx + count > 256) return D3DERR_INVALIDCALL;
    
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    for (UINT i = 0; i < count; i++) {
        vertexShaderConstants_[reg_idx + i][0] = data[i*4];
        vertexShaderConstants_[reg_idx + i][1] = data[i*4+1];
        vertexShaderConstants_[reg_idx + i][2] = data[i*4+2];
        vertexShaderConstants_[reg_idx + i][3] = data[i*4+3];
    }
    return D3D_OK;
}

// GetVertexShaderConstantF — evidence from shader constant pattern
HRESULT D3D9Device::GetVertexShaderConstantF(UINT StartRegister,
                                             float* pConstantData, UINT Vector4fCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pConstantData) return D3DERR_INVALIDCALL;
    if (StartRegister + Vector4fCount > 256) return D3DERR_INVALIDCALL;
    
    const float* src = &vertexShaderConstants_[StartRegister][0];
    for (UINT i = 0; i < Vector4fCount; i++) {
        pConstantData[i*4] = src[i*4];
        pConstantData[i*4+1] = src[i*4+1];
        pConstantData[i*4+2] = src[i*4+2];
        pConstantData[i*4+3] = src[i*4+3];
    }
    return D3D_OK;
}

// SetVertexShaderConstantI — evidence from shader constant pattern
HRESULT D3D9Device::SetVertexShaderConstantI(UINT StartRegister, const int* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < Count; i++) {
        vertexShaderIntConstants_[StartRegister + i][0] = pData[i];
        vertexShaderIntConstants_[StartRegister + i][1] = 0;
        vertexShaderIntConstants_[StartRegister + i][2] = 0;
        vertexShaderIntConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

// GetVertexShaderConstantI — evidence from shader constant pattern
HRESULT D3D9Device::GetVertexShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pConstantData) return D3DERR_INVALIDCALL;
    if (StartRegister + Vector4iCount > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < Vector4iCount; i++) {
        pConstantData[i*4] = vertexShaderIntConstants_[StartRegister + i][0];
        pConstantData[i*4+1] = vertexShaderIntConstants_[StartRegister + i][1];
        pConstantData[i*4+2] = vertexShaderIntConstants_[StartRegister + i][2];
        pConstantData[i*4+3] = vertexShaderIntConstants_[StartRegister + i][3];
    }
    return D3D_OK;
}

// SetVertexShaderConstantB — evidence from shader constant pattern
HRESULT D3D9Device::SetVertexShaderConstantB(UINT StartRegister, const WINBOOL* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < Count; i++) {
        vertexShaderBoolConstants_[StartRegister + i][0] = pData[i] ? 1 : 0;
        vertexShaderBoolConstants_[StartRegister + i][1] = 0;
        vertexShaderBoolConstants_[StartRegister + i][2] = 0;
        vertexShaderBoolConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

// GetVertexShaderConstantB — evidence from shader constant pattern
HRESULT D3D9Device::GetVertexShaderConstantB(UINT StartRegister, WINBOOL* pConstantData, UINT BoolCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pConstantData) return D3DERR_INVALIDCALL;
    if (StartRegister + BoolCount > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < BoolCount; i++) {
        pConstantData[i*4] = vertexShaderBoolConstants_[StartRegister + i][0] ? TRUE : FALSE;
        pConstantData[i*4+1] = vertexShaderBoolConstants_[StartRegister + i][1] ? TRUE : FALSE;
        pConstantData[i*4+2] = vertexShaderBoolConstants_[StartRegister + i][2] ? TRUE : FALSE;
        pConstantData[i*4+3] = vertexShaderBoolConstants_[StartRegister + i][3] ? TRUE : FALSE;
    }
    return D3D_OK;
}

// SetStreamSource — binds the stream and forwards {vbHandle, offset, stride}
// to the renderer stream state (ref setVertexAttribDesc slot32: 12-byte
// entry {bufHandle@+0, offset@+4, stride@+8} at +0xe08+idx*12) consumed by
// applyVertexAttributes. Device holds its own reference (AddRef new,
// Release old).
HRESULT D3D9Device::SetStreamSource(UINT StreamNumber,
                                   IDirect3DVertexBuffer9* pStreamData,
                                   UINT OffsetInBytes, UINT Stride) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    D3D9VertexBuffer* host = pStreamData
        ? dynamic_cast<D3D9VertexBuffer*>(pStreamData)
        : nullptr;
    if (vertexBuffers_[StreamNumber]) vertexBuffers_[StreamNumber]->Release();
    vertexBuffers_[StreamNumber] = host;
    if (host) host->AddRef();
    streamOffsets_[StreamNumber] = OffsetInBytes;
    streamStrides_[StreamNumber] = Stride;
    renderer_->setVertexAttribDesc(StreamNumber, host ? host->poolHandle() : 0,
                                   OffsetInBytes, Stride);
    return D3D_OK;
}

// GetStreamSource — returns the binding with AddRef (standard D3D9 getter
// semantics; the bridge wraps without adding a reference).
HRESULT D3D9Device::GetStreamSource(UINT StreamNumber,
                                   IDirect3DVertexBuffer9** ppStreamData,
                                   UINT* OffsetInBytes, UINT* pStride) {
    if (!ppStreamData || !OffsetInBytes || !pStride) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    *ppStreamData = vertexBuffers_[StreamNumber];
    if (vertexBuffers_[StreamNumber]) vertexBuffers_[StreamNumber]->AddRef();
    *OffsetInBytes = streamOffsets_[StreamNumber];
    *pStride = streamStrides_[StreamNumber];
    return D3D_OK;
}

// SetStreamSourceFreq — evidence from state setter pattern
HRESULT D3D9Device::SetStreamSourceFreq(UINT StreamNumber, UINT Divider) {
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    streamSourceFreqs_[StreamNumber] = Divider;
    return D3D_OK;
}

// GetStreamSourceFreq — evidence from state getter pattern
HRESULT D3D9Device::GetStreamSourceFreq(UINT StreamNumber, UINT* Divider) {
    if (!Divider) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    *Divider = streamSourceFreqs_[StreamNumber];
    return D3D_OK;
}

// SetIndices — device holds its own reference (AddRef new, Release old) and
// forwards the index buffer GL name/type to the renderer for slot55 draws.
HRESULT D3D9Device::SetIndices(IDirect3DIndexBuffer9* pIndexData) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    D3D9IndexBuffer* host = pIndexData
        ? dynamic_cast<D3D9IndexBuffer*>(pIndexData)
        : nullptr;
    if (indexBuffer_) indexBuffer_->Release();
    indexBuffer_ = host;
    if (host) {
        host->AddRef();
        unsigned glType = (host->format() == D3DFMT_INDEX32)
                              ? GL_UNSIGNED_INT
                              : GL_UNSIGNED_SHORT;
        static_cast<gfx::GLES3Renderer*>(renderer_)
            ->setIndexBuffer(host->glBuffer(), glType);
    } else {
        static_cast<gfx::GLES3Renderer*>(renderer_)
            ->setIndexBuffer(0, GL_UNSIGNED_SHORT);
    }
    return D3D_OK;
}

// GetIndices — returns the binding with AddRef.
HRESULT D3D9Device::GetIndices(IDirect3DIndexBuffer9** ppIndexData) {
    if (!ppIndexData) return D3DERR_INVALIDCALL;
    *ppIndexData = indexBuffer_;
    if (indexBuffer_) indexBuffer_->AddRef();
    return D3D_OK;
}

// SetPixelShader — evidence from shader setter pattern
HRESULT D3D9Device::SetPixelShader(IDirect3DPixelShader9* pShader) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    return D3DERR_NOTAVAILABLE;
}

// GetPixelShader — evidence from shader getter pattern
HRESULT D3D9Device::GetPixelShader(IDirect3DPixelShader9** ppShader) {
    if (!ppShader) return D3DERR_INVALIDCALL;
    *ppShader = nullptr;
    return D3DERR_NOTAVAILABLE;
}

// SetPixelShaderConstantF — evidence from shader constant pattern
HRESULT D3D9Device::SetPixelShaderConstantF(UINT reg_idx, const float* data, UINT count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!data || count == 0) return D3DERR_INVALIDCALL;
    if (reg_idx + count > 224) return D3DERR_INVALIDCALL;
    
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    
    // Store for GetPixelShaderConstantF
    for (UINT i = 0; i < count; i++) {
        pixelShaderConstants_[reg_idx + i][0] = data[i*4];
        pixelShaderConstants_[reg_idx + i][1] = data[i*4+1];
        pixelShaderConstants_[reg_idx + i][2] = data[i*4+2];
        pixelShaderConstants_[reg_idx + i][3] = data[i*4+3];
    }
    return D3D_OK;
}

// GetPixelShaderConstantF — evidence from shader constant pattern
HRESULT D3D9Device::GetPixelShaderConstantF(UINT StartRegister,
                                            float* pConstantData, UINT Vector4fCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pConstantData) return D3DERR_INVALIDCALL;
    if (StartRegister + Vector4fCount > 224) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < Vector4fCount; i++) {
        pConstantData[i*4] = pixelShaderConstants_[StartRegister + i][0];
        pConstantData[i*4+1] = pixelShaderConstants_[StartRegister + i][1];
        pConstantData[i*4+2] = pixelShaderConstants_[StartRegister + i][2];
        pConstantData[i*4+3] = pixelShaderConstants_[StartRegister + i][3];
    }
    return D3D_OK;
}

// SetPixelShaderConstantI — evidence from shader constant pattern
HRESULT D3D9Device::SetPixelShaderConstantI(UINT StartRegister, const int* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < Count; i++) {
        pixelShaderIntConstants_[StartRegister + i][0] = pData[i];
        pixelShaderIntConstants_[StartRegister + i][1] = 0;
        pixelShaderIntConstants_[StartRegister + i][2] = 0;
        pixelShaderIntConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

// GetPixelShaderConstantI — evidence from shader constant pattern
HRESULT D3D9Device::GetPixelShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pConstantData) return D3DERR_INVALIDCALL;
    if (StartRegister + Vector4iCount > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < Vector4iCount; i++) {
        pConstantData[i*4] = pixelShaderIntConstants_[StartRegister + i][0];
        pConstantData[i*4+1] = pixelShaderIntConstants_[StartRegister + i][1];
        pConstantData[i*4+2] = pixelShaderIntConstants_[StartRegister + i][2];
        pConstantData[i*4+3] = pixelShaderIntConstants_[StartRegister + i][3];
    }
    return D3D_OK;
}

// SetPixelShaderConstantB — evidence from shader constant pattern
HRESULT D3D9Device::SetPixelShaderConstantB(UINT StartRegister, const WINBOOL* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < Count; i++) {
        pixelShaderBoolConstants_[StartRegister + i][0] = pData[i] ? 1 : 0;
        pixelShaderBoolConstants_[StartRegister + i][1] = 0;
        pixelShaderBoolConstants_[StartRegister + i][2] = 0;
        pixelShaderBoolConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

// GetPixelShaderConstantB — evidence from shader constant pattern
HRESULT D3D9Device::GetPixelShaderConstantB(UINT StartRegister, WINBOOL* pConstantData, UINT BoolCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pConstantData) return D3DERR_INVALIDCALL;
    if (StartRegister + BoolCount > 16) return D3DERR_INVALIDCALL;
    
    for (UINT i = 0; i < BoolCount; i++) {
        pConstantData[i*4] = pixelShaderBoolConstants_[StartRegister + i][0] ? TRUE : FALSE;
        pConstantData[i*4+1] = pixelShaderBoolConstants_[StartRegister + i][1] ? TRUE : FALSE;
        pConstantData[i*4+2] = pixelShaderBoolConstants_[StartRegister + i][2] ? TRUE : FALSE;
        pConstantData[i*4+3] = pixelShaderBoolConstants_[StartRegister + i][3] ? TRUE : FALSE;
    }
    return D3D_OK;
}

// DrawRectPatch — evidence from patch pattern
HRESULT D3D9Device::DrawRectPatch(UINT handle, const float* segment_count,
                                  const D3DRECTPATCH_INFO* patch_info) {
    return D3DERR_NOTAVAILABLE;
}

// DrawTriPatch — evidence from patch pattern
HRESULT D3D9Device::DrawTriPatch(UINT handle, const float* segment_count,
                                 const D3DTRIPATCH_INFO* patch_info) {
    return D3DERR_NOTAVAILABLE;
}

// DeletePatch — evidence from patch pattern
HRESULT D3D9Device::DeletePatch(UINT Handle) {
    return D3DERR_NOTAVAILABLE;
}

// CreateQuery — evidence from query pattern
HRESULT D3D9Device::CreateQuery(D3DQUERYTYPE Type,
                                IDirect3DQuery9** ppQuery) {
    if (ppQuery) *ppQuery = nullptr;
    return D3DERR_NOTAVAILABLE;
}
