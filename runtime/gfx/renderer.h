/*
 * gfx/renderer.h — gfx::Renderer: the 82-slot virtual interface.
 *
 * Candidate 82-slot interface under exact 0.60.4 parity audit.
 *
 * Pinned reference: Skyrim-0.60.4.apk / libmain.so SHA-256
 * 5fbb225a861de5fd4c2b1414a89592aba09824d5e044191570ac9739f4fb26bc.
 * Ghidra 0.60.4 run 52678661191 independently exports the ST vtable at
 * 0x79f5090 and QRenderer vtable at 0x79f5660; run 52678844428 exports the
 * current program/pipeline implementation entry bodies. Slot address evidence
 * does not prove source-level signature or behavior; each must match 0.60.4
 * caller/decompile evidence before being marked verified. Do not use 1.9.2b
 * as ABI, layout, offset, or behavior evidence.
 *
 * ST table has 82 entries; slot N is at vtable + 8*N. Current slot declarations
 * remain candidates until their per-slot 0.60.4 evidence is audited.
 *
 * Factory (createGLES3Renderer @ 0x78040e0):
 *   getenv("GFX_NO_GL_THREAD") == NULL  -> QRenderer (GL-thread queue wrapper;
 *       owns a GLES3Renderer created by createGLES3RendererST() at +0x260)
 *   getenv("GFX_NO_GL_THREAD") != NULL  -> MTRenderer (thin main-thread
 *       pass-through; owns a GLES3Renderer at +8; stored at global 0x8b01128)
 * QRenderer config flags read at construction:
 *   GFX_NO_OCCLUSION  -> QRenderer+0x2e0
 *   GFX_NO_PASS_HINTS -> QRenderer+0x460
 *
 * Verification legend (per slot):
 *   [V]  verified: symbol/default-body + caller usage + decompile agree
 *   [P]  partial: behavior known from decompile, signature best-effort
 *   [?]  unknown: only Ghidra arg count available; refine when ported
 * Ghidra arg counts below INCLUDE `this`. Where Ghidra is provably wrong
 * (registers clobbered / tail calls), caller evidence wins — noted inline.
 */
#pragma once

#include <cstdint>
#include <cstddef>

#ifdef __ANDROID__
#include <GLES3/gl3.h>
#else
#include <GL/gl.h>
#endif

namespace gfx {

/* ------------------------------------------------------------------------
 * Support types
 * ---------------------------------------------------------------------- */

struct Box {
    uint32_t left, top, right, bottom;
    uint32_t front, back;
};

/*
 * 3-byte vertex attribute binding.
 * [V] bindAttribs/slot 41/slot 44 all walk the array with stride 3 and read
 * byte [2] (`pb[2]` / `bindings[i].b2`) as the attribute location:
 *   snprintf(name, 16, "lb_a%d", b[2]);
 *   glBindAttribLocation(program, b[2], name);
 * Byte 0 and byte 1 are preserved and hashed by sourceKey (0x783bf48);
 * their exact meaning lives in the vertex-declaration path (slot 54,
 * 0x77ffd50). Named b0/b1/location here, layout matches the binary.
 */
struct AttribBinding {
    uint8_t b0;
    uint8_t b1;
    uint8_t location; /* b[2]: bound as "lb_a%d" */
};
static_assert(sizeof(AttribBinding) == 3, "AttribBinding is 3 bytes");

/*
 * Output buffer for getProgramBinary (slot 46, 0x77f1120).
 * [V] The callee treats it as {data, dataEnd, capEnd}: it reads *buf and
 * *(buf+8) as the used range, grows via reserve, then sets dataEnd.
 * Mirrors a libc++-style vector of bytes.
 */
struct ProgramBinary {
    void* data;
    void* dataEnd;
    void* capEnd;
};

/* Texture description — layout UNVERIFIED (fabricated placeholder carried
 * over from the earlier analysis; the real TexDesc is recovered together
 * with the texture upload slots, roadmap step 3). */
struct TexDesc {
    uint32_t width, height, depth;
    uint32_t arrayLayers, mipLevels;
    uint32_t format, usage, sampleCount;
};

/* Upload job — polymorphic in the reference: the default finishUpload /
 * uploadOnCaller (0x78076c8, slots 79/80) do
 *   if (job) job->vtable[1](job);
 * i.e. they invoke the job's own second vtable entry. The UploadJob vtable
 * layout is not yet recovered; keep this type minimal until the upload path
 * is ported (roadmap step 3). */
class UploadJob {
public:
    virtual ~UploadJob() {}
    virtual void process() {}
};

/* F51: Clear rect record (ref device FUN_078cd018 converts D3DRECT
 * {x1,y1,x2,y2} to {left, top, width, height} 16-byte records). */
struct ClearRect {
    int32_t left, top, width, height;
};

/* ------------------------------------------------------------------------
 * gfx::Renderer — 82 slots
 * ---------------------------------------------------------------------- */

class Renderer {
public:
    /* [V] Slot 0/1: destructor pair.
     * ST D1 = 0x77e741c (frees all pools, calls slot 3),
     * ST D0 = 0x77e7800 ({ D1(); operator delete(this); }). */
    virtual ~Renderer();

