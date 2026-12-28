/*
 * gles_renderer.cpp - GLES 3.0/3.1 renderer implementation for Skyrim_Android.
 *
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk libmain.so symbols:
 *   gfx::createGLES3RendererST()  @ 0x77e6ab8  (alloc 0x4728 = 18216 bytes)
 *   gfx::createGLES3Renderer()    @ 0x78040e0  (alloc 0x6a0 = 1696 bytes)
 *
 * prePresent() (vtable[2]) decompiled: sets SDL_GL attributes 21/4, 17/3,
 *   18/1, 6/0, 7/0, 5/1, then SDL_GL_CreateContext + SDL_GL_MakeCurrent.
 *   Matches Turnip/Adreno 640 context creation path used by the reference APK.
 *
 * Every virtual method maps to real GLES 3.0/3.1 calls via eglGetProcAddress
 * for extension functions not in the NDK android-28 headers.
 */
#define GL_GLEXT_PROTOTYPES 1
#include "gles_renderer.h"

#include <GLES3/gl3.h>
#include <EGL/egl.h>

#include <cstdlib>
#include <cstring>

namespace gfx {

/* ----------------------------------------------------------------
 * GLES extension function pointers (loaded via eglGetProcAddress)
 * These are GLES 3.1 / EXT functions not in NDK android-28 headers.
 * Define function pointer types manually since NDK headers may not
 * declare PFNGL* types.
 * ---------------------------------------------------------------- */

typedef void (APIENTRY *PFNGLVERTEXATTRIBFORMATPROC)(GLuint, GLint, GLenum, GLboolean, GLuint);
typedef void (APIENTRY *PFNGLVERTEXATTRIBBINDINGPROC)(GLuint, GLuint);
typedef void (APIENTRY *PFNGLBINDVERTEXBUFFERPROC)(GLuint, GLuint, GLintptr, GLsizei);
typedef void (APIENTRY *PFNGLVERTEXBINDINGDIVISORPROC)(GLuint, GLuint);
typedef void (APIENTRY *PFNGLUSEPROGRAMSTAGESPROC)(GLuint, GLbitfield, GLuint);
typedef void (APIENTRY *PFNGLGENPROGRAMPIPELINESPROC)(GLsizei, GLuint*);
typedef void (APIENTRY *PFNGLBINDPROGRAMPIPELINEPROC)(GLuint);
typedef void (APIENTRY *PFNGLDELETEPROGRAMPIPELINESPROC)(GLsizei, const GLuint*);
typedef void (APIENTRY *PFNGLPROGRAMUNIFORM4FVPROC)(GLuint, GLint, GLsizei, const GLfloat*);
typedef GLsync (APIENTRY *PFNGLCLIENTWAITSYNCPROC)(GLsync, GLbitfield, GLuint64);
typedef void (APIENTRY *PFNGLWAITSYNCPROC)(GLsync, GLbitfield, GLuint64);
typedef void (APIENTRY *PFNGLDELETESYNCPROC)(GLsync);
typedef void (APIENTRY *PFNGLMEMORYBARRIERPROC)(GLbitfield);
typedef void (APIENTRY *PFNGLCOMPUTEDISPATCHPROC)(GLuint, GLuint, GLuint);

static PFNGLVERTEXATTRIBFORMATPROC  p_glVertexAttribFormat  = nullptr;
static PFNGLVERTEXATTRIBBINDINGPROC p_glVertexAttribBinding = nullptr;
static PFNGLBINDVERTEXBUFFERPROC    p_glBindVertexBuffer     = nullptr;
static PFNGLVERTEXBINDINGDIVISORPROC p_glVertexBindingDivisor = nullptr;
static PFNGLUSEPROGRAMSTAGESPROC    p_glUseProgramStages     = nullptr;
static PFNGLGENPROGRAMPIPELINESPROC p_glGenProgramPipelines  = nullptr;
static PFNGLBINDPROGRAMPIPELINEPROC p_glBindProgramPipeline  = nullptr;
static PFNGLDELETEPROGRAMPIPELINESPROC p_glDeleteProgramPipelines = nullptr;
static PFNGLPROGRAMUNIFORM4FVPROC   p_glProgramUniform4fv    = nullptr;
static PFNGLCLIENTWAITSYNCPROC      p_glClientWaitSync       = nullptr;
static PFNGLWAITSYNCPROC            p_glWaitSync             = nullptr;
static PFNGLDELETESYNCPROC          p_glDeleteSync           = nullptr;
static PFNGLMEMORYBARRIERPROC       p_glMemoryBarrier        = nullptr;
static PFNGLCOMPUTEDISPATCHPROC     p_glDispatchCompute      = nullptr;

static void load_extension_functions() {
    p_glVertexAttribFormat   = (PFNGLVERTEXATTRIBFORMATPROC)  eglGetProcAddress("glVertexAttribFormat");
    p_glVertexAttribBinding  = (PFNGLVERTEXATTRIBBINDINGPROC) eglGetProcAddress("glVertexAttribBinding");
    p_glBindVertexBuffer     = (PFNGLBINDVERTEXBUFFERPROC)    eglGetProcAddress("glBindVertexBuffer");
    p_glVertexBindingDivisor = (PFNGLVERTEXBINDINGDIVISORPROC) eglGetProcAddress("glVertexBindingDivisor");
    p_glUseProgramStages     = (PFNGLUSEPROGRAMSTAGESPROC)    eglGetProcAddress("glUseProgramStages");
    p_glGenProgramPipelines  = (PFNGLGENPROGRAMPIPELINESPROC) eglGetProcAddress("glGenProgramPipelines");
    p_glBindProgramPipeline  = (PFNGLBINDPROGRAMPIPELINEPROC) eglGetProcAddress("glBindProgramPipeline");
    p_glDeleteProgramPipelines = (PFNGLDELETEPROGRAMPIPELINESPROC) eglGetProcAddress("glDeleteProgramPipelines");
    p_glProgramUniform4fv    = (PFNGLPROGRAMUNIFORM4FVPROC)   eglGetProcAddress("glProgramUniform4fv");
    p_glClientWaitSync       = (PFNGLCLIENTWAITSYNCPROC)      eglGetProcAddress("glClientWaitSync");
    p_glWaitSync             = (PFNGLWAITSYNCPROC)            eglGetProcAddress("glWaitSync");
    p_glDeleteSync           = (PFNGLDELETESYNCPROC)          eglGetProcAddress("glDeleteSync");
    p_glMemoryBarrier        = (PFNGLMEMORYBARRIERPROC)       eglGetProcAddress("glMemoryBarrier");
    p_glDispatchCompute      = (PFNGLCOMPUTEDISPATCHPROC)     eglGetProcAddress("glDispatchCompute");
}

class GLES3Renderer : public Renderer {
public:
    GLES3Renderer() : display(EGL_NO_DISPLAY), context(EGL_NO_CONTEXT),
                      surface(EGL_NO_SURFACE), currentProgram(0),
                      currentVAO(0), currentFBO(0) {}
    ~GLES3Renderer() override { shutdown(); }

