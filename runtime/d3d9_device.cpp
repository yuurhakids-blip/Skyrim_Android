// runtime/d3d9_device.cpp — Ported IDirect3D9 and IDirect3DDevice9 implementation
#include "d3d9_device.h"
#include "gfx/gles3_renderer.h"
#include "rt.h"
#include <cstring>
#include <cstdlib>
#include <algorithm>

extern "C" {
void* platform_window();
void SDL_GetWindowSize(void* window, int* w, int* h);
}

namespace {
    gfx::Renderer* get_or_create_renderer(int* outW, int* outH) {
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
    if (val == 0) {
        delete this;
    }
    return val;
}

HRESULT D3D9SwapChain::Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion, DWORD dwFlags) {
    (void)pSourceRect; (void)pDestRect; (void)hDestWindowOverride; (void)pDirtyRegion; (void)dwFlags;
    return D3D_OK;
}

HRESULT D3D9SwapChain::GetFrontBufferData(IDirect3DSurface9* pDestSurface) {
    (void)pDestSurface;
    return D3DERR_INVALIDCALL;
}

HRESULT D3D9SwapChain::GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer) {
    (void)iBackBuffer; (void)Type;
    if (!ppBackBuffer) return E_POINTER;
    *ppBackBuffer = nullptr;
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
    if (val == 0) {
        delete this;
    }
    return val;
}

HRESULT D3D9Root::RegisterSoftwareDevice(void* pInitializeFunction) {
    (void)pInitializeFunction;
    return D3D_OK;
}

UINT D3D9Root::GetAdapterCount() {
    return 1;
}

