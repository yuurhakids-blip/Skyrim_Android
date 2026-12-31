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
    if (val == 0) {
        delete this;
    }
    return val;
}

HRESULT D3D9Root::RegisterSoftwareDevice(void* pInitializeFunction) {
    (void)pInitializeFunction;
    return D3D_OK;  // stub 0789f4fc returns 0
}

UINT D3D9Root::GetAdapterCount() {
    return 1;  // 078c8454 returns 1
}

HRESULT D3D9Root::GetAdapterIdentifier(UINT Adapter, DWORD Flags,
                                        D3DADAPTER_IDENTIFIER9* pIdentifier) {
    if (Adapter != 0 || !pIdentifier) return D3DERR_INVALIDCALL;
    (void)Flags;

    gfx::Renderer* ren = get_or_create_renderer(nullptr, nullptr);

    // memset(out+0x1f8, 0, 600)
    std::memset(reinterpret_cast<char*>(pIdentifier) + 0x1f8, 0, 600);

    // strncpy(out, "gles3", 0x1ff)
    std::strncpy(pIdentifier->Driver, "gles3",
                 sizeof(pIdentifier->Driver) - 1);
    pIdentifier->Driver[sizeof(pIdentifier->Driver) - 1] = '\0';

    // if renderer: strncpy(out+0x200, driverInfo+0x40, 0x1ff)
    if (ren && ren->driverInfo()) {
        std::strncpy(pIdentifier->Description, ren->driverInfo() + 0x40,
                     sizeof(pIdentifier->Description) - 1);
        pIdentifier->Description[sizeof(pIdentifier->Description) - 1] = '\0';
    }

    // out+0x400..+0x41f <- "\\.\DISPLAY1\0" (overlapping 8B stores)
    std::strncpy(pIdentifier->DeviceName, "\\\\.\\DISPLAY1",
                 sizeof(pIdentifier->DeviceName) - 1);
    pIdentifier->DeviceName[sizeof(pIdentifier->DeviceName) - 1] = '\0';

    // out[0x438..0x43b] = "GYKS"
    std::memcpy(&pIdentifier->DriverVersion, "GYKS", 4);

    // out[0x448] = 1, out[0x449..0x44b] = 0
    pIdentifier->WHQLLevel = 1;

    // out[1099] = 0 (null terminator)
    reinterpret_cast<char*>(pIdentifier)[1099] = '\0';

    // GFX_NO_RESZ guard: static = getenv("GFX_NO_RESZ") == NULL
    if (!std::getenv("GFX_NO_RESZ")) {
        // out[0x428..0x42b] = 86 80 00 00 (VendorId 0x8086, Intel)
        pIdentifier->VendorId = 0x8086;
        pIdentifier->DeviceId = 0x0116;
    }
    return D3D_OK;
}

UINT D3D9Root::GetAdapterModeCount(UINT Adapter, D3DFORMAT Format) {
    (void)Format;
    if (Adapter != 0) return 0;
    return 1;  // 078c8454 returns 1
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
    pMode->Format = Format;  // format = arg3 (standard Format), passthrough
    return D3D_OK;
}

HRESULT D3D9Root::GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode) {
    // Tail-calls slot 7 EnumAdapterModes(this, 0, 0x16, 0, pMode)
    return EnumAdapterModes(Adapter, (D3DFORMAT)0x16, 0, pMode);
}

HRESULT D3D9Root::CheckDeviceType(UINT iAdapter, D3DDEVTYPE DevType,
                                   D3DFORMAT DisplayFormat, D3DFORMAT BackBufferFormat,
                                   WINBOOL bWindowed) {
    (void)iAdapter; (void)DisplayFormat; (void)BackBufferFormat; (void)bWindowed;
    if (DevType != D3DDEVTYPE_HAL) return D3DERR_NOTAVAILABLE;
    return D3D_OK;  // 0 iff DevType==1 else NOTAVAILABLE
}