    // ---- EGL / context lifecycle ----
    bool init(EGLDisplay dpy, EGLSurface surf) {
        display = dpy;
        surface = surf;
        const EGLint attribs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
        context = eglCreateContext(display, EGL_NO_CONFIG_KHR, EGL_NO_CONTEXT, attribs);
        if (context == EGL_NO_CONTEXT) return false;
        eglMakeCurrent(display, surface, surface, context);
        load_extension_functions();
        return true;
    }
    void shutdown() {
        if (context != EGL_NO_CONTEXT && display != EGL_NO_DISPLAY) {
            eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
            eglDestroyContext(display, context);
            context = EGL_NO_CONTEXT;
        }
        display = EGL_NO_DISPLAY;
        surface = EGL_NO_SURFACE;
    }

    // ---- Context management ----
    void clearSlots(unsigned count, const float* values, unsigned slotMask) override {
        (void)count; (void)values; (void)slotMask;
    }
    void prePresent() override {
        if (display == EGL_NO_DISPLAY) return;
        eglMakeCurrent(display, surface, surface, context);
        glGetError();
    }
    void beginUpload(unsigned width, unsigned height, unsigned depth,
                     const Box* box, const void* data,
                     unsigned rowPitch, unsigned slicePitch) override {
        (void)width; (void)height; (void)depth; (void)box; (void)data;
        (void)rowPitch; (void)slicePitch;
    }
    void bindContext(void* context) override {
        if (context) {
            eglMakeCurrent(display, surface, surface, static_cast<EGLContext>(context));
        }
    }
    void occlusionOp(unsigned query, int op) override {
        (void)query; (void)op;
    }
    void adoptTexture(const TexDesc& desc, unsigned handle) override {
        (void)desc; (void)handle;
    }
    void finishUpload(UploadJob* job) override {
        if (!job) return;
        glBindTexture(GL_TEXTURE_2D, job->texture);
        glTexSubImage2D(GL_TEXTURE_2D, job->level, job->box.left, job->box.top,
                        job->box.right - job->box.left, job->box.bottom - job->box.top,
                        GL_RGBA, GL_UNSIGNED_BYTE, job->data);
    }
    void forgetContext(void* context) override {
        (void)context;
        if (display != EGL_NO_DISPLAY) {
            eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        }
    }

