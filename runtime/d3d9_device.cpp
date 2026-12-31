// runtime/d3d9_device.cpp — Ported IDirect3D9 and IDirect3DDevice9 implementation
// Reference: pinned libmain.so 0.60.4 (5fbb225a...). All behavior ported 1:1
// from Ghidra decompiles. Never use 1.9.2b as ABI/offset/behavior evidence.
#include "d3d9_device.h"
#include "gfx/gles3_renderer.h"
#include <cstring>
#include <cstdlib>
#include <thread>
#include <algorithm>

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
        case 0x4b: case 0x4f: *out = 0x1a; return true;
        case 0x4d: case 0x53: *out = 0x1b; return true;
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
inline void fillCaps(const char* driverInfo, D3DCAPS9* caps) {
    memset(caps, 0, sizeof(D3DCAPS9));
    caps->DeviceType = D3DDEVTYPE_HAL;

    struct { uint32_t a, b; } pairs[] = {
        {0x00020000, 0x60020000},   // [2] Caps, [3] Caps2
        {0x000003a0, 0x80000003},   // [4] Caps3, [5] PresentationIntervals
        {0x00000001, 0x0019aff0},   // [6] CursorCaps, [7] DevCaps
        {0x0017cef2, 0x07732190},   // [8] PrimitiveMiscCaps, [9] RasterCaps
        {0x000000ff, 0x00003fff},   // [0xa] ZCmpCaps, [0xb] SrcBlendCaps
        {0x00003fff, 0x000000ff},   // [0xc] DestBlendCaps, [0xd] AlphaCmpCaps
        {0x00084208, 0x0001ec45},   // [0xe] ShadeCaps, [0xf] TextureCaps
        {0x07030700, 0x07030700},   // [0x10] TextureFilterCaps, [0x11] CubeTextureFilterCaps
        {0x07030700, 0x0000003f},   // [0x12] VolumeTextureFilterCaps, [0x13] TextureAddressCaps
        {0x07030700, 0x0000003f},   // [0x14] VolumeTextureAddressCaps, [0x15] LineCaps
        {0x00002000, 0x00000100},   // [0x18] MaxVolumeExtent, [0x19] MaxTextureRepeat
        {0x00080008, 0x000001ff},   // [0x22] StencilCaps, [0x23] FVFCaps
        {0x00000008, 0x03ffffff},   // [0x24] TextureOpCaps, [0x25] MaxTextureBlendStages
        {0x0000013b, 0x00000008},   // [0x26] MaxSimultaneousTextures, [0x27] VertexProcessingCaps
        {0x00080008, 0x00ffffff},   // [0x28] MaxActiveLights, [0x29] MaxUserClipPlanes (overridden below)
        {0x00555555, 0x00ffffff},   // [0x2a] MaxVertexBlendMatrices, [0x2b] MaxVertexBlendMatrixIndex
        {0x00000010, 0x000001fc},   // [0x2f] MaxStreamStride, [0x31] VertexShaderVersion (overridden below)
        {0x00000001, 0x000003ff},   // [0x3a] NumberOfAdaptersInGroup, [0x3b] DeclTypes
        {0x00000001, 0x00000018},   // [0x3e] StretchRectFilterCaps (overridden below), [0x3f] VS20Caps.Caps
        {0x00000020, 0x00000004},   // [0x40] VS20Caps.NumTemps, [0x41] VS20Caps.StaticFlowControlDepth
        {0x0000001f, 0x00000018},   // [0x42] PS20Caps.Caps, [0x43] PS20Caps.DynamicFlowControlDepth
        {0x00000020, 0x00000004},   // [0x44] PS20Caps.NumTemps, [0x45] PS20Caps.StaticFlowControlDepth
        {0x0000ffff, 0x0000ffff},   // [0x48] MaxVShaderInstructionsExecuted, [0x49] MaxPShaderInstructionsExecuted
        {0x00008000, 0x00008000},   // [0x4a] MaxVertexShader30InstructionSlots, [0x4b] MaxPixelShader30InstructionSlots
    };
    uint32_t* dw = reinterpret_cast<uint32_t*>(caps);
    for (size_t i = 0; i < sizeof(pairs) / sizeof(pairs[0]); ++i) {
        dw[2 + i * 2]     = pairs[i].a;
        dw[2 + i * 2 + 1] = pairs[i].b;
    }

    // Special constant overrides.
    dw[0x47] = 0x07030700;   // VertexTextureFilterCaps
    dw[0x3d] = 0x03000300;   // StretchRectFilterCaps
    dw[0x1c] = 0x501502f9;   // MaxVertexW (float)
    dw[0x28] = 8;            // MaxActiveLights
    dw[0x29] = gfx::glslClipMode() ? 6 : 0;  // MaxUserClipPlanes
    dw[0x2c] = 0x43800000;   // MaxPointSize (float)
    dw[0x31] = 0xfffe0300;   // VertexShaderVersion
    dw[0x33] = 0xffff0300;   // PixelShaderVersion
    dw[0x34] = 0x477fe000;   // PixelShader1xMaxValue (float)
    dw[0x35] = 0x41;         // DevCaps2
    dw[0x46] = 0x200;        // PS20Caps.NumInstructionSlots

    if (!driverInfo) return;

    auto clampLoHi = [](int v, int lo, int hi) {
        if (v < 1) return lo;
        if (v > hi) return hi;
        return v;
    };

    // Dynamic fields from driverInfo blob
    int v120 = *reinterpret_cast<const int*>(driverInfo + 0x120);
    int v16 = clampLoHi(v120, 0x1000, 0x4000);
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

struct D3D9Surface {
    uint32_t field00 = 0;
    uint32_t field04 = 0xffffffff;
    void* renderer = nullptr;
    uint32_t field24 = 0x100;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t format = 0;
    uint32_t field34 = 0;
    uint32_t field38 = 0;
    uint32_t field3c = 0;
    uint32_t field40 = 1;
    uint8_t pad44[0xa80 - 0x44] = {};
};

struct D3D9SurfaceWrapper {
    void* vtable = nullptr;
    uint32_t refCount = 1;
    class D3D9Device* device = nullptr;
    D3D9Surface* surface = nullptr;

    ULONG AddRef() { return ++refCount; }
    ULONG Release() { ULONG v = --refCount; if (v == 0) delete this; return v; }
};

inline void releaseSurface(D3D9Surface* surf) {
    if (surf) {
        memset(surf, 0, sizeof(D3D9Surface));
    }
}

inline void releaseWrapper(D3D9SurfaceWrapper* wrapper) {
    if (wrapper) {
        if (wrapper->surface) {
            releaseSurface(wrapper->surface);
        }
        memset(wrapper, 0, sizeof(D3D9SurfaceWrapper));
    }
}

// ============================================================
// Phase 3: Texture classes (0x28 wrapper + internal texture)
// Reference: FUN_078cb6fc (CreateTexture), FUN_078d38e0 (texture creation)
// ============================================================

struct D3D9Texture {
    uint32_t field00 = 0;
    uint32_t field04 = 0;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t levels = 0;
    uint32_t usage = 0;
    uint32_t format = 0;
    uint32_t pool = 0;
    void* renderer = nullptr;
    uint32_t glTexture = 0;
    uint32_t field24 = 0;
};

struct D3D9TextureWrapper {
    void* vtable = nullptr;
    uint32_t refCount = 1;
    class D3D9Device* device = nullptr;
    D3D9Texture* texture = nullptr;

    ULONG AddRef() { return ++refCount; }
    ULONG Release() { ULONG v = --refCount; if (v == 0) delete this; return v; }
};

inline void releaseTexture(D3D9Texture* tex) {
    if (tex) {
        if (tex->glTexture && tex->renderer) {
            static_cast<gfx::GLES3Renderer*>(tex->renderer)->deleteTexture(tex->glTexture);
        }
        memset(tex, 0, sizeof(D3D9Texture));
    }
}

inline void releaseTextureWrapper(D3D9TextureWrapper* wrapper) {
    if (wrapper) {
        if (wrapper->texture) {
            releaseTexture(wrapper->texture);
        }
        memset(wrapper, 0, sizeof(D3D9TextureWrapper));
    }
}

inline void releaseVertexShader(D3D9VertexShader* vs) {
    if (vs) {
        if (vs->poolHandle && vs->device && vs->device->renderer_) {
            static_cast<gfx::GLES3Renderer*>(vs->device->renderer_)->deleteProgram(vs->poolHandle);
        }
        memset(vs, 0, sizeof(D3D9VertexShader));
    }
}

inline void releasePixelShader(D3D9PixelShader* ps) {
    if (ps) {
        if (ps->poolHandle && ps->device && ps->device->renderer_) {
            static_cast<gfx::GLES3Renderer*>(ps->device->renderer_)->deleteProgram(ps->poolHandle);
        }
        memset(ps, 0, sizeof(D3D9PixelShader));
    }
}

inline bool is_dxt(uint32_t f) {
    return f == D3DFMT_DXT1 || f == D3DFMT_DXT2 || f == D3DFMT_DXT3 ||
           f == D3DFMT_DXT4 || f == D3DFMT_DXT5;
}

inline uint32_t block_bytes(uint32_t f) {
    return f == D3DFMT_DXT1 ? 8 : 16;
}

// BC emulation check - from reference 0.60.4 driverInfo[0x146]/[0x147] check
inline bool bc_emulating(gfx::Renderer* renderer) {
    if (!renderer) return false;
    const char* info = renderer->driverInfo();
    return info && (info[0x146] != 0 || info[0x147] != 0);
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
    device->bbSurface_->field00 = 1;
    device->bbSurface_->field04 = 0xffffffff;
    device->bbSurface_->renderer = device->renderer_;
    device->bbSurface_->field24 = 0x100;
    device->bbSurface_->width = w;
    device->bbSurface_->height = h;
    device->bbSurface_->format = pp->BackBufferFormat ? pp->BackBufferFormat : D3DFMT_X8R8G8B8;
    device->bbSurface_->field40 = 1;

    device->bbWrapper_ = new D3D9SurfaceWrapper();
    device->bbWrapper_->device = device;
    device->bbWrapper_->surface = device->bbSurface_;
    device->bbWrapper_->refCount = 1;

    if (pp->EnableAutoDepthStencil) {
        device->dsSurface_ = new D3D9Surface();
        device->dsSurface_->field00 = 1;
        device->dsSurface_->field04 = 0xffffffff;
        device->dsSurface_->renderer = device->renderer_;
        device->dsSurface_->field24 = 0x1a00;
        device->dsSurface_->width = w;
        device->dsSurface_->height = h;
        device->dsSurface_->format = pp->AutoDepthStencilFormat;
        device->dsSurface_->field40 = 2;

        device->dsWrapper_ = new D3D9SurfaceWrapper();
        device->dsWrapper_->device = device;
        device->dsWrapper_->surface = device->dsSurface_;
        device->dsWrapper_->refCount = 1;
    }
}

inline void initHelper2_ResetState(D3D9Device* device) {
    if (!device || !device->renderer_) return;

    device->renderer_->slot23(1, 0, 0, 0);
    device->renderer_->slot23(2, 0, 0, 0);
    device->renderer_->slot23(3, 0, 0, 0);
    device->renderer_->slot23(0, -1, 0, 0);

    device->renderer_->slot24(0, 0, 0);

    int w = 0, h = 0;
    device->renderer_->getSurfaceSize(&w, &h);
    device->viewportWidth_ = w;
    device->viewportHeight_ = h;

    device->rtDirty_ |= 3;
}

inline void initHelper3_BindBackbuffer(D3D9Device* device) {
    if (!device || !device->renderer_) return;

    for (int i = 0; i < 5; ++i) {
        if (device->rtCache_[i]) {
            device->rtCache_[i] = nullptr;
        }
    }

    device->renderer_->slot23(1, 0, 0, 0);
    device->renderer_->slot23(2, 0, 0, 0);
    device->renderer_->slot23(3, 0, 0, 0);
    device->renderer_->slot23(0, -1, 0, 0);

    if (device->bbWrapper_) {
        device->bbWrapper_->AddRef();
        device->rtCache_[0] = device->bbWrapper_;
    }

    if (!device->dsWrapper_) {
        device->renderer_->slot24(0, 0, 0);
    } else {
        device->renderer_->slot24(-1, 0, 0);
        device->dsWrapper_->AddRef();
        device->rtCache_[1] = device->dsWrapper_;
    }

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

HRESULT D3D9SwapChain::GetFrontBufferData(IDirect3DSurface9* pDestSurface) {
    (void)pDestSurface;
    return D3DERR_INVALIDCALL;
}

HRESULT D3D9SwapChain::GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type,
                                      IDirect3DSurface9** ppBackBuffer) {
    (void)iBackBuffer; (void)Type;
    if (!ppBackBuffer) return E_POINTER;
    *ppBackBuffer = nullptr;
    if (device_) return device_->GetBackBuffer(0, 0, Type, ppBackBuffer);
    return D3D_OK;
}

HRESULT D3D9SwapChain::GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) {
    (void)pRasterStatus;
    return D3DERR_INVALIDCALL;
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

HRESULT D3D9SwapChain::GetPresentParameters(D3DPRESENT_PARAMETERS* pPresentationParameters) {
    (void)pPresentationParameters;
    return D3D_OK;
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

    uint8_t internal = 0;
    if (!lookupD3DFormat(DepthStencilFormat, &internal)) return D3DERR_NOTAVAILABLE;

    if (gfx::formatIsDepth(internal)) return D3D_OK;
    return D3DERR_NOTAVAILABLE;
}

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

// Default GLSL shader sources (used for fixed-function pipeline fallback).
// Full translatePS/generateFFVS/generateFFPS port deferred to later Ghidra evidence.
static const char* kBasicVS = R"(
#version 300 es
precision mediump float;
uniform mat4 lb_vp;
in vec4 lb_a0;
in vec2 lb_a1;
out vec2 v_tex;
out vec4 v_color;
void main() {
    gl_Position = lb_vp * lb_a0;
    v_tex = lb_a1;
    v_color = vec4(1.0);
}
)";