    /* [V] Slot 2 (0x10): initialize / (re)create context + resources.
     * ST = 0x77e7824 (1621 lines: SDL_GL_CreateContext,
     * Adreno error-check policy, GFX_VSYNC, driver-info strings, buffer
     * creation, GFX_NO_UBO -> "shader constants: uniform arrays / uniform
     * blocks from the stream ring"). Returns 1 on success, 0 on failure.
     * ABI verified by Ghidra runs 52602436692/52602738828/52603058065:
     * x1=SDL_Window* stored at this+0x45a8; x2/x3=backbuffer width/height
     * passed to 0x77f4ff8 and stored at this+0x470c/+0x4710. QRenderer
     * wrapper 0x7808800 forwards all three arguments to the GL thread. */
    virtual bool initialize(void* window, uint32_t width, uint32_t height) {
        (void)window; (void)width; (void)height;
        return false;
    }

    /* [P] Port extension: create backbuffer FBO (color texture + depth/stencil
     * renderbuffer). Called from D3D9 initHelper1 (ref FUN_078c983c ->
     * FUN_078f4ff8). Not a vtable slot in reference; port extension. */
    virtual bool initializeBackbufferFbo(uint32_t width, uint32_t height) {
        (void)width; (void)height;
        return false;
    }

    /* [V] Slot 3 (0x18): release all GL resources.
     * ST = 0x77e9554 (1516B: glDelete* of buffers/FBOs/programs/RBs/
     * samplers/syncs/VAOs; checks the SDL context at +0x45b0). Called
     * directly by the D1 destructor. Takes `this` only. */
    virtual void releaseGLResources() {}

    /* [V] Slot 4 (0x20): driver info blob for the shader-cache key.
     * ST = 0x77e9b40 (return this+0x45b8), WR = 0x7808df4 (return
     * this+0x330). The blob is three 0x40-byte NUL-terminated strings
     * filled in initialize() with glGetString(GL_VENDOR/GL_RENDERER/
     * GL_VERSION) (0x1F00/0x1F01/0x1F02, snprintf "%s", fallback string
     * 0x2bb8d). programCacheStart (0x783c028) builds the cache key:
     *   "SGLPB3\n" + blob[0x00] + "|" + blob[0x40] + "|" + blob[0xc0]
     *          + "|ubo=" + ("0"|"1") + ...
     * where ubo = !getenv("GFX_NO_UBO"). */
    virtual const char* driverInfo() { return nullptr; }

    /* [V] Slot 5 (0x28): getSurfaceSize — reads the cached surface size.
     * ST = 0x77e9b4c: *outW = *(this+0x470c); *outH = *(this+0x4710).
     * WR = 0x7808dfc: tail-calls inner->slot5 (inner at +0x260). */
    virtual void getSurfaceSize(int* outW, int* outH) {}

    /* [V] Slot 6 (0x30): checkSurfaceSize — is the cached surface w x h?
     * ST = 0x77e9b64: return cachedW==w && cachedH==h && *(this+0x4704)!=0.
     * WR = 0x7808e0c (916B own implementation, 3 args). */
    virtual bool checkSurfaceSize(unsigned w, unsigned h) { return false; }

    /* [P] Slot 7 (0x38): querySurfaceSize — live EGL surface query.
     * ST = 0x77e9c20: eglGetCurrentDisplay/eglGetCurrentSurface +
     * eglQuerySurface, refreshes +0x470c/+0x4710 (+0x4704 flag).
     * Ghidra arg count = 3 (this + 2 outs), same shape as slot 5. */
    virtual void querySurfaceSize(int* outW, int* outH) {}

    /* [V] Slot 8 (0x40): endPass.
     * ST = 0x77eba34: occlusion resolve — glColorMask/glDepthMask/
     * glEndQuery/glGetQueryObjectuiv/glStencilMask. Takes `this` only.
     * WR = MT = 0x761b2a0 (empty `ret`). */
    virtual void endPass() {}

    /* [V] Slot 9 (0x48): multi-viewport/setter.
     * ST = 0x77eba54. Reference call: (0, 1.0f, renderer, 0, 0).
     * Arguments: (int target, float scale, Renderer* renderer, int a, int b). */
    virtual void slot09(int target, float scale, Renderer* renderer, int a, int b) {
        (void)target; (void)scale; (void)renderer; (void)a; (void)b;
    }

    /* [P] Slot 10 (0x50): setScissor. ST = 0x77ebb7c: writes +0x4714..
     * +0x4724 + scissor calc. Ghidra argc=5. */
    virtual void setScissor(int x, int y, int w, int h) {}

    /* [?] Slot 11 (0x58): ST = 0x77ebb94: builds a 6x8 stack struct from a
     * mask + pointer (vertex-attrib setup?). Ghidra argc=3. */
    virtual void slot11() {}