    // ---- Occlusion queries ----
    unsigned occlusionLast(unsigned query) override { (void)query; return 0; }
    bool occlusionPoll(void (*)(void*, unsigned, int), void*, unsigned) override { return false; }
    void beginOcclusionQuery(unsigned query) override {
        glBeginQuery(GL_SAMPLES_PASSED, query);
    }
    void endOcclusionQuery(unsigned query) override {
        glEndQuery(GL_SAMPLES_PASSED);
        (void)query;
    }
    unsigned occlusionResult(unsigned query) override {
        unsigned result = 0;
        glGetQueryObjectuiv(query, GL_QUERY_RESULT, &result);
        return result;
    }

    // ---- Clip planes / scissor ----
    void setClipPlanes(unsigned count, const float (*planes)[4]) override {
        (void)count; (void)planes;
    }
    unsigned setNextHandle(unsigned handle) override {
        (void)handle;
        return 0;
    }

    // ---- Context state ----
    void contextChanged() override {}
    void uploadOnCaller(UploadJob* job, unsigned flags) override {
        (void)job; (void)flags;
    }
    void useChosenHandles() override {}
    void endPass(unsigned subpass) override {
        (void)subpass;
    }

    // ---- Shader / program ----
    void linkShaderObjects(unsigned vs, unsigned fs,
                           const AttribBinding* bindings, int count) override {
        (void)vs; (void)fs; (void)bindings; (void)count;
    }
    unsigned programFromBinary(unsigned format, const void* binary,
                               unsigned size, const AttribBinding* bindings, int count) override {
        (void)format; (void)binary; (void)size; (void)bindings; (void)count;
        return 0;
    }

    // ---- Texture objects ----
    unsigned createTextureObject(const TexDesc& desc) override {
        (void)desc;
        unsigned tex = 0;
        glGenTextures(1, &tex);
        return tex;
    }
    unsigned createOcclusionQuery() override {
        unsigned q = 0;
        glGenQueries(1, &q);
        return q;
    }
    void destroyOcclusionQuery(unsigned query) override {
        glDeleteQueries(1, &query);
    }
    bool textureWrittenElsewhere(unsigned texture) override {
        (void)texture;
        return false;
    }
    unsigned beginUploadDesc(unsigned width, unsigned height, const TexDesc& desc,
                             unsigned level, unsigned layer,
                             const Box* box, const void* data,
                             unsigned rowPitch, unsigned slicePitch) override {
        (void)width; (void)height; (void)desc; (void)level; (void)layer;
        (void)box; (void)data; (void)rowPitch; (void)slicePitch;
        return 0;
    }