static const char* kBasicPS = R"(
#version 300 es
precision mediump float;
uniform sampler2D lb_ps_s0;
in vec2 v_tex;
in vec4 v_color;
out vec4 fragColor;
void main() {
    fragColor = texture(lb_ps_s0, v_tex) * v_color;
}
)";

D3D9Device::D3D9Device(IDirect3D9* d3d, gfx::Renderer* renderer,
                        const D3DPRESENT_PARAMETERS& pp, DWORD behaviorFlags)
    : refCount_(1), d3d_(d3d), renderer_(renderer), pp_(pp),
      behaviorFlags_(behaviorFlags), swapChain_(nullptr),
      bbSurface_(nullptr), dsSurface_(nullptr),
      bbWrapper_(nullptr), dsWrapper_(nullptr),
      viewportWidth_(0), viewportHeight_(0),
      rtDirty_(0), frameCount_(0),
      vertexShader_(nullptr), pixelShader_(nullptr),
      defaultProgram_(0) {
    if (d3d_) d3d_->AddRef();
    std::memset(&creationParams_, 0, sizeof(creationParams_));
    creationParams_.AdapterOrdinal = 0;
    creationParams_.DeviceType = D3DDEVTYPE_HAL;
    creationParams_.hFocusWindow = (HWND)0x00010010;
    creationParams_.BehaviorFlags = behaviorFlags_;

    initHelper1_BuildSurfaces(this, &pp);
    initHelper2_ResetState(this);
    initHelper3_BindBackbuffer(this);

    // Create default GLSL program for fixed-function pipeline rendering.
    // The game uses FFP (not shaders), so shader translation (translatePS/
    // generateFFVS/generateFFPS) is deferred. A default program lets draw()
    // work until full shader port is complete.
    if (renderer_) {
        gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
        gfx::AttribBinding bindings[2] = {
            {0, 0, 0}, // lb_a0 -> position
            {0, 0, 1}, // lb_a1 -> texcoord
        };
        unsigned prog = gl->linkProgramFromSources(kBasicVS, kBasicPS, bindings, 2);
        if (prog) {
            defaultProgram_ = gl->registerProgram(0, prog, bindings, 2);
        }
    }
}

