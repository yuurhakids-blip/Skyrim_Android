#pragma once

#include <cstdint>
#include <cstddef>

namespace gfx {

struct Box {
    uint32_t left, top, right, bottom;
    uint32_t front, back;
};

struct AttribBinding {
    uint32_t location;
    uint32_t format;
    uint32_t offset;
    uint32_t stride;
};

struct TexDesc {
    uint32_t width;
    uint32_t height;
    uint32_t depth;
    uint32_t arrayLayers;
    uint32_t mipLevels;
    uint32_t format;
    uint32_t usage;
    uint32_t sampleCount;
};

struct UploadJob {
    uint32_t texture;
    uint32_t level;
    uint32_t layer;
    Box box;
    const void* data;
    uint32_t rowPitch;
    uint32_t slicePitch;
};

struct PipelineState {
    // Pipeline state bitmask and fields (reverse-engineered from libmain.so)
    uint32_t blendEnable;
    uint32_t blendSrc, blendDst;
    uint32_t blendSrcAlpha, blendDstAlpha;
    uint32_t blendEquation, blendEquationAlpha;
    uint32_t colorWriteMask;
    uint32_t depthEnable, depthWrite, depthFunc;
    uint32_t stencilEnable;
    uint32_t stencilFunc[2]; // front, back
    uint32_t stencilRef[2];
    uint32_t stencilMask[2];
    uint32_t stencilOpSFail[2], stencilOpDPFail[2], stencilOpDPPass[2];
    uint32_t cullFace;
    uint32_t frontFace;
    uint32_t polygonOffset;
    float polygonOffsetFactor, polygonOffsetUnits;
    uint32_t scissor;
    uint32_t viewportCount;
    float viewport[16]; // 4 viewports x 4 floats
    float scissorBox[16];
    uint32_t sampleMask;
    uint32_t primitiveRestart;
    uint32_t rasterizerDiscard;
};

class Renderer {
public:
    virtual ~Renderer();

    // Context management
    virtual void clearSlots(unsigned count, const float* values, unsigned slotMask) {};
    virtual void prePresent() {};

    // Texture/upload
    virtual void beginUpload(unsigned width, unsigned height, unsigned depth,
                             const Box* box, const void* data,
                             unsigned rowPitch, unsigned slicePitch) {};
    virtual void bindContext(void* context) {};
    virtual void occlusionOp(unsigned query, int op) {};
    virtual void adoptTexture(const TexDesc& desc, unsigned handle) {};
    virtual void finishUpload(UploadJob* job) {};
    virtual void forgetContext(void* context) {};

    // Occlusion queries
    virtual unsigned occlusionLast(unsigned query) { return 0; };
    virtual bool occlusionPoll(void (*callback)(void*, unsigned, int), void* data, unsigned query) { return false; };
    virtual void beginOcclusionQuery(unsigned query) {};
    virtual void endOcclusionQuery(unsigned query) {};
    virtual unsigned occlusionResult(unsigned query) { return 0; };

    // Clip planes / scissor
    virtual void setClipPlanes(unsigned count, const float (*planes)[4]) {};
    virtual unsigned setNextHandle(unsigned handle) { return 0; };

    // Context state
    virtual void contextChanged() {};
    virtual void uploadOnCaller(UploadJob* job, unsigned flags) {};
    virtual void useChosenHandles() {};
    virtual void endPass(unsigned subpass) {};

    // Shader / program
    virtual void linkShaderObjects(unsigned vs, unsigned fs,
                                   const AttribBinding* bindings, int count) {};
    virtual unsigned programFromBinary(unsigned format, const void* binary,
                                       unsigned size, const AttribBinding* bindings, int count) { return 0; };

