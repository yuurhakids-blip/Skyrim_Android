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
#include <vector>

#ifdef __ANDROID__
#include <GLES3/gl3.h>
#else
#include <GL/gl.h>
#endif

namespace gfx {
class Renderer;
}

class D3D9Device;  // forward declaration for shader/buffer structs

// F50: internal surface object (ref: created by FUN_078d38e0, type 1=RT /
// 2=DS; refCount@+0x00 bumped by the wrapper — FUN_078cbd00/078cbdc4).
// Port layout is independent; glTexture==0 means the default framebuffer
// (backbuffer). `type` mirrors ref field40 (1 color, 2 depth-stencil).
struct D3D9Surface {
    uint32_t refCount = 0;
    uint32_t glTexture = 0;       // GL texture name; 0 = backbuffer/default FBO
    void* renderer = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t format = 0;          // D3DFORMAT
    uint32_t type = 0;            // 1 = color/RT, 2 = depth-stencil (ref field40)
    uint32_t level = 0;           // F53: mip level (GetSurfaceLevel surfaces)
    uint32_t face = 0;            // F56: cube face (0-5, glCube surfaces)
    bool isBackbuffer = false;    // device-owned (bb/ds); wrapper never deletes
    bool deviceOwned = false;     // true: device dtor frees via releaseSurface
    bool glShared = false;        // F53: GL name owned elsewhere (texture levels)
    bool cpuOnly = false;         // F53: offscreen plain surface (no GPU data)
    bool glCube = false;          // F56: GL_TEXTURE_CUBE_MAP (face/level used)
    // LockRect CPU mirror
    uint8_t* mirror = nullptr;
    uint32_t mirrorPitch = 0;
    bool mirrorValid = false;
    bool locked = false;
};

class D3D9SurfaceWrapper;  // full definition after D3D9Device (needs AddRef)
class D3D9Texture;         // full definition after D3D9Device (F53)
class D3D9VertexShader;    // full definition after D3D9Device (F53)
class D3D9PixelShader;     // full definition after D3D9Device (F53)
class D3D9VertexBuffer;
class D3D9IndexBuffer;
class D3D9VertexDecl;

// Forward declaration of D3DPLANE (defined in d3d9.h)
struct D3DPLANE {
    D3DVECTOR Normal;
    float Distance;
};

// F53: D3D9VertexShader / D3D9PixelShader / D3D9Texture are real COM
// classes (real interface vtables) defined after D3D9Device — the bridge
// shims make host virtual calls on them (GetFunction/GetLevelDesc/
// LockRect/...), so plain structs were not ABI-safe (same bug class as
// F49 buffers / F50 surfaces).

// Full D3D9VertexBuffer / D3D9IndexBuffer / D3D9VertexDecl definitions live
// after the D3D9Device class (they call D3D9Device methods inline).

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

    // Reference 0.60.4 device format list (device+0x134).
    // Populated with reference format values during CreateDevice.
    // Used by CheckDepthStencilMatch for validation.
    const std::vector<uint32_t>& getDeviceFormatList() const { return deviceFormatList_; }
    void populateDeviceFormatList();

private:
    LONG refCount_ = 1;
    std::vector<uint32_t> deviceFormatList_;
};

