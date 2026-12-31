#pragma once

/* runtime/d3d9_device.h — Ported 0.60.4 host D3D9 implementation.
 *
 * Reference: pinned libmain.so 0.60.4 (5fbb225a...). D3D9 root vtable at
 * R2 0x79f3e08 (19 slots), device vtable at R2 0x79f3f08 (119 standard
 * slots + 2 extra dtor slots), swapchain vtable at R2 0x79f4328.
 *
 * All behavior ported 1:1 from Ghidra decompiles of 0.60.4. Phase 1:
 * QI/AddRef/Release/CreateDevice real; remaining device methods are
 * reference-value stubs. C++ member offsets need not mirror reference
 * layout (annotated where known).
 *
 * Never use 1.9.2b as ABI/offset/behavior evidence.
 */

#include <d3d9.h>

#ifdef __ANDROID__
#include <GLES3/gl3.h>
#else
#include <GL/gl.h>
#endif

namespace gfx {
class Renderer;
}

struct D3D9Surface;
struct D3D9SurfaceWrapper;

class D3D9Root : public IDirect3D9 {
public:
    D3D9Root();
    virtual ~D3D9Root();

    STDMETHOD(QueryInterface)(THIS_ REFIID riid, void** ppvObject) override;
    STDMETHOD_(ULONG, AddRef)(THIS) override;
    STDMETHOD_(ULONG, Release)(THIS) override;

    STDMETHOD(RegisterSoftwareDevice)(THIS_ void* pInitializeFunction) override;
    STDMETHOD_(UINT, GetAdapterCount)(THIS) override;
    STDMETHOD(GetAdapterIdentifier)(THIS_ UINT Adapter, DWORD Flags,
                                     D3DADAPTER_IDENTIFIER9* pIdentifier) override;
    STDMETHOD_(UINT, GetAdapterModeCount)(THIS_ UINT Adapter, D3DFORMAT Format) override;
    STDMETHOD(EnumAdapterModes)(THIS_ UINT Adapter, D3DFORMAT Format, UINT Mode,
                                D3DDISPLAYMODE* pMode) override;
    STDMETHOD(GetAdapterDisplayMode)(THIS_ UINT Adapter, D3DDISPLAYMODE* pMode) override;
    STDMETHOD(CheckDeviceType)(THIS_ UINT iAdapter, D3DDEVTYPE DevType,
                               D3DFORMAT DisplayFormat, D3DFORMAT BackBufferFormat,
                               WINBOOL bWindowed) override;
    STDMETHOD(CheckDeviceFormat)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType,
                                 D3DFORMAT AdapterFormat, DWORD Usage,
                                 D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) override;
    STDMETHOD(CheckDeviceMultiSampleType)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType,
                                          D3DFORMAT SurfaceFormat, BOOL Windowed,
                                          D3DMULTISAMPLE_TYPE MultiSampleType,
                                          DWORD* pQualityLevels) override;
    STDMETHOD(CheckDepthStencilMatch)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType,
                                      D3DFORMAT AdapterFormat,
                                      D3DFORMAT RenderTargetFormat,
                                      D3DFORMAT DepthStencilFormat) override;
    STDMETHOD(CheckDeviceFormatConversion)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType,
                                           D3DFORMAT SourceFormat,
                                           D3DFORMAT TargetFormat) override;
    STDMETHOD(GetDeviceCaps)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType,
                             D3DCAPS9* pCaps) override;
    STDMETHOD_(HMONITOR, GetAdapterMonitor)(THIS_ UINT Adapter) override;
    STDMETHOD(CreateDevice)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow,
                            DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters,
                            IDirect3DDevice9** ppReturnedDeviceInterface) override;

private:
    LONG refCount_ = 1;
};

struct D3D9Surface;
struct D3D9SurfaceWrapper;

class D3D9SwapChain : public IDirect3DSwapChain9 {
public:
    D3D9SwapChain(class D3D9Device* device);
    virtual ~D3D9SwapChain();

    STDMETHOD(QueryInterface)(THIS_ REFIID riid, void** ppvObject) override;
    STDMETHOD_(ULONG, AddRef)(THIS) override;
    STDMETHOD_(ULONG, Release)(THIS) override;