HRESULT D3D9Root::GetAdapterIdentifier(UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier) {
    if (Adapter != 0 || !pIdentifier) return D3DERR_INVALIDCALL;
    (void)Flags;
    std::memset(pIdentifier, 0, sizeof(*pIdentifier));
    std::strncpy(pIdentifier->Driver, "gles3", sizeof(pIdentifier->Driver) - 1);
    
    int dummyW, dummyH;
    gfx::Renderer* ren = get_or_create_renderer(&dummyW, &dummyH);
    if (ren && ren->driverInfo()) {
        std::strncpy(pIdentifier->Description, ren->driverInfo() + 0x40, sizeof(pIdentifier->Description) - 1);
    }
    std::strncpy(pIdentifier->DeviceName, "\\\\.\\DISPLAY1", sizeof(pIdentifier->DeviceName) - 1);
    std::memcpy(&pIdentifier->DeviceIdentifier, "GYKS", 4);
    pIdentifier->WHQLLevel = 1;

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

HRESULT D3D9Root::EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode) {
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

HRESULT D3D9Root::CheckDeviceType(UINT iAdapter, D3DDEVTYPE DevType, D3DFORMAT DisplayFormat, D3DFORMAT BackBufferFormat, WINBOOL bWindowed) {
    (void)iAdapter; (void)DisplayFormat; (void)BackBufferFormat; (void)bWindowed;
    if (DevType != D3DDEVTYPE_HAL) return D3DERR_NOTAVAILABLE;
    return D3D_OK;
}

HRESULT D3D9Root::CheckDeviceFormat(UINT iAdapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage, D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) {
    (void)iAdapter; (void)DeviceType; (void)AdapterFormat;
    if (CheckFormat == 0x5a534552) { // "RESZ"
        return (RType == D3DRTYPE_SURFACE && !std::getenv("GFX_NO_RESZ")) ? D3D_OK : D3DERR_NOTAVAILABLE;
    }
    int dummyW, dummyH;
    gfx::Renderer* ren = get_or_create_renderer(&dummyW, &dummyH);
    if (!ren) return D3DERR_NOTAVAILABLE;

    bool valid = ren->formatIsValid(CheckFormat, (Usage & 3) != 0, 0);
    return valid ? D3D_OK : D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Root::CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat, WINBOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType, DWORD* pQualityLevels) {
    (void)Adapter; (void)DeviceType; (void)SurfaceFormat; (void)Windowed;
    if (pQualityLevels) *pQualityLevels = 1;
    return (MultiSampleType == D3DMULTISAMPLE_NONE) ? D3D_OK : D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Root::CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat) {
    (void)Adapter; (void)DeviceType; (void)AdapterFormat; (void)RenderTargetFormat;
    if (gfx::formatIsDepth(DepthStencilFormat)) {
        return D3D_OK;
    }
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Root::CheckDeviceFormatConversion(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SourceFormat, D3DFORMAT TargetFormat) {
    (void)Adapter; (void)DeviceType; (void)SourceFormat; (void)TargetFormat;
    return D3D_OK;
}

HRESULT D3D9Root::GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps) {
    if (Adapter != 0 || DeviceType != D3DDEVTYPE_HAL || !pCaps) return D3DERR_INVALIDCALL;
    int dummyW, dummyH;
    gfx::Renderer* ren = get_or_create_renderer(&dummyW, &dummyH);
    if (!ren) return D3DERR_NOTAVAILABLE;

    std::memset(pCaps, 0, sizeof(*pCaps));
    pCaps->DeviceType = D3DDEVTYPE_HAL;
    pCaps->AdapterOrdinal = 0;
    
    const char* info = ren->driverInfo();
    if (info) {
        int v1 = *(const int*)(info + 0x120);
        pCaps->MaxTextureWidth = std::clamp(v1 > 0 ? v1 : 4096, 0x1000, 0x4000);
        pCaps->MaxTextureHeight = pCaps->MaxTextureWidth;
        pCaps->MaxVolumeExtent = pCaps->MaxTextureWidth;

        float f1 = *(const float*)(info + 0x13c);
        pCaps->MaxVertexW = f1 > 0.0f ? f1 : 10.0f;

        int v2 = *(const int*)(info + 0x134);
        pCaps->MaxAnisotropy = (v2 < 1 || v2 > 0xff) ? 16 : v2;

        int v3 = *(const int*)(info + 0x12c);
        pCaps->MaxTextureAspectRatio = (v3 < 2 || v3 > 4) ? 4 : v3;

        pCaps->RasterCaps = gfx::glslClipMode() ? 6 : 0;
    } else {
        pCaps->MaxTextureWidth = 4096;
        pCaps->MaxTextureHeight = 4096;
        pCaps->MaxVertexW = 10.0f;
        pCaps->MaxAnisotropy = 16;
        pCaps->MaxTextureAspectRatio = 4;
    }
    return D3D_OK;
}

HMONITOR D3D9Root::GetAdapterMonitor(UINT Adapter) {
    (void)Adapter;
    return (HMONITOR)0x00010001;
}

HRESULT D3D9Root::CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DDevice9** ppReturnedDeviceInterface) {
    if (!pPresentationParameters || !ppReturnedDeviceInterface) return D3DERR_INVALIDCALL;
    *ppReturnedDeviceInterface = nullptr;

    LOG("startup: graphics: CreateDevice %ux%u, windowed %d", pPresentationParameters->BackBufferWidth, pPresentationParameters->BackBufferHeight, (int)pPresentationParameters->Windowed);

    int curW = 1280, curH = 720;
    gfx::Renderer* ren = get_or_create_renderer(&curW, &curH);
    if (!ren) return D3DERR_NOTAVAILABLE;

    int surfW = 0, surfH = 0;
    ren->getSurfaceSize(&surfW, &surfH);
    UINT w = pPresentationParameters->BackBufferWidth ? pPresentationParameters->BackBufferWidth : (surfW ? surfW : curW);
    UINT h = pPresentationParameters->BackBufferHeight ? pPresentationParameters->BackBufferHeight : (surfH ? surfH : curH);

    if (surfW && surfH && (w != (UINT)surfW || h != (UINT)surfH)) {
        if (!ren->checkSurfaceSize(w, h)) {
            // Surface mismatch handled or accepted per F21
        }
    }

    pPresentationParameters->BackBufferWidth = w;
    pPresentationParameters->BackBufferHeight = h;
    if (pPresentationParameters->BackBufferCount == 0) pPresentationParameters->BackBufferCount = 1;
    if (pPresentationParameters->BackBufferFormat == 0) pPresentationParameters->BackBufferFormat = (D3DFORMAT)0x16;

    gfx::programCacheStart(ren);
    if (std::getenv("GFX_SHADER_PRELOAD")) {
        int threads = 4;
        gfx::preloadShaders(ren, g_game_dir, threads);
    }

    D3D9Device* dev = new D3D9Device(this, ren, *pPresentationParameters, BehaviorFlags);
    LOG("startup: graphics: device created (%dx%d); the game loads its data next", (int)w, (int)h);
    *ppReturnedDeviceInterface = dev;
    return D3D_OK;
}