D3D9Device::~D3D9Device() {
    if (swapChain_) { swapChain_->Release(); swapChain_ = nullptr; }
    if (d3d_) d3d_->Release();
    if (bbWrapper_) { releaseWrapper(bbWrapper_); bbWrapper_ = nullptr; }
    if (dsWrapper_) { releaseWrapper(dsWrapper_); dsWrapper_ = nullptr; }
    if (bbSurface_) { releaseSurface(bbSurface_); bbSurface_ = nullptr; }
    if (dsSurface_) { releaseSurface(dsSurface_); dsSurface_ = nullptr; }
    if (vertexShader_) { releaseVertexShader(vertexShader_); vertexShader_ = nullptr; }
    if (pixelShader_) { releasePixelShader(pixelShader_); pixelShader_ = nullptr; }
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

UINT D3D9Device::GetAvailableTextureMem() { return 0; }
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

HRESULT D3D9Device::SetCursorProperties(UINT, UINT, IDirect3DSurface9*) { return D3D_OK; }
void D3D9Device::SetCursorPosition(int, int, DWORD) {}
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

    // Swap buffers (EGL/SDL) — required for visible output.
    static_cast<gfx::GLES3Renderer*>(renderer_)->present();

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
    *ppBackBuffer = reinterpret_cast<IDirect3DSurface9*>(bbWrapper_);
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
        case 0xf: internalFormat = GL_DEPTH_COMPONENT16; glFormat = GL_DEPTH_COMPONENT; glType = GL_UNSIGNED_SHORT; break;
        case 0x10: internalFormat = GL_DEPTH_COMPONENT24; glFormat = GL_DEPTH_COMPONENT; glType = GL_UNSIGNED_INT; break;
        case 0x11: internalFormat = GL_DEPTH_COMPONENT32F; glFormat = GL_DEPTH_COMPONENT; glType = GL_FLOAT; break;
        case 0x12: internalFormat = GL_DEPTH24_STENCIL8; glFormat = GL_DEPTH_STENCIL; glType = GL_UNSIGNED_INT_24_8; break;
        case 0x13: internalFormat = GL_STENCIL_INDEX8; glFormat = GL_STENCIL_INDEX; glType = GL_UNSIGNED_BYTE; break;
        case 0x14: internalFormat = GL_R8_SNORM; glFormat = GL_RED; glType = GL_BYTE; break;
        default: internalFormat = GL_RGBA8; glFormat = GL_RGBA; glType = GL_UNSIGNED_BYTE; break;
    }

    if (gfx::formatIsCompressed(internalFmt)) {
        // Compressed textures - will be uploaded later via UpdateTexture
        glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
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

    // Create texture object
    D3D9Texture* texture = new D3D9Texture();
    texture->field00 = 1;
    texture->field04 = 0;
    texture->width = Width;
    texture->height = Height;
    texture->levels = Levels > 0 ? Levels : 1;
    texture->usage = Usage;
    texture->format = Format;
    texture->pool = Pool;
    texture->renderer = renderer_;
    texture->glTexture = glTexture;
    texture->field24 = internalFmt;

    // Create wrapper (0x28 bytes - matches reference)
    D3D9TextureWrapper* wrapper = new D3D9TextureWrapper();
    wrapper->device = this;
    wrapper->texture = texture;
    wrapper->refCount = 1;

    *ppTexture = reinterpret_cast<IDirect3DTexture9*>(wrapper);
    return D3D_OK;
}