HRESULT D3D9Root::CheckDeviceFormat(UINT iAdapter, D3DDEVTYPE DeviceType,
                                     D3DFORMAT AdapterFormat, DWORD Usage,
                                     D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) {
    (void)iAdapter; (void)DeviceType; (void)AdapterFormat;

    // RESZ magic check
    if (CheckFormat == 0x5a534552u) {  // "RESZ"
        bool reszEnabled = !std::getenv("GFX_NO_RESZ");
        if (reszEnabled && RType == D3DRTYPE_SURFACE) return D3D_OK;
        return D3DERR_NOTAVAILABLE;
    }

    gfx::Renderer* ren = get_or_create_renderer(nullptr, nullptr);
    if (!ren) return D3DERR_NOTAVAILABLE;

    uint8_t internal = 0;
    if (!lookupD3DFormat(CheckFormat, &internal)) return D3DERR_NOTAVAILABLE;

    bool depth = gfx::formatIsDepth(internal);

    // Usage gate 1: (Usage&3)==0 || (((Usage&2)==0) ^ depth)
    if (((Usage & 3) != 0) && !(((Usage & 2) == 0) ^ depth)) {
        return D3DERR_NOTAVAILABLE;
    }

    // Usage bit16: pass only if (byte-3 > 0xfd || formatIsCompressed)
    if ((Usage >> 16) & 1) {
        if (!((internal - 3) > 0xfd || gfx::formatIsCompressed(internal))) {
            return D3DERR_NOTAVAILABLE;
        }
    }

    // Usage bit18: pass only if (byte-3 > 0xfd)
    if ((Usage >> 18) & 1) {
        if (!((internal - 3) > 0xfd)) {
            return D3DERR_NOTAVAILABLE;
        }
    }

    // Usage bit17: pass only if (byte-0x12 > 2 || driverInfo[0x148]!=0)
    if ((Usage >> 17) & 1) {
        const char* info = ren->driverInfo();
        if (!((internal - 0x12) > 2 || (info && info[0x148] != 0))) {
            return D3DERR_NOTAVAILABLE;
        }
    }

    // !(RType==5 && depth)  — RType==5 = D3DRTYPE_CUBETEXTURE
    if (RType == D3DRTYPE_CUBETEXTURE && depth) return D3DERR_NOTAVAILABLE;

    // mode = RType==4 ? 2 : 0  (disassembly R2 0x77c8770: RType==4 -> mode=2, else 0)
    int mode = (RType == D3DRTYPE_VOLUMETEXTURE) ? 2 : 0;

    // slot16: formatIsValid(internal, (Usage&3)!=0, mode)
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
    return D3D_OK;  // stub 0789f4fc returns 0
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
    return (HMONITOR)0;  // reference returns nullptr (mov x0,xzr)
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

    // Phase 2: Call init helpers
    initHelper1_BuildSurfaces(this, &pp);
    initHelper2_ResetState(this);
    initHelper3_BindBackbuffer(this);
}

D3D9Device::~D3D9Device() {
    if (swapChain_) {
        swapChain_->Release();
        swapChain_ = nullptr;
    }
    if (d3d_) {
        d3d_->Release();
    }
    // Release surface resources
    if (bbWrapper_) { releaseWrapper(static_cast<D3D9SurfaceWrapper*>(bbWrapper_)); bbWrapper_ = nullptr; }
    if (dsWrapper_) { releaseWrapper(static_cast<D3D9SurfaceWrapper*>(dsWrapper_)); dsWrapper_ = nullptr; }
    if (bbSurface_) { releaseSurface(static_cast<D3D9Surface*>(bbSurface_)); bbSurface_ = nullptr; }
    if (dsSurface_) { releaseSurface(static_cast<D3D9Surface*>(dsSurface_)); dsSurface_ = nullptr; }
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
    return (HRESULT)0x80000000;  // 078ca9bc
}

UINT D3D9Device::GetAvailableTextureMem() {
    return 0;  // stub
}

HRESULT D3D9Device::EvictManagedResources() {
    return D3D_OK;  // stub
}

