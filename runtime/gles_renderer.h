#pragma once

#include <cstdint>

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

class Renderer {
public:
    virtual ~Renderer();

    virtual void clearSlots(unsigned count, const float* values, unsigned slotMask);
    virtual void prePresent();
    virtual void beginUpload(unsigned width, unsigned height, unsigned depth,
                             const Box* box, const void* data,
                             unsigned rowPitch, unsigned slicePitch);
    virtual void bindContext(void* context);
    virtual void occlusionOp(unsigned query, int op);
    virtual void adoptTexture(const TexDesc& desc, unsigned handle);
    virtual void finishUpload(UploadJob* job);
    virtual void forgetContext(void* context);
    virtual unsigned occlusionLast(unsigned query);
    virtual bool occlusionPoll(void (*callback)(void*, unsigned, int), void* data, unsigned query);
    virtual void setClipPlanes(unsigned count, const float (*planes)[4]);
    virtual unsigned setNextHandle(unsigned handle);
    virtual void contextChanged();
    virtual void uploadOnCaller(UploadJob* job, unsigned flags);
    virtual unsigned occlusionResult(unsigned query);
    virtual void useChosenHandles();
    virtual void endOcclusionQuery(unsigned query);
    virtual void linkShaderObjects(unsigned vs, unsigned fs,
                                   const AttribBinding* bindings, int count);
    virtual unsigned programFromBinary(unsigned format, const void* binary,
                                       unsigned size, const AttribBinding* bindings, int count);
    virtual void beginOcclusionQuery(unsigned query);
    virtual unsigned createTextureObject(const TexDesc& desc);
    virtual unsigned createOcclusionQuery();
    virtual void destroyOcclusionQuery(unsigned query);
    virtual bool textureWrittenElsewhere(unsigned texture);
    virtual void endPass(unsigned subpass);
    virtual unsigned beginUploadDesc(unsigned width, unsigned height, const TexDesc& desc,
                                     unsigned level, unsigned layer,
                                     const Box* box, const void* data,
                                     unsigned rowPitch, unsigned slicePitch);
};

/* Create a GLES 3.0 renderer. The ST variant is the single-threaded path
 * used by the port. Returns a heap-allocated Renderer (caller owns it). */
Renderer* createGLES3RendererST();
Renderer* createGLES3Renderer();

} // namespace gfx