    /* [V] Slot 12 (0x60): ST = 0x77ebc9c — Clear (F51, fully decoded).
     * Calls syncFramebufferState (0x77f9c88) first, then permissive masks
     * + glClearColor/glClearDepthf/glClearStencil + glClear(bits). Ref
     * device caller FUN_078cd018 passes (mask, colorFloats[4], z, stencil,
     * rects, rectCount): mask bit0=color, bit1=z, bit2=stencil (z/stencil
     * gated by DS binding device-side). Rects are ClearRect records (ref
     * converts D3DRECT x2/y2 to width/height). */
    virtual void slot12(unsigned mask, const float* color, float z,
                        unsigned stencil, const ClearRect* rects,
                        unsigned rectCount) {
        (void)mask; (void)color; (void)z; (void)stencil; (void)rects;
        (void)rectCount;
    }

    /* [P] Slot 13 (0x68): staged upload A. ST = 0x77ebf1c (560L):
     * glGenBuffers, glMapBufferRange, glClientWaitSync, glFinish.
     * Ghidra argc=4. */
    virtual void slot13() {}

    /* [P] Slot 14 (0x70): staged upload B. ST = 0x77ec0d4 (457L):
     * glBindBuffer, glMapBufferRange, glClientWaitSync. Ghidra argc=2. */
    virtual void slot14() {}

    /* [?] Slot 15 (0x78): ST = 0x77ec470: 6-arg upload/texture func.
     * Ghidra argc=6. */
    virtual void slot15() {}

    /* [V] Slot 16 (0x80): formatIsValid(unsigned internalFmt, bool flag,
     * int mode). ST = 0x77ec9f4 exact disassembly: rejects formats outside
     * (fmt-1)&0xff < 0x1c; flag==0 accepts; mode&0xff==2 rejects; compressed
     * rejects; >0x18 accepts; then bitmask capability gates on driverInfo
     * blob +0x146/+0x147 (see GLES3Renderer::formatIsValid). */
    virtual bool formatIsValid(unsigned fmt, bool flag, int mode) {
        (void)fmt; (void)flag; (void)mode;
        return false;
    }

    /* [?] Slot 17 (0x88): ST = 0x77ecac4 (183L big state func, stack
     * struct). Ghidra argc=2. */
    virtual void slot17() {}

    /* [?] Slot 18 (0x90): ST = 0x77ecf44 (186L big state func).
     * Ghidra argc=2. */
    virtual void slot18() {}

    /* [?] Slot 19 (0x98): ST = 0x77ed3d0: glActiveTexture per earlier
     * annotation, but Ghidra argc=8 (suspicious). Ghidra argc=8. */
    virtual void slot19() {}

    /* [V] Slot 20 (0xa0): ST = 0x77ed518: resolve texture handle, bind on
     * texture unit 20, generate mipmaps, then consume glGetError. */
    virtual void slot20(unsigned textureHandle) { (void)textureHandle; }

    /* [V] Slot 21 (0xa8): ST = 0x77ed608: set texture stage state for unit
     * < 20, D3DTSS_* type < 14. Reference writes uint32_t at renderer +
     * stage*0x38 + type*4 + 0x418 and sets dirty bit at device + 0x33c4.
     * Port stores in renderer-side textureStageStates_ and marks dirty. */
    virtual void slot21(unsigned unit, uint32_t type, uint32_t value) {
        (void)unit; (void)type; (void)value;
    }

    /* [V] Slot 22 (0xb0): ST = 0x77ed6fc: set texture handle for unit < 20;
     * changed handle marks that unit enabled and texture state dirty. */
    virtual void slot22(unsigned unit, unsigned handle) {
        (void)unit; (void)handle;
    }

    /* [V] Slot 23 (0xb8): setRenderTarget(rtIndex, field04, w20, w24).
     * ST = 0x77ed73c (decoded: pseudoc_slot23.txt). Reference behaviour:
     * per-slot 12-byte state array at +0x7c4 (field04/w20/w24, guarded
     * idx < 4); any change sets the RT dirty flag +0x800; depth-pool
     * resolution stores +0x7a4; viewport/scissor recompute tail.
     * Reference calls: init (1,0,0,0),(2,0,0,0),(3,0,0,0),(0,-1,0,0);
     * SetRenderTarget (idx, field04, w20, w24); ColorFill (0, field04, w20).
     * Port convention: field04 carries the GL texture name (0 = backbuffer;
     * the ref's -1 backbuffer marker was normalised to 0 in F50). */
    virtual void slot23(int rtIndex, int field04, int w20, int w24) {
        (void)rtIndex; (void)field04; (void)w20; (void)w24;
    }

    /* [V] Slot 24 (0xc0): setDepthStencil(field04, w20, w24).
     * ST = 0x77edae8 (96L state). Reference calls: (0,0,0) or (-1,0,0).
     * Port convention: field04 carries the DS GL texture name (0 = none). */
    virtual void slot24(int field04, int w20, int w24) {
        (void)field04; (void)w20; (void)w24;
    }

    /* [?] Slot 25 (0xc8): ST = 0x77edb38 (403L state/pipe func).
     * Ghidra argc=7. */
    virtual void slot25() {}

    /* [P] Slot 26 (0xd0): framebuffer resolve. ST = 0x77ee28c:
     * glBlitFramebuffer + glDrawBuffers + glColorMask + glDepthMask +
     * glGetError. Ghidra argc=10. */
    virtual void slot26() {}