HRESULT D3D9Device::GetDirect3D(IDirect3D9** ppD3D9) {
    if (!ppD3D9) return D3DERR_INVALIDCALL;
    *ppD3D9 = d3d_;
    if (d3d_) d3d_->AddRef();
    return S_OK;  // 078ca9c4
}

HRESULT D3D9Device::GetDeviceCaps(D3DCAPS9* pCaps) {
    if (!pCaps || !renderer_) return D3DERR_INVALIDCALL;
    return d3d_->GetDeviceCaps(0, D3DDEVTYPE_HAL, pCaps);  // 078ca9fc
}

HRESULT D3D9Device::GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode) {
    if (iSwapChain != 0 || !pMode) return D3DERR_INVALIDCALL;
    // writes {device+0x20, device+0x24, 60, 0x16}
    uint32_t* dw = reinterpret_cast<uint32_t*>(&pp_);
    pMode->Width = dw[0];
    pMode->Height = dw[1];
    pMode->RefreshRate = 60;
    pMode->Format = D3DFMT_X8R8G8B8;
    return S_OK;  // 078caa44
}

HRESULT D3D9Device::GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) {
    if (!pParameters) return D3DERR_INVALIDCALL;
    pParameters->AdapterOrdinal = creationParams_.AdapterOrdinal;
    pParameters->DeviceType = creationParams_.DeviceType;
    pParameters->hFocusWindow = creationParams_.hFocusWindow;
    pParameters->BehaviorFlags = creationParams_.BehaviorFlags;
    return S_OK;  // 078caa7c
}

// --- Phase-1 stubs (return reference values) ---

HRESULT D3D9Device::SetCursorProperties(UINT, UINT, IDirect3DSurface9*) { return D3D_OK; }
void D3D9Device::SetCursorPosition(int, int, DWORD) {}
WINBOOL D3D9Device::ShowCursor(WINBOOL) { return FALSE; }

HRESULT D3D9Device::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS*,
                                               IDirect3DSwapChain9**) {
    return D3DERR_NOTAVAILABLE;  // 078caaa8
}

HRESULT D3D9Device::GetSwapChain(UINT iSwapChain, IDirect3DSwapChain9** ppSwapChain) {
    if (!ppSwapChain) return D3DERR_INVALIDCALL;
    if (iSwapChain == 0) {
        if (!swapChain_) {
            swapChain_ = new D3D9SwapChain(this);
        }
        if (!swapChain_) return D3DERR_INVALIDCALL;
        swapChain_->AddRef();
        *ppSwapChain = swapChain_;
        return S_OK;  // 078caabc allocates 0x18 swapchain
    }
    *ppSwapChain = nullptr;
    return D3DERR_INVALIDCALL;
}

UINT D3D9Device::GetNumberOfSwapChains() {
    return 1;  // 078c8454 returns 1
}

// --- Phase 2: Core path 1:1 implementations ---

HRESULT D3D9Device::Reset(D3DPRESENT_PARAMETERS* pp) {
    if (!pp) return D3DERR_INVALIDCALL;

    // Call renderer checkSurfaceSize (slot 6)
    if (renderer_ && !renderer_->checkSurfaceSize(pp->BackBufferWidth, pp->BackBufferHeight)) {
        return D3DERR_INVALIDCALL;
    }

    // Update presentation parameters
    pp_ = *pp;
    if (pp_->BackBufferCount == 0) pp_->BackBufferCount = 1;
    if (pp_->BackBufferFormat == D3DFMT_UNKNOWN) pp_->BackBufferFormat = D3DFMT_X8R8G8B8;

    // Rebuild surfaces
    initHelper1_BuildSurfaces(this, pp);
    initHelper2_ResetState(this);
    initHelper3_BindBackbuffer(this);

    return D3D_OK;
}

HRESULT D3D9Device::Present(const RECT* src_rect, const RECT* dst_rect,
                             HWND dst_window_override, const RGNDATA* dirty_region) {
    (void)src_rect; (void)dst_rect; (void)dst_window_override; (void)dirty_region;

    if (!renderer_) return D3DERR_INVALIDCALL;

    // Call renderer slot54 (draw) to present frame
    // In reference, this would swap buffers and present
    // For now, just call renderer's present-like method
    // The actual present is done by the renderer's end-of-frame

    // Increment frame counter
    frameCount_++;

    return D3D_OK;
}

