// Minimal D3D9 header for Skyrim Android port — replaces DXVK's d3d9.h
// Provides types/constants + COM interface forward declarations & class definitions
// that the ported code inherits from (D3D9Root, D3D9Device, etc.)

#pragma once

#include <stdint.h>
#include <stddef.h>

// Basic Windows types
#ifndef _WINDOWS_
typedef uint32_t DWORD;
typedef uint32_t UINT;
typedef int32_t INT;
typedef int32_t LONG;
typedef uint32_t ULONG;
typedef int64_t LONGLONG;
typedef uint64_t ULONGLONG;
typedef uintptr_t SIZE_T;
typedef intptr_t INT_PTR;
typedef uintptr_t UINT_PTR;
typedef intptr_t LONG_PTR;
typedef uintptr_t ULONG_PTR;
typedef void* HANDLE;
typedef HANDLE HWND;
typedef HANDLE HMODULE;
typedef uint32_t HRESULT;
typedef uint32_t WPARAM;
typedef uint32_t LPARAM;
typedef int64_t LRESULT;
typedef uint32_t COLORREF;
typedef uint16_t WORD;
typedef uint8_t BYTE;
typedef int32_t BOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef const char* LPCSTR;
typedef char* LPSTR;
typedef const wchar_t* LPCWSTR;
typedef wchar_t* LPWSTR;
typedef void* LPVOID;
typedef const void* LPCVOID;

#define FALSE 0
#define TRUE 1
#define NULL 0

#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#define FAILED(hr) (((HRESULT)(hr)) < 0)

#define S_OK ((HRESULT)0x00000000L)
#define S_FALSE ((HRESULT)0x00000001L)
#define E_FAIL ((HRESULT)0x80004005L)
#define E_INVALIDARG ((HRESULT)0x80070057L)
#define E_OUTOFMEMORY ((HRESULT)0x8007000EL)
#define E_NOTIMPL ((HRESULT)0x80004001L)
#define E_NOINTERFACE ((HRESULT)0x80004002L)
#define E_POINTER ((HRESULT)0x80004003L)
#define E_UNEXPECTED ((HRESULT)0x8000FFFFL)
#define D3D_OK S_OK
#define D3DERR_INVALIDCALL ((HRESULT)0x8876086cL)
#define D3DERR_NOTAVAILABLE ((HRESULT)0x8876086aL)
#define D3DERR_OUTOFVIDEOMEMORY ((HRESULT)0x8876017cL)
#define D3DERR_DEVICELOST ((HRESULT)0x88760868L)
#define D3DERR_DEVICENOTRESET ((HRESULT)0x88760869L)
#define D3DERR_DRIVERINTERNALERROR ((HRESULT)0x8876086bL)
#define D3DERR_WRONGTEXTUREFORMAT ((HRESULT)0x8876086dL)
#define D3DERR_UNSUPPORTEDCOLOROPERATION ((HRESULT)0x8876086fL)
#define D3DERR_UNSUPPORTEDCOLORARG ((HRESULT)0x88760870L)
#define D3DERR_UNSUPPORTEDALPHAOPERATION ((HRESULT)0x88760871L)
#define D3DERR_UNSUPPORTEDALPHAARG ((HRESULT)0x88760872L)
#define D3DERR_TOOMANYOPERATIONS ((HRESULT)0x88760873L)
#define D3DERR_CONFLICTINGTEXTUREFILTER ((HRESULT)0x88760874L)
#define D3DERR_UNSUPPORTEDFACTORVALUE ((HRESULT)0x88760875L)
#define D3DERR_CONFLICTINGRENDERSTATE ((HRESULT)0x88760876L)
#define D3DERR_UNSUPPORTEDTEXTUREFILTER ((HRESULT)0x88760877L)
#define D3DERR_CONFLICTINGTEXTUREPALETTE ((HRESULT)0x88760878L)
#define D3DERR_DEVICEHUNG ((HRESULT)0x8876086eL)

#define MAKE_HRESULT(sev, fac, code) \
    ((HRESULT)(((uint32_t)(sev) << 31) | ((uint32_t)(fac) << 16) | ((uint32_t)(code))))

#define STDMETHODCALLTYPE __stdcall
#define STDMETHOD(method) virtual HRESULT STDMETHODCALLTYPE method
#define STDMETHOD_(type, method) virtual type STDMETHODCALLTYPE method
#define THIS_ void* This,

#ifndef __cplusplus
#define THIS_ void* This,
#endif

#define DECLSPEC_UUID(x)

#endif // _WINDOWS_

// Forward declarations for COM interfaces
struct IDirect3D9;
struct IDirect3DDevice9;
struct IDirect3DSwapChain9;
struct IDirect3DResource9;
struct IDirect3DBaseTexture9;
struct IDirect3DTexture9;
struct IDirect3DCubeTexture9;
struct IDirect3DVolumeTexture9;
struct IDirect3DVolume9;
struct IDirect3DSurface9;
struct IDirect3DVertexBuffer9;
struct IDirect3DIndexBuffer9;
struct IDirect3DVertexDeclaration9;
struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct IDirect3DStateBlock9;
struct IDirect3DQuery9;

// IUnknown
struct IUnknown {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(const struct _GUID& riid, void** ppvObj) = 0;
    virtual ULONG STDMETHODCALLTYPE AddRef() = 0;
    virtual ULONG STDMETHODCALLTYPE Release() = 0;
};

// Helper macros for interface definitions
#define PURE = 0
#define DECLARE_INTERFACE_(iface, base) struct iface : public base

// GUID
typedef struct _GUID {
    DWORD Data1;
    WORD Data2;
    WORD Data3;
    BYTE Data4[8];
} GUID;

#define IID_IDirect3D9 {0x81bdcbc0, 0x95c1, 0x11d2, {0xb8, 0x8e, 0x00, 0xc0, 0x4f, 0xd9, 0x30, 0xc5}}
#define IID_IDirect3DDevice9 {0xd0223b96, 0xbf7a, 0x43fd, {0x92, 0xbd, 0xa4, 0x3a, 0x0d, 0x4e, 0x18, 0x45}}
#define IID_IDirect3DSwapChain9 {0x93281572, 0x8c61, 0x4989, {0x94, 0x92, 0x94, 0x35, 0x5b, 0x71, 0x8e, 0x26}}

