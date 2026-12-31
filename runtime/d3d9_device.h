// runtime/d3d9_device.h — Ported IDirect3D9, IDirect3DDevice9, IDirect3DSwapChain9
#pragma once
#include <d3d9.h>
#include <cstdint>

namespace gfx {
class Renderer;
}

class D3D9Root : public IDirect3D9 {
public:
    D3D9Root();
    virtual ~D3D9Root();

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid, void** ppvObject) override;
    STDMETHOD_(ULONG, AddRef)(THIS) override;
    STDMETHOD_(ULONG, Release)(THIS) override;

    STDMETHOD(RegisterSoftwareDevice)(THIS_ void* pInitializeFunction) override;
    STDMETHOD_(UINT, GetAdapterCount)(THIS) override;
    STDMETHOD(GetAdapterIdentifier)(THIS_ UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier) override;
    STDMETHOD_(UINT, GetAdapterModeCount)(THIS_ UINT Adapter, D3DFORMAT Format) override;
    STDMETHOD(EnumAdapterModes)(THIS_ UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode) override;
    STDMETHOD(GetAdapterDisplayMode)(THIS_ UINT Adapter, D3DDISPLAYMODE* pMode) override;
    STDMETHOD(CheckDeviceType)(THIS_ UINT iAdapter, D3DDEVTYPE DevType, D3DFORMAT DisplayFormat, D3DFORMAT BackBufferFormat, WINBOOL bWindowed) override;
    STDMETHOD(CheckDeviceFormat)(THIS_ UINT iAdapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage, D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) override;
    STDMETHOD(CheckDeviceMultiSampleType)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat, WINBOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType, DWORD* pQualityLevels) override;
    STDMETHOD(CheckDepthStencilMatch)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat) override;
    STDMETHOD(CheckDeviceFormatConversion)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SourceFormat, D3DFORMAT TargetFormat) override;
    STDMETHOD(GetDeviceCaps)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps) override;
    STDMETHOD_(HMONITOR, GetAdapterMonitor)(THIS_ UINT Adapter) override;
    STDMETHOD(CreateDevice)(THIS_ UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DDevice9** ppReturnedDeviceInterface) override;

private:
    LONG refCount_ = 1;
};

class D3D9SwapChain : public IDirect3DSwapChain9 {
public:
    D3D9SwapChain(class D3D9Device* device);
    virtual ~D3D9SwapChain();

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid, void** ppvObject) override;
    STDMETHOD_(ULONG, AddRef)(THIS) override;
    STDMETHOD_(ULONG, Release)(THIS) override;

    STDMETHOD(Present)(THIS_ const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion, DWORD dwFlags) override;
    STDMETHOD(GetFrontBufferData)(THIS_ IDirect3DSurface9* pDestSurface) override;
    STDMETHOD(GetBackBuffer)(THIS_ UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer) override;
    STDMETHOD(GetRasterStatus)(THIS_ D3DRASTER_STATUS* pRasterStatus) override;
    STDMETHOD(GetDisplayMode)(THIS_ D3DDISPLAYMODE* pMode) override;
    STDMETHOD(GetDevice)(THIS_ IDirect3DDevice9** ppDevice) override;
    STDMETHOD(GetPresentParameters)(THIS_ D3DPRESENT_PARAMETERS* pPresentationParameters) override;

private:
    LONG refCount_ = 1;
    class D3D9Device* device_;
};

class D3D9Device : public IDirect3DDevice9 {
public:
    D3D9Device(IDirect3D9* d3d, gfx::Renderer* renderer, const D3DPRESENT_PARAMETERS& pp, DWORD behaviorFlags);
    virtual ~D3D9Device();

    STDMETHOD_(HRESULT, QueryInterface)(THIS_ REFIID riid, void** ppvObject) override;
    STDMETHOD_(ULONG, AddRef)(THIS) override;
    STDMETHOD_(ULONG, Release)(THIS) override;