IDirect3D9* D3D9Create9() {
    LOG("D3D9: host implementation on OpenGL ES 3.0\n");
    return new D3D9Root();
}

// ---------------------------------------------------------------------------
// D3D9Device Implementation
// ---------------------------------------------------------------------------

D3D9Device::D3D9Device(IDirect3D9* d3d, gfx::Renderer* renderer, const D3DPRESENT_PARAMETERS& pp, DWORD behaviorFlags)
    : refCount_(1), d3d_(d3d), renderer_(renderer), pp_(pp), behaviorFlags_(behaviorFlags) {
    if (d3d_) d3d_->AddRef();
    std::memset(&creationParams_, 0, sizeof(creationParams_));
    creationParams_.AdapterOrdinal = 0;
    creationParams_.DeviceType = D3DDEVTYPE_HAL;
    creationParams_.hFocusWindow = (HWND)0x00010010;
    creationParams_.BehaviorFlags = behaviorFlags_;
}

D3D9Device::~D3D9Device() {
    if (swapChain_) {
        swapChain_->Release();
        swapChain_ = nullptr;
    }
    if (d3d_) {
        d3d_->Release();
    }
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
    if (val == 0) {
        delete this;
    }
    return val;
}

HRESULT D3D9Device::TestCooperativeLevel() {
    return (HRESULT)0x80000000;
}

UINT D3D9Device::GetAvailableTextureMem() {
    return 1024 * 1024 * 1024;
}

HRESULT D3D9Device::EvictManagedResources() {
    return D3D_OK;
}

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
    pMode->Width = pp_.BackBufferWidth;
    pMode->Height = pp_.BackBufferHeight;
    pMode->RefreshRate = 60;
    pMode->Format = pp_.BackBufferFormat;
    return D3D_OK;
}

HRESULT D3D9Device::GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) {
    if (!pParameters) return D3DERR_INVALIDCALL;
    std::memcpy(pParameters, &creationParams_, sizeof(creationParams_));
    return D3D_OK;
}

HRESULT D3D9Device::SetCursorProperties(UINT XHotSpot, UINT YHotSpot, IDirect3DSurface9* pCursorBitmap) {
    (void)XHotSpot; (void)YHotSpot; (void)pCursorBitmap;
    return D3D_OK;
}

void D3D9Device::SetCursorPosition(int X, int Y, DWORD Flags) {
    (void)X; (void)Y; (void)Flags;
}

WINBOOL D3D9Device::ShowCursor(WINBOOL bShow) {
    (void)bShow;
    return TRUE;
}

HRESULT D3D9Device::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain9** ppSwapChain) {
    (void)pPresentationParameters;
    if (ppSwapChain) *ppSwapChain = nullptr;
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::GetSwapChain(UINT iSwapChain, IDirect3DSwapChain9** ppSwapChain) {
    if (iSwapChain != 0 || !ppSwapChain) {
        if (ppSwapChain) *ppSwapChain = nullptr;
        return D3DERR_INVALIDCALL;
    }
    if (!swapChain_) {
        swapChain_ = new D3D9SwapChain(this);
    } else {
        swapChain_->AddRef();
    }
    *ppSwapChain = swapChain_;
    return D3D_OK;
}

UINT D3D9Device::GetNumberOfSwapChains() {
    return 1;
}

HRESULT D3D9Device::Reset(D3DPRESENT_PARAMETERS* pPresentationParameters) {
    if (!pPresentationParameters) return D3DERR_INVALIDCALL;
    pp_ = *pPresentationParameters;
    return D3D_OK;
}

HRESULT D3D9Device::Present(const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion) {
    (void)pSourceRect; (void)pDestRect; (void)hDestWindowOverride; (void)pDirtyRegion;
    return D3D_OK;
}

HRESULT D3D9Device::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer) {
    (void)iSwapChain; (void)iBackBuffer; (void)Type;
    if (!ppBackBuffer) return E_POINTER;
    *ppBackBuffer = nullptr;
    return D3D_OK;
}