// IDirect3D9
DECLARE_INTERFACE_(IDirect3D9, IUnknown) {
    STDMETHOD(QueryInterface)(THIS_ const GUID* riid, void** ppvObj) PURE;
    STDMETHOD_(ULONG, AddRef)(THIS) PURE;
    STDMETHOD_(ULONG, Release)(THIS) PURE;
    STDMETHOD(RegisterSoftwareDevice)(THIS_ void* pInitializeFunction) PURE;
    STDMETHOD_(UINT, GetAdapterCount)(THIS) PURE;
    STDMETHOD(GetAdapterIdentifier)(THIS_ UINT Adapter, DWORD Flags, struct _D3DADAPTER_IDENTIFIER9* pIdentifier) PURE;
    STDMETHOD_(UINT, GetAdapterModeCount)(THIS_ UINT Adapter, int Format) PURE;
    STDMETHOD(EnumAdapterModes)(THIS_ UINT Adapter, int Format, UINT Mode, struct _D3DDISPLAYMODE* pMode) PURE;
    STDMETHOD(GetAdapterDisplayMode)(THIS_ UINT Adapter, struct _D3DDISPLAYMODE* pMode) PURE;
    STDMETHOD(CheckDeviceType)(THIS_ UINT Adapter, int DevType, int DisplayFormat, int BackBufferFormat, BOOL Windowed) PURE;
    STDMETHOD(CheckDeviceFormat)(THIS_ UINT Adapter, int DeviceType, int AdapterFormat, DWORD Usage, int RType, int CheckFormat) PURE;
    STDMETHOD(CheckDeviceMultiSampleType)(THIS_ UINT Adapter, int DeviceType, int SurfaceFormat, BOOL Windowed, int MultiSampleType, DWORD* pQualityLevels) PURE;
    STDMETHOD(CheckDepthStencilMatch)(THIS_ UINT Adapter, int DeviceType, int AdapterFormat, int RenderTargetFormat, int DepthStencilFormat) PURE;
    STDMETHOD(CheckDeviceFormatConversion)(THIS_ UINT Adapter, int DeviceType, int SourceFormat, int TargetFormat) PURE;
    STDMETHOD(GetDeviceCaps)(THIS_ UINT Adapter, int DeviceType, struct _D3DCAPS9* pCaps) PURE;
    STDMETHOD_(HMONITOR, GetAdapterMonitor)(THIS_ UINT Adapter) PURE;
    STDMETHOD(CreateDevice)(THIS_ UINT Adapter, int DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, struct _D3DPRESENT_PARAMETERS* pPresentationParameters, struct IDirect3DDevice9** ppReturnedDeviceInterface) PURE;
};