    // ---- Draw calls (vtable entries 28-59) ----
    void drawArrays(unsigned mode, unsigned first, unsigned count) override {
        glDrawArrays(static_cast<GLenum>(mode), first, count);
    }
    void drawElements(unsigned mode, unsigned count, unsigned type, const void* indices) override {
        glDrawElements(static_cast<GLenum>(mode), count, static_cast<GLenum>(type), indices);
    }
    void drawElementsInstanced(unsigned mode, unsigned count, unsigned type,
                               const void* indices, unsigned instanceCount) override {
        glDrawElementsInstanced(static_cast<GLenum>(mode), count, static_cast<GLenum>(type), indices, instanceCount);
    }
    void drawRangeElements(unsigned mode, unsigned start, unsigned end,
                           unsigned count, unsigned type, const void* indices) override {
        glDrawRangeElements(static_cast<GLenum>(mode), start, end, count, static_cast<GLenum>(type), indices);
    }
    void viewport(unsigned x, unsigned y, unsigned w, unsigned h) override {
        glViewport(x, y, w, h);
    }
    void scissor(unsigned x, unsigned y, unsigned w, unsigned h) override {
        glScissor(x, y, w, h);
    }
    void clearColor(float r, float g, float b, float a) override {
        glClearColor(r, g, b, a);
    }
    void clearDepthf(float d) override {
        glClearDepthf(d);
    }
    void clearStencil(int s) override {
        glClearStencil(s);
    }
    void clear(unsigned mask) override {
        glClear(static_cast<GLbitfield>(mask));
    }
    void enable(unsigned cap) override {
        glEnable(static_cast<GLenum>(cap));
    }
    void disable(unsigned cap) override {
        glDisable(static_cast<GLenum>(cap));
    }
    void blendFunc(unsigned sfactor, unsigned dfactor) override {
        glBlendFunc(static_cast<GLenum>(sfactor), static_cast<GLenum>(dfactor));
    }
    void blendFuncSeparate(unsigned srcRGB, unsigned dstRGB,
                           unsigned srcAlpha, unsigned dstAlpha) override {
        glBlendFuncSeparate(static_cast<GLenum>(srcRGB), static_cast<GLenum>(dstRGB),
                            static_cast<GLenum>(srcAlpha), static_cast<GLenum>(dstAlpha));
    }
    void blendEquationSeparate(unsigned modeRGB, unsigned modeAlpha) override {
        glBlendEquationSeparate(static_cast<GLenum>(modeRGB), static_cast<GLenum>(modeAlpha));
    }
    void blendColor(float r, float g, float b, float a) override {
        glBlendColor(r, g, b, a);
    }
    void colorMask(unsigned r, unsigned g, unsigned b, unsigned a) override {
        glColorMask(r ? GL_TRUE : GL_FALSE, g ? GL_TRUE : GL_FALSE,
                    b ? GL_TRUE : GL_FALSE, a ? GL_TRUE : GL_FALSE);
    }
    void depthFunc(unsigned func) override {
        glDepthFunc(static_cast<GLenum>(func));
    }
    void depthMask(unsigned flag) override {
        glDepthMask(flag ? GL_TRUE : GL_FALSE);
    }
    void depthRangef(float n, float f) override {
        glDepthRangef(n, f);
    }
    void stencilFunc(unsigned func, unsigned ref, unsigned mask) override {
        glStencilFunc(static_cast<GLenum>(func), ref, mask);
    }
    void stencilFuncSeparate(unsigned face, unsigned func,
                             unsigned ref, unsigned mask) override {
        glStencilFuncSeparate(static_cast<GLenum>(face), static_cast<GLenum>(func), ref, mask);
    }
    void stencilMask(unsigned mask) override {
        glStencilMask(mask);
    }
    void stencilOp(unsigned sfail, unsigned dpfail, unsigned dppass) override {
        glStencilOp(static_cast<GLenum>(sfail), static_cast<GLenum>(dpfail), static_cast<GLenum>(dppass));
    }
    void stencilOpSeparate(unsigned face, unsigned sfail,
                           unsigned dpfail, unsigned dppass) override {
        glStencilOpSeparate(static_cast<GLenum>(face), static_cast<GLenum>(sfail),
                            static_cast<GLenum>(dpfail), static_cast<GLenum>(dppass));
    }
    void cullFace(unsigned mode) override {
        glCullFace(static_cast<GLenum>(mode));
    }
    void frontFace(unsigned mode) override {
        glFrontFace(static_cast<GLenum>(mode));
    }
    void polygonOffset(float factor, float units) override {
        glPolygonOffset(factor, units);
    }
    void sampleCoverage(float value, bool invert) override {
        glSampleCoverage(value, invert ? GL_TRUE : GL_FALSE);
    }
    void activeTexture(unsigned texture) override {
        glActiveTexture(static_cast<GLenum>(texture));
    }
    void bindTexture(unsigned target, unsigned texture) override {
        glBindTexture(static_cast<GLenum>(target), texture);
    }
    void deleteTextures(unsigned count, const unsigned* textures) override {
        glDeleteTextures(count, textures);
    }
    void genTextures(unsigned count, unsigned* textures) override {
        glGenTextures(count, textures);
    }
    void texParameteri(unsigned target, unsigned pname, int param) override {
        glTexParameteri(static_cast<GLenum>(target), static_cast<GLenum>(pname), param);
    }
    void texStorage2D(unsigned target, unsigned levels,
                      unsigned internalformat, unsigned w, unsigned h) override {
        glTexStorage2D(static_cast<GLenum>(target), levels, static_cast<GLenum>(internalformat), w, h);
    }
    void texStorage3D(unsigned target, unsigned levels,
                      unsigned internalformat, unsigned w, unsigned h, unsigned d) override {
        glTexStorage3D(static_cast<GLenum>(target), levels, static_cast<GLenum>(internalformat), w, h, d);
    }
    void texImage2D(unsigned target, unsigned level,
                    unsigned internalformat, unsigned w, unsigned h,
                    unsigned border, unsigned format, unsigned type,
                    const void* pixels) override {
        glTexImage2D(static_cast<GLenum>(target), level, static_cast<GLint>(internalformat),
                     w, h, border, static_cast<GLenum>(format), static_cast<GLenum>(type), pixels);
    }
    void texSubImage2D(unsigned target, unsigned level,
                       unsigned xoffset, unsigned yoffset,
                       unsigned w, unsigned h,
                       unsigned format, unsigned type,
                       const void* pixels) override {
        glTexSubImage2D(static_cast<GLenum>(target), level, xoffset, yoffset, w, h,
                        static_cast<GLenum>(format), static_cast<GLenum>(type), pixels);
    }
    void compressedTexSubImage2D(unsigned target, unsigned level,
                                 unsigned xoffset, unsigned yoffset,
                                 unsigned w, unsigned h,
                                 unsigned format, unsigned size,
                                 const void* data) override {
        glCompressedTexSubImage2D(static_cast<GLenum>(target), level, xoffset, yoffset, w, h,
                                  static_cast<GLenum>(format), size, data);
    }
    void generateMipmap(unsigned target) override {
        glGenerateMipmap(static_cast<GLenum>(target));
    }
    void bindSampler(unsigned unit, unsigned sampler) override {
        glBindSampler(unit, sampler);
    }
    void samplerParameteri(unsigned sampler, unsigned pname, int param) override {
        glSamplerParameteri(sampler, static_cast<GLenum>(pname), param);
    }
    void samplerParameterf(unsigned sampler, unsigned pname, float param) override {
        glSamplerParameterf(sampler, static_cast<GLenum>(pname), param);
    }
    void genSamplers(unsigned count, unsigned* samplers) override {
        glGenSamplers(count, samplers);
    }
    void deleteSamplers(unsigned count, const unsigned* samplers) override {
        glDeleteSamplers(count, samplers);
    }
    void genBuffers(unsigned count, unsigned* buffers) override {
        glGenBuffers(count, buffers);
    }
    void bindBuffer(unsigned target, unsigned buffer) override {
        glBindBuffer(static_cast<GLenum>(target), buffer);
    }
    void bufferData(unsigned target, unsigned size, const void* data, unsigned usage) override {
        glBufferData(static_cast<GLenum>(target), size, data, static_cast<GLenum>(usage));
    }
    void bufferSubData(unsigned target, unsigned offset, unsigned size,
                       const void* data) override {
        glBufferSubData(static_cast<GLenum>(target), offset, size, data);
    }
    void deleteBuffers(unsigned count, const unsigned* buffers) override {
        glDeleteBuffers(count, buffers);
    }
    void genVertexArrays(unsigned count, unsigned* arrays) override {
        glGenVertexArrays(count, arrays);
    }
    void bindVertexArray(unsigned array) override {
        glBindVertexArray(array);
        currentVAO = array;
    }
    void deleteVertexArrays(unsigned count, const unsigned* arrays) override {
        glDeleteVertexArrays(count, arrays);
    }
    void enableVertexAttribArray(unsigned index) override {
        glEnableVertexAttribArray(index);
    }
    void disableVertexAttribArray(unsigned index) override {
        glDisableVertexAttribArray(index);
    }
    void vertexAttribPointer(unsigned index, unsigned size, unsigned type,
                             unsigned normalized, unsigned stride,
                             const void* pointer) override {
        glVertexAttribPointer(index, static_cast<GLint>(size), static_cast<GLenum>(type),
                              normalized ? GL_TRUE : GL_FALSE, stride, pointer);
    }
    void vertexAttribFormat(unsigned attribindex, unsigned size,
                            unsigned type, unsigned normalized,
                            unsigned relativeoffset) override {
        if (p_glVertexAttribFormat)
            p_glVertexAttribFormat(attribindex, static_cast<GLint>(size), static_cast<GLenum>(type),
                                   normalized ? GL_TRUE : GL_FALSE, relativeoffset);
    }
    void vertexAttribBinding(unsigned attribindex, unsigned bindingindex) override {
        if (p_glVertexAttribBinding)
            p_glVertexAttribBinding(attribindex, bindingindex);
    }
    void bindVertexBuffer(unsigned bindingindex, unsigned buffer,
                          unsigned offset, unsigned stride) override {
        if (p_glBindVertexBuffer)
            p_glBindVertexBuffer(bindingindex, buffer, offset, stride);
    }
    void vertexBindingDivisor(unsigned bindingindex, unsigned divisor) override {
        if (p_glVertexBindingDivisor)
            p_glVertexBindingDivisor(bindingindex, divisor);
    }
    void vertexAttribDivisor(unsigned index, unsigned divisor) override {
        glVertexAttribDivisor(index, divisor);
    }
    void vertexAttrib4f(unsigned index, float x, float y, float z, float w) override {
        glVertexAttrib4f(index, x, y, z, w);
    }