struct D3D9Surface;
struct D3D9SurfaceWrapper;
struct D3D9VertexShader;
struct D3D9PixelShader;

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

    // Reference 0.60.4 device format list (device+0x134).
    // Populated with reference format values during CreateDevice.
    // Used by CheckDepthStencilMatch for validation.
    std::vector<uint32_t> deviceFormatList_;

    // Phase 2: Surface management (ref offsets from 0.60.4)
    struct D3D9Surface* bbSurface_ = nullptr;         // +0x3378 backbuffer surface (0xb20)
    struct D3D9Surface* dsSurface_ = nullptr;         // +0x3380 depth-stencil surface (0xb20)
    D3D9SurfaceWrapper* bbWrapper_ = nullptr;  // ref +0x3388 backbuffer wrapper (0x30, vtable 0x79f4610)
    D3D9SurfaceWrapper* dsWrapper_ = nullptr;  // ref +0x33b8 depth-stencil wrapper (SetDepthStencilSurface FUN_077ccefc)
    D3D9SurfaceWrapper* rtCache_[4] = {nullptr}; // ref +0x3398..+0x33b0, 4 RT slots (idx<=3 validated)

    // Viewport / render state
    int viewportWidth_ = 0;             // +0x2fc8/+0x2fcc
    int viewportHeight_ = 0;            // +0x2fe0/+0x2fe4
    uint32_t rtDirty_ = 0;              // +0x33c0 RT dirty flags
    uint32_t frameCount_ = 0;           // +0x35f8 frame counter

    // Phase 4: Device state tracking
    D3DMATRIX transforms_[4] = {};          // D3DTS_* matrices (world, view, proj, texture0)
    D3DVIEWPORT9 viewport_ = {};          // viewport
    RECT scissorRect_ = {};               // scissor rect
    DWORD renderStates_[256] = {};        // D3DRS_* states
    DWORD samplerStates_[20][16] = {};    // D3DSAMP_* per sampler
    DWORD textureStageStates_[20][16] = {}; // D3DTSS_* per texture stage
    UINT streamOffsets_[20] = {};         // stream offsets
    UINT streamStrides_[20] = {};         // stream strides
    UINT streamSourceFreqs_[20] = {};     // stream source frequencies
    UINT cursorHotSpotX_ = 0;             // cursor hot spot X
    UINT cursorHotSpotY_ = 0;             // cursor hot spot Y
    IDirect3DSurface9* cursorBitmap_ = nullptr; // cursor bitmap
    WINBOOL dialogBoxMode_ = FALSE;       // dialog box mode flag
    IDirect3DVertexDeclaration9* vertexDecl_ = nullptr; // vertex declaration
    DWORD fvf_ = 0;                       // FVF

    // Phase 4: material / lights / clip
    D3DMATERIAL9 material_ = {};          // current material
    D3DLIGHT9 lights_[8] = {};            // light sources
    WINBOOL lightEnable_[8] = {};         // light enable flags
    D3DCLIPSTATUS9 clipStatus_ = {};      // clip status
    D3DPLANE clipPlanes_[6] = {};         // clip planes
    DWORD currentTexturePalette_ = 0;     // current texture palette

    // Phase 4: shader constants
    float vertexShaderConstants_[256][4] = {};   // vertex shader float constants
    float pixelShaderConstants_[224][4] = {};    // pixel shader float constants
    int vertexShaderIntConstants_[16][4] = {};   // vertex shader int constants
    int pixelShaderIntConstants_[16][4] = {};    // pixel shader int constants
    bool vertexShaderBoolConstants_[16][4] = {}; // vertex shader bool constants
    bool pixelShaderBoolConstants_[16][4] = {};  // pixel shader bool constants

    // Phase 4: shader objects
    D3D9VertexShader* vertexShader_ = nullptr;
    D3D9PixelShader* pixelShader_ = nullptr;

    // F55: texture stage bindings (ref device+0xcf8 stage array,
    // SetTexture FUN_077ce6d0 / GetTexture FUN_077ce668). Ref defers the
    // renderer binding via dirty bits (+0x33c0 |= 4, +0x33c4 |= 1<<stage)
    // consumed at draw time; the port propagates immediately via
    // renderer slot22 — observably identical final state.
    IDirect3DBaseTexture9* stageTex_[16] = {};

    // Phase 4: buffer objects
    D3D9VertexBuffer* vertexBuffers_[20] = {};   // per-stream bindings (SetStreamSource)
    D3D9IndexBuffer* indexBuffer_ = nullptr;      // current index binding (SetIndices)
    D3D9VertexDecl* vertexDeclHost_ = nullptr;    // current decl host (SetVertexDeclaration)

    // F49: created-object lists for device-lifetime cleanup (each holds +1)
    std::vector<D3D9VertexBuffer*> createdVBs_;
    std::vector<D3D9IndexBuffer*> createdIBs_;
    std::vector<D3D9VertexDecl*> createdDecls_;

    // Friend helper functions (defined in .cpp)
    friend void initHelper1_BuildSurfaces(D3D9Device* device, const D3DPRESENT_PARAMETERS* pp);
    friend void initHelper2_ResetState(D3D9Device* device);
    friend void initHelper3_BindBackbuffer(D3D9Device* device);
    friend bool is_dxt(uint32_t f);
    friend uint32_t block_bytes(uint32_t f);
    friend void releaseSurface(struct D3D9Surface* surf);
    friend void releaseWrapper(class D3D9SurfaceWrapper* wrapper);
};

