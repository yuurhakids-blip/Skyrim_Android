/*
 * gfx/renderer.h — gfx::Renderer: the 82-slot virtual interface.
 *
 * 1:1 reconstruction from the reference libmain.so
 * (skyrim_gfx-1.9.2b.apk, MD5 72957d797c83dea358fb8f91e8d6f570).
 *
 * Verified directly from the binary (2026-12-29):
 *   ST  gfx::(anon)::GLES3Renderer  vtable @ 0x79f5090, typeinfo 0x79f5330,
 *       "N3gfx12_GLOBAL__N_113GLES3RendererE", alloc 0x4728, factory 0x77e6ab8
 *   WR  gfx::(anon)::QRenderer      vtable @ 0x79f5660, typeinfo 0x79f58f0,
 *       "N3gfx12_GLOBAL__N_19QRendererE", alloc 0x6a0, factory 0x78040e0
 *   MT  gfx::(anon)::MTRenderer     vtable @ 0x79f53a8, typeinfo 0x79f5638,
 *       "N3gfx12_GLOBAL__N_110MTRendererE", alloc 0x10
 * All three: offset-to-top = 0, single inheritance, exactly 82 function
 * entries. Slot N lives at vtable + 8*N. Entries 0/1 are the D1/D0
 * destructor pair (NDK clang order: complete destructor, then deleting).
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
 * [V] Evidence:
 *   - bindAttribs (slot 42, 0x77f0c50) copies the array with end = start +
 *     3*count (func_0x077fded4).
 *   - sourceKey (0x783bf48) FNV-1a-hashes exactly 3 bytes per binding.
 *   - programCacheGet (0x783d064) computes count = bytes / 3 (magic
 *     0x5555555555555555 high-multiply).
 *   - programCachePut (0x783d61c) serializes bindings with 3-byte stride.
 * Field names are a best guess; refine when porting bindAttribs (slot 42)
 * and its consumer func_0x077fe490.
 */
struct AttribBinding {
    uint8_t location; /* UNVERIFIED */
    uint8_t format;   /* UNVERIFIED */
    uint8_t usage;    /* UNVERIFIED */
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
     * Called with no arguments by 3 call sites; the factories do NOT call
     * it — callers invoke it right after construction. */
    virtual bool initialize() { return false; }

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

    /* [?] Slot 9 (0x48): Ghidra argc=9. ST = 0x77eba54: sets viewport-ish
     * fields (+0x89c..0x8b0 region, byte offsets via ulong* = 0x44e0..0x4580)
     * + center calculation. Likely a multi-viewport setter. */
    virtual void slot09() {}

    /* [P] Slot 10 (0x50): setScissor. ST = 0x77ebb7c: writes +0x4714..
     * +0x4724 + scissor calc. Ghidra argc=5. */
    virtual void setScissor(int x, int y, int w, int h) {}

    /* [?] Slot 11 (0x58): ST = 0x77ebb94: builds a 6x8 stack struct from a
     * mask + pointer (vertex-attrib setup?). Ghidra argc=3. */
    virtual void slot11() {}

    /* [?] Slot 12 (0x60): ST = 0x77ebc9c: calls 0x77f9c88, checks +0x15c
     * != 0xf (blend/depth state?). Ghidra argc=7. */
    virtual void slot12() {}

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

    /* [P] Slot 16 (0x80): formatIsValid. ST = 0x77ec9f4: checks
     * (fmt-1)&0xff <= 0x1c. Ghidra signature not captured. */
    virtual bool formatIsValid(unsigned fmt) { return false; }

    /* [?] Slot 17 (0x88): ST = 0x77ecac4 (183L big state func, stack
     * struct). Ghidra argc=2. */
    virtual void slot17() {}

    /* [?] Slot 18 (0x90): ST = 0x77ecf44 (186L big state func).
     * Ghidra argc=2. */
    virtual void slot18() {}

    /* [?] Slot 19 (0x98): ST = 0x77ed3d0: glActiveTexture per earlier
     * annotation, but Ghidra argc=8 (suspicious). Ghidra argc=8. */
    virtual void slot19() {}