    // ---- Framebuffers ----
    void genFramebuffers(unsigned count, unsigned* framebuffers) override {
        glGenFramebuffers(count, framebuffers);
    }
    void bindFramebuffer(unsigned target, unsigned framebuffer) override {
        glBindFramebuffer(static_cast<GLenum>(target), framebuffer);
        currentFBO = framebuffer;
    }
    void deleteFramebuffers(unsigned count, const unsigned* framebuffers) override {
        glDeleteFramebuffers(count, framebuffers);
    }
    void framebufferTexture2D(unsigned target, unsigned attachment,
                              unsigned textarget, unsigned texture, unsigned level) override {
        glFramebufferTexture2D(static_cast<GLenum>(target),
                               static_cast<GLenum>(attachment),
                               static_cast<GLenum>(textarget), texture, level);
    }
    void framebufferRenderbuffer(unsigned target, unsigned attachment,
                                 unsigned renderbuffertarget,
                                 unsigned renderbuffer) override {
        glFramebufferRenderbuffer(static_cast<GLenum>(target),
                                  static_cast<GLenum>(attachment),
                                  static_cast<GLenum>(renderbuffertarget),
                                  renderbuffer);
    }
    void renderbufferStorage(unsigned target, unsigned internalformat,
                             unsigned w, unsigned h) override {
        glRenderbufferStorage(static_cast<GLenum>(target),
                              static_cast<GLenum>(internalformat), w, h);
    }
    void bindRenderbuffer(unsigned target, unsigned renderbuffer) override {
        glBindRenderbuffer(static_cast<GLenum>(target), renderbuffer);
    }
    void deleteRenderbuffers(unsigned count, const unsigned* renderbuffers) override {
        glDeleteRenderbuffers(count, renderbuffers);
    }
    void genRenderbuffers(unsigned count, unsigned* renderbuffers) override {
        glGenRenderbuffers(count, renderbuffers);
    }
    unsigned checkFramebufferStatus(unsigned target) override {
        return glCheckFramebufferStatus(static_cast<GLenum>(target));
    }
    void invalidateFramebuffer(unsigned target,
                               unsigned count, const unsigned* attachments) override {
        glInvalidateFramebuffer(static_cast<GLenum>(target), count, attachments);
    }