    STDMETHOD(Present)(THIS_ const RECT* pSourceRect, const RECT* pDestRect,
                       HWND hDestWindowOverride, const RGNDATA* pDirtyRegion,
                       DWORD dwFlags) override;
    STDMETHOD(GetFrontBufferData)(THIS_ IDirect3DSurface9* pDestSurface) override;
    STDMETHOD(GetBackBuffer)(THIS_ UINT iBackBuffer, D3DBACKBUFFER_TYPE Type,
                             IDirect3DSurface9** ppBackBuffer) override;
    STDMETHOD(GetRasterStatus)(THIS_ D3DRASTER_STATUS* pRasterStatus) override;
    STDMETHOD(GetDisplayMode)(THIS_ D3DDISPLAYMODE* pMode) override;
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override;
    STDMETHOD(GetPresentParameters)(THIS_ D3DPRESENT_PARAMETERS*
                                    pPresentationParameters) override;

private:
    LONG refCount_ = 1;
    class D3D9Device* device_ = nullptr;
};

// Standalone vertex buffer class
struct D3D9VertexBuffer {
    uint32_t glBuffer = 0;
    uint32_t size = 0;
    uint32_t usage = 0;
    uint32_t fvf = 0;
    uint8_t* lockPtr = nullptr;
    uint32_t lockOffset = 0;
    uint32_t lockSize = 0;
    uint32_t lockFlags = 0;
    bool locked = false;
    uint32_t refCount = 1;

    HRESULT Lock(UINT Offset, UINT Size, void** ppData, DWORD Flags) {
        if (!ppData) return D3DERR_INVALIDCALL;
        if (locked) return D3DERR_INVALIDCALL;
        glBindBuffer(GL_ARRAY_BUFFER, glBuffer);
        void* ptr = glMapBufferRange(GL_ARRAY_BUFFER, Offset, Size,
                                     GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT);
        if (!ptr) return D3DERR_OUTOFVIDEOMEMORY;
        lockPtr = static_cast<uint8_t*>(ptr);
        lockOffset = Offset;
        lockSize = Size;
        lockFlags = Flags;
        locked = true;
        *ppData = ptr;
        return D3D_OK;
    }
    HRESULT Unlock() {
        if (!locked) return D3DERR_INVALIDCALL;
        glUnmapBuffer(GL_ARRAY_BUFFER);
        lockPtr = nullptr;
        lockOffset = 0;
        lockSize = 0;
        lockFlags = 0;
        locked = false;
        return D3D_OK;
    }
    ULONG AddRef() { return ++refCount; }
    ULONG Release() { ULONG v = --refCount; if (v == 0) delete this; return v; }
};

// Standalone index buffer class
struct D3D9IndexBuffer {
    uint32_t glBuffer = 0;
    uint32_t size = 0;
    D3DFORMAT format = D3DFMT_INDEX16;
    uint8_t* lockPtr = nullptr;
    uint32_t lockOffset = 0;
    uint32_t lockSize = 0;
    uint32_t lockFlags = 0;
    bool locked = false;
    uint32_t refCount = 1;

    HRESULT Lock(UINT Offset, UINT Size, void** ppData, DWORD Flags) {
        if (!ppData) return D3DERR_INVALIDCALL;
        if (locked) return D3DERR_INVALIDCALL;
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, glBuffer);
        void* ptr = glMapBufferRange(GL_ELEMENT_ARRAY_BUFFER, Offset, Size,
                                     GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT);
        if (!ptr) return D3DERR_OUTOFVIDEOMEMORY;
        lockPtr = static_cast<uint8_t*>(ptr);
        lockOffset = Offset;
        lockSize = Size;
        lockFlags = Flags;
        locked = true;
        *ppData = ptr;
        return D3D_OK;
    }
    HRESULT Unlock() {
        if (!locked) return D3DERR_INVALIDCALL;
        glUnmapBuffer(GL_ELEMENT_ARRAY_BUFFER);
        lockPtr = nullptr;
        lockOffset = 0;
        lockSize = 0;
        lockFlags = 0;
        locked = false;
        return D3D_OK;
    }
    ULONG AddRef() { return ++refCount; }
    ULONG Release() { ULONG v = --refCount; if (v == 0) delete this; return v; }
};