// ===========================================================================
// F49: host COM wrappers implementing the real D3D9 interface vtables.
// The bridge shims make host virtual calls on these objects (e.g.
// buffer_lock in d3d9_bridge.cpp calls b->GetDesc/b->Lock), so plain
// structs are not ABI-safe. Reference layouts (evidence):
//   VB/IB wrapper: 0x88 bytes, FUN_077cb9d0 — vtable@0x00 (0x79f4b00),
//     refCount@0x08, device@0x10, Usage@0x24, Pool@0x28, Length@0x2c,
//     FVF@0x30, staging ptr@0x38 (ref stages in system memory; the port
//     maps the GL buffer directly — non-critical difference).
//   Decl object: 0x60 bytes, FUN_078cfbb8 — vtable@0x00 (0x79fec8),
//     refCount@0x08, device@0x10, element vector@0x18, poolHandle@0x30,
//     attribute vector@0x38, magic 0x0202020202020202@0x54.
// Port ownership: GL names are created device-side (F48 pattern); the
// renderer VB/decl pools resolve handles for applyVertexAttributes.
// ===========================================================================

class D3D9VertexBuffer : public IDirect3DVertexBuffer9 {
public:
    D3D9VertexBuffer(D3D9Device* device, unsigned glBuffer,
                     unsigned poolHandle, unsigned size, unsigned usage,
                     unsigned fvf)
        : device_(device), glBuffer_(glBuffer), poolHandle_(poolHandle),
          size_(size), usage_(usage), fvf_(fvf) {}

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    STDMETHOD(SetPrivateData)(THIS_ REFGUID guid, const void* data,
                              DWORD data_size, DWORD flags) override {
        (void)guid; (void)data; (void)data_size; (void)flags;
        return D3D_OK;
    }
    STDMETHOD(GetPrivateData)(THIS_ REFGUID refguid, void* pData,
                              DWORD* pSizeOfData) override {
        (void)refguid; (void)pData;
        if (pSizeOfData) *pSizeOfData = 0;
        return D3DERR_NOTFOUND;
    }
    STDMETHOD(FreePrivateData)(THIS_ REFGUID refguid) override {
        (void)refguid;
        return D3D_OK;
    }
    STDMETHOD_(DWORD, SetPriority)(THIS_ DWORD PriorityNew) override {
        DWORD old = priority_;
        priority_ = PriorityNew;
        return old;
    }
    STDMETHOD_(DWORD, GetPriority)(THIS) override { return priority_; }
    STDMETHOD_(void, PreLoad)(THIS) override {}
    STDMETHOD_(D3DRESOURCETYPE, GetType)(THIS) override {
        return D3DRTYPE_VERTEXBUFFER;
    }
    STDMETHOD(Lock)(THIS_ UINT OffsetToLock, UINT SizeToLock,
                    void** ppbData, DWORD Flags) override {
        (void)Flags;
        if (!ppbData) return D3DERR_INVALIDCALL;
        if (locked_) return D3DERR_INVALIDCALL;
        glBindBuffer(GL_ARRAY_BUFFER, glBuffer_);
        void* ptr = glMapBufferRange(GL_ARRAY_BUFFER, OffsetToLock, SizeToLock,
                                     GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT);
        if (!ptr) return D3DERR_OUTOFVIDEOMEMORY;
        locked_ = true;
        *ppbData = ptr;
        return D3D_OK;
    }
    STDMETHOD(Unlock)(THIS) override {
        if (!locked_) return D3DERR_INVALIDCALL;
        glUnmapBuffer(GL_ARRAY_BUFFER);
        locked_ = false;
        return D3D_OK;
    }
    STDMETHOD(GetDesc)(THIS_ D3DVERTEXBUFFER_DESC* pDesc) override {
        if (!pDesc) return D3DERR_INVALIDCALL;
        pDesc->Format = D3DFMT_UNKNOWN; // no FVF->format decode in port
        pDesc->Type = D3DRTYPE_VERTEXBUFFER;
        pDesc->Usage = usage_;
        pDesc->Pool = D3DPOOL_DEFAULT;
        pDesc->Size = size_;
        pDesc->FVF = fvf_;
        return D3D_OK;
    }

    unsigned poolHandle() const { return poolHandle_; }
    unsigned glBuffer() const { return glBuffer_; }

private:
    D3D9Device* device_;
    unsigned glBuffer_;
    unsigned poolHandle_; // renderer VB pool handle (1-based)
    unsigned size_;
    unsigned usage_;
    unsigned fvf_;
    DWORD priority_ = 0;
    bool locked_ = false;
    ULONG refCount_ = 1;
};