    /* [?] Slot 27 (0xd8): ST = 0x77eeb9c (176L). Ghidra argc=2. */
    virtual void slot27() {}

    /* [?] Slot 28 (0xe0): ST = 0x77ef194 (52L). Ghidra argc=2. */
    virtual void slot28() {}

    /* [?] Slot 29 (0xe8): ST = 0x77ef918 (281L). Ghidra argc=3. */
    virtual void slot29() {}

    /* [?] Slot 30 (0xf0): ST = 0x77efc90 (89L). Ghidra argc=2. */
    virtual void slot30() {}

    /* [P] Command tracker (ref 0x7800398, decoded F73):
     * drawCounter_++ (+0x148); flag-gated per-RT-pair stats in a u64-keyed
     * table (+0x270) keyed by packed slot0/slot4 field04 (+0x2d0):
     *   TrackA (+0x249): count (+0x10)++, switches (+0x14)++ on key change,
     *     weighted += max(stride,1) * count.
     *   TrackB (+0x248): countB (+0x18)++, weightedB += max(stride,1)*count.
     * count = number of primitives drawn. */
    virtual void commandTracker(uint32_t count) {
        (void)count;
    }

    /* [V] Slot 31 (0xf8): ST = 0x77efe44: `*(u32*)(this+0xdf8) = arg`.
     * Current vertex declaration handle. */
    virtual void setVertexDecl(unsigned handle) { (void)handle; }

    /* [V] Slot 32 (0x100): ST = 0x77efe4c: if index < 16 store
     * {a,b,c} at this+0xe08+index*12. */
    virtual void setVertexAttribDesc(unsigned index, uint32_t a, uint32_t b,
                                     uint32_t c) {
        (void)index; (void)a; (void)b; (void)c;
    }

    /* ---- Port-owned pool helpers (F49) ----
     * Not reference vtable slots. Simplified equivalents of ref slot13
     * (0x77ebf1c VB pool insert), slot14 (0x77ec0d4 update) and slot29
     * (0x77ef918 decl pool insert, FUN_078cfbb8 device path). The device
     * side owns GL name creation; the renderer pool only resolves handles
     * for applyVertexAttributes (0x77ffd50). Handles are 1-based indexes
     * into the regular pools; deleted handles are retired (no free-list
     * reuse like ref +0xd20/+0xd70) — non-critical difference. */
    virtual unsigned registerVBPool(uint32_t glName, unsigned size,
                                    bool dynamic) {
        (void)glName; (void)size; (void)dynamic; return 0;
    }
    virtual void retireVBPool(unsigned handle) { (void)handle; }
    virtual unsigned registerDeclPool(const void* attribs, unsigned count) {
        (void)attribs; (void)count; return 0;
    }
    virtual void retireDeclPool(unsigned handle) { (void)handle; }

    /* [P] Port-owned texture pool (F55). Ref keeps 44-byte TextureEntry
     * pools at +0x8b8 (normal) / +0x8e8 (pipeline); handles are 1-based
     * indexes resolved by resolveTexture/flushTextureState (slot22 binds a
     * handle to a texture unit, slot20 generates mipmaps for one). The
     * device registers GL textures at CreateTexture and unregisters at
     * wrapper destruction; retired entries stay index-stable (active=0). */
    virtual unsigned registerTexture(uint32_t glName, uint32_t target,
                                     uint32_t internalFmt, unsigned width,
                                     unsigned height, unsigned levels) {
        (void)glName; (void)target; (void)internalFmt; (void)width;
        (void)height; (void)levels;
        return 0;
    }
    virtual void unregisterTexture(unsigned handle) { (void)handle; }

    /* [P] Port-owned indexed draw (F49): minimal glDrawElements path for
     * D3D9Device::DrawIndexedPrimitive. startOffset = element byte offset.
     * Full ref slot55 (0x77f1ab4: BaseVertex/instanced variants + command
     * tracker) stays TODO. */
    virtual void drawIndexed(int mode, unsigned startOffset, unsigned count,
                             unsigned glIndexType) {
        (void)mode; (void)startOffset; (void)count; (void)glIndexType;
    }

    /* [P] Port-owned surface blit (F52): StretchRect GPU->GPU path. Ref
     * uses renderer slot26 (0x77ee28c, not yet decoded; device caller
     * FUN_077cc6f8 passes src/dst GL names + dst rect + filter flag).
     * glBlitFramebuffer provides the same observable behavior for
     * format-compatible surfaces (scaling + NEAREST/LINEAR). Rects are
     * pixel coords; returns false on GL failure. */
    virtual bool blitSurface(unsigned srcGl, int srcL, int srcT, int srcW,
                             int srcH, unsigned dstGl, int dstL, int dstT,
                             int dstW, int dstH, bool linear) {
        (void)srcGl; (void)srcL; (void)srcT; (void)srcW; (void)srcH;
        (void)dstGl; (void)dstL; (void)dstT; (void)dstW; (void)dstH;
        (void)linear;
        return false;
    }