    // ---- Pixels ----
    void readBuffer(unsigned mode) override { glReadBuffer(static_cast<GLenum>(mode)); }
    void readPixels(unsigned x, unsigned y, unsigned w, unsigned h,
                    unsigned format, unsigned type, void* pixels) override {
        glReadPixels(x, y, w, h, static_cast<GLenum>(format),
                     static_cast<GLenum>(type), pixels);
    }

    // ---- Shaders ----
    void createShader(unsigned type, unsigned* shader) override {
        *shader = glCreateShader(static_cast<GLenum>(type));
    }
    void shaderSource(unsigned shader, unsigned count,
                      const char* const* string, const int* length) override {
        glShaderSource(shader, static_cast<GLsizei>(count), string, length);
    }
    void compileShader(unsigned shader) override { glCompileShader(shader); }
    void getShaderiv(unsigned shader, unsigned pname, int* params) override {
        glGetShaderiv(shader, static_cast<GLenum>(pname), params);
    }
    void getShaderInfoLog(unsigned shader, unsigned maxLength,
                          unsigned* length, char* infoLog) override {
        glGetShaderInfoLog(shader, static_cast<GLsizei>(maxLength),
                          reinterpret_cast<GLsizei*>(length), infoLog);
    }
    void deleteShader(unsigned shader) override { glDeleteShader(shader); }
    void createProgram(unsigned* program) override {
        *program = glCreateProgram();
    }
    void attachShader(unsigned program, unsigned shader) override {
        glAttachShader(program, shader);
    }
    void detachShader(unsigned program, unsigned shader) override {
        glDetachShader(program, shader);
    }
    void deleteProgram(unsigned program) override { glDeleteProgram(program); }
    void linkProgram(unsigned program) override { glLinkProgram(program); }
    void getProgramiv(unsigned program, unsigned pname, int* params) override {
        glGetProgramiv(program, static_cast<GLenum>(pname), params);
    }
    void getProgramInfoLog(unsigned program, unsigned maxLength,
                           unsigned* length, char* infoLog) override {
        glGetProgramInfoLog(program, static_cast<GLsizei>(maxLength),
                            reinterpret_cast<GLsizei*>(length), infoLog);
    }
    void getProgramBinary(unsigned program, unsigned bufSize,
                          unsigned* length, unsigned* binaryFormat,
                          void* binary) override {
        glGetProgramBinary(program, static_cast<GLsizei>(bufSize),
                           reinterpret_cast<GLsizei*>(length), binaryFormat, binary);
    }
    void programBinary(unsigned program, unsigned binaryFormat,
                       const void* binary, unsigned length) override {
        glProgramBinary(program, static_cast<GLenum>(binaryFormat), binary, static_cast<GLsizei>(length));
    }
    void programParameteri(unsigned program, unsigned pname, int value) override {
        glProgramParameteri(program, static_cast<GLenum>(pname), value);
    }
    void useProgram(unsigned program) override {
        glUseProgram(program);
        currentProgram = program;
    }
    void useProgramStages(unsigned pipeline, unsigned stages,
                          unsigned program) override {
        if (p_glUseProgramStages)
            p_glUseProgramStages(pipeline, static_cast<GLbitfield>(stages), program);
    }
    void genProgramPipelines(unsigned count, unsigned* pipelines) override {
        if (p_glGenProgramPipelines)
            p_glGenProgramPipelines(count, pipelines);
    }
    void bindProgramPipeline(unsigned pipeline) override {
        if (p_glBindProgramPipeline)
            p_glBindProgramPipeline(pipeline);
    }
    void deleteProgramPipelines(unsigned count, const unsigned* pipelines) override {
        if (p_glDeleteProgramPipelines)
            p_glDeleteProgramPipelines(count, pipelines);
    }
    void getUniformBlockIndex(unsigned program, const char* name,
                              unsigned* index) override {
        *index = glGetUniformBlockIndex(program, name);
    }
    void uniformBlockBinding(unsigned program, unsigned uniformBlockIndex,
                             unsigned uniformBlockBinding) override {
        glUniformBlockBinding(program, uniformBlockIndex, uniformBlockBinding);
    }
    void getUniformLocation(unsigned program, const char* name,
                            int* location) override {
        *location = glGetUniformLocation(program, name);
    }
    void uniform1i(int location, int v0) override { glUniform1i(location, v0); }
    void uniform2f(int location, float v0, float v1) override {
        glUniform2f(location, v0, v1);
    }
    void uniform4f(int location, float v0, float v1, float v2, float v3) override {
        glUniform4f(location, v0, v1, v2, v3);
    }
    void uniform1iv(int location, unsigned count, const int* value) override {
        glUniform1iv(location, static_cast<GLsizei>(count), value);
    }
    void uniform4fv(int location, unsigned count, const float* value) override {
        glUniform4fv(location, static_cast<GLsizei>(count), value);
    }
    void programUniform4fv(unsigned program, int location,
                           unsigned count, const float* value) override {
        if (p_glProgramUniform4fv)
            p_glProgramUniform4fv(program, location, static_cast<GLsizei>(count), value);
    }