class D3D9IndexBuffer : public IDirect3DIndexBuffer9 {
public:
    D3D9IndexBuffer(D3D9Device* device, unsigned glBuffer, unsigned poolHandle,
                    unsigned size, D3DFORMAT format, unsigned usage)
        : device_(device), glBuffer_(glBuffer), poolHandle_(poolHandle),
          size_(size), format_(format), usage_(usage) {}

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    STDMETHOD(SetPrivateData)(THIS_ REFGUID guid, const void* data,
                              DWORD data_size, DWORD flags) override {
        (void)guid; (void)data; (void)data_size; (void)flags;
        return D3D_OK;
    }
    STDMETHOD(GetPrivateData)(THIS_ REFGUID refguid, void* pData,
                              DWORD* pSizeOfData) override {
        (void)refguid; (void)pData;
        if (pSizeOfData) *pSizeOfData = 0;
        return D3DERR_NOTFOUND;
    }
    STDMETHOD(FreePrivateData)(THIS_ REFGUID refguid) override {
        (void)refguid;
        return D3D_OK;
    }
    STDMETHOD_(DWORD, SetPriority)(THIS_ DWORD PriorityNew) override {
        DWORD old = priority_;
        priority_ = PriorityNew;
        return old;
    }
    STDMETHOD_(DWORD, GetPriority)(THIS) override { return priority_; }
    STDMETHOD_(void, PreLoad)(THIS) override {}
    STDMETHOD_(D3DRESOURCETYPE, GetType)(THIS) override {
        return D3DRTYPE_INDEXBUFFER;
    }
    STDMETHOD(Lock)(THIS_ UINT OffsetToLock, UINT SizeToLock,
                    void** ppbData, DWORD Flags) override {
        (void)Flags;
        if (!ppbData) return D3DERR_INVALIDCALL;
        if (locked_) return D3DERR_INVALIDCALL;
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, glBuffer_);
        void* ptr = glMapBufferRange(GL_ELEMENT_ARRAY_BUFFER, OffsetToLock,
                                     SizeToLock,
                                     GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT);
        if (!ptr) return D3DERR_OUTOFVIDEOMEMORY;
        locked_ = true;
        *ppbData = ptr;
        return D3D_OK;
    }
    STDMETHOD(Unlock)(THIS) override {
        if (!locked_) return D3DERR_INVALIDCALL;
        glUnmapBuffer(GL_ELEMENT_ARRAY_BUFFER);
        locked_ = false;
        return D3D_OK;
    }
    STDMETHOD(GetDesc)(THIS_ D3DINDEXBUFFER_DESC* pDesc) override {
        if (!pDesc) return D3DERR_INVALIDCALL;
        pDesc->Format = format_;
        pDesc->Type = D3DRTYPE_INDEXBUFFER;
        pDesc->Usage = usage_;
        pDesc->Pool = D3DPOOL_DEFAULT;
        pDesc->Size = size_;
        return D3D_OK;
    }

    unsigned poolHandle() const { return poolHandle_; }
    unsigned glBuffer() const { return glBuffer_; }
    D3DFORMAT format() const { return format_; }

private:
    D3D9Device* device_;
    unsigned glBuffer_;
    unsigned poolHandle_;
    unsigned size_;
    D3DFORMAT format_;
    unsigned usage_;
    DWORD priority_ = 0;
    bool locked_ = false;
    ULONG refCount_ = 1;
};

class D3D9VertexDecl : public IDirect3DVertexDeclaration9 {
public:
    D3D9VertexDecl(D3D9Device* device, unsigned poolHandle)
        : device_(device), poolHandle_(poolHandle) {}

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    // Ref FUN_078cfbb8 stores the element array plus a {0x11000000ff}
    // terminator ({Stream=0xFF, Type=0x11}); GetDeclaration hands the
    // elements back with the terminator appended.
    STDMETHOD(GetDeclaration)(THIS_ D3DVERTEXELEMENT9* pDecl,
                              UINT* pNumElements) override {
        if (!pNumElements) return D3DERR_INVALIDCALL;
        if (pDecl) {
            for (unsigned i = 0; i < elementCount_; ++i) {
                pDecl[i] = elements_[i];
            }
            D3DVERTEXELEMENT9& end = pDecl[elementCount_];
            end.Stream = 0xFF;
            end.Offset = 0;
            end.Type = 0x11; // D3DDECLTYPE_UNUSED
            end.Method = 0;
            end.Usage = 0;
            end.UsageIndex = 0;
        }
        *pNumElements = elementCount_;
        return D3D_OK;
    }