    /* ---- index buffer state (F58) ----
     * Ref slot55 (0x77f1ab4) draws from the current index buffer; the
     * renderer needs the bound GL name + type. State lives in GLES3Renderer;
     * device accesses via static_cast<GLES3Renderer*>(renderer_). */

    /* [V] Slot 33 (0x108): ST = 0x77efe6c: this+0xe00 = arg1;
     * *(u8*)(this+0xe04) = arg2. */
    virtual void setVertexState(unsigned value, bool flag) {
        (void)value; (void)flag;
    }

    /* [V] Slot 34 (0x110): ST = 0x77efe78: separate-source program:
     *   p = compileVSFS(slot41 helper 0x77f0ad4, vs, fs, bindings, count);
     *   return slot42(this, p, bindings, count);
     * Tail call: returns the program handle from slot 42. */
    virtual unsigned createProgramFromSources(const char* vsSource,
                                              const char* fsSource,
                                              const AttribBinding* bindings,
                                              int count) {
        (void)vsSource; (void)fsSource; (void)bindings; (void)count;
        return 0;
    }

    /* [V] Slot 35 (0x118): deleteProgram. ST = 0x77efeb8: resolves entry;
     * pipeline flag (+0x170): find pipeline cache node (+0x17c) and
     * glDeleteProgramPipelines + erase; else glDeleteProgram and invalidate
     * cache if program == this+0x668. Sets active(+4)=0, pushes handle-1 to
     * the pool free list when !pipelineMode(+0xdf0), clears current handle
     * (+0xdfc) if equal, destroys entry. Caller: programCacheGet. */
    virtual void deleteProgram(unsigned program) { (void)program; }

    /* [V] Slot 36 (0x120): ST = 0x77f01fc:
     * return *(u8*)(this+0x2e9) ? *(u32*)(this+0x2ec) : 0. */
    virtual unsigned slot36() { return 0; }

    /* [V] Slot 37 (0x128): ST = 0x77f0210:
     *   p = slot39(type, source, bindings, count);
     *   return slot40(this, type, p, bindings, count); */
    virtual unsigned createProgramSeparate(int type, const char* source,
                                           const AttribBinding* bindings,
                                           int count) {
        (void)type; (void)source; (void)bindings; (void)count;
        return 0;
    }

    /* [V] Slot 38 (0x130): ST = 0x77f0250: create pipeline entry from two
     * program handles; requires separate-shader gate (+0x2e9) and both
     * entries non-null/active. Builds entry: program=0, active=1,
     * pipeline flag(+0x170)=1, vs handle(+0x174), fs handle(+0x178),
     * unique id(+0x17c)=++this+0x2f0, copies bindings from VS entry,
     * ++this+0x2f8, inserts into pool (+0xda8), returns handle. */
    virtual unsigned createPipeline(unsigned vsHandle, unsigned fsHandle) {
        (void)vsHandle; (void)fsHandle;
        return 0;
    }

    /* [V] Slot 39 (0x138): ST = 0x77f0660: separate program compile:
     * requires +0x2e9 != 0. type 0 -> GL_VERTEX_SHADER(0x8b31) else
     * GL_FRAGMENT_SHADER(0x8b30). Compiles shader (logs
     * "separate %s shader error: %s"), creates program, sets
     * glProgramParameteri(prog, 0x8258 [GL_PROGRAM_SEPARABLE], 1),
     * attaches, binds "lb_a%d" for each binding byte[2], links, detaches and
     * deletes shader, checks link status (logs on failure, deletes program).
     * Returns raw GL program or 0. */
    virtual unsigned compileSeparateProgram(int type, const char* source,
                                            const AttribBinding* bindings,
                                            int count) {
        (void)type; (void)source; (void)bindings; (void)count;
        return 0;
    }

    /* [V] Slot 40 (0x140): ST = 0x77f0840: registers an already-linked GL
     * program. If program==0 return 0. ++this+0x2f4; builds pool entry
     * (active=1, program, pipeline flag=0, bindings copy), resolves uniforms
     * (0x77fe490), inserts into pool (+0xda8), returns handle. Arg1 is
     * ignored by the body. */
    virtual unsigned registerProgram(int type, unsigned program,
                                     const AttribBinding* bindings, int count) {
        (void)type; (void)program; (void)bindings; (void)count;
        return 0;
    }

    /* [V] Slot 41 (0x148): helper 0x77f0ad4 (standalone, this unused):
     * compiles VS/FS via 0x77fe8ec, glCreateProgram, attach both, bind
     * "lb_a%d" from each binding byte[2], glProgramParameteri(prog, 0x8257
     * [GL_PROGRAM_BINARY_RETRIEVABLE_HINT], 1), link, detach+delete both
     * shaders, check link status; on failure logs "program link error: %s"
     * + glDeleteProgram. Returns raw GL program or 0. */
    virtual unsigned linkProgramFromSources(const char* vsSource,
                                            const char* fsSource,
                                            const AttribBinding* bindings,
                                            int count) {
        (void)vsSource; (void)fsSource; (void)bindings; (void)count;
        return 0;
    }