    // Early / real methods (F22)
    STDMETHOD(TestCooperativeLevel)(THIS) override;
    STDMETHOD_(UINT, GetAvailableTextureMem)(THIS) override;
    STDMETHOD(EvictManagedResources)(THIS) override;
    STDMETHOD(GetDirect3D)(THIS_ IDirect3D9** ppD3D9) override;
    STDMETHOD(GetDeviceCaps)(THIS_ D3DCAPS9* pCaps) override;
    STDMETHOD(GetDisplayMode)(THIS_ UINT iSwapChain, D3DDISPLAYMODE* pMode) override;
    STDMETHOD(GetCreationParameters)(THIS_ D3DDEVICE_CREATION_PARAMETERS* pParameters) override;
    STDMETHOD(SetCursorProperties)(THIS_ UINT XHotSpot, UINT YHotSpot, IDirect3DSurface9* pCursorBitmap) override;
    STDMETHOD_(void, SetCursorPosition)(THIS_ int X, int Y, DWORD Flags) override;
    STDMETHOD_(WINBOOL, ShowCursor)(THIS_ WINBOOL bShow) override;
    STDMETHOD(CreateAdditionalSwapChain)(THIS_ D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain9** ppSwapChain) override;
    STDMETHOD(GetSwapChain)(THIS_ UINT iSwapChain, IDirect3DSwapChain9** ppSwapChain) override;
    STDMETHOD_(UINT, GetNumberOfSwapChains)(THIS) override;
    STDMETHOD(Reset)(THIS_ D3DPRESENT_PARAMETERS* pPresentationParameters) override;
    STDMETHOD(Present)(THIS_ const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion) override;
    STDMETHOD(GetBackBuffer)(THIS_ UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer) override;

    // Remaining methods stubbed to S_OK / standard return values for Phase 1
    #define STUB_METHOD_RET(rettype, name, args) STDMETHOD_(rettype, name)(THIS_ args) override { return (rettype)0; }
    #define STUB_METHOD(name, args) STDMETHOD(name)(THIS_ args) override { return D3D_OK; }