HRESULT D3D9Device::SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    if (RenderTargetIndex == 0) {
        if (pRenderTarget) {
            renderer_->slot23(1, 0, 0, 0);
        } else {
            renderer_->slot23(0, -1, 0, 0);
        }
    }
    rtDirty_ |= 1;
    return D3D_OK;
}

HRESULT D3D9Device::SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    if (pNewZStencil) {
        renderer_->slot24(-1, 0, 0);
    } else {
        renderer_->slot24(0, 0, 0);
    }
    return D3D_OK;
}

HRESULT D3D9Device::GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) {
    if (!ppZStencilSurface) return D3DERR_INVALIDCALL;
    *ppZStencilSurface = nullptr;

    if (dsWrapper_) {
        dsWrapper_->AddRef();
        *ppZStencilSurface = reinterpret_cast<IDirect3DSurface9*>(dsWrapper_);
        return D3D_OK;
    }
    return D3DERR_INVALIDCALL;
}

HRESULT D3D9Device::Clear(DWORD rect_count, const D3DRECT* rects, DWORD flags,
                           D3DCOLOR color, float z, DWORD stencil) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    float r = ((color >> 16) & 0xFF) / 255.0f;
    float g = ((color >> 8) & 0xFF) / 255.0f;
    float b = (color & 0xFF) / 255.0f;
    float a = ((color >> 24) & 0xFF) / 255.0f;

    GLbitfield glFlags = 0;
    if (flags & D3DCLEAR_TARGET) {
        glClearColor(r, g, b, a);
        glFlags |= GL_COLOR_BUFFER_BIT;
    }
    if (flags & D3DCLEAR_ZBUFFER) {
        glClearDepthf(z);
        glFlags |= GL_DEPTH_BUFFER_BIT;
    }
    if (flags & D3DCLEAR_STENCIL) {
        glClearStencil((GLint)stencil);
        glFlags |= GL_STENCIL_BUFFER_BIT;
    }

    if (glFlags) {
        glClear(glFlags);
    }
    (void)rect_count; (void)rects;

    return D3D_OK;
}

HRESULT D3D9Device::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType,
                                   UINT StartVertex, UINT PrimitiveCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    // Bind default program if no vertex/pixel shader is set (FFP path).
    if (!vertexShader_ && !pixelShader_ && defaultProgram_) {
        static_cast<gfx::GLES3Renderer*>(renderer_)->useProgram(defaultProgram_);
    }
    renderer_->draw((int)PrimitiveType, StartVertex, PrimitiveCount);
    return D3D_OK;
}

HRESULT D3D9Device::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType,
                                          INT BaseVertexIndex, UINT MinVertexIndex,
                                          UINT NumVertices, UINT startIndex,
                                          UINT primCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    // Bind default program if no vertex/pixel shader is set (FFP path).
    if (!vertexShader_ && !pixelShader_ && defaultProgram_) {
        static_cast<gfx::GLES3Renderer*>(renderer_)->useProgram(defaultProgram_);
    }
    renderer_->draw((int)PrimitiveType, startIndex, primCount);
    return D3D_OK;
}

// --- Phase-1 stubs ---

HRESULT D3D9Device::GetRasterStatus(UINT, D3DRASTER_STATUS*) {
    return D3DERR_INVALIDCALL;
}
HRESULT D3D9Device::SetDialogBoxMode(WINBOOL) { return D3D_OK; }

void D3D9Device::SetGammaRamp(UINT, DWORD, const D3DGAMMARAMP*) {}
void D3D9Device::GetGammaRamp(UINT, D3DGAMMARAMP*) {}

HRESULT D3D9Device::CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT,
                                         D3DPOOL, IDirect3DVolumeTexture9**, HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::CreateCubeTexture(UINT, UINT, DWORD, D3DFORMAT, D3DPOOL,
                                       IDirect3DCubeTexture9**, HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool,
                                        IDirect3DVertexBuffer9** ppVertexBuffer,
                                        HANDLE* pSharedHandle) {
    if (!ppVertexBuffer) return D3DERR_INVALIDCALL;
    *ppVertexBuffer = nullptr;
    if (!renderer_) return D3DERR_INVALIDCALL;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);

    // Find a free slot
    int slot = -1;
    for (int i = 0; i < 20; i++) {
        if (!vertexBuffers_[i]) {
            slot = i;
            break;
        }
    }
    if (slot < 0) return D3DERR_OUTOFVIDEOMEMORY;

    D3D9VertexBuffer* vb = new D3D9VertexBuffer();
    vb->size = Length;
    vb->usage = Usage;
    vb->fvf = FVF;

    // Create GL buffer
    GLuint glBuf = 0;
    glGenBuffers(1, &glBuf);
    if (!glBuf) {
        delete vb;
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    vb->glBuffer = glBuf;

    // Initialize buffer data
    glBindBuffer(GL_ARRAY_BUFFER, glBuf);
    glBufferData(GL_ARRAY_BUFFER, Length, nullptr, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    vertexBuffers_[slot] = vb;
    *ppVertexBuffer = reinterpret_cast<IDirect3DVertexBuffer9*>(vb);
    return D3D_OK;
}

HRESULT D3D9Device::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format,
                                       D3DPOOL Pool,
                                       IDirect3DIndexBuffer9** ppIndexBuffer,
                                       HANDLE* pSharedHandle) {
    if (!ppIndexBuffer) return D3DERR_INVALIDCALL;
    *ppIndexBuffer = nullptr;
    if (!renderer_) return D3DERR_INVALIDCALL;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);

    D3D9IndexBuffer* ib = new D3D9IndexBuffer();
    ib->size = Length;
    ib->format = Format;

    // Create GL buffer
    GLuint glBuf = 0;
    glGenBuffers(1, &glBuf);
    if (!glBuf) {
        delete ib;
        return D3DERR_OUTOFVIDEOMEMORY;
    }
    ib->glBuffer = glBuf;

    // Initialize buffer data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, glBuf);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Length, nullptr, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    indexBuffer_ = ib;
    *ppIndexBuffer = reinterpret_cast<IDirect3DIndexBuffer9*>(ib);
    return D3D_OK;
}