// IDirect3DDevice9
DECLARE_INTERFACE_(IDirect3DDevice9, IUnknown) {
    STDMETHOD(QueryInterface)(THIS_ const GUID* riid, void** ppvObj) PURE;
    STDMETHOD_(ULONG, AddRef)(THIS) PURE;
    STDMETHOD_(ULONG, Release)(THIS) PURE;
    STDMETHOD(TestCooperativeLevel)(THIS) PURE;
    STDMETHOD_(UINT, GetAvailableTextureMem)(THIS) PURE;
    STDMETHOD(EvictManagedResources)(THIS) PURE;
    STDMETHOD(GetDirect3D)(THIS_ struct IDirect3D9** ppD3D9) PURE;
    STDMETHOD(GetDeviceCaps)(THIS_ struct _D3DCAPS9* pCaps) PURE;
    STDMETHOD(GetDisplayMode)(THIS_ UINT iSwapChain, struct _D3DDISPLAYMODE* pMode) PURE;
    STDMETHOD(GetCreationParameters)(THIS_ struct _D3DDEVICE_CREATION_PARAMETERS* pParameters) PURE;
    STDMETHOD(SetCursorProperties)(THIS_ UINT XHotSpot, UINT YHotSpot, struct IDirect3DSurface9* pCursorBitmap) PURE;
    STDMETHOD_(void, SetCursorPosition)(THIS_ int X, int Y, DWORD Flags) PURE;
    STDMETHOD_(BOOL, ShowCursor)(THIS_ BOOL bShow) PURE;
    STDMETHOD(CreateAdditionalSwapChain)(THIS_ struct _D3DPRESENT_PARAMETERS* pPresentationParameters, struct IDirect3DSwapChain9** ppSwapChain) PURE;
    STDMETHOD(GetSwapChain)(THIS_ UINT iSwapChain, struct IDirect3DSwapChain9** ppSwapChain) PURE.
    STDMETHOD_(UINT, GetNumberOfSwapChains)(THIS) PURE.
    STDMETHOD(Reset)(THIS_ struct _D3DPRESENT_PARAMETERS* pPresentationParameters) PURE;
    STDMETHOD(Present)(THIS_ const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const struct _RGNDATA* pDirtyRegion) PURE;
    STDMETHOD(GetBackBuffer)(THIS_ UINT iSwapChain, UINT iBackBuffer, int Type, struct IDirect3DSurface9** ppBackBuffer) PURE;
    STDMETHOD(GetRasterStatus)(THIS_ UINT iSwapChain, struct _D3DRASTER_STATUS* pRasterStatus) PURE.
    STDMETHOD(GetDialogBoxMode)(THIS_ BOOL* pbDialogBoxMode) PURE.
    STDMETHOD(SetDialogBoxMode)(THIS_ BOOL bEnableDialogs) PURE.
    STDMETHOD(SetGammaRamp)(THIS_ UINT iSwapChain, DWORD Flags, const struct _D3DGAMMARAMP* pGammaRamp) PURE.
    STDMETHOD(GetGammaRamp)(THIS_ UINT iSwapChain, struct _D3DGAMMARAMP* pGammaRamp) PURE.
    STDMETHOD(CreateTexture)(THIS_ UINT Width, UINT Height, UINT Levels, DWORD Usage, int Format, int Pool, struct IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle) PURE.
    STDMETHOD(CreateVolumeTexture)(THIS_ UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, int Format, int Pool, struct IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle) PURE.
    STDMETHOD(CreateCubeTexture)(THIS_ UINT EdgeLength, UINT Levels, DWORD Usage, int Format, int Pool, struct IDirect3DCubeTexture9** ppCubeTexture, HANDLE* pSharedHandle) PURE.
    STDMETHOD(CreateVertexBuffer)(THIS_ UINT Length, DWORD Usage, DWORD FVF, int Pool, struct IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle) PURE.
    STDMETHOD(CreateIndexBuffer)(THIS_ UINT Length, DWORD Usage, int Format, int Pool, struct IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle) PURE.
    STDMETHOD(CreateRenderTarget)(THIS_ UINT Width, UINT Height, int Format, int MultiSampleType, DWORD MultiSampleQuality, BOOL Lockable, struct IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) PURE.
    STDMETHOD(CreateDepthStencilSurface)(THIS_ UINT Width, UINT Height, int Format, int MultiSampleType, DWORD MultiSampleQuality, BOOL Discard, struct IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) PURE.
    STDMETHOD(UpdateSurface)(THIS_ struct IDirect3DSurface9* pSourceSurface, const RECT* pSourceRect, struct IDirect3DSurface9* pDestinationSurface, const POINT* pDestPoint) PURE.
    STDMETHOD(UpdateTexture)(THIS_ struct IDirect3DBaseTexture9* pSourceTexture, struct IDirect3DBaseTexture9* pDestinationTexture) PURE.
    STDMETHOD(GetRenderTargetData)(THIS_ struct IDirect3DSurface9* pRenderTarget, struct IDirect3DSurface9* pDestSurface) PURE.
    STDMETHOD(GetFrontBufferData)(THIS_ UINT iSwapChain, struct IDirect3DSurface9* pDestSurface) PURE.
    STDMETHOD(StretchRect)(THIS_ struct IDirect3DSurface9* pSourceSurface, const RECT* pSourceRect, struct IDirect3DSurface9* pDestSurface, const RECT* pDestRect, int Filter) PURE.
    STDMETHOD(ColorFill)(THIS_ struct IDirect3DSurface9* pSurface, const RECT* pRect, DWORD color) PURE.
    STDMETHOD(CreateOffscreenPlainSurface)(THIS_ UINT Width, UINT Height, int Format, int Pool, struct IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle) PURE.
    STDMETHOD(SetRenderTarget)(THIS_ DWORD RenderTargetIndex, struct IDirect3DSurface9* pRenderTarget) PURE.
    STDMETHOD(GetRenderTarget)(THIS_ DWORD RenderTargetIndex, struct IDirect3DSurface9** ppRenderTarget) PURE.
    STDMETHOD(SetDepthStencilSurface)(THIS_ struct IDirect3DSurface9* pNewZStencil) PURE.
    STDMETHOD(GetDepthStencilSurface)(THIS_ struct IDirect3DSurface9** ppZStencilSurface) PURE.
    STDMETHOD(BeginScene)(THIS) PURE.
    STDMETHOD(EndScene)(THIS) PURE.
    STDMETHOD(Clear)(THIS_ DWORD Count, const struct _D3DRECT* pRects, DWORD Flags, DWORD Color, FLOAT Z, DWORD Stencil) PURE.
    STDMETHOD(SetTransform)(THIS_ int State, const FLOAT* pMatrix) PURE.
    STDMETHOD(GetTransform)(THIS_ int State, FLOAT* pMatrix) PURE.
    STDMETHOD(MultiplyTransform)(THIS_ int State, const FLOAT* pMatrix) PURE.
    STDMETHOD(SetViewport)(THIS_ const struct _D3DVIEWPORT9* pViewport) PURE.
    STDMETHOD(GetViewport)(THIS_ struct _D3DVIEWPORT9* pViewport) PURE.
    STDMETHOD(SetMaterial)(THIS_ const struct _D3DMATERIAL9* pMaterial) PURE.
    STDMETHOD(GetMaterial)(THIS_ struct _D3DMATERIAL9* pMaterial) PURE.
    STDMETHOD(SetLight)(THIS_ DWORD Index, const struct _D3DLIGHT9* pLight) PURE.
    STDMETHOD(LightEnable)(THIS_ DWORD Index, BOOL Enable) PURE.
    STDMETHOD(GetLight)(THIS_ DWORD Index, struct _D3DLIGHT9* pLight) PURE.
    STDMETHOD(SetClipPlane)(THIS_ DWORD Index, const FLOAT* pPlane) PURE.
    STDMETHOD(GetClipPlane)(THIS_ DWORD Index, FLOAT* pPlane) PURE.
    STDMETHOD(SetRenderState)(THIS_ int State, DWORD Value) PURE.
    STDMETHOD(GetRenderState)(THIS_ int State, DWORD* pValue) PURE.
    STDMETHOD(CreateStateBlock)(THIS_ int Type, struct IDirect3DStateBlock9** ppSB) PURE.
    STDMETHOD(BeginStateBlock)(THIS) PURE.
    STDMETHOD(EndStateBlock)(THIS_ struct IDirect3DStateBlock9** ppSB) PURE.
    STDMETHOD(SetClipStatus)(THIS_ const struct _D3DCLIPSTATUS9* pClipStatus) PURE.
    STDMETHOD(GetClipStatus)(THIS_ struct _D3DCLIPSTATUS9* pClipStatus) PURE.
    STDMETHOD(GetTexture)(THIS_ DWORD Stage, struct IDirect3DBaseTexture9** ppTexture) PURE.
    STDMETHOD(SetTexture)(THIS_ DWORD Stage, struct IDirect3DBaseTexture9* pTexture) PURE.
    STDMETHOD(SetTextureStageState)(THIS_ DWORD Stage, int Type, DWORD Value) PURE.
    STDMETHOD(GetTextureStageState)(THIS_ DWORD Stage, int Type, DWORD* pValue) PURE.
    STDMETHOD(GetSamplerState)(THIS_ DWORD Sampler, int Type, DWORD* pValue) PURE.
    STDMETHOD(SetSamplerState)(THIS_ DWORD Sampler, int Type, DWORD Value) PURE.
    STDMETHOD(ValidateDevice)(THIS_ DWORD* pNumPasses) PURE.
    STDMETHOD(SetPaletteEntries)(THIS_ UINT PaletteNumber, const PALETTEENTRY* pEntries) PURE.
    STDMETHOD(GetPaletteEntries)(THIS_ UINT PaletteNumber, PALETTEENTRY* pEntries) PURE.
    STDMETHOD(SetCurrentTexturePalette)(THIS_ UINT PaletteNumber) PURE.
    STDMETHOD(GetCurrentTexturePalette)(THIS_ UINT* PaletteNumber) PURE.
    STDMETHOD(SetScissorRect)(THIS_ const RECT* pRect) PURE.
    STDMETHOD(GetScissorRect)(THIS_ RECT* pRect) PURE.
    STDMETHOD(SetSoftwareVertexProcessing)(THIS_ BOOL bSoftwareVertexProcessing) PURE.
    STDMETHOD_(BOOL, GetSoftwareVertexProcessing)(THIS) PURE.
    STDMETHOD(SetNPatchMode)(THIS_ float nSegments) PURE.
    STDMETHOD_(float, GetNPatchMode)(THIS) PURE.
    STDMETHOD(DrawPrimitive)(THIS_ int PrimitiveType, UINT StartVertex, UINT PrimitiveCount) PURE.
    STDMETHOD(DrawIndexedPrimitive)(THIS_ int PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount) PURE.
    STDMETHOD(DrawPrimitiveUP)(THIS_ int PrimitiveType, UINT PrimitiveCount, const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) PURE.
    STDMETHOD(DrawIndexedPrimitiveUP)(THIS_ int PrimitiveType, UINT PrimitiveCount, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, int IndexFormat, const void* pIndexData, UINT IndexStride, const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) PURE.
    STDMETHOD(ProcessVertices)(THIS_ UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, struct IDirect3DVertexBuffer9* pDestBuffer, struct IDirect3DVertexDeclaration9* pVertexDecl, DWORD Flags) PURE.
    STDMETHOD(CreateVertexDeclaration)(THIS_ const void* pVertexElements, struct IDirect3DVertexDeclaration9** ppVertexDecl) PURE.
    STDMETHOD(SetVertexDeclaration)(THIS_ struct IDirect3DVertexDeclaration9* pVertexDecl) PURE.
    STDMETHOD(GetVertexDeclaration)(THIS_ struct IDirect3DVertexDeclaration9** ppVertexDecl) PURE.
    STDMETHOD(SetFVF)(THIS_ DWORD FVF) PURE.
    STDMETHOD(GetFVF)(THIS_ DWORD* pFVF) PURE.
    STDMETHOD(CreateVertexShader)(THIS_ const DWORD* pFunction, struct IDirect3DVertexShader9** ppShader) PURE.
    STDMETHOD(SetVertexShader)(THIS_ struct IDirect3DVertexShader9* pShader) PURE.
    STDMETHOD(GetVertexShader)(THIS_ struct IDirect3DVertexShader9** ppShader) PURE.
    STDMETHOD(SetVertexShaderConstantF)(THIS_ UINT StartRegister, const float* pConstantData, UINT Vector4fCount) PURE.
    STDMETHOD(GetVertexShaderConstantF)(THIS_ UINT StartRegister, float* pConstantData, UINT Vector4fCount) PURE.
    STDMETHOD(SetVertexShaderConstantI)(THIS_ UINT StartRegister, const int* pConstantData, UINT Vector4iCount) PURE.
    STDMETHOD(GetVertexShaderConstantI)(THIS_ UINT StartRegister, int* pConstantData, UINT Vector4iCount) PURE.
    STDMETHOD(SetVertexShaderConstantB)(THIS_ UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) PURE.
    STDMETHOD(GetVertexShaderConstantB)(THIS_ UINT StartRegister, BOOL* pConstantData, UINT BoolCount) PURE.
    STDMETHOD(SetPixelShaderConstantF)(THIS_ UINT StartRegister, const float* pConstantData, UINT Vector4fCount) PURE.
    STDMETHOD(GetPixelShaderConstantF)(THIS_ UINT StartRegister, float* pConstantData, UINT Vector4fCount) PURE.
    STDMETHOD(SetPixelShaderConstantI)(THIS_ UINT StartRegister, const int* pConstantData, UINT Vector4iCount) PURE.
    STDMETHOD(GetPixelShaderConstantI)(THIS_ UINT StartRegister, int* pConstantData, UINT Vector4iCount) PURE.
    STDMETHOD(SetPixelShaderConstantB)(THIS_ UINT StartRegister, const BOOL* pConstantData, UINT BoolCount) PURE.
    STDMETHOD(GetPixelShaderConstantB)(THIS_ UINT StartRegister, BOOL* pConstantData, UINT BoolCount) PURE.
    STDMETHOD(DrawRectPatch)(THIS_ UINT Handle, const float* pNumSegs, const struct _D3DRECT* pRect) PURE.
    STDMETHOD(DrawTriPatch)(THIS_ UINT Handle, const float* pNumSegs, const struct _D3DRECT* pRect) PURE.
    STDMETHOD(DeletePatch)(THIS_ UINT Handle) PURE.
    STDMETHOD(CreateQuery)(THIS_ int Type, struct IDirect3DQuery9** ppQuery) PURE.
};