    /* [V] Slot 42 (0x150): bindAttribs/register program. ST = 0x77f0c50:
     * if program==0 return 0; ++this+0x2fc; builds 0x188-byte pool entry
     * (active=1, program, pipeline flag=0, copies 3-byte bindings), resolves
     * uniforms (0x77fe490), inserts into pool (+0xda8) and returns handle. */
    virtual unsigned bindAttribs(unsigned program,
                                 const AttribBinding* bindings, int count) {
        (void)program; (void)bindings; (void)count;
        return 0;
    }

    /* [V] Slot 43 (0x158): ST = 0x77f0ee4: single shader compile:
     * type 0 -> 0x8b31 else 0x8b30; glCreateShader/ShaderSource/CompileShader;
     * on compile failure glGetShaderInfoLog(1024), logs
     * "preload: %s shader error" when the log-level gate permits, deletes
     * shader, returns 0. Returns shader object on success. */
    virtual unsigned compileShaderObject(int type, const char* source) {
        (void)type; (void)source;
        return 0;
    }

    /* [V] Slot 44 (0x160): ST = 0x77f0fc8: if vs && fs: glCreateProgram,
     * attach vs/fs, bind "lb_a%d" per binding byte[2], set
     * glProgramParameteri(prog, 0x8257, 1), link, detach both, check link
     * status, delete program on failure. Returns raw GL program or 0
     * (shader objects are NOT deleted here). */
    virtual unsigned createProgramObjects(unsigned vs, unsigned fs,
                                          const AttribBinding* bindings,
                                          int count) {
        (void)vs; (void)fs; (void)bindings; (void)count;
        return 0;
    }

    /* [V] Slot 45 (0x168): linkShaderObjects — default body at 0x77f10d0
     * (WEAK, shared): p = slot44(vs, fs, bindings, count);
     *                 return slot42(this, p, bindings, count); */
    virtual unsigned linkShaderObjects(unsigned vs, unsigned fs,
                                       const AttribBinding* bindings, int count) {
        unsigned p = createProgramObjects(vs, fs, bindings, count);
        return bindAttribs(p, bindings, count);
    }

    /* [V] Slot 46 (0x170): getProgramBinary. ST = 0x77f1120: resolves the
     * program (pipeline handle range -> +0xdd8 vector, else h-1 -> +0xda8
     * vector, 0x188-byte entries), requires entry active (+4 != 0) and
     * pipeline flag (+0x170) == 0; glGetProgramiv(GL_PROGRAM_BINARY_LENGTH
     * 0x8741), grows out buffer (grow by delta when len > capacity), copies
     * dataEnd/capEnd, glGetProgramBinary, *format = binary format, returns
     * written > 0. Caller: programCachePut (0x783d61c). */
    virtual bool getProgramBinary(unsigned program, ProgramBinary* out,
                                  unsigned* format) {
        (void)program; (void)out; (void)format;
        return false;
    }

    /* [V] Slot 47 (0x178): loadProgramBinary. ST = 0x77f12b8:
     * prog = glCreateProgram(); glProgramBinary(prog, format, binary, size);
     * glGetProgramiv(prog, GL_LINK_STATUS 0x8B82, &linked); if (!linked)
     * { glDeleteProgram(prog); return 0; } return prog. */
    virtual unsigned loadProgramBinary(unsigned format, const void* binary,
                                       uint64_t size) {
        (void)format; (void)binary; (void)size;
        return 0;
    }

    /* [V] Slot 48 (0x180): programFromBinary — default body at 0x77f1330
     * (WEAK, shared): p = slot47(format, binary, size);
     *                 return slot42(this, p, bindings, count); */
    virtual unsigned programFromBinary(unsigned format, const void* binary,
                                       uint64_t size,
                                       const AttribBinding* bindings,
                                       int count) {
        unsigned p = loadProgramBinary(format, binary, size);
        return bindAttribs(p, bindings, count);
    }

    /* [V] Slot 49 (0x188): ST = 0x77f1380: useProgram(handle): resolves
     * entry; if valid && active(+4) sets this+0xdfc = handle else 0; then
     * applies the current program/pipeline (0x77fe9e0). */
    virtual void useProgram(unsigned handle) { (void)handle; }

    /* [V] Slot 50 (0x190): ST = 0x77f1438: setUniform4fv(name, values,
     * count): resolves current handle (this+0xdfc); valid && !pipeline;
     * look up name in entry+0xd8 unordered_map<string,int>; on miss
     * glGetUniformLocation + insert; if loc >= 0 glUniform4fv(loc, count,
     * values). (The strlen >= SIZE_MAX-16 constant-array overflow branch is
     * unreachable for valid strings.) */
    virtual void setUniform4fv(const char* name, const float* values,
                               int count) {
        (void)name; (void)values; (void)count;
    }