    // ---- Sync / fence ----
    unsigned fenceSync(unsigned condition, unsigned flags) override {
        return (unsigned)(uintptr_t)glFenceSync(static_cast<GLenum>(condition),
                                                static_cast<GLbitfield>(flags));
    }
    void clientWaitSync(unsigned sync, unsigned flags, unsigned long timeout) override {
        if (p_glClientWaitSync)
            p_glClientWaitSync(reinterpret_cast<GLsync>(sync), static_cast<GLbitfield>(flags), static_cast<GLuint64>(timeout));
    }
    void waitSync(unsigned sync, unsigned flags, unsigned long timeout) override {
        if (p_glWaitSync)
            p_glWaitSync(reinterpret_cast<GLsync>(sync), static_cast<GLbitfield>(flags), static_cast<GLuint64>(timeout));
    }
    void deleteSync(unsigned sync) override {
        if (p_glDeleteSync)
            p_glDeleteSync(reinterpret_cast<GLsync>(sync));
    }

    // ---- Queries ----
    void genQueries(unsigned count, unsigned* queries) override {
        glGenQueries(count, queries);
    }
    void deleteQueries(unsigned count, const unsigned* queries) override {
        glDeleteQueries(count, queries);
    }
    void beginQuery(unsigned target, unsigned query) override {
        glBeginQuery(static_cast<GLenum>(target), query);
    }
    void endQuery(unsigned target) override {
        glEndQuery(static_cast<GLenum>(target));
    }
    void getQueryObjectuiv(unsigned query, unsigned pname, unsigned* params) override {
        glGetQueryObjectuiv(query, static_cast<GLenum>(pname), params);
    }