// Forward declaration of D3DPLANE (defined in d3d9.h)
struct D3DPLANE {
    D3DVECTOR Normal;
    float Distance;
};

class D3D9Device : public IDirect3DDevice9 {
public:
    D3D9Device(IDirect3D9* d3d, gfx::Renderer* renderer, const D3DPRESENT_PARAMETERS& pp, DWORD behaviorFlags);
    virtual ~D3D9Device();

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid, void** ppvObject) override;
    STDMETHOD_(ULONG, AddRef)(THIS) override;
    STDMETHOD_(ULONG, Release)(THIS) override;

    STDMETHOD(TestCooperativeLevel)(THIS) override;
    STDMETHOD_(UINT, GetAvailableTextureMem)(THIS) override;
    STDMETHOD(EvictManagedResources)(THIS) override;
    STDMETHOD(GetDirect3D)(THIS_ IDirect3D9** ppD3D9) override;
    STDMETHOD(GetDeviceCaps)(THIS_ D3DCAPS9* pCaps) override;
    STDMETHOD(GetDisplayMode)(THIS_ UINT iSwapChain, D3DDISPLAYMODE* pMode) override;
    STDMETHOD(GetCreationParameters)(THIS_ D3DDEVICE_CREATION_PARAMETERS* pParameters) override;
    STDMETHOD(SetCursorProperties)(THIS_ UINT XHotSpot, UINT YHotSpot,
                                   IDirect3DSurface9* pCursorBitmap) override;
    STDMETHOD_(void, SetCursorPosition)(THIS_ int X, int Y, DWORD Flags) override;
    STDMETHOD_(WINBOOL, ShowCursor)(THIS_ WINBOOL bShow) override;
    STDMETHOD(CreateAdditionalSwapChain)(THIS_ D3DPRESENT_PARAMETERS* pPresentationParameters,
                                         IDirect3DSwapChain9** ppSwapChain) override;
    STDMETHOD(GetSwapChain)(THIS_ UINT iSwapChain,
                            IDirect3DSwapChain9** ppSwapChain) override;
    STDMETHOD_(UINT, GetNumberOfSwapChains)(THIS) override;
    STDMETHOD(Reset)(THIS_ D3DPRESENT_PARAMETERS* pPresentationParameters) override;
    STDMETHOD(Present)(THIS_ const RECT* pSourceRect, const RECT* pDestRect,
                       HWND hDestWindowOverride, const RGNDATA* pDirtyRegion) override;
    STDMETHOD(GetBackBuffer)(THIS_ UINT iSwapChain, UINT iBackBuffer,
                             D3DBACKBUFFER_TYPE Type,
                             IDirect3DSurface9** ppBackBuffer) override;
    STDMETHOD(GetRasterStatus)(THIS_ UINT iSwapChain,
                               D3DRASTER_STATUS* pRasterStatus) override;
    STDMETHOD(SetDialogBoxMode)(THIS_ WINBOOL bEnableDialogs) override;
    STDMETHOD_(void, SetGammaRamp)(THIS_ UINT swapchain_idx, DWORD flags,
                                   const D3DGAMMARAMP* ramp) override;
    STDMETHOD_(void, GetGammaRamp)(THIS_ UINT iSwapChain,
                                   D3DGAMMARAMP* pRamp) override;
    STDMETHOD(CreateTexture)(THIS_ UINT Width, UINT Height, UINT Levels, DWORD Usage,
                             D3DFORMAT Format, D3DPOOL Pool,
                             IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle) override;
    STDMETHOD(CreateVolumeTexture)(THIS_ UINT Width, UINT Height, UINT Depth, UINT Levels,
                                   DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                   IDirect3DVolumeTexture9** ppVolumeTexture,
                                   HANDLE* pSharedHandle) override;
    STDMETHOD(CreateCubeTexture)(THIS_ UINT EdgeLength, UINT Levels, DWORD Usage,
                                 D3DFORMAT Format, D3DPOOL Pool,
                                 IDirect3DCubeTexture9** ppCubeTexture,
                                 HANDLE* pSharedHandle) override;
    STDMETHOD(CreateVertexBuffer)(THIS_ UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool,
                                  IDirect3DVertexBuffer9** ppVertexBuffer,
                                  HANDLE* pSharedHandle) override;
    STDMETHOD(CreateIndexBuffer)(THIS_ UINT Length, DWORD Usage, D3DFORMAT Format,
                                 D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer,
                                 HANDLE* pSharedHandle) override;
    STDMETHOD(CreateRenderTarget)(THIS_ UINT Width, UINT Height, D3DFORMAT Format,
                                  D3DMULTISAMPLE_TYPE MultiSample,
                                  DWORD MultisampleQuality, WINBOOL Lockable,
                                  IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) override;
    STDMETHOD(CreateDepthStencilSurface)(THIS_ UINT Width, UINT Height, D3DFORMAT Format,
                                         D3DMULTISAMPLE_TYPE MultiSample,
                                         DWORD MultisampleQuality, WINBOOL Discard,
                                         IDirect3DSurface9** ppSurface,
                                         HANDLE* pSharedHandle) override;
    STDMETHOD(UpdateSurface)(THIS_ IDirect3DSurface9* src_surface, const RECT* src_rect,
                             IDirect3DSurface9* dst_surface, const POINT* dst_point) override;
    STDMETHOD(UpdateTexture)(THIS_ IDirect3DBaseTexture9* pSourceTexture,
                             IDirect3DBaseTexture9* pDestinationTexture) override;
    STDMETHOD(GetRenderTargetData)(THIS_ IDirect3DSurface9* pRenderTarget,
                                   IDirect3DSurface9* pDestSurface) override;
    STDMETHOD(GetFrontBufferData)(THIS_ UINT iSwapChain,
                                  IDirect3DSurface9* pDestSurface) override;
    STDMETHOD(StretchRect)(THIS_ IDirect3DSurface9* src_surface, const RECT* src_rect,
                           IDirect3DSurface9* dst_surface, const RECT* dst_rect,
                           D3DTEXTUREFILTERTYPE filter) override;
    STDMETHOD(ColorFill)(THIS_ IDirect3DSurface9* surface, const RECT* rect,
                         D3DCOLOR color) override;
    STDMETHOD(CreateOffscreenPlainSurface)(THIS_ UINT Width, UINT Height, D3DFORMAT Format,
                                           D3DPOOL Pool,
                                           IDirect3DSurface9** ppSurface,
                                           HANDLE* pSharedHandle) override;
    STDMETHOD(SetRenderTarget)(THIS_ DWORD RenderTargetIndex,
                               IDirect3DSurface9* pRenderTarget) override;
    STDMETHOD(GetRenderTarget)(THIS_ DWORD RenderTargetIndex,
                               IDirect3DSurface9** ppRenderTarget) override;
    STDMETHOD(SetDepthStencilSurface)(THIS_ IDirect3DSurface9* pNewZStencil) override;
    STDMETHOD(GetDepthStencilSurface)(THIS_ IDirect3DSurface9** ppZStencilSurface) override;
    STDMETHOD(BeginScene)(THIS) override;
    STDMETHOD(EndScene)(THIS) override;
    STDMETHOD(Clear)(THIS_ DWORD Count, const D3DRECT* pRects, DWORD Flags,
                     D3DCOLOR Color, float Z, DWORD Stencil) override;
    STDMETHOD(SetTransform)(THIS_ D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) override;
    STDMETHOD(GetTransform)(THIS_ D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) override;
    STDMETHOD(MultiplyTransform)(THIS_ D3DTRANSFORMSTATETYPE State,
                                 const D3DMATRIX* pMatrix) override;
    STDMETHOD(SetViewport)(THIS_ const D3DVIEWPORT9* pViewport) override;
    STDMETHOD(GetViewport)(THIS_ D3DVIEWPORT9* pViewport) override;
    STDMETHOD(SetMaterial)(THIS_ const D3DMATERIAL9* pMaterial) override;
    STDMETHOD(GetMaterial)(THIS_ D3DMATERIAL9* pMaterial) override;
    STDMETHOD(SetLight)(THIS_ DWORD Index, const D3DLIGHT9* pLight) override;
    STDMETHOD(GetLight)(THIS_ DWORD Index, D3DLIGHT9*) override;
    STDMETHOD(LightEnable)(THIS_ DWORD Index, WINBOOL Enable) override;
    STDMETHOD(GetLightEnable)(THIS_ DWORD Index, WINBOOL* pEnable) override;
    STDMETHOD(SetClipPlane)(THIS_ DWORD Index, const float* pPlane) override;
    STDMETHOD(GetClipPlane)(THIS_ DWORD Index, float* pPlane) override;
    STDMETHOD(SetRenderState)(THIS_ D3DRENDERSTATETYPE State, DWORD Value) override;
    STDMETHOD(GetRenderState)(THIS_ D3DRENDERSTATETYPE State, DWORD* pValue) override;
    STDMETHOD(CreateStateBlock)(THIS_ D3DSTATEBLOCKTYPE Type,
                                IDirect3DStateBlock9** ppSB) override;
    STDMETHOD(BeginStateBlock)(THIS) override;
    STDMETHOD(EndStateBlock)(THIS_ IDirect3DStateBlock9** ppSB) override;
    STDMETHOD(SetClipStatus)(THIS_ const D3DCLIPSTATUS9* clip_status) override;
    STDMETHOD(GetClipStatus)(THIS_ D3DCLIPSTATUS9* pClipStatus) override;
    STDMETHOD(GetTexture)(THIS_ DWORD Stage,
                          IDirect3DBaseTexture9** ppTexture) override;
    STDMETHOD(SetTexture)(THIS_ DWORD Stage,
                          IDirect3DBaseTexture9* pTexture) override;
    STDMETHOD(GetTextureStageState)(THIS_ DWORD Stage,
                                    D3DTEXTURESTAGESTATETYPE Type,
                                    DWORD* pValue) override;
    STDMETHOD(SetTextureStageState)(THIS_ DWORD Stage,
                                    D3DTEXTURESTAGESTATETYPE Type,
                                    DWORD Value) override;
    STDMETHOD(GetSamplerState)(THIS_ DWORD Sampler, D3DSAMPLERSTATETYPE Type,
                               DWORD* pValue) override;
    STDMETHOD(SetSamplerState)(THIS_ DWORD Sampler, D3DSAMPLERSTATETYPE Type,
                               DWORD Value) override;
    STDMETHOD(ValidateDevice)(THIS_ DWORD* pNumPasses) override;
    STDMETHOD(SetPaletteEntries)(THIS_ UINT palette_idx,
                                 const PALETTEENTRY* entries) override;
    STDMETHOD(GetPaletteEntries)(THIS_ UINT PaletteNumber,
                                 PALETTEENTRY* pEntries) override;
    STDMETHOD(SetCurrentTexturePalette)(THIS_ UINT PaletteNumber) override;
    STDMETHOD(GetCurrentTexturePalette)(THIS_ UINT* PaletteNumber) override;
    STDMETHOD(SetScissorRect)(THIS_ const RECT* rect) override;
    STDMETHOD(GetScissorRect)(THIS_ RECT* pRect) override;
    STDMETHOD(SetSoftwareVertexProcessing)(THIS_ WINBOOL bSoftware) override;
    STDMETHOD_(WINBOOL, GetSoftwareVertexProcessing)(THIS) override;
    STDMETHOD(SetNPatchMode)(THIS_ float nSegments) override;
    STDMETHOD_(float, GetNPatchMode)(THIS) override;
    STDMETHOD(DrawPrimitive)(THIS_ D3DPRIMITIVETYPE PrimitiveType,
                             UINT StartVertex, UINT PrimitiveCount) override;
    STDMETHOD(DrawIndexedPrimitive)(THIS_ D3DPRIMITIVETYPE, INT BaseVertexIndex,
                                    UINT MinVertexIndex, UINT NumVertices,
                                    UINT startIndex, UINT primCount) override;
    STDMETHOD(DrawPrimitiveUP)(THIS_ D3DPRIMITIVETYPE primitive_type,
                               UINT primitive_count, const void* data,
                               UINT stride) override;
    STDMETHOD(DrawIndexedPrimitiveUP)(THIS_ D3DPRIMITIVETYPE primitive_type,
                                      UINT min_vertex_idx, UINT vertex_count,
                                      UINT primitive_count, const void* index_data,
                                      D3DFORMAT index_format, const void* data,
                                      UINT stride) override;
    STDMETHOD(ProcessVertices)(THIS_ UINT SrcStartIndex, UINT DestIndex,
                               UINT VertexCount,
                               IDirect3DVertexBuffer9* pDestBuffer,
                               IDirect3DVertexDeclaration9* pVertexDecl,
                               DWORD Flags) override;
    STDMETHOD(CreateVertexDeclaration)(THIS_ const D3DVERTEXELEMENT9* elements,
                                       IDirect3DVertexDeclaration9** declaration) override;
    STDMETHOD(SetVertexDeclaration)(THIS_ IDirect3DVertexDeclaration9* pDecl) override;
    STDMETHOD(GetVertexDeclaration)(THIS_ IDirect3DVertexDeclaration9** ppDecl) override;
    STDMETHOD(SetFVF)(THIS_ DWORD FVF) override;
    STDMETHOD(GetFVF)(THIS_ DWORD* pFVF) override;
    STDMETHOD(CreateVertexShader)(THIS_ const DWORD* byte_code,
                                  IDirect3DVertexShader9** shader) override;
    STDMETHOD(SetVertexShader)(THIS_ IDirect3DVertexShader9* pShader) override;
    STDMETHOD(GetVertexShader)(THIS_ IDirect3DVertexShader9** ppShader) override;
    STDMETHOD(SetVertexShaderConstantF)(THIS_ UINT reg_idx, const float* data,
                                        UINT count) override;
    STDMETHOD(GetVertexShaderConstantF)(THIS_ UINT StartRegister,
                                        float* pConstantData, UINT Vector4fCount) override;
    STDMETHOD(SetVertexShaderConstantI)(THIS_ UINT reg_idx, const int* data,
                                        UINT count) override;
    STDMETHOD(GetVertexShaderConstantI)(THIS_ UINT StartRegister,
                                        int* pConstantData, UINT Vector4iCount) override;
    STDMETHOD(SetVertexShaderConstantB)(THIS_ UINT reg_idx,
                                        const WINBOOL* data, UINT count) override;
    STDMETHOD(GetVertexShaderConstantB)(THIS_ UINT StartRegister,
                                        WINBOOL* pConstantData, UINT BoolCount) override;
    STDMETHOD(SetStreamSource)(THIS_ UINT StreamNumber,
                               IDirect3DVertexBuffer9* pStreamData,
                               UINT OffsetInBytes, UINT Stride) override;
    STDMETHOD(GetStreamSource)(THIS_ UINT StreamNumber,
                               IDirect3DVertexBuffer9** ppStreamData,
                               UINT* OffsetInBytes, UINT* pStride) override;
    STDMETHOD(SetStreamSourceFreq)(THIS_ UINT StreamNumber, UINT Divider) override;
    STDMETHOD(GetStreamSourceFreq)(THIS_ UINT StreamNumber, UINT* Divider) override;
    STDMETHOD(SetIndices)(THIS_ IDirect3DIndexBuffer9* pIndexData) override;
    STDMETHOD(GetIndices)(THIS_ IDirect3DIndexBuffer9** ppIndexData) override;
    STDMETHOD(LockVertexBuffer)(THIS_ IDirect3DVertexBuffer9* pBuffer, UINT Offset,
                                 UINT Size, void** ppData, DWORD Flags);
    STDMETHOD(UnlockVertexBuffer)(THIS_ IDirect3DVertexBuffer9* pBuffer);
    STDMETHOD(LockIndexBuffer)(THIS_ IDirect3DIndexBuffer9* pBuffer, UINT Offset,
                                UINT Size, void** ppData, DWORD Flags);
    STDMETHOD(UnlockIndexBuffer)(THIS_ IDirect3DIndexBuffer9* pBuffer);
    STDMETHOD(CreatePixelShader)(THIS_ const DWORD* byte_code,
                                 IDirect3DPixelShader9** shader) override;
    STDMETHOD(SetPixelShader)(THIS_ IDirect3DPixelShader9* pShader) override;
    STDMETHOD(GetPixelShader)(THIS_ IDirect3DPixelShader9** ppShader) override;
    STDMETHOD(SetPixelShaderConstantF)(THIS_ UINT reg_idx, const float* data,
                                       UINT count) override;
    STDMETHOD(GetPixelShaderConstantF)(THIS_ UINT StartRegister,
                                       float* pConstantData, UINT Vector4fCount) override;
    STDMETHOD(SetPixelShaderConstantI)(THIS_ UINT reg_idx, const int* data,
                                       UINT count) override;
    STDMETHOD(GetPixelShaderConstantI)(THIS_ UINT StartRegister,
                                       int* pConstantData, UINT Vector4iCount) override;
    STDMETHOD(SetPixelShaderConstantB)(THIS_ UINT reg_idx,
                                       const WINBOOL* data, UINT count) override;
    STDMETHOD(GetPixelShaderConstantB)(THIS_ UINT StartRegister,
                                       WINBOOL* pConstantData, UINT BoolCount) override;
    STDMETHOD(DrawRectPatch)(THIS_ UINT handle, const float* segment_count,
                             const D3DRECTPATCH_INFO* patch_info) override;
    STDMETHOD(DrawTriPatch)(THIS_ UINT handle, const float* segment_count,
                            const D3DTRIPATCH_INFO* patch_info) override;
    STDMETHOD(DeletePatch)(THIS_ UINT Handle) override;
    STDMETHOD(CreateQuery)(THIS_ D3DQUERYTYPE Type,
                           IDirect3DQuery9** ppQuery) override;