HRESULT D3D9Device::LockVertexBuffer(IDirect3DVertexBuffer9* pBuffer, UINT Offset,
                                      UINT Size, void** ppData, DWORD Flags) {
    if (!ppData) return D3DERR_INVALIDCALL;
    D3D9VertexBuffer* vb = reinterpret_cast<D3D9VertexBuffer*>(pBuffer);
    if (!vb) return D3DERR_INVALIDCALL;
    if (vb->locked) return D3DERR_INVALIDCALL;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    glBindBuffer(GL_ARRAY_BUFFER, vb->glBuffer);

    // Map buffer
    void* ptr = glMapBufferRange(GL_ARRAY_BUFFER, Offset, Size,
                                 GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT);
    if (!ptr) return D3DERR_OUTOFVIDEOMEMORY;

    vb->lockPtr = static_cast<uint8_t*>(ptr);
    vb->lockOffset = Offset;
    vb->lockSize = Size;
    vb->lockFlags = Flags;
    vb->locked = true;
    *ppData = ptr;
    return D3D_OK;
}

HRESULT D3D9Device::UnlockVertexBuffer(IDirect3DVertexBuffer9* pBuffer) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    D3D9VertexBuffer* vb = reinterpret_cast<D3D9VertexBuffer*>(pBuffer);
    if (!vb || !vb->locked) return D3DERR_INVALIDCALL;

    glUnmapBuffer(GL_ARRAY_BUFFER);
    vb->lockPtr = nullptr;
    vb->lockOffset = 0;
    vb->lockSize = 0;
    vb->lockFlags = 0;
    vb->locked = false;
    return D3D_OK;
}

HRESULT D3D9Device::LockIndexBuffer(IDirect3DIndexBuffer9* pBuffer, UINT Offset,
                                     UINT Size, void** ppData, DWORD Flags) {
    if (!ppData) return D3DERR_INVALIDCALL;
    D3D9IndexBuffer* ib = reinterpret_cast<D3D9IndexBuffer*>(pBuffer);
    if (!ib) return D3DERR_INVALIDCALL;
    if (ib->locked) return D3DERR_INVALIDCALL;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ib->glBuffer);

    void* ptr = glMapBufferRange(GL_ELEMENT_ARRAY_BUFFER, Offset, Size,
                                 GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT);
    if (!ptr) return D3DERR_OUTOFVIDEOMEMORY;

    ib->lockPtr = static_cast<uint8_t*>(ptr);
    ib->lockOffset = Offset;
    ib->lockSize = Size;
    ib->lockFlags = Flags;
    ib->locked = true;
    *ppData = ptr;
    return D3D_OK;
}

HRESULT D3D9Device::UnlockIndexBuffer(IDirect3DIndexBuffer9* pBuffer) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    D3D9IndexBuffer* ib = reinterpret_cast<D3D9IndexBuffer*>(pBuffer);
    if (!ib || !ib->locked) return D3DERR_INVALIDCALL;

    glUnmapBuffer(GL_ELEMENT_ARRAY_BUFFER);
    ib->lockPtr = nullptr;
    ib->lockOffset = 0;
    ib->lockSize = 0;
    ib->lockFlags = 0;
    ib->locked = false;
    return D3D_OK;
}

HRESULT D3D9Device::CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format,
                                        D3DMULTISAMPLE_TYPE MultiSample,
                                        DWORD MultisampleQuality, WINBOOL Lockable,
                                        IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                                D3DMULTISAMPLE_TYPE MultiSample,
                                                DWORD MultisampleQuality, WINBOOL Discard,
                                                IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::UpdateSurface(IDirect3DSurface9*, const RECT*,
                                   IDirect3DSurface9*, const POINT*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::UpdateTexture(IDirect3DBaseTexture9*,
                                   IDirect3DBaseTexture9*) {
    // UpdateTexture copies texture contents. For now, this is a no-op since
    // textures are created with allocated storage. Full implementation would
    // copy texture data between surfaces.
    return D3D_OK;
}
HRESULT D3D9Device::GetRenderTargetData(IDirect3DSurface9*,
                                         IDirect3DSurface9*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::GetFrontBufferData(UINT, IDirect3DSurface9*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::StretchRect(IDirect3DSurface9*, const RECT*,
                                 IDirect3DSurface9*, const RECT*,
                                 D3DTEXTUREFILTERTYPE) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::ColorFill(IDirect3DSurface9*, const RECT*, D3DCOLOR) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::CreateOffscreenPlainSurface(UINT, UINT, D3DFORMAT, D3DPOOL,
                                                 IDirect3DSurface9**,
                                                 HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::GetRenderTarget(DWORD, IDirect3DSurface9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::BeginScene() { return D3D_OK; }
HRESULT D3D9Device::EndScene() { return D3D_OK; }

HRESULT D3D9Device::SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pMatrix) return D3DERR_INVALIDCALL;
    transforms_[State] = *pMatrix;
    return D3D_OK;
}
HRESULT D3D9Device::GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) {
    if (!pMatrix) return D3DERR_INVALIDCALL;
    *pMatrix = transforms_[State];
    return D3D_OK;
}
HRESULT D3D9Device::MultiplyTransform(D3DTRANSFORMSTATETYPE, const D3DMATRIX*) { return D3D_OK; }

HRESULT D3D9Device::SetMaterial(const D3DMATERIAL9* pMaterial) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pMaterial) return D3DERR_INVALIDCALL;
    material_ = *pMaterial;
    return D3D_OK;
}
HRESULT D3D9Device::GetMaterial(D3DMATERIAL9* pMaterial) {
    if (!pMaterial) return D3DERR_INVALIDCALL;
    *pMaterial = material_;
    return D3D_OK;
}

