// GLES D3D9 backend implementation: maps D3D9 COM calls to GLES3 renderer.
#include "d3d9_gles_backend.h"
#include "gfx/gles3_renderer.h"
#include <cstring>

namespace d3d9_gles {

gfx::GLES3Renderer* g_renderer = nullptr;
GLESDevice* g_device = nullptr;

bool init_backend(gfx::GLES3Renderer* renderer) {
    if (!renderer) return false;
    g_renderer = renderer;
    if (!g_device) {
        g_device = new GLESDevice();
    }
    return true;
}

GLESDevice* get_device() {
    return g_device;
}

// D3D9 format → GLES internal format
GLenum d3d_format_to_gl(uint32_t format, uint32_t* type, uint32_t* size) {
    switch (format) {
        case D3DFMT_A8R8G8B8:
            *type = GL_UNSIGNED_BYTE;
            *size = 4;
            return GL8;  // Will use GL_RGBA8 in actual call
        case D3DFMT_X8R8G8B8:
            *type = GL_UNSIGNED_BYTE;
            *size = 4;
            return GL8;
        case D3DFMT_R5G6B5:
            *type = GL_UNSIGNED_SHORT_5_6_5;
            *size = 2;
            return GL_RGB565;
        default:
            *type = GL_UNSIGNED_BYTE;
            *size = 4;
            return GL8;
    }
}

HRESULT GLESDevice::Initialize(gfx::GLES3Renderer* r, uint32_t w, uint32_t h,
                               const D3DPRESENT_PARAMETERS* params) {
    renderer = r;
    width = w;
    height = h;
    if (params) {
        presentParams = *params;
    }
    
    // Create default render target FBO (will be 0 for default framebuffer)
    currentRT = 0;
    currentDepth = 0;
    
    // Initialize state
    std::memset(currentTexture, 0, sizeof(currentTexture));
    currentVAO = 0;
    
    return D3D_OK;
}

HRESULT GLESDevice::Reset(const D3DPRESENT_PARAMETERS* params) {
    if (params) {
        presentParams = *params;
    }
    // Reset state
    currentRT = 0;
    currentDepth = 0;
    std::memset(currentTexture, 0, sizeof(currentTexture));
    return D3D_OK;
}

void GLESDevice::Present(const RECT* srcRect, const RECT* destRect,
                         HWND destWindow, UINT behavior) {
    // Swap buffers via SDL (renderer owns window)
    if (renderer && renderer->getWindow()) {
        // SDL_GL_SwapWindow handled by SDL renderer
    }
}

HRESULT GLESDevice::CreateTexture(UINT w, UINT h, UINT levels, UINT usage,
                                  D3DFORMAT fmt, D3DPOOL pool,
                                  IDirect3DTexture9** out, HANDLE shared) {
    if (!out) return D3DERR_INVALIDCALL;
    
    // Create GL texture
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    
    uint32_t type, size;
    GLenum format = d3d_format_to_gl(fmt, &type, &size);
    
    // Allocate texture storage
    glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, type, nullptr);
    
    // Set default filters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    // Register in map
    // Note: 'out' is guest pointer, need to cast to host pointer for map
    textureMap[out] = tex;
    
    *out = nullptr; // Placeholder - actual COM object creation needs wrapper
    return D3D_OK;
}

HRESULT GLESDevice::CreateVertexBuffer(UINT length, UINT usage, DWORD fvf, D3DPOOL pool,
                                       IDirect3DVertexBuffer9** out, HANDLE shared) {
    if (!out) return D3DERR_INVALIDCALL;
    
    GLuint vbo = 0;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, length, nullptr, GL_DYNAMIC_DRAW);
    
    vboMap[out] = vbo;
    *out = nullptr;
    return D3D_OK;
}

HRESULT GLESDevice::CreateIndexBuffer(UINT length, D3DFORMAT fmt, D3DPOOL pool,
                                      IDirect3DIndexBuffer9** out, HANDLE shared) {
    if (!out) return D3DERR_INVALIDCALL;
    
    GLuint ibo = 0;
    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, length, nullptr, GL_DYNAMIC_DRAW);
    
    iboMap[out] = ibo;
    *out = nullptr;
    return D3D_OK;
}

HRESULT GLESDevice::SetRenderTarget(UINT renderTargetIndex, IDirect3DSurface9* surface) {
    // Bind render target
    if (surface) {
        // Look up FBO from surface
        // For now, use default framebuffer
        currentRT = 0;
    } else {
        currentRT = 0;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, currentRT);
    return D3D_OK;
}

HRESULT GLESDevice::SetDepthStencilSurface(IDirect3DSurface9* surface) {
    // Bind depth buffer
    currentDepth = 0; // Default depth buffer
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, currentDepth);
    return D3D_OK;
}

HRESULT GLESDevice::SetVertexShader(IDirect3DVertexShader9* shader) {
    if (shader) {
        // Look up GL program from shader
        // For now, no-op
    }
    return D3D_OK;
}

HRESULT GLESDevice::SetPixelShader(IDirect3DPixelShader9* shader) {
    if (shader) {
        // Look up GL program from shader
    }
    return D3D_OK;
}

HRESULT GLESDevice::SetStreamSource(UINT streamIndex, IDirect3DVertexBuffer9* stream,
                                    UINT offset, UINT stride) {
    if (!stream) {
        glVertexAttribDivisor(streamIndex, 0);
        return D3D_OK;
    }
    
    auto it = vboMap.find(stream);
    if (it == vboMap.end()) return D3DERR_INVALIDCALL;
    
    glBindBuffer(GL_ARRAY_BUFFER, it->second);
    glVertexAttribPointer(streamIndex, stride, GL_FLOAT, GL_FALSE, stride, 
                          (void*)(intptr_t)offset);
    glEnableVertexAttribArray(streamIndex);
    
    return D3D_OK;
}