HRESULT D3D9Device::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer,
                                   D3DBACKBUFFER_TYPE Type,
                                   IDirect3DSurface9** ppBackBuffer) {
    (void)iSwapChain; (void)iBackBuffer; (void)Type;
    if (!ppBackBuffer) return E_POINTER;
    *ppBackBuffer = nullptr;

    if (!bbWrapper_) return D3DERR_INVALIDCALL;

    // Return the backbuffer wrapper surface
    static_cast<D3D9SurfaceWrapper*>(bbWrapper_)->AddRef();
    *ppBackBuffer = static_cast<IDirect3DSurface9*>(bbWrapper_);
    return D3D_OK;
}

HRESULT D3D9Device::CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage,
                                   D3DFORMAT Format, D3DPOOL Pool,
                                   IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle) {
    if (!ppTexture) return D3DERR_INVALIDCALL;
    *ppTexture = nullptr;

    if (!renderer_) return D3DERR_INVALIDCALL;

    // BCemu check (from d3d9_bcemu.cpp)
    if (is_dxt(Format) && bc_emulating(renderer_)) {
        Format = D3DFMT_A8R8G8B8;  // emulate as A8R8G8B8
    }

    // TODO: Create actual texture via renderer
    // For now, return a dummy texture
    // In real implementation, this would call renderer slot to create texture

    return D3DERR_NOTAVAILABLE;  // Will implement texture creation in Phase 3
}

HRESULT D3D9Device::SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    if (RenderTargetIndex == 0) {
        if (pRenderTarget) {
            // Bind the surface as render target
            // Call renderer slot23 (setRenderTarget)
            renderer_->slot23(1, 0, 0, 0);  // Simplified
        } else {
            // Unbind - call with null
            renderer_->slot23(0, -1, 0, 0);
        }
    }
    rtDirty_ |= 1;
    return D3D_OK;
}

HRESULT D3D9Device::SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    if (pNewZStencil) {
        // Bind depth-stencil surface
        renderer_->slot24(-1, 0, 0);  // DS wrapper
    } else {
        // Unbind
        renderer_->slot24(0, 0, 0);
    }
    return D3D_OK;
}

HRESULT D3D9Device::GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) {
    if (!ppZStencilSurface) return D3DERR_INVALIDCALL;
    *ppZStencilSurface = nullptr;

    if (dsWrapper_) {
        static_cast<D3D9SurfaceWrapper*>(dsWrapper_)->AddRef();
        *ppZStencilSurface = static_cast<IDirect3DSurface9*>(dsWrapper_);
        return D3D_OK;
    }
    return D3DERR_INVALIDCALL;
}

HRESULT D3D9Device::Clear(DWORD rect_count, const D3DRECT* rects, DWORD flags,
                           D3DCOLOR color, float z, DWORD stencil) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    // Convert D3DCOLOR to float components
    float r = ((color >> 16) & 0xFF) / 255.0f;
    float g = ((color >> 8) & 0xFF) / 255.0f;
    float b = (color & 0xFF) / 255.0f;
    float a = ((color >> 24) & 0xFF) / 255.0f;

    // Call renderer to clear
    // For now, just use glClear
    GLbitfield glFlags = 0;
    if (flags & D3DCLEAR_TARGET) glFlags |= GL_COLOR_BUFFER_BIT;
    if (flags & D3DCLEAR_ZBUFFER) glFlags |= GL_DEPTH_BUFFER_BIT;
    if (flags & D3DCLEAR_STENCIL) glFlags |= GL_STENCIL_BUFFER_BIT;

    if (rect_count > 0 && rects) {
        // Scissor clear for each rect
        for (DWORD i = 0; i < rect_count; ++i) {
            const D3DRECT& r = rects[i];
            // Set scissor and clear
            // This is simplified - real implementation would handle rects properly
        }
    } else {
        // Full clear
        // glClearColor(r, g, b, a); glClearDepth(z); glClearStencil(stencil);
        // glClear(glFlags);
    }

    return D3D_OK;
}