private:
    LONG refCount_ = 1;
    IDirect3D9* d3d_ = nullptr;
    gfx::Renderer* renderer_ = nullptr;
    D3DPRESENT_PARAMETERS pp_;
    DWORD behaviorFlags_ = 0;
    D3DDEVICE_CREATION_PARAMETERS creationParams_;
    IDirect3DSwapChain9* swapChain_ = nullptr;

    // Phase 2: Surface management (ref offsets from 0.60.4)
    struct D3D9Surface* bbSurface_ = nullptr;         // +0x3378 backbuffer surface (0xb20)
    struct D3D9Surface* dsSurface_ = nullptr;         // +0x3380 depth-stencil surface (0xb20)
    struct D3D9SurfaceWrapper* bbWrapper_ = nullptr;  // +0x3388 backbuffer wrapper (0x30, vtable 0x7af4610)
    struct D3D9SurfaceWrapper* dsWrapper_ = nullptr;  // +0x3390 depth-stencil wrapper (0x30)
    struct D3D9SurfaceWrapper* rtCache_[5] = {nullptr}; // +0x3398..+0x33b8 RT cache (5 ptrs)

    // Viewport / render state
    int viewportWidth_ = 0;             // +0x2fc8/+0x2fcc
    int viewportHeight_ = 0;            // +0x2fe0/+0x2fe4
    uint32_t rtDirty_ = 0;              // +0x33c0 RT dirty flags
    uint32_t frameCount_ = 0;           // +0x35f8 frame counter

    // Friend helper functions (defined in .cpp)
    friend void initHelper1_BuildSurfaces(D3D9Device* device, const D3DPRESENT_PARAMETERS* pp);
    friend void initHelper2_ResetState(D3D9Device* device);
    friend void initHelper3_BindBackbuffer(D3D9Device* device);
    friend bool is_dxt(uint32_t f);
    friend uint32_t block_bytes(uint32_t f);
    friend void releaseSurface(struct D3D9Surface* surf);
    friend void releaseWrapper(struct D3D9SurfaceWrapper* wrapper);
    friend void releaseVertexShader(struct D3D9VertexShader* vs);
    friend void releasePixelShader(struct D3D9PixelShader* ps);
    friend void releaseVertexBuffer(struct D3D9VertexBuffer* vb);
    friend void releaseIndexBuffer(struct D3D9IndexBuffer* ib);
    friend HRESULT lockVertexBuffer(struct D3D9VertexBuffer* vb, UINT Offset, UINT Size,
                                     void** ppData, DWORD Flags);
    friend HRESULT unlockVertexBuffer(struct D3D9VertexBuffer* vb);
    friend HRESULT lockIndexBuffer(struct D3D9IndexBuffer* ib, UINT Offset, UINT Size,
                                    void** ppData, DWORD Flags);
    friend HRESULT unlockIndexBuffer(struct D3D9IndexBuffer* ib);

    // Phase 3: shader objects
    struct D3D9VertexShader* vertexShader_ = nullptr;
    struct D3D9PixelShader* pixelShader_ = nullptr;
    uint32_t defaultProgram_ = 0;   // default GLSL program for FFP rendering

    // Phase 4: vertex/index buffers
    // Vertex buffer pool - uses standalone D3D9VertexBuffer class
    // Index buffer object (standalone struct defined above)

    // Phase 4: device state tracking
    D3D9VertexBuffer* vertexBuffers_[20] = {};   // vertex buffer objects
    D3D9IndexBuffer* indexBuffer_ = nullptr;      // index buffer object
    DWORD renderStates_[256] = {};          // D3DRS_* states
    DWORD samplerStates_[20][16] = {};      // D3DSAMP_* per sampler
    DWORD textureStageStates_[20][16] = {}; // D3DTSS_* per texture stage
    D3DVIEWPORT9 viewport_ = {};            // viewport
    D3DMATRIX transforms_[4] = {};          // D3DTS_* matrices (world, view, proj, texture0)
    UINT streamOffsets_[20] = {};           // stream offsets
    UINT streamStrides_[20] = {};           // stream strides
    IDirect3DVertexDeclaration9* vertexDecl_ = nullptr; // vertex declaration
    DWORD fvf_ = 0;                         // FVF
    RECT scissorRect_ = {};                 // scissor rect

    // Phase 4: shader constants
    float vertexShaderConstants_[256][4] = {};   // vertex shader float constants
    float pixelShaderConstants_[224][4] = {};    // pixel shader float constants
    int vertexShaderIntConstants_[16][4] = {};   // vertex shader int constants
    int pixelShaderIntConstants_[16][4] = {};    // pixel shader int constants
    bool vertexShaderBoolConstants_[16][4] = {}; // vertex shader bool constants
    bool pixelShaderBoolConstants_[16][4] = {};  // pixel shader bool constants

    // Phase 4: additional state
    D3DMATERIAL9 material_ = {};                  // current material
    D3DLIGHT9 lights_[8] = {};                    // light sources
    WINBOOL lightEnable_[8] = {};                 // light enable flags
    D3DCLIPSTATUS9 clipStatus_ = {};              // clip status
    D3DPLANE clipPlanes_[6] = {};                 // clip planes
    DWORD currentTexturePalette_ = 0;             // current texture palette
    UINT streamSourceFreqs_[20] = {};             // stream source frequencies

};

