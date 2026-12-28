/*
 * gles_renderer.cpp - GLES 3.0 renderer stub for Skyrim_Android.
 *
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk libmain.so symbols:
 *   gfx::createGLES3RendererST()  @ 0x77e6ab8  (alloc 0x4728 = 18216 bytes)
 *   gfx::createGLES3Renderer()    @ 0x78040e0  (alloc 0x6a0 = 1696 bytes)
 *
 * Both functions only allocate + zero-init a Renderer object; they do NOT
 * call any GLES/EGL functions. The actual GLES command dispatch lives in
 * virtual methods of gfx::Renderer, which are all stubbed here since the
 * port uses DXVK/Vulkan as its primary renderer. This file exists to
 * satisfy the symbol references so the link succeeds.
 */
#include "gles_renderer.h"

#include <GLES3/gl3.h>
#include <EGL/egl.h>

#include <cstdlib>
#include <cstring>

namespace gfx {

Renderer::~Renderer() {}

void Renderer::clearSlots(unsigned, const float*, unsigned) {}
void Renderer::prePresent() {}
void Renderer::beginUpload(unsigned, unsigned, unsigned,
                           const Box*, const void*, unsigned, unsigned) {}
void Renderer::bindContext(void*) {}
void Renderer::occlusionOp(unsigned, int) {}
void Renderer::adoptTexture(const TexDesc&, unsigned) {}
void Renderer::finishUpload(UploadJob*) {}
void Renderer::forgetContext(void*) {}
unsigned Renderer::occlusionLast(unsigned) { return 0; }
bool Renderer::occlusionPoll(void (*)(void*, unsigned, int), void*, unsigned) {
    return false;
}
void Renderer::setClipPlanes(unsigned, const float (*)[4]) {}
unsigned Renderer::setNextHandle(unsigned) { return 0; }
void Renderer::contextChanged() {}
void Renderer::uploadOnCaller(UploadJob*, unsigned) {}
unsigned Renderer::occlusionResult(unsigned) { return 0; }
void Renderer::useChosenHandles() {}
void Renderer::endOcclusionQuery(unsigned) {}
void Renderer::linkShaderObjects(unsigned, unsigned,
                                 const AttribBinding*, int) {}
unsigned Renderer::programFromBinary(unsigned, const void*, unsigned,
                                     const AttribBinding*, int) {
    return 0;
}
void Renderer::beginOcclusionQuery(unsigned) {}
unsigned Renderer::createTextureObject(const TexDesc&) { return 0; }
unsigned Renderer::createOcclusionQuery() { return 0; }
void Renderer::destroyOcclusionQuery(unsigned) {}
bool Renderer::textureWrittenElsewhere(unsigned) { return false; }
void Renderer::endPass(unsigned) {}
unsigned Renderer::beginUploadDesc(unsigned, unsigned, const TexDesc&,
                                   unsigned, unsigned, const Box*,
                                   const void*, unsigned, unsigned) {
    return 0;
}

Renderer* createGLES3RendererST() {
    /* 0x4728 = 18216 bytes allocation in the reference */
    return new GLES3Renderer();
}

Renderer* createGLES3Renderer() {
    /* 0x6a0 = 1696 bytes allocation in the reference;
     * checks an env var before deciding path, but both end up
     * returning a Renderer instance. */
    const char* env = ::getenv("GFX_GLES_RENDERER");
    (void)env;
    return new GLES3Renderer();
}

} // namespace gfx