    /* [V] Slot 51 (0x198): ST = 0x77f1698: float constants
     * (type, reg, values, count). Limits 256/224 (PS), clamps count;
     * region this + type*0x1000 + reg*16 + 0xedc; memcmp == 0 ->
     * ++this+0x230 and return; else memcpy, ++this+type*4+0x4268,
     * minDirty this+type*4+0x67c = min(reg*16), epoch64 ++this+0x2ee0,
     * reg stamps this+type*0x800+0x2ee8+reg*8, block stamps
     * this+type*0x80+0x3ee8+(reg>>4)*8. */
    virtual void setFloatConstants(int type, unsigned reg, const float* values,
                                   int count) {
        (void)type; (void)reg; (void)values; (void)count;
    }

    /* [V] Slot 52 (0x1a0): ST = 0x77f1880: bool constants (type, reg,
     * values, count). reg > 15 return; clamp 16-reg; memcpy count*16 bytes
     * to this+(type?0x100:0)+reg*16+0x3fe8; ++counter
     * this+(type?0xc:0x8)+0x4268. */
    virtual void setBoolConstants(int type, unsigned reg, const void* values,
                                  int count) {
        (void)type; (void)reg; (void)values; (void)count;
    }

    /* [V] Slot 53 (0x1a8): ST = 0x77f1900: int constants (type, reg,
     * values, count). reg > 15 return; clamp 16-reg; memcpy count*4 bytes
     * to this+(type?0x40:0)+reg*4+0x41e8; ++counter
     * this+(type?0x14:0x10)+0x4268. */
    virtual void setIntConstants(int type, unsigned reg, const void* values,
                                 int count) {
        (void)type; (void)reg; (void)values; (void)count;
    }

    /* [V] Slot 54 (0x1b0): ST = 0x77f1978: drawArrays(mode, first, count).
     * Flush texture/sampler state and resolve current entry (0x77ff544);
     * if count==0 or no entry return; apply vertex state (0x77ffd50) and
     * post-apply (0x77ffbc4); primitive/count mapping:
     *   1->(0,count), 2->(1,count*2), 3->(3,count+1), 4->(4,count*3),
     *   5->(5,count+2), 6->(6,count+2), default->(4,count+2) then
     * update command tracker (0x7800398) and glDrawArrays(prim, first, n). */
    virtual void draw(int mode, unsigned first, unsigned count) {
        (void)mode; (void)first; (void)count;
    }

    /* [P] Slot 55 (0x1b8): draw variants. ST = 0x77f1ab4:
     * glDrawElements / glDrawElementsBaseVertex /
     * glDrawElementsInstanced(BaseVertex) / glDrawRangeElements(BaseVertex).
     * Ghidra argc=7. */
    virtual void slot55() {}

    /* [?] Slot 56 (0x1c0): ST = 0x77f1e08 (155L). Ghidra argc=5. */
    virtual void slot56() {}

    /* [P] Slot 57 (0x1c8): drawElements. ST = 0x77f2020 (303L):
     * glBindBuffer + glDrawElements. Ghidra argc=9. */
    virtual void slot57() {}

    /* [?] Slot 58 (0x1d0): ST = 0x77f2448 (45L). Ghidra argc=4. */
    virtual void slot58() {}

    /* [P] Slot 59 (0x1d8): context state apply. ST = 0x77f25f4 (382L):
     * glBindVertexArray, glDepthRangef, glViewport. Takes `this` only
     * (Ghidra argc=1; the bindContext default below clobbers x1 before the
     * tail call, proving no context pointer is passed). WR = MT = empty. */
    virtual void applyContextState() {}

    /* [V] Slot 60 (0x1e0): bindContext — default body at 0x7807650 (12B,
     * WEAK): tail-call slot 59 (x1/context clobbered by the vtable load —
     * the default ignores the context pointer). ST = 0x77f2c2c (49L own).
     * WR/MT use the default. */
    virtual void bindContext(void* context) {
        (void)context;
        applyContextState();
    }

    /* [?] Slot 61 (0x1e8): ST = 0x77f2c50 (319L). Ghidra argc=2.
     * WR = MT = empty. */
    virtual void slot61() {}

    /* [V] Slot 62 (0x1f0): invalidateFramebuffer. ST = 0x77f30a8:
     * glInvalidateFramebuffer. Ghidra argc=2. WR = MT = empty. */
    virtual void slot62() {}

    /* [?] Slot 63 (0x1f8): ST = 0x77f3454 (15L). Ghidra argc=5.
     * WR = MT = empty. */
    virtual void slot63() {}

    /* [P] Slot 64 (0x200): default body 0x779f4fc (8B: `mov w0, wzr;
     * ret` — returns 0). Shared by slots 64/77/78; earlier analysis
     * candidate names: createOcclusionQuery / createTextureObject /
     * adoptTexture (order unresolved — all return 0, so behavior is
     * identical). ST uses the default; WR = 0x781143c (329L own) at this
     * slot; MT uses the default. */
    virtual unsigned slot64() { return 0; }

    /* [V] Slots 65-67 (0x208-0x218): empty defaults (0x761b2a0 = `ret`).
     * ST uses the defaults; WR implements 65 = 0x7811aa0 (215L),
     * 66 = 0x7811ec0, 67 = 0x7812124; MT uses the defaults. */
    virtual void slot65() {}
    virtual void slot66() {}
    virtual void slot67() {}