// IDirect3DSwapChain9
DECLARE_INTERFACE_(IDirect3DSwapChain9, IUnknown) {
    STDMETHOD(QueryInterface)(THIS_ const GUID* riid, void** ppvObj) PURE;
    STDMETHOD_(ULONG, AddRef)(THIS) PURE;
    STDMETHOD_(ULONG, Release)(THIS) PURE;
    STDMETHOD(Present)(THIS_ const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const struct _RGNDATA* pDirtyRegion) PURE.
    STDMETHOD(GetFrontBufferData)(THIS_ struct IDirect3DSurface9* pDestSurface) PURE.
    STDMETHOD(GetBackBuffer)(THIS_ UINT iBackBuffer, int Type, struct IDirect3DSurface9** ppBackBuffer) PURE.
    STDMETHOD(GetRasterStatus)(THIS_ struct _D3DRASTER_STATUS* pRasterStatus) PURE.
    STDMETHOD(GetDisplayMode)(THIS_ struct _D3DDISPLAYMODE* pMode) PURE.
    STDMETHOD(GetDevice)(THIS_ struct IDirect3DDevice9** ppDevice) PURE.
    STDMETHOD(GetPresentParameters)(THIS_ struct _D3DPRESENT_PARAMETERS* pPresentationParameters) PURE.
};

// D3D9 specific types
typedef int D3DDEVTYPE;
#define D3DDEVTYPE_HAL 1
#define D3DDEVTYPE_REF 2
#define D3DDEVTYPE_SW 3
#define D3DDEVTYPE_NULLREF 4