    /* [?] Slot 20 (0xa0): ST = 0x77ed518: pushes to a vector pool
     * (+0x8e8/+0x8f0, element size 0x2c=44). Ghidra argc=2. */
    virtual void slot20() {}

    /* [?] Slot 21 (0xa8): ST = 0x77ed608 (37L). Ghidra argc=5. */
    virtual void slot21() {}

    /* [?] Slot 22 (0xb0): ST = 0x77ed6fc (16L). Ghidra argc=3. */
    virtual void slot22() {}

    /* [?] Slot 23 (0xb8): ST = 0x77ed73c (132L state). Ghidra argc=6. */
    virtual void slot23() {}

    /* [?] Slot 24 (0xc0): ST = 0x77edae8 (96L state). Ghidra argc=7. */
    virtual void slot24() {}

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

    /* [?] Slot 31 (0xf8): ST = 0x77efe44: setter, [0xdf8] = arg.
     * Ghidra argc=2. */
    virtual void slot31() {}

    /* [?] Slot 32 (0x100): ST = 0x77efe4c: switch getter (cmp 0xf,
     * mov 0xc). Ghidra argc=5. */
    virtual unsigned slot32() { return 0; }

    /* [?] Slot 33 (0x108): ST = 0x77efe6c (10L small getter).
     * Ghidra argc=3. */
    virtual unsigned slot33() { return 0; }

    /* [?] Slot 34 (0x110): ST = 0x77efe78 (277L). Ghidra argc=5. */
    virtual void slot34() {}

    /* [V] Slot 35 (0x118): deleteProgram. ST = 0x77efeb8:
     * glDeleteProgram + glDeleteProgramPipelines. Caller: programCacheGet
     * (0x783d064) calls slot35(this, handle) when a duplicate cache insert
     * fails. Ghidra argc=2. */
    virtual void deleteProgram(unsigned program) {}

    /* [?] Slot 36 (0x120): ST = 0x77f01fc: getter, [0x2e9]?[0x2ec]:0.
     * Ghidra argc=1. */
    virtual unsigned slot36() { return 0; }

    /* [?] Slot 37 (0x128): ST = 0x77f0210 (277L). Ghidra argc=5. */
    virtual void slot37() {}

    /* [?] Slot 38 (0x130): ST = 0x77f0250 (322L). Ghidra argc=3. */
    virtual void slot38() {}

    /* [V] Slot 39 (0x138): compileShader. ST = 0x77f0660: glCreateShader,
     * glShaderSource, glCompileShader, glGetShaderiv, glGetShaderInfoLog.
     * Ghidra argc=5. */
    virtual unsigned compileShader() { return 0; }

    /* [?] Slot 40 (0x140): ST = 0x77f0840 (276L, stack 0x310).
     * Ghidra argc=5. */
    virtual void slot40() {}

    /* [P] Slot 41 (0x148): ST = 0x77f0ad4: createProgram + attach +
     * deleteShader. Ghidra argc=5. (Distinct from slot 44: this one also
     * deletes the shader objects after linking.) */
    virtual unsigned slot41() { return 0; }

    /* [V] Slot 42 (0x150): bindAttribs. ST = 0x77f0c50: copies the 3-byte
     * binding array (end = start + 3*count), expands it into GL vertex
     * attrib state via func_0x077fe490, registers the program in the
     * 0x188-byte entry pool at +0xda8 (func_0x077fd940). Returns non-zero
     * on success (programCacheGet relies on this). Called by the default
     * linkShaderObjects (slot 45) and programFromBinary (slot 48). */
    virtual unsigned bindAttribs(unsigned program,
                                 const AttribBinding* bindings, int count) {
        return 0;
    }

    /* [?] Slot 43 (0x158): ST = 0x77f0ee4 (18L small). Ghidra argc=3. */
    virtual void slot43() {}