HRESULT GLESDevice::SetIndices(IDirect3DIndexBuffer9* indices) {
    if (indices) {
        auto it = iboMap.find(indices);
        if (it == iboMap.end()) return D3DERR_INVALIDCALL;
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, it->second);
    } else {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    }
    return D3D_OK;
}

void GLESDevice::DrawPrimitive(D3DPRIMITIVETYPE type, UINT startVertex, UINT primitiveCount) {
    if (renderer) {
        // Use GLES3 renderer draw path
        // This needs to map D3D primitive types to GL modes
        GLenum mode = GL_TRIANGLES;
        if (type == D3DPT_LINELIST) mode = GL_LINES;
        else if (type == D3DPT_POINTLIST) mode = GL_POINTS;
        
        // For now, stub - actual implementation needs to track current program/VAO
        // and call renderer->slot54(mode, startVertex, primitiveCount);
    }
}

void GLESDevice::DrawIndexedPrimitive(D3DPRIMITIVETYPE type, INT minIndex,
                                      UINT baseVertex, INT startIndex, UINT primitiveCount) {
    // Similar to DrawPrimitive but with indices
    // Call glDrawElements with appropriate mode
}

HRESULT GLESDevice::SetRenderState(D3DRENDERSTATETYPE state, DWORD value) {
    switch (state) {
        case D3DRS_ZENABLE:
            depthTestEnabled = (value != D3DZTEST_NONE);
            if (depthTestEnabled) glEnable(GL_DEPTH_TEST);
            else glDisable(GL_DEPTH_TEST);
            break;
        case D3DRS_ZWRITEENABLE:
            depthWriteEnabled = (value != 0);
            glDepthMask(depthWriteEnabled ? GL_TRUE : GL_FALSE);
            break;
        case D3DRS_ALPHATESTENABLE:
            alphaTestEnabled = (value != 0);
            if (alphaTestEnabled) glEnable(GL_ALPHA_TEST);
            else glDisable(GL_ALPHA_TEST);
            break;
        case D3DRS_ALPHAREF:
            alphaTestRef = value;
            glAlphaFunc(alphaTestFunc, (GLfloat)alphaTestRef / 255.0f);
            break;
        case D3DRS_SRCBLEND:
            // Map D3D blend factors to GL
            break;
        case D3DRS_DESTBLEND:
            break;
        case D3DRS_CULLMODE:
            renderState.cullMode = value;
            if (value != D3DCULL_NONE) {
                glEnable(GL_CULL_FACE);
                if (value == D3DCULL_CW) glFrontFace(GL_CW);
                else glFrontFace(GL_CCW);
            } else {
                glDisable(GL_CULL_FACE);
            }
            break;
        case D3DRS_FILLMODE:
            renderState.fillMode = value;
            if (value == D3DFILL_WIREFRAME) {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            } else {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            }
            break;
        default:
            // Track in renderState cache
            break;
    }
    return D3D_OK;
}

void GLESDevice::GetRenderState(D3DRENDERSTATETYPE state, DWORD* out) {
    if (!out) return;
    
    switch (state) {
        case D3DRS_ZENABLE:
            *out = depthTestEnabled ? D3DZTEST_TRUE : D3DZTEST_NONE;
            break;
        case D3DRS_ZWRITEENABLE:
            *out = depthWriteEnabled ? 1 : 0;
            break;
        case D3DRS_ALPHATESTENABLE:
            *out = alphaTestEnabled ? 1 : 0;
            break;
        case D3DRS_CULLMODE:
            *out = renderState.cullMode;
            break;
        default:
            *out = 0;
            break;
    }
}

HRESULT GLESDevice::SetTexture(UINT stage, IDirect3DBaseTexture9* texture) {
    if (stage >= 16) return D3DERR_INVALIDCALL;
    
    if (texture) {
        auto it = textureMap.find(texture);
        if (it != textureMap.end()) {
            currentTexture[stage] = it->second;
            glActiveTexture(GL_TEXTURE0 + stage);
            glBindTexture(GL_TEXTURE_2D, currentTexture[stage]);
        }
    } else {
        currentTexture[stage] = 0;
        glActiveTexture(GL_TEXTURE0 + stage);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    return D3D_OK;
}

void GLESDevice::Clear(UINT count, const D3DRECT* rects, DWORD flags,
                       COLOR_ARGB color, DWORD stencil) {
    GLbitfield clearMask = 0;
    if (flags & D3DCLEAR_TARGET) clearMask |= GL_COLOR_BUFFER_BIT;
    if (flags & D3DCLEAR_ZBUFFER) clearMask |= GL_DEPTH_BUFFER_BIT;
    if (flags & D3DCLEAR_STENCIL) clearMask |= GL_STENCIL_BUFFER_BIT;
    
    if (flags & D3DCLEAR_TARGET) {
        GLclampf r = ((color >> 16) & 0xFF) / 255.0f;
        GLclampf g = ((color >> 8) & 0xFF) / 255.0f;
        GLclampf b = (color & 0xFF) / 255.0f;
        GLclampf a = ((color >> 24) & 0xFF) / 255.0f;
        glClearColor(r, g, b, a);
    }
    if (flags & D3DCLEAR_ZBUFFER) {
        glClearDepth((GLdouble)stencil / 0xFFFFFFFFu);
    }
    if (flags & D3DCLEAR_STENCIL) {
        glClearStencil(stencil);
    }
    
    glClear(clearMask);
}

} // namespace d3d9_gles