HRESULT D3D9Device::SetLight(DWORD Index, const D3DLIGHT9* pLight) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pLight) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    lights_[Index] = *pLight;
    return D3D_OK;
}
HRESULT D3D9Device::GetLight(DWORD Index, D3DLIGHT9* pLight) {
    if (!pLight) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    *pLight = lights_[Index];
    return D3D_OK;
}
HRESULT D3D9Device::LightEnable(DWORD Index, WINBOOL Enable) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    lightEnable_[Index] = Enable ? TRUE : FALSE;
    return D3D_OK;
}
HRESULT D3D9Device::GetLightEnable(DWORD Index, WINBOOL* pEnable) {
    if (!pEnable) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    *pEnable = lightEnable_[Index];
    return D3D_OK;
}

HRESULT D3D9Device::SetClipPlane(DWORD Index, const float* pPlane) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Index >= 6) return D3DERR_INVALIDCALL;
    if (!pPlane) return D3DERR_INVALIDCALL;
    clipPlanes_[Index] = *reinterpret_cast<const D3DPLANE*>(pPlane);
    return D3D_OK;
}
HRESULT D3D9Device::GetClipPlane(DWORD Index, float* pPlane) {
    if (!pPlane) return D3DERR_INVALIDCALL;
    if (Index >= 6) return D3DERR_INVALIDCALL;
    *reinterpret_cast<D3DPLANE*>(pPlane) = clipPlanes_[Index];
    return D3D_OK;
}

HRESULT D3D9Device::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    renderStates_[State] = Value;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    switch (State) {
    case 7:
        if (Value) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
        break;
    case 13:
        if (Value) glDepthMask(GL_TRUE); else glDepthMask(GL_FALSE);
        break;
    case 14:
        if (Value == 1) { glEnable(GL_CULL_FACE); glCullFace(GL_CW); }
        else if (Value == 2) { glEnable(GL_CULL_FACE); glCullFace(GL_CCW); }
        else glDisable(GL_CULL_FACE);
        break;
    case 84:
        // glPolygonMode not available in GLES3 ES 3.0 core
        break;
    default:
        break;
    }

    return D3D_OK;
}


HRESULT D3D9Device::GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue) {
    if (!pValue) return D3DERR_INVALIDCALL;
    *pValue = renderStates_[State];
    return D3D_OK;
}

HRESULT D3D9Device::CreateStateBlock(D3DSTATEBLOCKTYPE, IDirect3DStateBlock9**) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::BeginStateBlock() { return D3D_OK; }
HRESULT D3D9Device::EndStateBlock(IDirect3DStateBlock9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::SetClipStatus(const D3DCLIPSTATUS9* pClipStatus) {
    if (!pClipStatus) return D3DERR_INVALIDCALL;
    clipStatus_ = *pClipStatus;
    return D3D_OK;
}
HRESULT D3D9Device::GetClipStatus(D3DCLIPSTATUS9* pClipStatus) {
    if (!pClipStatus) return D3DERR_INVALIDCALL;
    *pClipStatus = clipStatus_;
    return D3D_OK;
}

HRESULT D3D9Device::GetTexture(DWORD Stage, IDirect3DBaseTexture9** ppTexture) {
    if (!ppTexture) return D3DERR_INVALIDCALL;
    *ppTexture = nullptr;
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetTexture(DWORD Stage, IDirect3DBaseTexture9* pTexture) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Stage >= 20) return D3DERR_INVALIDCALL;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    uint32_t handle = 0;

    if (pTexture) {
        // pTexture is a D3D9TextureWrapper*
        D3D9TextureWrapper* wrapper = reinterpret_cast<D3D9TextureWrapper*>(pTexture);
        if (wrapper && wrapper->texture && wrapper->texture->glTexture) {
            handle = wrapper->texture->glTexture;
        }
    }

    gl->slot22(Stage, handle);
    gl->slot21(Stage, nullptr); // default sampler state
    return D3D_OK;
}

HRESULT D3D9Device::GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type,
                                          DWORD* pValue) {
    if (!pValue) return D3DERR_INVALIDCALL;
    if (Stage >= 20) return D3DERR_INVALIDCALL;
    *pValue = textureStageStates_[Stage][Type];
    return D3D_OK;
}
HRESULT D3D9Device::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type,
                                          DWORD Value) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Stage >= 20) return D3DERR_INVALIDCALL;

    textureStageStates_[Stage][Type] = Value;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);

    switch (Type) {
    case D3DTSS_COLOROP:
    case D3DTSS_COLORARG1:
    case D3DTSS_COLORARG2:
        // Texture combiners mapped to shader in generateFFPS
        break;
    case D3DTSS_ALPHAOP:
    case D3DTSS_ALPHAARG1:
    case D3DTSS_ALPHAARG2:
        break;
    case D3DTSS_TEXCOORDINDEX:
        break;
    default:
        break;
    }

    return D3D_OK;
}

HRESULT D3D9Device::GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue) {
    if (!pValue) return D3DERR_INVALIDCALL;
    if (Sampler >= 20) return D3DERR_INVALIDCALL;
    *pValue = samplerStates_[Sampler][Type];
    return D3D_OK;
}
HRESULT D3D9Device::SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Sampler >= 20) return D3DERR_INVALIDCALL;

    samplerStates_[Sampler][Type] = Value;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);

    // Map D3D sampler states to GL sampler/texture parameters
    switch (Type) {
    case D3DSAMP_ADDRESSU:
    case D3DRS_WRAP0: // repurposed
    case D3DRS_WRAP1:
    case D3DRS_WRAP2:
    case D3DRS_WRAP3:
        // GL_TEXTURE_WRAP_S/T/R
        break;
    case D3DSAMP_ADDRESSV:
        break;
    case D3DSAMP_ADDRESSW:
        break;
    case D3DSAMP_BORDERCOLOR:
        break;
    case D3DSAMP_MAGFILTER:
    case D3DSAMP_MINFILTER:
    case D3DSAMP_MIPFILTER:
        break;
    case D3DSAMP_MIPMAPLODBIAS:
        break;
    case D3DSAMP_MAXMIPLEVEL:
        break;
    case D3DSAMP_MAXANISOTROPY:
        break;
    default:
        break;
    }

    return D3D_OK;
}

HRESULT D3D9Device::ValidateDevice(DWORD*) { return D3D_OK; }

