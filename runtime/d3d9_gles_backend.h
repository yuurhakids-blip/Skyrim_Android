// GLES D3D9 backend: replaces DXVK/Vulkan with GLES3 renderer for 0.60.4 parity.
// Implements IDirect3D9 and IDirect3DDevice9 semantics using gfx::GLES3Renderer.
#pragma once

#include "d3d9_bridge.h"
#include "gfx/gles3_renderer.h"
#include <memory>
#include <vector>
#include <unordered_map>

namespace d3d9_gles {

// Forward declarations for COM objects
struct GLESDevice;
struct GLesTexture;
struct GLESVertexBuffer;
struct GLESIndexBuffer;
struct GLESShader;
struct GLESVertexDeclaration;

// Global renderer instance (set by initialize)
extern gfx::GLES3Renderer* g_renderer;
extern GLESDevice* g_device;

// D3D9 format → GLES internal format mapping
GLenum d3d_format_to_gl(uint32_t format, uint32_t* type, uint32_t* size);

// D3D9 caps → GLES capabilities
bool init_gles_caps(uint32_t adapter, D3DCAPS9* caps);

// Device wrapper
struct GLESDevice {
    gfx::GLES3Renderer* renderer = nullptr;
    uint32_t width = 0, height = 0;
    D3DPRESENT_PARAMETERS presentParams{};
    
    // Resource registries
    std::unordered_map<void*, GLuint> textureMap;      // IDirect3DTexture9* → GL texture
    std::unordered_map<void*, GLuint> vboMap;          // IDirect3DVertexBuffer9* → GL buffer
    std::unordered_map<void*, GLuint> iboMap;          // IDirect3DIndexBuffer9* → GL buffer
    std::unordered_map<void*, GLuint> shaderMap;       // shader handles → GL program
    std::unordered_map<void*, GLuint> declMap;         // vertex declarations → GL VAO
    
    // Current state
    GLuint currentRT = 0;                              // bound render target FBO
    GLuint currentDepth = 0;                           // bound depth buffer
    GLuint currentTexture[16] = {};                    // bound textures per stage
    GLuint currentVAO = 0;                             // vertex array object
    
    // State tracking
    uint32_t viewportX = 0, viewportY = 0, viewportW = 0, viewportH = 0;
    bool scissorEnabled = false;
    uint32_t scissorX = 0, scissorY = 0, scissorW = 0, scissorH = 0;
    bool depthTestEnabled = false;
    bool depthWriteEnabled = true;
    uint32_t blendSrc = GL_ONE, blendDst = GL_ZERO;
    bool alphaTestEnabled = false;
    uint32_t alphaTestFunc = GL_GEQUAL;
    uint32_t alphaTestRef = 0;
    
    // Render state cache
    struct RenderState {
        uint32_t cullMode = D3DCULL_NONE;
        uint32_t fillMode = D3DFILL_SOLID;
        uint32_t zFunc = D3DCMP_ALWAYS;
        uint32_t colorOp = D3DBLENDOP_ADD;
        uint32_t alphaOp = D3DBLENDOP_ADD;
    } renderState;
    
    HRESULT Initialize(gfx::GLES3Renderer* r, uint32_t w, uint32_t h, 
                       const D3DPRESENT_PARAMETERS* params);
    HRESULT Reset(const D3DPRESENT_PARAMETERS* params);
    void Present(const RECT* srcRect, const RECT* destRect, 
                 HWND destWindow, UINT behavior);
    
    HRESULT CreateTexture(UINT w, UINT h, UINT levels, UINT usage,
                          D3DFORMAT fmt, D3DPOOL pool,
                          IDirect3DTexture9** out, HANDLE shared);
    HRESULT CreateVertexBuffer(UINT length, UINT usage, DWORD fvf, D3DPOOL pool,
                               IDirect3DVertexBuffer9** out, HANDLE shared);
    HRESULT CreateIndexBuffer(UINT length, D3DFORMAT fmt, D3DPOOL pool,
                              IDirect3DIndexBuffer9** out, HANDLE shared);
    
    HRESULT SetRenderTarget(UINT renderTargetIndex, IDirect3DSurface9* surface);
    HRESULT SetDepthStencilSurface(IDirect3DSurface9* surface);
    
    HRESULT SetVertexShader(IDirect3DVertexShader9* shader);
    HRESULT SetPixelShader(IDirect3DPixelShader9* shader);
    HRESULT SetStreamSource(UINT streamIndex, IDirect3DVertexBuffer9* stream,
                            UINT offset, UINT stride);
    HRESULT SetIndices(IDirect3DIndexBuffer9* indices);
    
    void DrawPrimitive(D3DPRIMITIVETYPE type, UINT startVertex, UINT primitiveCount);
    void DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT minIndex,
                              UINT baseVertex, INT startIndex, UINT primitiveCount);
    
    HRESULT SetRenderState(D3DRENDERSTATETYPE state, DWORD value);
    void GetRenderState(D3DRENDERSTATETYPE state, DWORD* out);
    
    HRESULT SetTexture(UINT stage, IDirect3DBaseTexture9* texture);
    
    void Clear(UINT count, const D3DRECT* rects, DWORD flags, 
               COLOR_ARGB color, DWORD stencil);
};

// Singleton accessor
GLESDevice* get_device();

// Initialize global renderer (called from createGLES3RendererST)
bool init_backend(gfx::GLES3Renderer* renderer);

} // namespace d3d9_gles