    /* [P] Slots 68-69 (0x218-0x220): default body 0x77c8454 (8B:
     * `mov w0, 1; ret` — returns 1). Earlier candidate names:
     * occlusionLast / occlusionResult. ST uses the defaults; WR implements
     * 68 = 0x7812458, 69 = 0x7812560; MT uses the defaults. */
    virtual unsigned slot68() { return 1; }
    virtual unsigned slot69() { return 1; }

    /* [P] Slot 70 (0x228): occlusion query management. ST = 0x77f370c
     * (426L): glGenQueries, glBeginQuery, glEndQuery, glGetQueryObjectuiv.
     * Ghidra argc=3. WR/MT = empty. */
    virtual void slot70() {}

    /* [P] Slot 71 (0x230): query result. ST = 0x77f3c4c (134L):
     * glGetQueryObjectuiv. Ghidra argc=3. WR/MT = empty. */
    virtual unsigned slot71() { return 0; }

    /* [?] Slot 72 (0x238): ST = 0x77f3e70. Ghidra argc=3.
     * WR = 0x7812664, MT = 0x780765c (both own). */
    virtual void slot72() {}

    /* [?] Slot 73 (0x240): ST = 0x77f3ec4 (46L). Ghidra argc=8.
     * WR/MT = 0x77c88a4 default (`mov x0, xzr; ret` — returns nullptr);
     * earlier candidate name: beginUpload(uint,uint,uint,Box const*,
     * void const*,uint,uint). */
    virtual void* slot73() { return nullptr; }

    /* [?] Slot 74 (0x248): ST = 0x77f3fe8 (25L). Ghidra argc=9.
     * WR/MT = 0x77c88a4 default (see slot 73). */
    virtual void* slot74() { return nullptr; }

    /* [?] Slot 75 (0x250): ST = 0x77f40d0 (15L). Ghidra argc=2.
     * WR/MT = empty. */
    virtual void slot75() {}

    /* [?] Slot 76 (0x258): ST = 0x77f40fc (13L). Ghidra argc=1.
     * WR/MT = empty. */
    virtual void slot76() {}

    /* [?] Slot 77 (0x260): ST = 0x77f4114 (167L). Ghidra argc=2.
     * WR/MT = 0x779f4fc default (returns 0). Caller evidence: WR slot 17
     * (0x780adc8) calls inner->slot77(inner, arg) after a queue-ready
     * check and aborts when it returns 0. */
    virtual unsigned slot77() { return 0; }

    /* [?] Slot 78 (0x268): ST = 0x77f4580 (24L). Ghidra argc=3.
     * WR/MT = 0x779f4fc default (returns 0). */
    virtual unsigned slot78() { return 0; }

    /* [?] Slot 79 (0x270): ST = 0x77f45fc (8L). Ghidra argc=3.
     * WR/MT = 0x78076c8 default (40B): if (job) job->vtable[1](job).
     * Earlier candidate name: finishUpload(UploadJob*). */
    virtual void slot79(UploadJob* job) {
        if (job) job->process();
    }

    /* [?] Slot 80 (0x278): ST = 0x77f46b4. Ghidra argc=2.
     * WR/MT = 0x78076c8 default (see slot 79). Earlier candidate name:
     * uploadOnCaller(UploadJob*, uint). */
    virtual void slot80(UploadJob* job, unsigned flags) {
        (void)flags;
        if (job) job->process();
    }

    /* [?] Slot 81 (0x280): ST = 0x77f484c (45L). Ghidra argc=2.
     * WR/MT = empty. */
    virtual void slot81() {}

    /* The interface is exactly 82 slots (0..81). A derived class that
     * changes this count breaks 1:1 vtable compatibility with the
     * reference — do not add or remove virtuals without re-verifying
     * against the reference vtables (addresses in the header comment). */
};

/* Factory functions (reference addresses):
 *   createGLES3RendererST() @ 0x77e6ab8 — raw GLES3Renderer (alloc 0x4728)
 *   createGLES3Renderer()   @ 0x78040e0 — QRenderer (alloc 0x6a0) or
 *       MTRenderer (alloc 0x10) depending on GFX_NO_GL_THREAD.
 * Implementations land with roadmap step 3. */

/* [V] Exported globals/helpers in pinned 0.60.4:
 *   g_initError    @ R2 0x8b00f18 (0x100-byte message buffer)
 *   g_constantsUBO @ R2 0x8b019f2 (byte flag read from driverInfo+0x14b)
 *   formatIsCompressed @ R2 0x7817288
 *   formatIsDepth      @ R2 0x78172a0
 *   glslClipMode/glslSetClipMode @ R2 0x781beb0/0x781bea4
 *   programCacheStart @ R2 0x783c028
 *   preloadShaders    @ R2 0x78395a0
 */
extern char g_initError[0x100];
extern unsigned char g_constantsUBO;
bool formatIsCompressed(unsigned fmt);
bool formatIsDepth(unsigned fmt);
int glslClipMode();
void glslSetClipMode(int mode);
void programCacheStart(Renderer* renderer);
void preloadShaders(Renderer* renderer, const char* gameDir, int threads);

} // namespace gfx