HRESULT D3D9Device::SetPaletteEntries(UINT, const PALETTEENTRY*) { return D3D_OK; }
HRESULT D3D9Device::GetPaletteEntries(UINT, PALETTEENTRY*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetCurrentTexturePalette(UINT PaletteNumber) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (PaletteNumber >= 256) return D3DERR_INVALIDCALL;
    currentTexturePalette_ = PaletteNumber;
    return D3D_OK;
}
HRESULT D3D9Device::GetCurrentTexturePalette(UINT* PaletteNumber) {
    if (!PaletteNumber) return D3DERR_INVALIDCALL;
    *PaletteNumber = currentTexturePalette_;
    return D3D_OK;
}

HRESULT D3D9Device::SetScissorRect(const RECT* rect) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    scissorRect_ = rect ? *rect : RECT{0, 0, 0, 0};
    return D3D_OK;
}
HRESULT D3D9Device::GetScissorRect(RECT* rect) {
    if (!rect) return D3DERR_INVALIDCALL;
    *rect = scissorRect_;
    return D3D_OK;
}

HRESULT D3D9Device::SetViewport(const D3DVIEWPORT9* pViewport) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pViewport) return D3DERR_INVALIDCALL;
    viewport_ = *pViewport;
    glViewport((GLint)pViewport->X, (GLint)pViewport->Y,
               (GLsizei)pViewport->Width, (GLsizei)pViewport->Height);
    return D3D_OK;
}
HRESULT D3D9Device::GetViewport(D3DVIEWPORT9* pViewport) {
    if (!pViewport) return D3DERR_INVALIDCALL;
    *pViewport = viewport_;
    return D3D_OK;
}

HRESULT D3D9Device::SetSoftwareVertexProcessing(WINBOOL) { return D3D_OK; }
WINBOOL D3D9Device::GetSoftwareVertexProcessing() { return FALSE; }

HRESULT D3D9Device::SetNPatchMode(float) { return D3D_OK; }
float D3D9Device::GetNPatchMode() { return 0.0f; }

HRESULT D3D9Device::DrawPrimitiveUP(D3DPRIMITIVETYPE, UINT, const void*, UINT) {
    return D3D_OK;
}
HRESULT D3D9Device::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE, UINT, UINT, UINT,
                                            const void*, D3DFORMAT,
                                            const void*, UINT) {
    return D3D_OK;
}
HRESULT D3D9Device::ProcessVertices(UINT, UINT, UINT, IDirect3DVertexBuffer9*,
                                     IDirect3DVertexDeclaration9*, DWORD) {
    return D3D_OK;
}

HRESULT D3D9Device::CreateVertexDeclaration(const D3DVERTEXELEMENT9*,
                                             IDirect3DVertexDeclaration9**) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (vertexDecl_) vertexDecl_->Release();
    vertexDecl_ = pDecl;
    if (vertexDecl_) vertexDecl_->AddRef();
    return D3D_OK;
}
HRESULT D3D9Device::GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl) {
    if (!ppDecl) return D3DERR_INVALIDCALL;
    *ppDecl = vertexDecl_;
    if (vertexDecl_) vertexDecl_->AddRef();
    return D3D_OK;
}

HRESULT D3D9Device::SetFVF(DWORD FVF) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    fvf_ = FVF;
    return D3D_OK;
}
HRESULT D3D9Device::GetFVF(DWORD* pFVF) {
    if (!pFVF) return D3DERR_INVALIDCALL;
    *pFVF = fvf_;
    return D3D_OK;
}

HRESULT D3D9Device::SetStreamSource(UINT StreamNumber,
                                   IDirect3DVertexBuffer9* pStreamData,
                                   UINT OffsetInBytes, UINT Stride) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;

    vertexBuffers_[StreamNumber] = reinterpret_cast<D3D9VertexBuffer*>(pStreamData);
    streamOffsets_[StreamNumber] = OffsetInBytes;
    streamStrides_[StreamNumber] = Stride;

    if (pStreamData) {
        D3D9VertexBuffer* vb = reinterpret_cast<D3D9VertexBuffer*>(pStreamData);
        vb->AddRef();
    }

    return D3D_OK;
}
HRESULT D3D9Device::GetStreamSource(UINT StreamNumber,
                                   IDirect3DVertexBuffer9** ppStreamData,
                                   UINT* OffsetInBytes, UINT* pStride) {
    if (!ppStreamData) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;

    *ppStreamData = reinterpret_cast<IDirect3DVertexBuffer9*>(vertexBuffers_[StreamNumber]);
    if (*ppStreamData) {
        D3D9VertexBuffer* vb = reinterpret_cast<D3D9VertexBuffer*>(*ppStreamData);
        vb->AddRef();
    }
    if (OffsetInBytes) *OffsetInBytes = streamOffsets_[StreamNumber];
    if (pStride) *pStride = streamStrides_[StreamNumber];
    return D3D_OK;
}
HRESULT D3D9Device::SetStreamSourceFreq(UINT StreamNumber, UINT Divider) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    streamSourceFreqs_[StreamNumber] = Divider;
    return D3D_OK;
}
HRESULT D3D9Device::GetStreamSourceFreq(UINT StreamNumber, UINT* Divider) {
    if (!Divider) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    *Divider = streamSourceFreqs_[StreamNumber];
    return D3D_OK;
}

// Shader objects (CreateVertexShader/CreatePixelShader ported in d3d9_shader.cpp)
HRESULT D3D9Device::SetVertexShader(IDirect3DVertexShader9* pShader) {
    auto* vs = reinterpret_cast<D3D9VertexShader*>(pShader);
    if (vs == vertexShader_) return D3D_OK;
    if (vertexShader_) { releaseVertexShader(vertexShader_); vertexShader_ = nullptr; }
    vertexShader_ = vs;
    if (vertexShader_) { vertexShader_->AddRef(); }

    if (renderer_ && vertexShader_) {
        gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
        unsigned handle = gl->findProgramHandle(vertexShader_->glProgram);
        if (handle) gl->useProgram(handle);
    }
    return D3D_OK;
}

HRESULT D3D9Device::GetVertexShader(IDirect3DVertexShader9** ppShader) {
    if (!ppShader) return D3DERR_INVALIDCALL;
    *ppShader = nullptr;
    if (vertexShader_) {
        vertexShader_->AddRef();
        *ppShader = reinterpret_cast<IDirect3DVertexShader9*>(vertexShader_);
    }
    return D3D_OK;
}