typedef int D3DFORMAT;
#define D3DFMT_UNKNOWN 0
#define D3DFMT_R8G8B8 20
#define D3DFMT_A8R8G8B8 21
#define D3DFMT_X8R8G8B8 22
#define D3DFMT_R5G6B5 23
#define D3DFMT_X1R5G5B5 24
#define D3DFMT_A1R5G5B5 25
#define D3DFMT_A4R4G4B4 26
#define D3DFMT_R3G3B2 27
#define D3DFMT_A8 28
#define D3DFMT_A8R3G3B2 29
#define D3DFMT_X4R4G4B4 30
#define D3DFMT_A2B10G10R10 31
#define D3DFMT_A8B8G8R8 32
#define D3DFMT_X8B8G8R8 33
#define D3DFMT_G16R16 34
#define D3DFMT_A2R10G10B10 35
#define D3DFMT_A16B16G16R16 36
#define D3DFMT_A8P8 40
#define D3DFMT_P8 41
#define D3DFMT_L8 50
#define D3DFMT_A8L8 51
#define D3DFMT_A4L4 52
#define D3DFMT_V8U8 60
#define D3DFMT_L6V5U5 61
#define D3DFMT_X8L8V8U8 62
#define D3DFMT_Q8W8V8U8 63
#define D3DFMT_V16U16 64
#define D3DFMT_A2W10V10U10 67
#define D3DFMT_UYVY ((uint32_t)'Y' | ((uint32_t)'U' << 8) | ((uint32_t)'Y' << 16) | ((uint32_t)'2' << 24))
#define D3DFMT_YUY2 ((uint32_t)'2' | ((uint32_t)'Y' << 8) | ((uint32_t)'U' << 16) | ((uint32_t)'Y' << 24))
#define D3DFMT_DXT1 ((uint32_t)'D' | ((uint32_t)'X' << 8) | ((uint32_t)'T' << 16) | ((uint32_t)'1' << 24))
#define D3DFMT_DXT2 ((uint32_t)'D' | ((uint32_t)'X' << 8) | ((uint32_t)'T' << 16) | ((uint32_t)'2' << 24))
#define D3DFMT_DXT3 ((uint32_t)'D' | ((uint32_t)'X' << 8) | ((uint32_t)'T' << 16) | ((uint32_t)'3' << 24))
#define D3DFMT_DXT4 ((uint32_t)'D' | ((uint32_t)'X' << 8) | ((uint32_t)'T' << 16) | ((uint32_t)'4' << 24))
#define D3DFMT_DXT5 ((uint32_t)'D' | ((uint32_t)'X' << 8) | ((uint32_t)'T' << 16) | ((uint32_t)'5' << 24))
#define D3DFMT_D16_LOCKABLE 70
#define D3DFMT_D32 71
#define D3DFMT_D15S1 72
#define D3DFMT_D24S8 75
#define D3DFMT_D24X8 77
#define D3DFMT_D24X4S4 79
#define D3DFMT_D16 80
#define D3DFMT_D32F_LOCKABLE 82
#define D3DFMT_D24FS8 83
#define D3DFMT_D32F 84
#define D3DFMT_VERTEXDATA 100
#define D3DFMT_INDEX16 101
#define D3DFMT_INDEX32 102
#define D3DFMT_Q16W16V16U16 110
#define D3DFMT_MULTI2_ARGB8 ((uint32_t)'M' | ((uint32_t)'E' << 8) | ((uint32_t)'T' << 16) | ((uint32_t)'2' << 24))

typedef int D3DPOOL;
#define D3DPOOL_DEFAULT 0
#define D3DPOOL_MANAGED 1
#define D3DPOOL_SYSTEMMEM 2
#define D3DPOOL_SCRATCH 3

typedef int D3DRESOURCETYPE;
#define D3DRTYPE_SURFACE 1
#define D3DRTYPE_VOLUME 2
#define D3DRTYPE_TEXTURE 3
#define D3DRTYPE_VOLUMETEXTURE 4
#define D3DRTYPE_CUBETEXTURE 5
#define D3DRTYPE_VERTEXBUFFER 6
#define D3DRTYPE_INDEXBUFFER 7
#define D3DRTYPE_VERTEXDECLARATION 8
#define D3DRTYPE_VERTEXSHADER 9
#define D3DRTYPE_PIXELSHADER 10

typedef int D3DUSAGE;
#define D3DUSAGE_RENDERTARGET 0x00000001
#define D3DUSAGE_DEPTHSTENCIL 0x00000002
#define D3DUSAGE_WRITEONLY 0x00000008
#define D3DUSAGE_SOFTWAREPROCESSING 0x00000010
#define D3DUSAGE_DONOTCLIP 0x00000020
#define D3DUSAGE_POINTS 0x00000040
#define D3DUSAGE_RTPATCHES 0x00000080
#define D3DUSAGE_NPATCHES 0x00000100
#define D3DUSAGE_DYNAMIC 0x00000200
#define D3DUSAGE_AUTOGENMIPMAP 0x00000400

typedef int D3DMULTISAMPLE_TYPE;
#define D3DMULTISAMPLE_NONE 0
#define D3DMULTISAMPLE_NONMASKABLE 1
#define D3DMULTISAMPLE_2_SAMPLES 2
#define D3DMULTISAMPLE_3_SAMPLES 3
#define D3DMULTISAMPLE_4_SAMPLES 4
#define D3DMULTISAMPLE_5_SAMPLES 5
#define D3DMULTISAMPLE_6_SAMPLES 6
#define D3DMULTISAMPLE_7_SAMPLES 7
#define D3DMULTISAMPLE_8_SAMPLES 8
#define D3DMULTISAMPLE_9_SAMPLES 9
#define D3DMULTISAMPLE_10_SAMPLES 10
#define D3DMULTISAMPLE_11_SAMPLES 11
#define D3DMULTISAMPLE_12_SAMPLES 12
#define D3DMULTISAMPLE_13_SAMPLES 13
#define D3DMULTISAMPLE_14_SAMPLES 14
#define D3DMULTISAMPLE_15_SAMPLES 15
#define D3DMULTISAMPLE_16_SAMPLES 16

typedef int D3DSWAPEFFECT;
#define D3DSWAPEFFECT_DISCARD 1
#define D3DSWAPEFFECT_FLIP 2
#define D3DSWAPEFFECT_COPY 3
#define D3DSWAPEFFECT_OVERLAY 4
#define D3DSWAPEFFECT_FLIPEX 5

typedef int D3DPRESENT_INTERVAL;
#define D3DPRESENT_INTERVAL_DEFAULT 0
#define D3DPRESENT_INTERVAL_ONE 1
#define D3DPRESENT_INTERVAL_TWO 2
#define D3DPRESENT_INTERVAL_THREE 4
#define D3DPRESENT_INTERVAL_FOUR 8
#define D3DPRESENT_INTERVAL_IMMEDIATE 0x80000000

// Rectangles
typedef struct tagRECT {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
} RECT;

typedef struct _D3DRECT {
    LONG x1;
    LONG y1;
    LONG x2;
    LONG y2;
} D3DRECT;

typedef struct _D3DVECTOR {
    FLOAT x;
    FLOAT y;
    FLOAT z;
} D3DVECTOR;

typedef struct _D3DVIEWPORT9 {
    DWORD X;
    DWORD Y;
    DWORD Width;
    DWORD Height;
    FLOAT MinZ;
    FLOAT MaxZ;
} D3DVIEWPORT9;

typedef struct _D3DCLIPSTATUS9 {
    DWORD ClipUnion;
    DWORD ClipIntersection;
} D3DCLIPSTATUS9;

typedef struct _D3DMATERIAL9 {
    FLOAT Diffuse[4];
    FLOAT Ambient[4];
    FLOAT Specular[4];
    FLOAT Emissive[4];
    FLOAT Power;
} D3DMATERIAL9;