    void setElements(const D3DVERTEXELEMENT9* elements, unsigned count) {
        elements_.assign(elements, elements + count);
        elementCount_ = count;
    }
    unsigned poolHandle() const { return poolHandle_; }

private:
    D3D9Device* device_;
    unsigned poolHandle_; // renderer decl pool handle (ref +0x30)
    std::vector<D3DVERTEXELEMENT9> elements_;
    unsigned elementCount_ = 0; // terminator excluded
    ULONG refCount_ = 1;
};

// ===========================================================================
// F50: surface wrapper — real IDirect3DSurface9 vtable (ref wrapper 0x30
// bytes, vtable 0x79f4610; FUN_078cbd00/078cbdc4 build it, FUN_077cccb0/
// FUN_077ccefc bind it). Bridge shims call host virtuals (s->GetDesc,
// s->LockRect, s->UnlockRect, s->GetContainer), so the plain-struct version
// was not ABI-safe.
//
// Ownership: the wrapper deletes its surface on final Release unless the
// surface is device-owned (backbuffer/auto-DS, freed by the device dtor).
// Ref couples surfaces via refCount (+1 per wrapper); the port uses the
// deviceOwned flag instead — observably identical lifetimes.
//
// LockRect: CPU mirror, read back via a temp FBO (texture surfaces) or
// glReadPixels on the default framebuffer (backbuffer). UnlockRect uploads
// the mirror back (skipped for the backbuffer — the game never writes it
// through LockRect; StretchRect/Present cover that path). Non-critical
// differences documented in the roadmap.
// ===========================================================================
class D3D9SurfaceWrapper : public IDirect3DSurface9 {
public:
    D3D9SurfaceWrapper(D3D9Device* device, D3D9Surface* surface)
        : device_(device), surface_(surface) {
        if (surface_) ++surface_->refCount;
    }
    ~D3D9SurfaceWrapper();

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    STDMETHOD(SetPrivateData)(THIS_ REFGUID guid, const void* data,
                              DWORD data_size, DWORD flags) override {
        (void)guid; (void)data; (void)data_size; (void)flags;
        return D3D_OK;
    }
    STDMETHOD(GetPrivateData)(THIS_ REFGUID refguid, void* pData,
                              DWORD* pSizeOfData) override {
        (void)refguid; (void)pData;
        if (pSizeOfData) *pSizeOfData = 0;
        return D3DERR_NOTFOUND;
    }
    STDMETHOD(FreePrivateData)(THIS_ REFGUID refguid) override {
        (void)refguid;
        return D3D_OK;
    }
    STDMETHOD_(DWORD, SetPriority)(THIS_ DWORD PriorityNew) override {
        DWORD old = priority_;
        priority_ = PriorityNew;
        return old;
    }
    STDMETHOD_(DWORD, GetPriority)(THIS) override { return priority_; }
    STDMETHOD_(void, PreLoad)(THIS) override {}
    STDMETHOD_(D3DRESOURCETYPE, GetType)(THIS) override {
        return D3DRTYPE_SURFACE;
    }
    // Ref has a real container (owning texture); the port surfaces are not
    // texture-backed objects, so there is no container to hand out.
    STDMETHOD(GetContainer)(THIS_ REFIID riid, void** ppContainer) override {
        (void)riid;
        if (ppContainer) *ppContainer = nullptr;
        return D3DERR_NOTAVAILABLE;
    }
    STDMETHOD(GetDesc)(THIS_ D3DSURFACE_DESC* pDesc) override {
        if (!pDesc || !surface_) return D3DERR_INVALIDCALL;
        pDesc->Width = surface_->width;
        pDesc->Height = surface_->height;
        pDesc->Format = (D3DFORMAT)surface_->format;
        pDesc->Type = D3DRTYPE_SURFACE;
        pDesc->Usage = 0;
        pDesc->Pool = D3DPOOL_DEFAULT;
        pDesc->MultiSampleType = D3DMULTISAMPLE_NONE;
        pDesc->MultiSampleQuality = 0;
        return D3D_OK;
    }
    STDMETHOD(LockRect)(THIS_ D3DLOCKED_RECT* locked_rect, const RECT* rect,
                        DWORD Flags) override;
    STDMETHOD(UnlockRect)(THIS) override;
    STDMETHOD(GetDC)(THIS_ HDC* phdc) override {
        if (phdc) *phdc = nullptr;
        return D3DERR_INVALIDCALL;
    }
    STDMETHOD(ReleaseDC)(THIS_ HDC hdc) override {
        (void)hdc;
        return D3DERR_INVALIDCALL;
    }