    STUB_METHOD(GetRasterStatus, UINT iSwapChain, D3DRASTER_STATUS* pRasterStatus)
    STUB_METHOD(SetDialogBoxMode, WINBOOL bEnableDialogs)
    STUB_METHOD_(void, SetGammaRamp, UINT iSwapChain, DWORD Flags, const D3DGAMMARAMP* pRamp)
    STUB_METHOD_(void, GetGammaRamp, UINT iSwapChain, D3DGAMMARAMP* pRamp)
    STUB_METHOD(CreateTexture, UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle)
    STUB_METHOD(CreateVolumeTexture, UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle)
    STUB_METHOD(CreateCubeTexture, UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9** ppCubeTexture, HANDLE* pSharedHandle)
    STUB_METHOD(CreateVertexBuffer, UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle)
    STUB_METHOD(CreateIndexBuffer, UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle)
    STUB_METHOD(CreateSurface, UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
    STUB_METHOD(CreateRenderTarget, UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, WINBOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
    STUB_METHOD(CreateDepthStencilSurface, UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, WINBOOL Discard, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
    STUB_METHOD(UpdateSurface, IDirect3DSurface9* pSourceSurface, const RECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, const POINT* pDestinationPoint)
    STUB_METHOD(UpdateTexture, IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture)
    STUB_METHOD(GetRenderTargetData, IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface)
    STUB_METHOD(GetFrontBufferData, UINT iSwapChain, IDirect3DSurface9* pDestSurface)
    STUB_METHOD(StretchRect, IDirect3DSurface9* pSourceSurface, const RECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, const RECT* pDestinationRect, D3DTEXTUREFILTERTYPE Filter)
    STUB_METHOD(ColorFill, IDirect3DSurface9* pSurface, const RECT* pRect, D3DCOLOR color)
    STUB_METHOD(CreateOffscreenPlainSurface, UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
    STUB_METHOD(SetRenderTarget, DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget)
    STUB_METHOD(GetRenderTarget, DWORD RenderTargetIndex, IDirect3DSurface9** ppRenderTarget)
    STUB_METHOD(SetDepthStencilSurface, IDirect3DSurface9* pNewZStencil)
    STUB_METHOD(GetDepthStencilSurface, IDirect3DSurface9** ppZStencilSurface)
    STUB_METHOD(BeginScene)
    STUB_METHOD(EndScene)
    STUB_METHOD(Clear, DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
    STUB_METHOD(SetTransform, D3DTRANSFORMSTATE State, const D3DMATRIX* pMatrix)
    STUB_METHOD(GetTransform, D3DTRANSFORMSTATE State, D3DMATRIX* pMatrix)
    STUB_METHOD(MultiplyTransform, D3DTRANSFORMSTATE State, const D3DMATRIX* pMatrix)
    STUB_METHOD(SetViewport, const D3DVIEWPORT9* pViewport)
    STUB_METHOD(GetViewport, D3DVIEWPORT9* pViewport)
    STUB_METHOD(SetMaterial, const D3DMATERIAL9* pMaterial)
    STUB_METHOD(GetMaterial, D3DMATERIAL9* pMaterial)
    STUB_METHOD(SetLight, DWORD Index, const D3DLIGHT9* pLight)
    STUB_METHOD(GetLight, DWORD Index, D3DLIGHT9* pLight)
    STUB_METHOD(LightEnable, DWORD Index, WINBOOL Enable)
    STUB_METHOD(GetLightEnable, DWORD Index, WINBOOL* pEnable)
    STUB_METHOD(SetClipPlane, DWORD Index, const float* pPlane)
    STUB_METHOD(GetClipPlane, DWORD Index, float* pPlane)
    STUB_METHOD(SetRenderState, D3DRENDERSTATETYPE State, DWORD Value)
    STUB_METHOD(GetRenderState, D3DRENDERSTATETYPE State, DWORD* pValue)
    STUB_METHOD(CreateStateBlock, D3DSTATEBLOCKTYPE Type, IDirect3DStateBlock9** ppSB)
    STUB_METHOD(BeginStateBlock)
    STUB_METHOD(EndStateBlock, IDirect3DStateBlock9** ppSB)
    STUB_METHOD(SetClipStatus, const D3DCLIPSTATUS9* pClipStatus)
    STUB_METHOD(GetClipStatus, D3DCLIPSTATUS9* pClipStatus)
    STUB_METHOD(GetTexture, DWORD Stage, IDirect3DBaseTexture9** ppTexture)
    STUB_METHOD(SetTexture, DWORD Stage, IDirect3DBaseTexture9* pTexture)
    STUB_METHOD(GetTextureStageState, DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue)
    STUB_METHOD(SetTextureStageState, DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
    STUB_METHOD(GetSamplerState, DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue)
    STUB_METHOD(SetSamplerState, DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
    STUB_METHOD(ValidateDevice, DWORD* pNumPasses)
    STUB_METHOD(SetPaletteEntries, UINT PaletteNumber, const PALETTEENTRY* pEntries)
    STUB_METHOD(GetPaletteEntries, UINT PaletteNumber, PALETTEENTRY* pEntries)
    STUB_METHOD(SetCurrentTexturePalette, UINT PaletteNumber)
    STUB_METHOD(GetCurrentTexturePalette, UINT* pPaletteNumber)
    STUB_METHOD(SetScissorRect, const RECT* pRect)
    STUB_METHOD(GetScissorRect, RECT* pRect)
    STUB_METHOD(SetSoftwareVertexProcessing, WINBOOL bSoftware)
    STUB_METHOD_(WINBOOL, GetSoftwareVertexProcessing, THIS)
    STUB_METHOD(SetNPatchMode, float nSegments)
    STUB_METHOD_(float, GetNPatchMode, THIS)
    STUB_METHOD(DrawPrimitive, D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
    STUB_METHOD(DrawIndexedPrimitive, D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount)
    STUB_METHOD(DrawPrimitiveUP, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
    STUB_METHOD(DrawIndexedPrimitiveUP, D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat, IDirect3DVertexBuffer9** ppData) // simplified
    STUB_METHOD(ProcessVertices, UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer9* pDestVertexBuffer, IDirect3DVertexDeclaration9* pDecl, DWORD Flags)
    STUB_METHOD(CreateVertexDeclaration, const D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl)
    STUB_METHOD(SetVertexDeclaration, IDirect3DVertexDeclaration9* pDecl)
    STUB_METHOD(GetVertexDeclaration, IDirect3DVertexDeclaration9** ppDecl)
    STUB_METHOD(SetFVF, DWORD FVF)
    STUB_METHOD(GetFVF, DWORD* pFVF)
    STUB_METHOD(CreateVertexShader, const DWORD* pFunction, IDirect3DVertexShader9** ppShader)
    STUB_METHOD(SetVertexShader, IDirect3DVertexShader9* pShader)
    STUB_METHOD(GetVertexShader, IDirect3DVertexShader9** ppShader)
    STUB_METHOD(SetVertexShaderConstantF, UINT StartRegister, const float* pConstantData, UINT Vector4fCount)
    STUB_METHOD(GetVertexShaderConstantF, UINT StartRegister, float* pConstantData, UINT Vector4fCount)
    STUB_METHOD(SetVertexShaderConstantI, UINT StartRegister, const int* pConstantData, UINT Vector4iCount)
    STUB_METHOD(GetVertexShaderConstantI, UINT StartRegister, int* pConstantData, UINT Vector4iCount)
    STUB_METHOD(SetVertexShaderConstantB, UINT StartRegister, const WINBOOL* pConstantData, UINT BoolCount)
    STUB_METHOD(GetVertexShaderConstantB, UINT StartRegister, WINBOOL* pConstantData, UINT BoolCount)
    STUB_METHOD(SetStreamSource, UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride)
    STUB_METHOD(GetStreamSource, UINT StreamNumber, IDirect3DVertexBuffer9** ppStreamData, UINT* OffsetInBytes, UINT* Stride)
    STUB_METHOD(SetStreamSourceFreq, UINT StreamNumber, UINT Setting)
    STUB_METHOD(GetStreamSourceFreq, UINT StreamNumber, UINT* Setting)
    STUB_METHOD(SetIndices, IDirect3DIndexDevice9_OR_Something* pIndexData) // stubbed macro match
    #undef STUB_METHOD
    #undef STUB_METHOD_RET

    // Remaining standard stubs for Index / Pixel Shader / Query
    STDMETHOD(SetIndices)(THIS_ IDirect3DIndexBuffer9* pIndexData) override { return D3D_OK; }
    STDMETHOD(GetIndices)(THIS_ IDirect3DIndexBuffer9** ppIndexData) override { *ppIndexData = nullptr; return D3D_OK; }
    STDMETHOD(CreatePixelShader)(THIS_ const DWORD* pFunction, IDirect3DPixelShader9** ppShader) override { return D3D_OK; }
    STDMETHOD(SetPixelShader)(THIS_ IDirect3DPixelShader9* pShader) override { return D3D_OK; }
    STDMETHOD(GetPixelShader)(THIS_ IDirect3DPixelShader9** ppShader) override { *ppShader = nullptr; return D3D_OK; }
    STDMETHOD(SetPixelShaderConstantF)(THIS_ UINT StartRegister, const float* pConstantData, UINT Vector4fCount) override { return D3D_OK; }
    STDMETHOD(GetPixelShaderConstantF)(THIS_ UINT StartRegister, float* pConstantData, UINT Vector4fCount) override { return D3D_OK; }
    STDMETHOD(SetPixelShaderConstantI)(THIS_ UINT StartRegister, const int* pConstantData, UINT Vector4iCount) override { return D3D_OK; }
    STDMETHOD(GetPixelShaderConstantI)(THIS_ UINT StartRegister, int* pConstantData, UINT Vector4iCount) override { return D3D_OK; }
    STDMETHOD(SetPixelShaderConstantB)(THIS_ UINT StartRegister, const WINBOOL* pConstantData, UINT BoolCount) override { return D3D_OK; }
    STDMETHOD(GetPixelShaderConstantB)(THIS_ UINT StartRegister, WINBOOL* pConstantData, UINT BoolCount) override { return D3D_OK; }
    STDMETHOD(DrawRectPatch)(THIS_ UINT Handle, const float* pNumSegs, const D3DRECTPATCH_INFO* pRectPatchInfo) override { return D3D_OK; }
    STDMETHOD(DrawTriPatch)(THIS_ UINT Handle, const float* pNumSegs, const D3DTRIPATCH_INFO* pTriPatchInfo) override { return D3D_OK; }
    STDMETHOD(DeletePatch)(THIS_ UINT Handle) override { return D3D_OK; }
    STDMETHOD(CreateQuery)(THIS_ D3DQUERYTYPE Type, IDirect3DQuery9** ppQuery) override { return D3D_OK; }

private:
    LONG refCount_ = 1;
    IDirect3D9* d3d_;
    gfx::Renderer* renderer_;
    D3DPRESENT_PARAMETERS pp_;
    DWORD behaviorFlags_;
    D3DDEVICE_CREATION_PARAMETERS creationParams_;
    IDirect3DSwapChain9* swapChain_ = nullptr;
};