typedef struct _D3DLIGHT9 {
    int Type;
    FLOAT Diffuse[4];
    FLOAT Specular[4];
    FLOAT Ambient[4];
    FLOAT Position[3];
    FLOAT Direction[3];
    FLOAT Range;
    FLOAT Falloff;
    FLOAT Attenuation0;
    FLOAT Attenuation1;
    FLOAT Attenuation2;
    FLOAT Theta;
    FLOAT Phi;
} D3DLIGHT9;

typedef struct _D3DRASTER_STATUS {
    BOOL InVBlank;
    UINT ScanLine;
} D3DRASTER_STATUS;

typedef struct _D3DGAMMARAMP {
    WORD red[256];
    WORD green[256];
    WORD blue[256];
} D3DGAMMARAMP;

typedef struct _D3DCAPS9 {
    int DevCaps;
    int PrimitiveMiscCaps;
    int RasterCaps;
    int ZCmpCaps;
    int SrcBlendCaps;
    int DestBlendCaps;
    int AlphaCmpCaps;
    int ShadeCaps;
    int TextureCaps;
    int TextureFilterCaps;
    int CubeTextureFilterCaps;
    int VolumeTextureFilterCaps;
    int TextureAddressCaps;
    int VolumeTextureAddressCaps;
    int LineCaps;
    int MaxTextureWidth, MaxTextureHeight;
    int MaxVolumeExtent;
    int MaxTextureRepeat;
    int MaxTextureAspectRatio;
    int MaxAnisotropy;
    FLOAT MaxVertexW;
    float GuardBandLeft;
    float GuardBandTop;
    float GuardBandRight;
    float GuardBandBottom;
    float ExtentsAdjust;
    int StencilCaps;
    int FVFCaps;
    int TextureOpCaps;
    int MaxTextureBlendStages;
    int MaxSimultaneousTextures;
    int VertexProcessingCaps;
    int MaxActiveLights;
    int MaxUserClipPlanes;
    int MaxVertexBlendMatrices;
    int MaxVertexBlendMatrixIndex;
    float MaxPointSize;
    int MaxPrimitiveCount;
    int MaxVertexIndex;
    int MaxStreams;
    int MaxStreamStride;
    int VertexShaderVersion;
    int MaxVShaderInstructionsExecuted;
    int MaxPShaderInstructionsExecuted;
    int VertexShaderConstBoolCaps;
    int VertexShaderConstIntCaps;
    int VertexShaderConstFloatCaps;
    int PixelShaderVersion;
    float PixelShader1xMaxValue;
    int DevCaps2;
    float MaxNpatchTessellationLevel;
    int Reserved5;
    int MasterAdapterOrdinal;
    int AdapterOrdinal;
    int VendorId;
    int DeviceId;
    int SubSysId;
    int Revision;
    D3DVECTOR DeviceGUID[3];
} D3DCAPS9;

typedef struct _D3DADAPTER_IDENTIFIER9 {
    char Driver[512];
    char Description[512];
    char DeviceName[32];
    DWORD DriverVersionLowPart;
    DWORD DriverVersionHighPart;
    DWORD VendorId;
    DWORD DeviceId;
    DWORD SubSysId;
    DWORD Revision;
    struct _GUID {
        DWORD Data1;
        WORD Data2;
        WORD Data3;
        BYTE Data4[8];
    } DeviceIdentifier;
    DWORD WHQLLevel;
} D3DADAPTER_IDENTIFIER9;

typedef struct _D3DDISPLAYMODE {
    UINT Width;
    UINT Height;
    int RefreshRate;
    int Format;
} D3DDISPLAYMODE;

typedef struct _D3DPRESENT_PARAMETERS {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    int BackBufferFormat;
    UINT BackBufferCount;
    int MultiSampleType;
    DWORD MultiSampleQuality;
    int SwapEffect;
    HWND hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    int AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    int PresentationInterval;
} D3DPRESENT_PARAMETERS;

typedef struct _D3DDEVICE_CREATION_PARAMETERS {
    UINT AdapterOrdinal;
    int DeviceType;
    HWND hFocusWindow;
    DWORD BehaviorFlags;
} D3DDEVICE_CREATION_PARAMETERS;

// GUID
typedef struct _GUID {
    DWORD Data1;
    WORD Data2;
    WORD Data3;
    BYTE Data4[8];
} GUID;

#define IID_IDirect3D9 {0x81bdcbc0, 0x95c1, 0x11d2, {0xb8, 0x8e, 0x00, 0xc0, 0x4f, 0xd9, 0x30, 0xc5}}
#define IID_IDirect3DDevice9 {0xd0223b96, 0xbf7a, 0x43fd, {0x92, 0xbd, 0xa4, 0x3a, 0x0d, 0x4e, 0x18, 0x45}}
#define IID_IDirect3DSwapChain9 {0x93281572, 0x8c61, 0x4989, {0x94, 0x92, 0x94, 0x35, 0x5b, 0x71, 0x8e, 0x26}}

// Common D3D9 constants
#define D3DPRESENTFLAG_LOCKABLE_BACKBUFFER 0x00000001
#define D3DPRESENTFLAG_DISCARD_DEPTHSTENCIL 0x00000002
#define D3DPRESENTFLAG_DEVICECLIP 0x00000004
#define D3DPRESENTFLAG_VIDEO 0x00000010
#define D3DPRESENTFLAG_NOAUTOROTATE 0x00000020
#define D3DPRESENTFLAG_UNPRUNEDMODE 0x00000040
#define D3DPRESENTFLAG_OCCLUSION 0x00000080

#define D3DCREATE_FPU_PRESERVE 0x00000002
#define D3DCREATE_MULTITHREADED 0x00000004
#define D3DCREATE_PUREDEVICE 0x00000010
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x00000020
#define D3DCREATE_HARDWARE_VERTEXPROCESSING 0x00000040
#define D3DCREATE_MIXED_VERTEXPROCESSING 0x00000080
#define D3DCREATE_DISABLE_DRIVER_MANAGEMENT 0x00000100
#define D3DCREATE_ADAPTERGROUP_DEVICE 0x00000200
#define D3DCREATE_DISABLE_PSGP_THREADING 0x00000400

#define D3DCLEAR_TARGET 0x00000001
#define D3DCLEAR_ZBUFFER 0x00000002
#define D3DCLEAR_STENCIL 0x00000004

#define D3DPT_POINTLIST 1
#define D3DPT_PRIMITIVE 2
#define D3DPT_LINELIST 3
#define D3DPT_LINESTRIP 4
#define D3DPT_TRIANGLELIST 5
#define D3DPT_TRIANGLESTRIP 6
#define D3DPT_TRIANGLEFAN 7