HRESULT D3D9Device::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType,
                                   UINT StartVertex, UINT PrimitiveCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    // Apply vertex attributes and draw state
    // Call renderer slot54 (draw)
    // This is a simplified implementation
    renderer_->draw((int)PrimitiveType, StartVertex, PrimitiveCount);
    return D3D_OK;
}

HRESULT D3D9Device::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType,
                                          INT BaseVertexIndex, UINT MinVertexIndex,
                                          UINT NumVertices, UINT startIndex,
                                          UINT primCount) {
    if (!renderer_) return D3DERR_INVALIDCALL;

    // Apply vertex attributes and draw state
    // Call renderer slot54 (draw) with index buffer bound
    renderer_->draw((int)PrimitiveType, startIndex, primCount);
    return D3D_OK;
}

// --- Phase-1 stubs (return reference values) ---

HRESULT D3D9Device::SetCursorProperties(UINT, UINT, IDirect3DSurface9*) { return D3D_OK; }
void D3D9Device::SetCursorPosition(int, int, DWORD) {}
WINBOOL D3D9Device::ShowCursor(WINBOOL) { return FALSE; }

HRESULT D3D9Device::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS*,
                                               IDirect3DSwapChain9**) {
    return D3DERR_NOTAVAILABLE;  // 078caaa8
}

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
HRESULT D3D9Device::CreateVertexBuffer(UINT, DWORD, DWORD, D3DPOOL,
                                        IDirect3DVertexBuffer9**, HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::CreateIndexBuffer(UINT, DWORD, D3DFORMAT, D3DPOOL,
                                       IDirect3DIndexBuffer9**, HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::CreateRenderTarget(UINT, UINT, D3DFORMAT,
                                        D3DMULTISAMPLE_TYPE, DWORD, WINBOOL,
                                        IDirect3DSurface9**, HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::CreateDepthStencilSurface(UINT, UINT, D3DFORMAT,
                                                D3DMULTISAMPLE_TYPE, DWORD,
                                                WINBOOL, IDirect3DSurface9**,
                                                HANDLE*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::UpdateSurface(IDirect3DSurface9*, const RECT*,
                                   IDirect3DSurface9*, const POINT*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::UpdateTexture(IDirect3DBaseTexture9*,
                                   IDirect3DBaseTexture9*) {
    return D3DERR_NOTAVAILABLE;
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

HRESULT D3D9Device::SetTransform(D3DTRANSFORMSTATETYPE, const D3DMATRIX*) { return D3D_OK; }
HRESULT D3D9Device::GetTransform(D3DTRANSFORMSTATETYPE, D3DMATRIX*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::MultiplyTransform(D3DTRANSFORMSTATETYPE, const D3DMATRIX*) {
    return D3D_OK;
}

HRESULT D3D9Device::SetViewport(const D3DVIEWPORT9*) { return D3D_OK; }
HRESULT D3D9Device::GetViewport(D3DVIEWPORT9*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::SetMaterial(const D3DMATERIAL9*) { return D3D_OK; }
HRESULT D3D9Device::GetMaterial(D3DMATERIAL9*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::SetLight(DWORD, const D3DLIGHT9*) { return D3D_OK; }
HRESULT D3D9Device::GetLight(DWORD, D3DLIGHT9*) { return D3DERR_NOTAVAILABLE; }
HRESULT D3D9Device::LightEnable(DWORD, WINBOOL) { return D3D_OK; }
HRESULT D3D9Device::GetLightEnable(DWORD, WINBOOL*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::SetClipPlane(DWORD, const float*) { return D3D_OK; }
HRESULT D3D9Device::GetClipPlane(DWORD, float*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::SetRenderState(D3DRENDERSTATETYPE, DWORD) { return D3D_OK; }
HRESULT D3D9Device::GetRenderState(D3DRENDERSTATETYPE, DWORD*) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::CreateStateBlock(D3DSTATEBLOCKTYPE, IDirect3DStateBlock9**) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::BeginStateBlock() { return D3D_OK; }
HRESULT D3D9Device::EndStateBlock(IDirect3DStateBlock9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::SetClipStatus(const D3DCLIPSTATUS9*) { return D3D_OK; }
HRESULT D3D9Device::GetClipStatus(D3DCLIPSTATUS9*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::GetTexture(DWORD, IDirect3DBaseTexture9**) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetTexture(DWORD, IDirect3DBaseTexture9*) { return D3D_OK; }

HRESULT D3D9Device::GetTextureStageState(DWORD, D3DTEXTURESTAGESTATETYPE,
                                          DWORD*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetTextureStageState(DWORD, D3DTEXTURESTAGESTATETYPE,
                                          DWORD) {
    return D3D_OK;
}

HRESULT D3D9Device::GetSamplerState(DWORD, D3DSAMPLERSTATETYPE, DWORD*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetSamplerState(DWORD, D3DSAMPLERSTATETYPE, DWORD) {
    return D3D_OK;
}

HRESULT D3D9Device::ValidateDevice(DWORD*) { return D3D_OK; }

HRESULT D3D9Device::SetPaletteEntries(UINT, const PALETTEENTRY*) { return D3D_OK; }
HRESULT D3D9Device::GetPaletteEntries(UINT, PALETTEENTRY*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetCurrentTexturePalette(UINT) { return D3D_OK; }
HRESULT D3D9Device::GetCurrentTexturePalette(UINT*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::SetScissorRect(const RECT*) { return D3D_OK; }
HRESULT D3D9Device::GetScissorRect(RECT*) { return D3DERR_NOTAVAILABLE; }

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
HRESULT D3D9Device::SetVertexDeclaration(IDirect3DVertexDeclaration9*) { return D3D_OK; }
HRESULT D3D9Device::GetVertexDeclaration(IDirect3DVertexDeclaration9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::SetFVF(DWORD) { return D3D_OK; }
HRESULT D3D9Device::GetFVF(DWORD*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::CreateVertexShader(const DWORD*, IDirect3DVertexShader9**) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetVertexShader(IDirect3DVertexShader9*) { return D3D_OK; }
HRESULT D3D9Device::GetVertexShader(IDirect3DVertexShader9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::SetVertexShaderConstantF(UINT, const float*, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetVertexShaderConstantF(UINT, float*, UINT) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetVertexShaderConstantI(UINT, const int*, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetVertexShaderConstantI(UINT, int*, UINT) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetVertexShaderConstantB(UINT, const WINBOOL*, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetVertexShaderConstantB(UINT, WINBOOL*, UINT) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::SetStreamSource(UINT, IDirect3DVertexBuffer9*, UINT, UINT) {
    return D3D_OK;
}
HRESULT D3D9Device::GetStreamSource(UINT, IDirect3DVertexBuffer9**, UINT*, UINT*) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetStreamSourceFreq(UINT, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetStreamSourceFreq(UINT, UINT*) { return D3DERR_NOTAVAILABLE; }

HRESULT D3D9Device::SetIndices(IDirect3DIndexBuffer9*) { return D3D_OK; }
HRESULT D3D9Device::GetIndices(IDirect3DIndexBuffer9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::CreatePixelShader(const DWORD*, IDirect3DPixelShader9**) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetPixelShader(IDirect3DPixelShader9*) { return D3D_OK; }
HRESULT D3D9Device::GetPixelShader(IDirect3DPixelShader9**) {
    return D3DERR_NOTAVAILABLE;
}

HRESULT D3D9Device::SetPixelShaderConstantF(UINT, const float*, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetPixelShaderConstantF(UINT, float*, UINT) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetPixelShaderConstantI(UINT, const int*, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetPixelShaderConstantI(UINT, int*, UINT) {
    return D3DERR_NOTAVAILABLE;
}
HRESULT D3D9Device::SetPixelShaderConstantB(UINT, const WINBOOL*, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetPixelShaderConstantB(UINT, WINBOOL*, UINT) {
    return D3DERR_NOTAVAILABLE;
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