    // Texture objects
    virtual unsigned createTextureObject(const TexDesc& desc) { return 0; };
    virtual unsigned createOcclusionQuery() { return 0; };
    virtual void destroyOcclusionQuery(unsigned query) {};
    virtual bool textureWrittenElsewhere(unsigned texture) { return false; };
    virtual unsigned beginUploadDesc(unsigned width, unsigned height, const TexDesc& desc,
                                     unsigned level, unsigned layer,
                                     const Box* box, const void* data,
                                     unsigned rowPitch, unsigned slicePitch) { return 0; };

    /* Additional virtual methods beyond the 27 named ones (vtable entries 27-59).
     * These handle draw calls, state changes, buffer ops, etc. */
    virtual void drawArrays(unsigned mode, unsigned first, unsigned count) {};
    virtual void drawElements(unsigned mode, unsigned count, unsigned type, const void* indices) {};
    virtual void drawElementsInstanced(unsigned mode, unsigned count, unsigned type,
                                       const void* indices, unsigned instanceCount) {};
    virtual void drawRangeElements(unsigned mode, unsigned start, unsigned end,
                                   unsigned count, unsigned type, const void* indices) {};
    virtual void viewport(unsigned x, unsigned y, unsigned w, unsigned h) {};
    virtual void scissor(unsigned x, unsigned y, unsigned w, unsigned h) {};
    virtual void clearColor(float r, float g, float b, float a) {};
    virtual void clearDepthf(float d) {};
    virtual void clearStencil(int s) {};
    virtual void clear(unsigned mask) {};
    virtual void enable(unsigned cap) {};
    virtual void disable(unsigned cap) {};
    virtual void blendFunc(unsigned sfactor, unsigned dfactor) {};
    virtual void blendFuncSeparate(unsigned srcRGB, unsigned dstRGB,
                                   unsigned srcAlpha, unsigned dstAlpha) {};
    virtual void blendEquationSeparate(unsigned modeRGB, unsigned modeAlpha) {};
    virtual void blendColor(float r, float g, float b, float a) {};
    virtual void colorMask(unsigned r, unsigned g, unsigned b, unsigned a) {};
    virtual void depthFunc(unsigned func) {};
    virtual void depthMask(unsigned flag) {};
    virtual void depthRangef(float n, float f) {};
    virtual void stencilFunc(unsigned func, unsigned ref, unsigned mask) {};
    virtual void stencilFuncSeparate(unsigned face, unsigned func,
                                     unsigned ref, unsigned mask) {};
    virtual void stencilMask(unsigned mask) {};
    virtual void stencilOp(unsigned sfail, unsigned dpfail, unsigned dppass) {};
    virtual void stencilOpSeparate(unsigned face, unsigned sfail,
                                   unsigned dpfail, unsigned dppass) {};
    virtual void cullFace(unsigned mode) {};
    virtual void frontFace(unsigned mode) {};
    virtual void polygonOffset(float factor, float units) {};
    virtual void sampleCoverage(float value, bool invert) {};
    virtual void activeTexture(unsigned texture) {};
    virtual void bindTexture(unsigned target, unsigned texture) {};
    virtual void deleteTextures(unsigned count, const unsigned* textures) {};
    virtual void genTextures(unsigned count, unsigned* textures) {};
    virtual void texParameteri(unsigned target, unsigned pname, int param) {};
    virtual void texStorage2D(unsigned target, unsigned levels,
                              unsigned internalformat, unsigned w, unsigned h) {};
    virtual void texStorage3D(unsigned target, unsigned levels,
                              unsigned internalformat, unsigned w, unsigned h, unsigned d) {};
    virtual void texImage2D(unsigned target, unsigned level,
                            unsigned internalformat, unsigned w, unsigned h,
                            unsigned border, unsigned format, unsigned type,
                            const void* pixels) {};
    virtual void texSubImage2D(unsigned target, unsigned level,
                               unsigned xoffset, unsigned yoffset,
                               unsigned w, unsigned h,
                               unsigned format, unsigned type,
                               const void* pixels) {};
    virtual void compressedTexSubImage2D(unsigned target, unsigned level,
                                         unsigned xoffset, unsigned yoffset,
                                         unsigned w, unsigned h,
                                         unsigned format, unsigned size,
                                         const void* data) {};
    virtual void generateMipmap(unsigned target) {};
    virtual void bindSampler(unsigned unit, unsigned sampler) {};
    virtual void samplerParameteri(unsigned sampler, unsigned pname, int param) {};
    virtual void samplerParameterf(unsigned sampler, unsigned pname, float param) {};
    virtual void genSamplers(unsigned count, unsigned* samplers) {};
    virtual void deleteSamplers(unsigned count, const unsigned* samplers) {};
    virtual void genBuffers(unsigned count, unsigned* buffers) {};
    virtual void bindBuffer(unsigned target, unsigned buffer) {};
    virtual void bufferData(unsigned target, unsigned size, const void* data, unsigned usage) {};
    virtual void bufferSubData(unsigned target, unsigned offset, unsigned size,
                               const void* data) {};
    virtual void deleteBuffers(unsigned count, const unsigned* buffers) {};
    virtual void genVertexArrays(unsigned count, unsigned* arrays) {};
    virtual void bindVertexArray(unsigned array) {};
    virtual void deleteVertexArrays(unsigned count, const unsigned* arrays) {};
    virtual void enableVertexAttribArray(unsigned index) {};
    virtual void disableVertexAttribArray(unsigned index) {};
    virtual void vertexAttribPointer(unsigned index, unsigned size, unsigned type,
                                     unsigned normalized, unsigned stride,
                                     const void* pointer) {};
    virtual void vertexAttribFormat(unsigned attribindex, unsigned size,
                                    unsigned type, unsigned normalized,
                                    unsigned relativeoffset) {};
    virtual void vertexAttribBinding(unsigned attribindex, unsigned bindingindex) {};
    virtual void bindVertexBuffer(unsigned bindingindex, unsigned buffer,
                                  unsigned offset, unsigned stride) {};
    virtual void vertexBindingDivisor(unsigned bindingindex, unsigned divisor) {};
    virtual void vertexAttribDivisor(unsigned index, unsigned divisor) {};
    virtual void vertexAttrib4f(unsigned index, float x, float y, float z, float w) {};
    virtual void genFramebuffers(unsigned count, unsigned* framebuffers) {};
    virtual void bindFramebuffer(unsigned target, unsigned framebuffer) {};
    virtual void deleteFramebuffers(unsigned count, const unsigned* framebuffers) {};
    virtual void framebufferTexture2D(unsigned target, unsigned attachment,
                                      unsigned textarget, unsigned texture, unsigned level) {};
    virtual void framebufferRenderbuffer(unsigned target, unsigned attachment,
                                         unsigned renderbuffertarget,
                                         unsigned renderbuffer) {};
    virtual void renderbufferStorage(unsigned target, unsigned internalformat,
                                     unsigned w, unsigned h) {};
    virtual void bindRenderbuffer(unsigned target, unsigned renderbuffer) {};
    virtual void deleteRenderbuffers(unsigned count, const unsigned* renderbuffers) {};
    virtual void genRenderbuffers(unsigned count, unsigned* renderbuffers) {};
    virtual unsigned checkFramebufferStatus(unsigned target) { return 0; };
    virtual void invalidateFramebuffer(unsigned target,
                                        unsigned count, const unsigned* attachments) {};
    virtual void readBuffer(unsigned mode) {};
    virtual void readPixels(unsigned x, unsigned y, unsigned w, unsigned h,
                            unsigned format, unsigned type, void* pixels) {};