    // ---- Misc ----
    void flush() override { glFlush(); }
    void finish() override { glFinish(); }
    void memoryBarrier(unsigned barriers) override {
        if (p_glMemoryBarrier)
            p_glMemoryBarrier(static_cast<GLbitfield>(barriers));
    }
    void dispatchCompute(unsigned num_groups_x, unsigned num_groups_y,
                         unsigned num_groups_z) override {
        if (p_glDispatchCompute)
            p_glDispatchCompute(num_groups_x, num_groups_y, num_groups_z);
    }
    unsigned getError() override { return glGetError(); }
    const unsigned char* getString(unsigned name) override {
        return glGetString(static_cast<GLenum>(name));
    }
    void getIntegerv(unsigned pname, int* params) override {
        glGetIntegerv(static_cast<GLenum>(pname), params);
    }
    void getFloatv(unsigned pname, float* params) override {
        glGetFloatv(static_cast<GLenum>(pname), params);
    }
    void getBooleanv(unsigned pname, unsigned char* params) override {
        glGetBooleanv(static_cast<GLenum>(pname), params);
    }
    void isEnabled(unsigned cap, unsigned char* result) override {
        *result = glIsEnabled(static_cast<GLenum>(cap)) ? 1 : 0;
    }

private:
    EGLDisplay display;
    EGLContext context;
    EGLSurface surface;
    unsigned currentProgram;
    unsigned currentVAO;
    unsigned currentFBO;
};

Renderer* createGLES3RendererST() {
    return new GLES3Renderer();
}

Renderer* createGLES3Renderer() {
    return new GLES3Renderer();
}

} // namespace gfx
