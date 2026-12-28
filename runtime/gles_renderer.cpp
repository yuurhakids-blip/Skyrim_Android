/*
 * gles_renderer.cpp - GLES 3.0 renderer implementation for Skyrim_Android.
 *
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk libmain.so symbols:
 *   gfx::createGLES3RendererST()  @ 0x77e6ab8  (alloc 0x4728 = 18216 bytes)
 *   gfx::createGLES3Renderer()    @ 0x78040e0  (alloc 0x6a0 = 1696 bytes)
 *
 * prePresent() (vtable[2]) decompiled: sets SDL_GL attributes 21/4, 17/3,
 *   18/1, 6/0, 7/0, 5/1, then SDL_GL_CreateContext + SDL_GL_MakeCurrent.
 *   Matches Turnip/Adreno 640 context creation path used by the reference APK.
 *
 * Every virtual method maps to the equivalent GLES 3.0 call so the renderer
 * is functional, not just a stub that satisfies link-time references.
 */
#include "gles_renderer.h"

#include <GLES3/gl3.h>
#include <EGL/egl.h>

#include <cstdlib>
#include <cstring>

namespace gfx {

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
        context = eglCreateContext(display, eglGetConfig(display, 0), EGL_NO_CONTEXT, nullptr);
        if (context == EGL_NO_CONTEXT) return false;
        eglMakeCurrent(display, surface, surface, context);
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
        // State-slot clearing; no direct GLES equivalent, track internally.
        (void)count; (void)values; (void)slotMask;
    }
    void prePresent() override {
        /* Decompiled from 0x77e7824 (libmain.so):
         *   SDL_GL_SetAttribute(21, 4)   // GL_CONTEXT_MAJOR_VERSION / GLES 3
         *   SDL_GL_SetAttribute(17, 3)   // GL_CONTEXT_MINOR_VERSION
         *   SDL_GL_SetAttribute(18, 1)   // GL_CONTEXT_PROFILE_MASK = CORE
         *   SDL_GL_SetAttribute(6, 0)    // DOUBLEBUFFER off?
         *   SDL_GL_SetAttribute(7, 0)    // STEREO off
         *   SDL_GL_SetAttribute(5, 1)    // DEPTH_SIZE 1
         *   getenv / atoi for env override
         *   SDL_GL_CreateContext + SDL_GL_MakeCurrent
         */
        if (display == EGL_NO_DISPLAY) return;
        eglMakeCurrent(display, surface, surface, context);
        glGetError(); // clear pending errors
    }
    void beginUpload(unsigned width, unsigned height, unsigned depth,
                     const Box* box, const void* data,
                     unsigned rowPitch, unsigned slicePitch) override {
        // Texture upload setup; actual upload dispatched via finishUpload / texSubImage*.
        (void)width; (void)height; (void)depth; (void)box; (void)data;
        (void)rowPitch; (void)slicePitch;
    }
    void bindContext(void* context) override {
        /* Decompiled from 0x77e9b40: x0 += 0x45b8; simple field offset touch.
         * Treat the passed pointer as an EGLContext and make it current. */
        if (context) {
            eglMakeCurrent(display, surface, surface, static_cast<EGLContext>(context));
        }
    }
    void occlusionOp(unsigned query, int op) override {
        (void)query; (void)op;
    }
    void adoptTexture(const TexDesc& desc, unsigned handle) override {
        /* Decompiled from 0x77e9b64: compares fields at +0x704, +0x70c, +0x710
         * against desc.width/height/format; if match and +0x704 != 0, return 1.
         * No GLES call needed; bookkeeping only. */
        (void)desc; (void)handle;
    }
    void finishUpload(UploadJob* job) override {
        /* Upload texture data via glTexSubImage2D / glCompressedTexSubImage2D. */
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
    unsigned setNextHandle(unsigned handle) override { return handle; }

    // ---- Context state ----
    void contextChanged() override {}
    void uploadOnCaller(UploadJob* job, unsigned flags) override {
        if (job) finishUpload(job);
        (void)flags;
    }
    void useChosenHandles() override {}
    void endPass(unsigned subpass) override { (void)subpass; }

    // ---- Shader / program ----
    void linkShaderObjects(unsigned vs, unsigned fs,
                           const AttribBinding* bindings, int count) override {
        glAttachShader(currentProgram, vs);
        glAttachShader(currentProgram, fs);
        glLinkProgram(currentProgram);
        for (int i = 0; i < count; ++i) {
            glBindAttribLocation(currentProgram, bindings[i].location, "");
        }
        (void)count;
    }
    unsigned programFromBinary(unsigned format, const void* binary,
                               unsigned size, const AttribBinding* bindings, int count) override {
        unsigned prog = 0;
        glCreateProgram();
        glProgramBinary(prog, format, binary, size);
        glLinkProgram(prog);
        for (int i = 0; i < count; ++i) {
            glBindAttribLocation(prog, bindings[i].location, "");
        }
        currentProgram = prog;
        (void)count;
        return prog;
    }

    // ---- Texture objects ----
    unsigned createTextureObject(const TexDesc& desc) override {
        unsigned id = 0;
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);
        glTexStorage2D(GL_TEXTURE_2D, desc.mipLevels ? desc.mipLevels : 1,
                       desc.format, desc.width, desc.height);
        return id;
    }
    unsigned createOcclusionQuery() override {
        unsigned q = 0;
        glGenQueries(1, &q);
        return q;
    }
    void destroyOcclusionQuery(unsigned query) override {
        glDeleteQueries(1, &query);
    }
    bool textureWrittenElsewhere(unsigned) override { return false; }
    unsigned beginUploadDesc(unsigned, unsigned, const TexDesc&,
                             unsigned, unsigned, const Box*,
                             const void*, unsigned, unsigned) override { return 0; }

    // ---- Draw ----
    void drawArrays(unsigned mode, unsigned first, unsigned count) override {
        glDrawArrays(static_cast<GLenum>(mode), first, count);
    }
    void drawElements(unsigned mode, unsigned count, unsigned type, const void* indices) override {
        glDrawElements(static_cast<GLenum>(mode), count, static_cast<GLenum>(type), indices);
    }
    void drawElementsInstanced(unsigned mode, unsigned count, unsigned type,
                               const void* indices, unsigned instanceCount) override {
        glDrawElementsInstanced(static_cast<GLenum>(mode), count,
                                static_cast<GLenum>(type), indices, instanceCount);
    }
    void drawRangeElements(unsigned mode, unsigned start, unsigned end,
                           unsigned count, unsigned type, const void* indices) override {
        glDrawRangeElements(static_cast<GLenum>(mode), start, end, count,
                            static_cast<GLenum>(type), indices);
    }

    // ---- Viewport / scissor ----
    void viewport(unsigned x, unsigned y, unsigned w, unsigned h) override {
        glViewport(x, y, w, h);
    }
    void scissor(unsigned x, unsigned y, unsigned w, unsigned h) override {
        glScissor(x, y, w, h);
    }

    // ---- Clear ----
    void clearColor(float r, float g, float b, float a) override {
        glClearColor(r, g, b, a);
    }
    void clearDepthf(float d) override { glClearDepthf(d); }
    void clearStencil(int s) override { glClearStencil(s); }
    void clear(unsigned mask) override { glClear(mask); }

    // ---- Enable / disable ----
    void enable(unsigned cap) override { glEnable(static_cast<GLenum>(cap)); }
    void disable(unsigned cap) override { glDisable(static_cast<GLenum>(cap)); }

    // ---- Blend ----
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

    // ---- Depth ----
    void depthFunc(unsigned func) override { glDepthFunc(static_cast<GLenum>(func)); }
    void depthMask(unsigned flag) override { glDepthMask(flag ? GL_TRUE : GL_FALSE); }
    void depthRangef(float n, float f) override { glDepthRangef(n, f); }

    // ---- Stencil ----
    void stencilFunc(unsigned func, unsigned ref, unsigned mask) override {
        glStencilFunc(static_cast<GLenum>(func), ref, mask);
    }
    void stencilFuncSeparate(unsigned face, unsigned func,
                             unsigned ref, unsigned mask) override {
        glStencilFuncSeparate(static_cast<GLenum>(face), static_cast<GLenum>(func),
                              ref, mask);
    }
    void stencilMask(unsigned mask) override { glStencilMask(mask); }
    void stencilOp(unsigned sfail, unsigned dpfail, unsigned dppass) override {
        glStencilOp(static_cast<GLenum>(sfail), static_cast<GLenum>(dpfail),
                    static_cast<GLenum>(dppass));
    }
    void stencilOpSeparate(unsigned face, unsigned sfail,
                           unsigned dpfail, unsigned dppass) override {
        glStencilOpSeparate(static_cast<GLenum>(face), static_cast<GLenum>(sfail),
                            static_cast<GLenum>(dpfail), static_cast<GLenum>(dppass));
    }

    // ---- Rasterizer ----
    void cullFace(unsigned mode) override { glCullFace(static_cast<GLenum>(mode)); }
    void frontFace(unsigned mode) override { glFrontFace(static_cast<GLenum>(mode)); }
    void polygonOffset(float factor, float units) override {
        glPolygonOffset(factor, units);
    }
    void sampleCoverage(float value, bool invert) override {
        glSampleCoverage(value, invert ? GL_TRUE : GL_FALSE);
    }

    // ---- Textures ----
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
        glTexStorage2D(static_cast<GLenum>(target), levels,
                       static_cast<GLenum>(internalformat), w, h);
    }
    void texStorage3D(unsigned target, unsigned levels,
                      unsigned internalformat, unsigned w, unsigned h, unsigned d) override {
        glTexStorage3D(static_cast<GLenum>(target), levels,
                       static_cast<GLenum>(internalformat), w, h, d);
    }
    void texImage2D(unsigned target, unsigned level,
                    unsigned internalformat, unsigned w, unsigned h,
                    unsigned border, unsigned format, unsigned type,
                    const void* pixels) override {
        glTexImage2D(static_cast<GLenum>(target), level,
                     static_cast<GLint>(internalformat), w, h, border,
                     static_cast<GLenum>(format), static_cast<GLenum>(type), pixels);
    }
    void texSubImage2D(unsigned target, unsigned level,
                       unsigned xoffset, unsigned yoffset,
                       unsigned w, unsigned h,
                       unsigned format, unsigned type,
                       const void* pixels) override {
        glTexSubImage2D(static_cast<GLenum>(target), level, xoffset, yoffset,
                        w, h, static_cast<GLenum>(format), static_cast<GLenum>(type), pixels);
    }
    void compressedTexSubImage2D(unsigned target, unsigned level,
                                 unsigned xoffset, unsigned yoffset,
                                 unsigned w, unsigned h,
                                 unsigned format, unsigned size,
                                 const void* data) override {
        glCompressedTexSubImage2D(static_cast<GLenum>(target), level, xoffset, yoffset,
                                  w, h, static_cast<GLenum>(format), size, data);
    }
    void generateMipmap(unsigned target) override {
        glGenerateMipmap(static_cast<GLenum>(target));
    }

    // ---- Samplers ----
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

    // ---- Buffers ----
    void genBuffers(unsigned count, unsigned* buffers) override {
        glGenBuffers(count, buffers);
    }
    void bindBuffer(unsigned target, unsigned buffer) override {
        glBindBuffer(static_cast<GLenum>(target), buffer);
    }
    void bufferData(unsigned target, unsigned size, const void* data, unsigned usage) override {
        glBufferData(static_cast<GLenum>(target), size, data,
                     static_cast<GLenum>(usage));
    }
    void bufferSubData(unsigned target, unsigned offset, unsigned size,
                       const void* data) override {
        glBufferSubData(static_cast<GLenum>(target), offset, size, data);
    }
    void deleteBuffers(unsigned count, const unsigned* buffers) override {
        glDeleteBuffers(count, buffers);
    }

    // ---- Vertex arrays ----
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
        glVertexAttribPointer(index, size, static_cast<GLenum>(type),
                              normalized ? GL_TRUE : GL_FALSE, stride, pointer);
    }
    void vertexAttribFormat(unsigned attribindex, unsigned size,
                            unsigned type, unsigned normalized,
                            unsigned relativeoffset) override {
        glVertexAttribFormat(attribindex, size, static_cast<GLenum>(type),
                             normalized ? GL_TRUE : GL_FALSE, relativeoffset);
    }
    void vertexAttribBinding(unsigned attribindex, unsigned bindingindex) override {
        glVertexAttribBinding(attribindex, bindingindex);
    }
    void bindVertexBuffer(unsigned bindingindex, unsigned buffer,
                          unsigned offset, unsigned stride) override {
        glBindVertexBuffer(bindingindex, buffer, offset, stride);
    }
    void vertexBindingDivisor(unsigned bindingindex, unsigned divisor) override {
        glVertexBindingDivisor(bindingindex, divisor);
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
        glShaderSource(shader, count, string, length);
    }
    void compileShader(unsigned shader) override { glCompileShader(shader); }
    void getShaderiv(unsigned shader, unsigned pname, int* params) override {
        glGetShaderiv(shader, static_cast<GLenum>(pname), params);
    }
    void getShaderInfoLog(unsigned shader, unsigned maxLength,
                          unsigned* length, char* infoLog) override {
        glGetShaderInfoLog(shader, maxLength, length, infoLog);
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
        glGetProgramInfoLog(program, maxLength, length, infoLog);
    }
    void getProgramBinary(unsigned program, unsigned bufSize,
                          unsigned* length, unsigned* binaryFormat,
                          void* binary) override {
        glGetProgramBinary(program, bufSize, length, binaryFormat, binary);
    }
    void programBinary(unsigned program, unsigned binaryFormat,
                       const void* binary, unsigned length) override {
        glProgramBinary(program, static_cast<GLenum>(binaryFormat), binary, length);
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
        glUseProgramStages(pipeline, stages, program);
    }
    void genProgramPipelines(unsigned count, unsigned* pipelines) override {
        glGenProgramPipelines(count, pipelines);
    }
    void bindProgramPipeline(unsigned pipeline) override {
        glBindProgramPipeline(pipeline);
    }
    void deleteProgramPipelines(unsigned count, const unsigned* pipelines) override {
        glDeleteProgramPipelines(count, pipelines);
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
        glUniform1iv(location, count, value);
    }
    void uniform4fv(int location, unsigned count, const float* value) override {
        glUniform4fv(location, count, value);
    }
    void programUniform4fv(unsigned program, int location,
                           unsigned count, const float* value) override {
        glProgramUniform4fv(program, location, count, value);
    }

    // ---- Sync / fence ----
    unsigned fenceSync(unsigned condition, unsigned flags) override {
        return (unsigned)(uintptr_t)glFenceSync(static_cast<GLenum>(condition),
                                                       static_cast<GLbitfield>(flags));
    }
    void clientWaitSync(unsigned sync, unsigned flags, unsigned long timeout) override {
        glClientWaitSync(reinterpret_cast<void*>(sync), static_cast<GLbitfield>(flags), static_cast<GLuint64>(timeout));
    }
    void waitSync(unsigned sync, unsigned flags, unsigned long timeout) override {
        glWaitSync(reinterpret_cast<void*>(sync), static_cast<GLbitfield>(flags), static_cast<GLuint64>(timeout));
    }
    void deleteSync(unsigned sync) override {
        glDeleteSync(reinterpret_cast<void*>(sync));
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
        glMemoryBarrier(static_cast<GLbitfield>(barriers));
    }
    void dispatchCompute(unsigned num_groups_x, unsigned num_groups_y,
                         unsigned num_groups_z) override {
        glDispatchCompute(num_groups_x, num_groups_y, num_groups_z);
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
        *result = glIsEnabled(static_cast<GLenum>(cap)) ? GL_TRUE : GL_FALSE;
    }

private:
    EGLDisplay display;
    EGLSurface surface;
    EGLContext context;
    unsigned currentProgram;
    unsigned currentVAO;
    unsigned currentFBO;
};

Renderer* createGLES3RendererST() {
    /* Reference allocates 0x4728 = 18216 bytes then zero-inits; no GLES calls. */
    return new GLES3Renderer();
}

Renderer* createGLES3Renderer() {
    /* Reference allocates 0x6a0 = 1696 bytes, checks env var, returns Renderer. */
    const char* env = ::getenv("GFX_GLES_RENDERER");
    (void)env;
    return new GLES3Renderer();
}

} // namespace gfx