    /* [V] Slot 44 (0x160): createProgram from shader objects.
     * ST = 0x77f0fc8: if (vs && ps): glCreateProgram, glAttachShader x2,
     * then processes the binding array (loop from bindings+2 — the same
     * 3-byte stride sourceKey hashes, i.e. a binding key/cache step).
     * Returns the program handle (0 if vs/ps invalid). Ghidra argc=5. */
    virtual unsigned createProgram(unsigned vs, unsigned fs,
                                   const AttribBinding* bindings, int count) {
        return 0;
    }

    /* [V] Slot 45 (0x168): linkShaderObjects — default body at 0x77f10d0
     * (WEAK, shared): { p = slot44(vs, fs, bindings, count);
     *                   slot42(p, bindings, count); }.
     * ST uses the default; WR = 0x780f294 (own). Ghidra argc=5. */
    virtual void linkShaderObjects(unsigned vs, unsigned fs,
                                   const AttribBinding* bindings, int count) {
        unsigned p = createProgram(vs, fs, bindings, count);
        bindAttribs(p, bindings, count);
    }

    /* [V] Slot 46 (0x170): getProgramBinary. ST = 0x77f1120: resolves the
     * program (handles >= 0xC0000000 as pipeline handles into the +0xdd8
     * pool, else handles into the +0xda8 pool, 0x188-byte entries), checks
     * entry validity (+8 != 0, +0x5c == 0), glGetProgramiv(GL_PROGRAM_BINARY_LENGTH
     * = 0x8741), grows the output buffer, glGetProgramBinary, *format =
     * binary format, returns written > 0. Caller: programCachePut
     * (0x783d61c). Ghidra argc=4. */
    virtual bool getProgramBinary(unsigned program, ProgramBinary* out,
                                  unsigned* format) {
        return false;
    }

    /* [V] Slot 47 (0x178): loadProgramBinary. ST = 0x77f12b8:
     * prog = glCreateProgram(); glProgramBinary(prog, format, binary, size);
     * glGetProgramiv(prog, GL_LINK_STATUS = 0x8B82, &linked); if (!linked)
     * { glDeleteProgram(prog); return 0; } return prog.
     * Ghidra argc=4. */
    virtual unsigned loadProgramBinary(unsigned format, const void* binary,
                                       uint64_t size) {
        return 0;
    }

    /* [V] Slot 48 (0x180): programFromBinary — default body at 0x77f1330
     * (WEAK, shared): { p = slot47(format, binary, size);
     *                   return bindAttribs-ish slot42(p, bindings, count); }.
     * NOTE: Ghidra typed the default void (tail call) but programCacheGet
     * uses the return value — the default returns the program handle via
     * the tail-called bindAttribs. ST uses the default; WR = 0x780f64c.
     * True signature = 6 args (this + 5); Ghidra's argc=3 is wrong. */
    virtual unsigned programFromBinary(unsigned format, const void* binary,
                                       uint64_t size,
                                       const AttribBinding* bindings,
                                       int count) {
        unsigned p = loadProgramBinary(format, binary, size);
        return bindAttribs(p, bindings, count);
    }

    /* [P] Slot 49 (0x188): useProgramStages. ST = 0x77f1380:
     * glGenProgramPipelines / glUseProgramStages / glBindProgramPipeline /
     * glUseProgram. Ghidra argc=2 (suspicious — likely more). */
    virtual void slot49() {}

    /* [P] Slot 50 (0x190): uniform upload. ST = 0x77f1438 (211L):
     * glGetUniformLocation + glUniform4fv (UBO path). Ghidra argc=4. */
    virtual void slot50() {}

    /* [?] Slot 51 (0x198): ST = 0x77f1698 (113L). Ghidra argc=5. */
    virtual void slot51() {}

    /* [?] Slot 52 (0x1a0): ST = 0x77f1880 (19L). Ghidra argc=5. */
    virtual void slot52() {}

    /* [?] Slot 53 (0x1a8): ST = 0x77f1900 (19L). Ghidra argc=5. */
    virtual void slot53() {}

    /* [?] Slot 54 (0x1b0): ST = 0x77f1978 (64L). Ghidra argc=4. */
    virtual void slot54() {}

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

} // namespace gfx