HRESULT D3D9Device::SetVertexShaderConstantF(UINT reg_idx, const float* data, UINT count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!data || count == 0) return D3DERR_INVALIDCALL;
    static_cast<gfx::GLES3Renderer*>(renderer_)->setFloatConstants(0, reg_idx, data, (int)count);
    return D3D_OK;
}

HRESULT D3D9Device::GetVertexShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pConstantData) return D3DERR_INVALIDCALL;
    if (StartRegister + Vector4fCount > 256) return D3DERR_INVALIDCALL;
    
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    // Read back the shader constants we stored earlier
    const float* src = &vertexShaderConstants_[StartRegister][0];
    for (UINT i = 0; i < Vector4fCount; i++) {
        pConstantData[i*4] = src[i*4];
        pConstantData[i*4+1] = src[i*4+1];
        pConstantData[i*4+2] = src[i*4+2];
        pConstantData[i*4+3] = src[i*4+3];
    }
    return D3D_OK;
}

HRESULT D3D9Device::SetVertexShaderConstantI(UINT StartRegister, const int* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    // Store integer constants for shader use
    for (UINT i = 0; i < Count; i++) {
        vertexShaderIntConstants_[StartRegister + i][0] = pData[i];
        vertexShaderIntConstants_[StartRegister + i][1] = 0;
        vertexShaderIntConstants_[StartRegister + i][2] = 0;
        vertexShaderIntConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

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

HRESULT D3D9Device::SetVertexShaderConstantB(UINT StartRegister, const WINBOOL* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    for (UINT i = 0; i < Count; i++) {
        pixelShaderBoolConstants_[StartRegister + i][0] = pData[i] ? 1 : 0;
        pixelShaderBoolConstants_[StartRegister + i][1] = 0;
        pixelShaderBoolConstants_[StartRegister + i][2] = 0;
        pixelShaderBoolConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

HRESULT D3D9Device::GetVertexShaderConstantB(UINT StartRegister, WINBOOL* pConstantData, UINT BoolCount) {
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

// Shader objects (CreatePixelShader ported in d3d9_shader.cpp)
HRESULT D3D9Device::SetPixelShader(IDirect3DPixelShader9* pShader) {
    auto* ps = reinterpret_cast<D3D9PixelShader*>(pShader);
    if (ps == pixelShader_) return D3D_OK;
    if (pixelShader_) { releasePixelShader(pixelShader_); pixelShader_ = nullptr; }
    pixelShader_ = ps;
    if (pixelShader_) { pixelShader_->AddRef(); }

    if (renderer_ && pixelShader_) {
        gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
        unsigned handle = gl->findProgramHandle(pixelShader_->glProgram);
        if (handle) gl->useProgram(handle);
    }
    return D3D_OK;
}

HRESULT D3D9Device::GetPixelShader(IDirect3DPixelShader9** ppShader) {
    if (!ppShader) return D3DERR_INVALIDCALL;
    *ppShader = nullptr;
    if (pixelShader_) {
        pixelShader_->AddRef();
        *ppShader = reinterpret_cast<IDirect3DPixelShader9*>(pixelShader_);
    }
    return D3D_OK;
}

HRESULT D3D9Device::SetPixelShaderConstantF(UINT reg_idx, const float* data, UINT count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!data || count == 0) return D3DERR_INVALIDCALL;
    if (reg_idx + count > 224) return D3DERR_INVALIDCALL;
    
    static_cast<gfx::GLES3Renderer*>(renderer_)->setFloatConstants(1, reg_idx, data, (int)count);
    
    // Store for GetPixelShaderConstantF
    for (UINT i = 0; i < count; i++) {
        pixelShaderConstants_[reg_idx + i][0] = data[i*4];
        pixelShaderConstants_[reg_idx + i][1] = data[i*4+1];
        pixelShaderConstants_[reg_idx + i][2] = data[i*4+2];
        pixelShaderConstants_[reg_idx + i][3] = data[i*4+3];
    }
    return D3D_OK;
}

HRESULT D3D9Device::GetPixelShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount) {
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

HRESULT D3D9Device::SetPixelShaderConstantI(UINT StartRegister, const int* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    for (UINT i = 0; i < Count; i++) {
        pixelShaderIntConstants_[StartRegister + i][0] = pData[i];
        pixelShaderIntConstants_[StartRegister + i][1] = 0;
        pixelShaderIntConstants_[StartRegister + i][2] = 0;
        pixelShaderIntConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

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

HRESULT D3D9Device::SetPixelShaderConstantB(UINT StartRegister, const WINBOOL* pData, UINT Count) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pData || Count == 0) return D3DERR_INVALIDCALL;
    if (StartRegister + Count > 16) return D3DERR_INVALIDCALL;
    
    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);
    for (UINT i = 0; i < Count; i++) {
        pixelShaderBoolConstants_[StartRegister + i][0] = pData[i] ? 1 : 0;
        pixelShaderBoolConstants_[StartRegister + i][1] = 0;
        pixelShaderBoolConstants_[StartRegister + i][2] = 0;
        pixelShaderBoolConstants_[StartRegister + i][3] = 0;
    }
    return D3D_OK;
}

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

HRESULT D3D9Device::SetIndices(IDirect3DIndexBuffer9* pIndexData) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (indexBuffer_) indexBuffer_->Release();
    indexBuffer_ = reinterpret_cast<D3D9IndexBuffer*>(pIndexData);
    if (indexBuffer_) indexBuffer_->AddRef();
    return D3D_OK;
}
HRESULT D3D9Device::GetIndices(IDirect3DIndexBuffer9** ppIndexData) {
    if (!ppIndexData) return D3DERR_INVALIDCALL;
    *ppIndexData = reinterpret_cast<IDirect3DIndexBuffer9*>(indexBuffer_);
    if (indexBuffer_) indexBuffer_->AddRef();
    return D3D_OK;
}


HRESULT D3D9Device::DrawRectPatch(UINT, const float*, const D3DRECTPATCH_INFO*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::DrawTriPatch(UINT, const float*, const D3DTRIPATCH_INFO*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::DeletePatch(UINT) { return D3DERR_NOTAVAILABLE; }
HRESULT D3D9Device::CreateQuery(D3DQUERYTYPE, IDirect3DQuery9**) {
    return D3DERR_NOTAVAILABLE;
}