    D3D9Surface* surface() const { return surface_; }

private:
    D3D9Device* device_;
    D3D9Surface* surface_;
    ULONG refCount_ = 1;
    DWORD priority_ = 0;
};

// ===========================================================================
// F53: texture wrapper — real IDirect3DTexture9 vtable (24 methods).
// Bridge shims call host virtuals: t->GetLevelDesc / t->LockRect(level,..)
// / t->UnlockRect(level) (d3d9_bridge.cpp) + generated resource/base-texture
// shims. GL name owned by this object (deleted in dtor); GetSurfaceLevel
// hands out level surfaces that SHARE the GL name (glShared — releaseSurface
// skips glDeleteTextures for those).
// ===========================================================================
class D3D9Texture : public IDirect3DTexture9 {
public:
    D3D9Texture(D3D9Device* device, unsigned glTexture, unsigned width,
                unsigned height, unsigned levels, unsigned usage,
                uint32_t format, unsigned pool, void* renderer,
                uint32_t internalFmt, unsigned uploadFmt,
                unsigned uploadType)
        : device_(device), glTexture_(glTexture), width_(width),
          height_(height), levels_(levels ? levels : 1), usage_(usage),
          format_(format), pool_(pool), renderer_(renderer),
          internalFmt_(internalFmt), uploadFmt_(uploadFmt),
          uploadType_(uploadType) {}
    ~D3D9Texture();

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    STDMETHOD(SetPrivateData)(THIS_ REFGUID guid, const void* data,
                              DWORD data_size, DWORD flags) override {
        (void)guid; (void)data; (void)data_size; (void)flags;
        return D3D_OK;
    }
    STDMETHOD(GetPrivateData)(THIS_ REFGUID refguid, void* pData,
                              DWORD* pSizeOfData) override {
        (void)refguid; (void)pData;
        if (pSizeOfData) *pSizeOfData = 0;
        return D3DERR_NOTFOUND;
    }
    STDMETHOD(FreePrivateData)(THIS_ REFGUID refguid) override {
        (void)refguid;
        return D3D_OK;
    }
    STDMETHOD_(DWORD, SetPriority)(THIS_ DWORD PriorityNew) override {
        DWORD old = priority_;
        priority_ = PriorityNew;
        return old;
    }
    STDMETHOD_(DWORD, GetPriority)(THIS) override { return priority_; }
    STDMETHOD_(void, PreLoad)(THIS) override {}
    STDMETHOD_(D3DRESOURCETYPE, GetType)(THIS) override {
        return D3DRTYPE_TEXTURE;
    }
    STDMETHOD_(DWORD, SetLOD)(THIS_ DWORD LODNew) override {
        DWORD old;
        memcpy(&old, &lod_, sizeof(old));
        float f;
        memcpy(&f, &LODNew, sizeof(f));
        lod_ = f;
        return old;
    }
    STDMETHOD_(DWORD, GetLOD)(THIS) override {
        DWORD bits;
        memcpy(&bits, &lod_, sizeof(bits));
        return bits;
    }
    STDMETHOD_(DWORD, GetLevelCount)(THIS) override { return levels_; }
    STDMETHOD(SetAutoGenFilterType)(THIS_ D3DTEXTUREFILTERTYPE FilterType) override {
        autoGenFilter_ = FilterType;
        return D3D_OK;
    }
    STDMETHOD_(D3DTEXTUREFILTERTYPE, GetAutoGenFilterType)(THIS) override {
        return autoGenFilter_;
    }
    STDMETHOD_(void, GenerateMipSubLevels)(THIS) override {
        if (!glTexture_) return;
        glBindTexture(GL_TEXTURE_2D, glTexture_);
        glGenerateMipmap(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    STDMETHOD(GetLevelDesc)(THIS_ UINT Level,
                            D3DSURFACE_DESC* pDesc) override;
    STDMETHOD(GetSurfaceLevel)(THIS_ UINT Level,
                               IDirect3DSurface9** ppSurfaceLevel) override;
    STDMETHOD(LockRect)(THIS_ UINT Level, D3DLOCKED_RECT* locked_rect,
                        const RECT* rect, DWORD Flags) override;
    STDMETHOD(UnlockRect)(THIS_ UINT Level) override;
    STDMETHOD(AddDirtyRect)(THIS_ const RECT* dirty_rect) override {
        if (dirty_rect) lastDirty_ = *dirty_rect;
        return D3D_OK;
    }

    unsigned glTexture() const { return glTexture_; }
    uint32_t format() const { return format_; }
    unsigned width() const { return width_; }
    unsigned height() const { return height_; }
    unsigned levels() const { return levels_; }
    uint8_t* mirror() const { return mirror_; }
    // F55: renderer texture-pool handle (registerTexture at CreateTexture,
    // unregistered in the dtor; SetTexture forwards it via renderer slot22)
    unsigned poolHandle() const { return poolHandle_; }
    void setPoolHandle(unsigned h) { poolHandle_ = h; }

private:
    D3D9Device* device_;
    unsigned glTexture_;
    unsigned poolHandle_ = 0;
    unsigned width_;
    unsigned height_;
    unsigned levels_;
    unsigned usage_;
    uint32_t format_;
    unsigned pool_;
    void* renderer_;
    uint32_t internalFmt_;
    unsigned uploadFmt_;   // F53: GL format/type for UnlockRect uploads
    unsigned uploadType_;
    float lod_ = 0.0f;
    D3DTEXTUREFILTERTYPE autoGenFilter_ = D3DTEXF_NONE;
    RECT lastDirty_ = {};
    uint8_t* mirror_ = nullptr;   // single mirror, resized per locked level
    uint32_t mirrorPitch_ = 0;
    bool locked_ = false;
    ULONG refCount_ = 1;
    DWORD priority_ = 0;
};

// ===========================================================================
// F56: cube texture — real IDirect3DCubeTexture9 vtable (22 methods).
// Bridge shims call host virtuals: t->GetCubeMapSurface / t->LockRect(face,
// level, ...) / t->UnlockRect(face, level) / t->GetLevelDesc + generated
// resource/base-texture shims. GL cube map owned by this object; face
// surfaces share it via glShared (face/level carried on the surface).
// ===========================================================================
class D3D9CubeTexture : public IDirect3DCubeTexture9 {
public:
    D3D9CubeTexture(D3D9Device* device, unsigned glTexture, unsigned edgeLength,
                    unsigned levels, unsigned usage, uint32_t format,
                    unsigned pool, void* renderer, uint32_t internalFmt,
                    unsigned uploadFmt, unsigned uploadType)
        : device_(device), glTexture_(glTexture), edgeLength_(edgeLength),
          levels_(levels ? levels : 1), usage_(usage), format_(format),
          pool_(pool), renderer_(renderer), internalFmt_(internalFmt),
          uploadFmt_(uploadFmt), uploadType_(uploadType) {}
    ~D3D9CubeTexture();

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    STDMETHOD(SetPrivateData)(THIS_ REFGUID guid, const void* data,
                              DWORD data_size, DWORD flags) override {
        (void)guid; (void)data; (void)data_size; (void)flags;
        return D3D_OK;
    }
    STDMETHOD(GetPrivateData)(THIS_ REFGUID refguid, void* pData,
                              DWORD* pSizeOfData) override {
        (void)refguid; (void)pData;
        if (pSizeOfData) *pSizeOfData = 0;
        return D3DERR_NOTFOUND;
    }
    STDMETHOD(FreePrivateData)(THIS_ REFGUID refguid) override {
        (void)refguid;
        return D3D_OK;
    }
    STDMETHOD_(DWORD, SetPriority)(THIS_ DWORD PriorityNew) override {
        DWORD old = priority_;
        priority_ = PriorityNew;
        return old;
    }
    STDMETHOD_(DWORD, GetPriority)(THIS) override { return priority_; }
    STDMETHOD_(void, PreLoad)(THIS) override {}
    STDMETHOD_(D3DRESOURCETYPE, GetType)(THIS) override {
        return D3DRTYPE_CUBETEXTURE;
    }
    STDMETHOD_(DWORD, SetLOD)(THIS_ DWORD LODNew) override {
        DWORD old;
        memcpy(&old, &lod_, sizeof(old));
        float f;
        memcpy(&f, &LODNew, sizeof(f));
        lod_ = f;
        return old;
    }
    STDMETHOD_(DWORD, GetLOD)(THIS) override {
        DWORD bits;
        memcpy(&bits, &lod_, sizeof(bits));
        return bits;
    }
    STDMETHOD_(DWORD, GetLevelCount)(THIS) override { return levels_; }
    STDMETHOD(SetAutoGenFilterType)(THIS_ D3DTEXTUREFILTERTYPE FilterType) override {
        autoGenFilter_ = FilterType;
        return D3D_OK;
    }
    STDMETHOD_(D3DTEXTUREFILTERTYPE, GetAutoGenFilterType)(THIS) override {
        return autoGenFilter_;
    }
    STDMETHOD_(void, GenerateMipSubLevels)(THIS) override {
        if (!glTexture_) return;
        glBindTexture(GL_TEXTURE_CUBE_MAP, glTexture_);
        glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
        glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    }
    STDMETHOD(GetLevelDesc)(THIS_ UINT Level,
                            D3DSURFACE_DESC* pDesc) override;
    STDMETHOD(GetCubeMapSurface)(THIS_ D3DCUBEMAP_FACES FaceType, UINT Level,
                                 IDirect3DSurface9** ppCubeMapSurface) override;
    STDMETHOD(LockRect)(THIS_ D3DCUBEMAP_FACES face, UINT Level,
                        D3DLOCKED_RECT* locked_rect, const RECT* rect,
                        DWORD Flags) override;
    STDMETHOD(UnlockRect)(THIS_ D3DCUBEMAP_FACES FaceType,
                          UINT Level) override;
    STDMETHOD(AddDirtyRect)(THIS_ D3DCUBEMAP_FACES face,
                            const RECT* dirty_rect) override {
        (void)face;
        if (dirty_rect) lastDirty_ = *dirty_rect;
        return D3D_OK;
    }

    unsigned glTexture() const { return glTexture_; }
    unsigned poolHandle() const { return poolHandle_; }
    void setPoolHandle(unsigned h) { poolHandle_ = h; }

private:
    D3D9Device* device_;
    unsigned glTexture_;
    unsigned edgeLength_;
    unsigned levels_;
    unsigned usage_;
    uint32_t format_;
    unsigned pool_;
    void* renderer_;
    uint32_t internalFmt_;
    unsigned uploadFmt_;
    unsigned uploadType_;
    unsigned poolHandle_ = 0;
    float lod_ = 0.0f;
    D3DTEXTUREFILTERTYPE autoGenFilter_ = D3DTEXF_NONE;
    RECT lastDirty_ = {};
    uint8_t* mirror_ = nullptr;
    uint32_t mirrorPitch_ = 0;
    bool locked_ = false;
    ULONG refCount_ = 1;
    DWORD priority_ = 0;
};

// ===========================================================================
// F53: shader wrappers — real vtables (bridge calls GetDevice/GetFunction).
// GetFunction: the port generates GLSL directly from FF state and keeps no
// DX bytecode; ref GetFunction behavior undecoded — graceful NOTAVAILABLE
// instead of a crash (vtable now exists). Revisit with shader-wrapper
// vtable evidence if the game requires real bytecode retrieval.
// ===========================================================================
class D3D9VertexShader : public IDirect3DVertexShader9 {
public:
    explicit D3D9VertexShader(D3D9Device* device) : device_(device) {}
    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    STDMETHOD(GetFunction)(THIS_ void* pData, UINT* pSizeOfData) override {
        (void)pData;
        if (pSizeOfData) *pSizeOfData = 0;
        return D3DERR_NOTAVAILABLE;
    }
private:
    D3D9Device* device_;
    ULONG refCount_ = 1;
};

class D3D9PixelShader : public IDirect3DPixelShader9 {
public:
    explicit D3D9PixelShader(D3D9Device* device) : device_(device) {}
    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid,
                                        void** ppvObject) override {
        (void)riid;
        if (!ppvObject) return E_POINTER;
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    STDMETHOD_(ULONG, AddRef)(THIS) override { return ++refCount_; }
    STDMETHOD_(ULONG, Release)(THIS) override {
        ULONG v = --refCount_;
        if (v == 0) delete this;
        return v;
    }
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override {
        if (!ppDevice) return D3DERR_INVALIDCALL;
        *ppDevice = device_;
        if (device_) device_->AddRef();
        return S_OK;
    }
    STDMETHOD(GetFunction)(THIS_ void* pData, UINT* pSizeOfData) override {
        (void)pData;
        if (pSizeOfData) *pSizeOfData = 0;
        return D3DERR_NOTAVAILABLE;
    }
private:
    D3D9Device* device_;
    ULONG refCount_ = 1;
};

IDirect3D9* D3D9Create9();