#define D3DFVF_RESERVED0 0x001
#define D3DFVF_POSITION_MASK 0x00E
#define D3DFVF_XYZ 0x002
#define D3DFVF_XYZRHW 0x004
#define D3DFVF_XYZB1 0x006
#define D3DFVF_XYZB2 0x008
#define D3DFVF_XYZB3 0x00A
#define D3DFVF_XYZB4 0x00C
#define D3DFVF_XYZB5 0x00E
#define D3DFVF_NORMAL 0x010
#define D3DFVF_PSIZE 0x020
#define D3DFVF_DIFFUSE 0x040
#define D3DFVF_SPECULAR 0x080
#define D3DFVF_TEXCOUNT_MASK 0xF00
#define D3DFVF_TEXCOUNT_SHIFT 8
#define D3DFVF_TEX0 0x000
#define D3DFVF_TEX1 0x100
#define D3DFVF_TEX2 0x200
#define D3DFVF_TEX3 0x300
#define D3DFVF_TEX4 0x400
#define D3DFVF_TEX5 0x500
#define D3DFVF_TEX6 0x600
#define D3DFVF_TEX7 0x700
#define D3DFVF_TEX8 0x800
#define D3DFVF_LASTBETA_UBYTE4 0x1000
#define D3DFVF_LASTBETA_D3DCOLOR 0x2000
#define D3DFVF_RESERVED2 0x4000

#define D3DDECLUSAGE_POSITION 0
#define D3DDECLUSAGE_BLENDWEIGHT 1
#define D3DDECLUSAGE_BLENDINDICES 2
#define D3DDECLUSAGE_NORMAL 3
#define D3DDECLUSAGE_PSIZE 4
#define D3DDECLUSAGE_TEXCOORD 5
#define D3DDECLUSAGE_TANGENT 6
#define D3DDECLUSAGE_BINORMAL 7
#define D3DDECLUSAGE_TESSFACTOR 8
#define D3DDECLUSAGE_POSITIONT 9
#define D3DDECLUSAGE_COLOR 10
#define D3DDECLUSAGE_FOG 11
#define D3DDECLUSAGE_DEPTH 12
#define D3DDECLUSAGE_SAMPLE 13

#define D3DDECLMETHOD_DEFAULT 0
#define D3DDECLMETHOD_PARTIALU 1
#define D3DDECLMETHOD_PARTIALV 2
#define D3DDECLMETHOD_CROSSUV 3
#define D3DDECLMETHOD_UV 4
#define D3DDECLMETHOD_LOOKUP 5
#define D3DDECLMETHOD_LOOKUPPRESAMPLED 6

#define D3DDECLTYPE_FLOAT1 0
#define D3DDECLTYPE_FLOAT2 1
#define D3DDECLTYPE_FLOAT3 2
#define D3DDECLTYPE_FLOAT4 3
#define D3DDECLTYPE_D3DCOLOR 4
#define D3DDECLTYPE_UBYTE4 5
#define D3DDECLTYPE_SHORT2 6
#define D3DDECLTYPE_SHORT4 7
#define D3DDECLTYPE_UBYTE4N 8
#define D3DDECLTYPE_SHORT2N 9
#define D3DDECLTYPE_SHORT4N 10
#define D3DDECLTYPE_USHORT2N 11
#define D3DDECLTYPE_USHORT4N 12
#define D3DDECLTYPE_UDEC3 13
#define D3DDECLTYPE_DEC3N 14
#define D3DDECLTYPE_FLOAT16_2 15
#define D3DDECLTYPE_FLOAT16_4 16
#define D3DDECLTYPE_UNUSED 17

#define D3DTS_VIEW 2
#define D3DTS_PROJECTION 3
#define D3DTS_TEXTURE0 16
#define D3DTS_TEXTURE1 17
#define D3DTS_TEXTURE2 18
#define D3DTS_TEXTURE3 19
#define D3DTS_TEXTURE4 20
#define D3DTS_TEXTURE5 21
#define D3DTS_TEXTURE6 22
#define D3DTS_TEXTURE7 23

#define D3DRS_ZENABLE 7
#define D3DRS_FILLMODE 8
#define D3DRS_SHADEMODE 9
#define D3DRS_ZWRITEENABLE 14
#define D3DRS_ALPHATESTENABLE 15
#define D3DRS_LASTPIXEL 16
#define D3DRS_SRCBLEND 19
#define D3DRS_DESTBLEND 20
#define D3DRS_CULLMODE 22
#define D3DRS_ZFUNC 23
#define D3DRS_ALPHAREF 24
#define D3DRS_ALPHAFUNC 25
#define D3DRS_DITHERENABLE 26
#define D3DRS_ALPHABLENDENABLE 27
#define D3DRS_FOGENABLE 28
#define D3DRS_FOGCOLOR 30
#define D3DRS_FOGTABLEMODE 31
#define D3DRS_FOGSTART 32
#define D3DRS_FOGEND 33
#define D3DRS_FOGDENSITY 34
#define D3DRS_RANGEFOGENABLE 35
#define D3DRS_STENCILENABLE 36
#define D3DRS_STENCILFAIL 37
#define D3DRS_STENCILZFAIL 38
#define D3DRS_STENCILPASS 39
#define D3DRS_STENCILFUNC 40
#define D3DRS_STENCILREF 41
#define D3DRS_STENCILMASK 42
#define D3DRS_STENCILWRITEMASK 43
#define D3DRS_TEXTUREFACTOR 44
#define D3DRS_WRAP0 128
#define D3DRS_WRAP1 129
#define D3DRS_WRAP2 130
#define D3DRS_WRAP3 131
#define D3DRS_WRAP4 132
#define D3DRS_WRAP5 133
#define D3DRS_WRAP6 134
#define D3DRS_WRAP7 135
#define D3DRS_CLIPPING 136
#define D3DRS_LIGHTING 137
#define D3DRS_AMBIENT 139
#define D3DRS_FOGVERTEXMODE 140
#define D3DRS_COLORVERTEX 141
#define D3DRS_LOCALVIEWER 142
#define D3DRS_NORMALIZENORMALS 143
#define D3DRS_DIFFUSEMATERIALSOURCE 144
#define D3DRS_SPECULARMATERIALSOURCE 145
#define D3DRS_AMBIENTMATERIALSOURCE 146
#define D3DRS_EMISSIVEMATERIALSOURCE 147
#define D3DRS_VERTEXBLEND 151
#define D3DRS_CLIPPLANEENABLE 152
#define D3DRS_POINTSIZE 154
#define D3DRS_POINTSIZE_MIN 155
#define D3DRS_POINTSPRITEENABLE 156
#define D3DRS_POINTSCALE_A 157
#define D3DRS_POINTSCALE_B 158
#define D3DRS_POINTSCALE_C 159
#define D3DRS_MULTISAMPLEANTIALIAS 160
#define D3DRS_MULTISAMPLEMASK 161
#define D3DRS_PATCHEDGESTYLE 162
#define D3DRS_DEBUGMONITORTOKEN 163
#define D3DRS_POINTSIZE_MAX 164
#define D3DRS_INDEXEDVERTEXBLENDENABLE 165
#define D3DRS_COLORWRITEENABLE 166
#define D3DRS_TWEENFACTOR 170
#define D3DRS_BLENDOP 171
#define D3DRS_POSITIONDEGREE 172
#define D3DRS_NORMALDEGREE 173
#define D3DRS_SCISSORTESTENABLE 174
#define D3DRS_SLOPESCALEDEPTHBIAS 175
#define D3DRS_ANTIALIASEDLINEENABLE 176
#define D3DRS_MINTESSELLATIONLEVEL 177
#define D3DRS_MAXTESSELLATIONLEVEL 178
#define D3DRS_ADAPTIVETESSELLATION 179
#define D3DRS_VERTEXBLENDSTACKED 180