    // Shaders
    virtual void createShader(unsigned type, unsigned* shader) {};
    virtual void shaderSource(unsigned shader, unsigned count,
                              const char* const* string, const int* length) {};
    virtual void compileShader(unsigned shader) {};
    virtual void getShaderiv(unsigned shader, unsigned pname, int* params) {};
    virtual void getShaderInfoLog(unsigned shader, unsigned maxLength,
                                  unsigned* length, char* infoLog) {};
    virtual void deleteShader(unsigned shader) {};
    virtual void createProgram(unsigned* program) {};
    virtual void attachShader(unsigned program, unsigned shader) {};
    virtual void detachShader(unsigned program, unsigned shader) {};
    virtual void deleteProgram(unsigned program) {};
    virtual void linkProgram(unsigned program) {};
    virtual void getProgramiv(unsigned program, unsigned pname, int* params) {};
    virtual void getProgramInfoLog(unsigned program, unsigned maxLength,
                                   unsigned* length, char* infoLog) {};
    virtual void getProgramBinary(unsigned program, unsigned bufSize,
                                  unsigned* length, unsigned* binaryFormat,
                                  void* binary) {};
    virtual void programBinary(unsigned program, unsigned binaryFormat,
                               const void* binary, unsigned length) {};
    virtual void programParameteri(unsigned program, unsigned pname, int value) {};
    virtual void useProgram(unsigned program) {};
    virtual void useProgramStages(unsigned pipeline, unsigned stages,
                                  unsigned program) {};
    virtual void genProgramPipelines(unsigned count, unsigned* pipelines) {};
    virtual void bindProgramPipeline(unsigned pipeline) {};
    virtual void deleteProgramPipelines(unsigned count, const unsigned* pipelines) {};
    virtual void getUniformBlockIndex(unsigned program, const char* name,
                                      unsigned* index) {};
    virtual void uniformBlockBinding(unsigned program, unsigned uniformBlockIndex,
                                     unsigned uniformBlockBinding) {};
    virtual void getUniformLocation(unsigned program, const char* name,
                                    int* location) {};
    virtual void uniform1i(int location, int v0) {};
    virtual void uniform2f(int location, float v0, float v1) {};
    virtual void uniform4f(int location, float v0, float v1, float v2, float v3) {};
    virtual void uniform1iv(int location, unsigned count, const int* value) {};
    virtual void uniform4fv(int location, unsigned count, const float* value) {};
    virtual void programUniform4fv(unsigned program, int location,
                                   unsigned count, const float* value) {};