// ============================================================
// Phase 3: Shader objects (basic GLSL stubs to fix black screen)
// Full translatePS/generateFFVS/generateFFPS port deferred to next Ghidra evidence.
// ============================================================

struct D3D9VertexShader {
    uint32_t glProgram = 0;     // raw GL program name
    uint32_t poolHandle = 0;    // renderer program pool handle
    uint32_t refCount = 1;
    class D3D9Device* device = nullptr;

    ULONG AddRef() { return ++refCount; }
    ULONG Release() { ULONG v = --refCount; if (v == 0) delete this; return v; }
};

struct D3D9PixelShader {
    uint32_t glProgram = 0;     // raw GL program name
    uint32_t poolHandle = 0;    // renderer program pool handle
    uint32_t refCount = 1;
    class D3D9Device* device = nullptr;

    ULONG AddRef() { return ++refCount; }
    ULONG Release() { ULONG v = --refCount; if (v == 0) delete this; return v; }
};

inline void releaseVertexShader(D3D9VertexShader* vs);
inline void releasePixelShader(D3D9PixelShader* ps);
inline void releaseVertexBuffer(struct D3D9VertexBuffer* vb);
inline void releaseIndexBuffer(struct D3D9IndexBuffer* ib);

IDirect3D9* D3D9Create9();