#define D3DTSS_COLOROP 1
#define D3DTSS_COLORARG1 2
#define D3DTSS_COLORARG2 3
#define D3DTSS_ALPHAOP 4
#define D3DTSS_ALPHAARG1 5
#define D3DTSS_ALPHAARG2 6
#define D3DTSS_BUMPENVMAT00 7
#define D3DTSS_BUMPENVMAT01 8
#define D3DTSS_BUMPENVMAT10 9
#define D3DTSS_BUMPENVMAT11 10
#define D3DTSS_TEXCOORDINDEX 11
#define D3DTSS_BUMPENVLSCALE 12
#define D3DTSS_BUMPENVLOFFSET 13
#define D3DTSS_TEXTURETRANSFORMFLAGS 14
#define D3DTSS_COLORARG0 15
#define D3DTSS_ALPHAARG0 16
#define D3DTSS_RESULTARG 17
#define D3DTSS_CONSTANT 18

#define D3DTOP_DISABLE 1
#define D3DTOP_SELECTARG1 2
#define D3DTOP_SELECTARG2 3
#define D3DTOP_MODULATE 4
#define D3DTOP_MODULATE2X 5
#define D3DTOP_MODULATE4X 6
#define D3DTOP_ADD 7
#define D3DTOP_ADDSIGNED 8
#define D3DTOP_ADDSIGNED2X 9
#define D3DTOP_ADDSMOOTH 11
#define D3DTOP_BLENDDIFFUSEALPHA 12
#define D3DTOP_BLENDTEXTUREALPHA 13
#define D3DTOP_BLENDFACTORALPHA 14
#define D3DTOP_BLENDTEXTUREALPHAPM 15
#define D3DTOP_BLENDCURRENTALPHA 16
#define D3DTOP_PREMODULATE 17
#define D3DTOP_MODULATEALPHADC 18
#define D3DTOP_MODULATECOLORALPHA 19
#define D3DTOP_MODULATEINVALPHA 20
#define D3DTOP_MODULATEINVCOLORALPHA 21
#define D3DTOP_DOTPRODUCT3 22
#define D3DTOP_MULTIPLYADD 23
#define D3DTOP_LERP 24

#define D3DTA_SELECTMASK 0x0000000f
#define D3DTA_DIFFUSE 0x00000000
#define D3DTA_CURRENT 0x00000001
#define D3DTA_TEXTURE 0x00000002
#define D3DTA_TFACTOR 0x00000003
#define D3DTA_SPECULAR 0x00000004
#define D3DTA_TEMP 0x00000005
#define D3DTA_CONSTANT 0x00000006
#define D3DTA_COMPLEMENT 0x00000010
#define D3DTA_ALPHAREPLICATE 0x00000020

#define D3DSAMP_ADDRESSU 1
#define D3DSAMP_ADDRESSV 2
#define D3DSAMP_ADDRESSW 3
#define D3DSAMP_BORDERCOLOR 4
#define D3DSAMP_MAGFILTER 5
#define D3DSAMP_MINFILTER 6
#define D3DSAMP_MIPFILTER 7
#define D3DSAMP_MIPMAPLODBIAS 8
#define D3DSAMP_MAXMIPLEVEL 9
#define D3DSAMP_MAXANISOTROPY 10
#define D3DSAMP_SRGBTEXTURE 11
#define D3DSAMP_ELEMENTINDEX 12
#define D3DSAMP_DMAPOFFSET 13

#define D3DTEXF_NONE 0
#define D3DTEXF_POINT 1
#define D3DTEXF_LINEAR 2
#define D3DTEXF_ANISOTROPIC 3
#define D3DTEXF_PYRAMIDALQUAD 6
#define D3DTEXF_GAUSSIANQUAD 7

#define D3DTADDRESS_WRAP 1
#define D3DTADDRESS_MIRROR 2
#define D3DTADDRESS_CLAMP 3
#define D3DTADDRESS_BORDER 4
#define D3DTADDRESS_MIRRORONCE 5

#define D3DUSAGE_QUERY_LEGACYBUMPMAP 0x80000000
#define D3DUSAGE_QUERY_SRGBREAD 0x40000000
#define D3DUSAGE_QUERY_FILTER 0x20000000
#define D3DUSAGE_QUERY_SRGBWRITE 0x10000000
#define D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING 0x08000000
#define D3DUSAGE_QUERY_VERTEXSHADER 0x01000000

// Pixel format helpers
#define D3DFMT_D32F_LOCKABLE 82
#define D3DFMT_D24FS8 83

// MAX macros
#ifndef MAX
#define MAX(a,b) (((a)>(b))?(a):(b))
#endif
#ifndef MIN
#define MIN(a,b) (((a)<(b))?(a):(b))
#endif

// POINT
typedef struct tagPOINT {
    LONG x;
    LONG y;
} POINT;

// RGNDATA
typedef struct _RGNDATAHEADER {
    DWORD dwSize;
    DWORD iType;
    DWORD nCount;
    DWORD nRgnSize;
    RECT rcBound;
} RGNDATAHEADER;

typedef struct _RGNDATA {
    RGNDATAHEADER rdh;
    char Buffer[1];
} RGNDATA;

// D3DSURFACE_DESC
typedef struct _D3DSURFACE_DESC {
    D3DFORMAT Format;
    D3DRESOURCETYPE Type;
    DWORD Usage;
    D3DPOOL Pool;
    UINT Size;
    UINT Width;
    UINT Height;
} D3DSURFACE_DESC;

// WINBOOL
typedef BOOL WINBOOL;

// REFIID
typedef const GUID& REFIID;

// HMONITOR
typedef HANDLE HMONITOR;

#endif // D3D9_H