    // Sync / fence
    virtual unsigned fenceSync(unsigned condition, unsigned flags) { return 0; };
    virtual void clientWaitSync(unsigned sync, unsigned flags, unsigned long timeout) {};
    virtual void waitSync(unsigned sync, unsigned flags, unsigned long timeout) {};
    virtual void deleteSync(unsigned sync) {};

    // Queries
    virtual void genQueries(unsigned count, unsigned* queries) {};
    virtual void deleteQueries(unsigned count, const unsigned* queries) {};
    virtual void beginQuery(unsigned target, unsigned query) {};
    virtual void endQuery(unsigned target) {};
    virtual void getQueryObjectuiv(unsigned query, unsigned pname, unsigned* params) {};

    // Misc
    virtual void flush() {};
    virtual void finish() {};
    virtual void memoryBarrier(unsigned barriers) {};
    virtual void dispatchCompute(unsigned num_groups_x, unsigned num_groups_y,
                                 unsigned num_groups_z) {};
    virtual unsigned getError() { return 0; };
    virtual const unsigned char* getString(unsigned name) { return 0; };
    virtual void getIntegerv(unsigned pname, int* params) {};
    virtual void getFloatv(unsigned pname, float* params) {};
    virtual void getBooleanv(unsigned pname, unsigned char* params) {};
    virtual void isEnabled(unsigned cap, unsigned char* result) {};
};

/* Create GLES 3.0 renderer. Matches reference APK allocation sizes:
 *   createGLES3RendererST(): 0x4728 = 18216 bytes
 *   createGLES3Renderer():   0x6a0  = 1696 bytes
 */
Renderer* createGLES3RendererST();
Renderer* createGLES3Renderer();

} // namespace gfx
