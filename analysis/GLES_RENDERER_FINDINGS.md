# GLES Renderer Analysis — skyrim_gfx-1.9.2b.apk vs Port
# Tanggal: 2026-12-29 | Sumber: libmain.so MD5 72957d797c83dea358fb8f91e8d6f570

## KESIMPULAN UTAMA
Port kita BELUM 1:1. Arsitektur rendering berbeda total:

| Aspek | Referensi | Port Kita | Status |
|---|---|---|---|
| D3D9 impl | Custom di libmain: `Direct3DCreate9`@0x77c826c → objek 0x10 byte, vtable `0x79f3e08` (IDirect3D9 custom), methods `B_IDirect3D*` | Bridge → `Direct3DCreate9` host = dxvk_d3d9 (Vulkan) | ❌ beda arsitektur |
| Renderer | `gfx::QRenderer` (wrapper, alloc 0x6a0, vtable 0x79f5660) + `gfx::GLES3Renderer` (ST, alloc 0x4728, vtable 0x79f5090) | `gfx::GLES3Renderer` fabricated (~130 method, banyak stub) | ❌ |
| Interface | Tepat **82 slot** vtable (ITTER ABI, single inheritance, offset-to-top=0) | ~130 method karangan | ❌ |
| Shader translation | `translatePS`@0x781c92c (5880B), `translateVS`, `generateFFVS`@0x7830268 (15692B), `generateFFPS`@0x7833fb4 (7008B), `splitFxp`, `isFp16PostShader/Narrow`, `varyingLocation/Name` | TIDAK ADA (dxvk+SPIRV-Cross handle) | ❌ |
| Texture transcode | `decodeDXT`@0x78173e8, `transcodeDXT1toASTC`, `astcFromDXT1Block` (2452B), `astcFromColorAlpha` (3368B), `transcodeDXT35toASTC`, conv* family | TIDAK ADA | ❌ |
| Shader cache | `programCacheStart/Get/Put/Progress/Stats`@0x783c028+, `preloadShaders`@0x78395a0, `readBsa`@0x783870c, `sourceKey` | TIDAK ADA | ❌ |
| GLSL gen | `kGlslHeaderVS/FS`, `glslFixupVS` (1292B), `glslClipFS`, `glslCheckerboard`, `glslSceneScale`, `glslAddClipExt` | TIDAK ADA | ❌ |
| Link GL | DT_NEEDED: `libEGL.so` + `libGLESv3.so` (+libz) | sempat libGLESv2 (salah) | ✅ fixed e501626 (GLESv3+z) |
| PipelineState | ~0x50 bytes; `samePipe`@0x77d6aac bandingkan field 0x00..0x4c | struct fabricated | ❌ |

## TYPEINFO (diverifikasi dari .data.rel.ro)
- vtable 0x79f5090 → `N3gfx12_GLOBAL__N_113GLES3RendererE` = `gfx::(anon)::GLES3Renderer`
- vtable 0x79f5660 → `N3gfx12_GLOBAL__N_19QRendererE` = `gfx::(anon)::QRenderer`
-keduanya turunan `gfx::Renderer`, 82 slot virtual.

## SIMBOL gfx::Renderer (25 default out-of-line, WEAK)
```
0x761b2a0 (empty,4B):  beginOcclusionQuery, occlusionPoll(cb,void*), setNextHandle, endPass,
                       useChosenHandles, prePresent, textureWrittenElsewhere, setClipPlanes,
                       clearSlots(uint,float const*,float,uint), occlusionOp, forgetContext,
                       contextChanged, endOcclusionQuery, destroyOcclusionQuery
0x779f4fc (8B):        adoptTexture(TexDesc const&,uint), createTextureObject(TexDesc const&),
                       createOcclusionQuery()
0x77c8454 (8B):        occlusionLast(uint), occlusionResult(uint)
0x77c88a4 (8B):        beginUpload(uint,uint,uint,Box const*,void const*,uint,uint)
0x77f10d0 (80B):       linkShaderObjects(uint,uint,AttribBinding const*,int)
                       -> { p=slot44(); slot42(this,p,bindings,count); }
0x77f1330 (80B):       programFromBinary(uint,void const*,ulong,AttribBinding const*,int)
                       -> { p=slot47(); slot42(this,p,bindings,count); }
0x7807650 (12B):       bindContext(void*) -> slot59
0x78076c8 (40B):       finishUpload(UploadJob*), uploadOnCaller(UploadJob*,uint)
```

## SLOT VTABLE TERPETAKAN (dari caller + simbol)
- slot 42 (0x150): bindAttribs(program, AttribBinding const*, int) — dipanggil default linkShaderObjects & programFromBinary
- slot 44 (0x160): createProgram-from-shaders(vs,fs) → uint
- slot 46 (0x170): dipanggil programCacheStart dengan (uint,ptr,ptr) — candidate: getProgramBinary/loadProgram
- slot 47 (0x178): createProgram-from-binary(format,binary,size) → uint
- slot 48 (0x180): programFromBinary ✓ (ST[48]=0x77f1330)
- slot 59 (0x1d8): releaseContext (dipanggil bindContext default)
- ST[46]=0x77f10d0=linkShaderObjects default ✓, ST[48]=0x77f1330 ✓
- ST[64]=0x779f4fc, ST[65..67]=0x761b2a0, ST[68..69]=0x77c8454
- WR[60]=0x7807650=bindContext, WR[73..74]=0x77c88a4=beginUpload,
  WR[77..78]=0x779f4fc, WR[79..80]=0x78076c8=finishUpload/uploadOnCaller
- slot 2 (0x10): dipanggil 3 caller tanpa arg (-release/current?)
- slot 3 (0x18): 6 arg (mode?)+2 arg variant
- slot 4 (0x20): 1 arg → int
- slot 6 (0x30): (ptr out)
- slot 9 (0x48): (&out)
- slot 35 (0x118): (int) — dipanggil programCacheGet setelah programFromBinary sukses

## ST VTABLE 82 SLOT (addr)
```
 0:0x77e741c(destructor:cleanup+call slot3)  1:0x77e7800  2:0x77e7824(1621Ln!)
 3:0x77e9554  4:0x77e9b40(ret this+0x45b8)   5:0x77e9b4c(get 0x470c/0x4710)
 6:0x77e9b64(cmp 0x470c/0x4710/0x4704)       7:0x77e9c20  8:0x77eba34
 9:0x77eba54 10:0x77ebb7c(sets 0x4714..0x4724+scissor calc) 11:0x77ebb94
12:0x77ebc9c 13:0x77ebf1c(560Ln) 14:0x77ec0d4 15:0x77ec470 16:0x77ec9f4
17:0x77ecac4 18:0x77ecf44 19:0x77ed3d0 20:0x77ed518 21:0x77ed608 22:0x77ed6fc
23:0x77ed73c 24:0x77edae8 25:0x77edb38(403Ln) 26:0x77ee28c 27:0x77eeb9c
28:0x77ef194 29:0x77ef918(281Ln) 30:0x77efc90 31:0x77efe44 32:0x77efe4c
33:0x77efe6c 34:0x77efe78(277Ln) 35:0x77efeb8(181Ln) 36:0x77f01fc 37:0x77f0210
38:0x77f0250(322Ln) 39:0x77f0660 40:0x77f0840 41:0x77f0ad4 42:0x77f0c50
43:0x77f0ee4 44:0x77f0fc8 45:0x77f10d0* 46:0x77f1120 47:0x77f12b8 48:0x77f1330*
```
(*=default shared; note: indexing 0-based dari dump; 45/48 = linkShaderObjects/programFromBinary defaults per simbol)
```
49:0x77f1380 50:0x77f1438(211Ln) 51:0x77f1698 52:0x77f1880 53:0x77f1900
54:0x77f1978 55:0x77f1ab4 56:0x77f1e08 57:0x77f2020(303Ln) 58:0x77f2448
59:0x77f25f4 60:0x77f2c2c 61:0x77f2c50(319Ln) 62:0x77f30a8 63:0x77f3454
64:0x779f4fc 65-67:0x761b2a0 68-69:0x77c8454 70:0x77f370c(426Ln) 71:0x77f3c4c
72:0x77f3e70 73:0x77f3ec4 74:0x77f3fe8 75:0x77f40d0 76:0x77f40fc 77:0x77f4114
78:0x77f4580 79:0x77f45fc 80:0x77f46b4 81:0x77f484c
```

## WR (QRenderer) VTABLE 82 SLOT (addr)
```
 0:0x78081fc  1:0x78087dc  2:0x7808800  3:0x7808a58  4:0x7808df4  5:0x7808dfc
 6:0x7808e0c  7:0x78091cc  8:0x761b2a0  9:0x78097e8 10:0x7809a74 11:0x7809d00
12:0x7809fd0(259Ln) 13:0x780a5bc 14:0x780a8a0 15:0x780ab08 16:0x780adb8
17:0x780adc8 18:0x780b1fc 19:0x780b508 20:0x780b9a0 21:0x780bc48 22:0x780bec0
23:0x780c18c 24:0x780c4fc 25:0x780c81c 26:0x780cc40(254Ln) 27:0x780d318
28:0x780d6b0 29:0x780d970 30:0x780dc50 31:0x780deb8 32:0x780e118 33:0x780e390
34:0x780e600 35:0x780e6e0 36:0x780e98c 37:0x780e994 38:0x780ea74(217Ln)
39:0x780eee0 40:0x780efa4 41:0x780f004 42:0x780f0c8 43:0x780f11c 44:0x780f1d0
45:0x780f294 46:0x780f374 47:0x780f590 48:0x780f64c 49:0x780f738 50:0x780fa94
51:0x780feac 52:0x7810160 53:0x7810414 54:0x78106d0 55:0x7810790 56:0x7810868
57:0x7810be8 58:0x781107c 59:0x761b2a0 60:0x7807650* 61-63:0x761b2a0
64:0x781143c(329Ln) 65:0x7811aa0(215Ln) 66:0x7811ec0 67:0x7812124 68:0x7812458
69:0x7812560 70-71:0x761b2a0 72:0x7812664 73-74:0x77c88a4* 75-76:0x761b2a0
77-78:0x779f4fc* 79-80:0x78076c8* 81:0x761b2a0
```

## GL/EGL IMPORTS (166 fungsi, direct link libGLESv3+libEGL)
Lihat ref_verify/ref_gl_imports.txt. Referensi TIDAK pakai eglGetProcAddress untuk fungsi ES3 core;
semua di-link langsung. eglGetProcAddress tetap diimport (ekstensi).

## DECOMPILATION ARTIFACTS
- `analysis/decompiled/gles_vtables_all.txt` (32117 baris, 169 fungsi vtable)
- `analysis/decompiled/gles_funcs/*.c` (per-fungsi)
- `analysis/decompiled/gles_callers.txt` (programCache*, preloadShaders, Present, Direct3DCreate9, releaseThreadContext, samePipe, sourceKey)
- `ref_verify/ref_gl_imports.txt` (166 import GL/EGL)

## KLASIFIKASI SLOT ST (dari decompile + PLT-annotated, 2026-12-29)
PLT map: `decompiled/plt_map.json` (449 thunkâ†’symbol, 148 GL/EGL).
Semua `gles_funcs/*.c` sudah dianotasi nama fungsi asli.

```
[ 0] 0x77e741c  destructor D1: cleanup semua pool + call slot3
[ 1] 0x77e7800  destructor D0 (trivial)
[ 2] 0x77e7824  destroyAll+recreate (1621L: glBufferData + semua glDelete*)
[ 3] 0x77e9554  releaseGLResources (semua glDelete*: Buffers/FBOs/Programs/RBs/Samplers/Sync/VAOs)
[ 4] 0x77e9b40  get member ptr: return this+0x45b8
[ 5] 0x77e9b4c  get int pair (0x470c, 0x4710)
[ 6] 0x77e9b64  check (0x470c,0x4710,0x4704) - isCurrent?
[ 7] 0x77e9c20  querySurfaceSize: eglGetCurrentDisplay/Surface + eglQuerySurface
[ 8] 0x77eba34  endPass/finishPass: glColorMask,glDepthMask,glEndQuery,glGetQueryObjectuiv,glStencilMask (occlusion resolve)
[ 9] 0x77eba54  set viewport-ish fields (0x89c..0x8b0) + center calc
[10] 0x77ebb7c  setScissor (0x4714..0x4724 + calc)
[11] 0x77ebb94  build 6x8 stack struct dari mask+ptr (vertex_attrib setup?)
[12] 0x77ebc9c  call 0x77f9c88 + check 0x15c!=0xf (blend/depth state?)
[13] 0x77ebf1c  staged upload A: glGenBuffers,glMapBufferRange,glClientWaitSync,glFinish (560L)
[14] 0x77ec0d4  staged upload B: glBindBuffer,glMapBufferRange,glClientWaitSync (457L)
[15] 0x77ec470  6-arg upload/texture func
[16] 0x77ec9f4  formatIsValid: (fmt-1)&0xff <= 0x1c checks
[17] 0x77ecac4  big state func (183L, stack struct)
[18] 0x77ecf44  big state func (186L)
[19] 0x77ed3d0  activeTexture (glActiveTexture)
[20] 0x77ed518  push to vector pool (0x8e8/0x8f0, elem size 0x2c=44)
[21] 0x77ed608  small (37L)
[22] 0x77ed6fc  small (16L)
[23] 0x77ed73c  132L state
[24] 0x77edae8  96L state
[25] 0x77edb38  403L state/pipe func
[26] 0x77ee28c  blitFramebuffer: glBlitFramebuffer+glDrawBuffers+glColorMask+glDepthMask+glGetError (resolve)
[27] 0x77eeb9c  176L
[28] 0x77ef194  52L
[29] 0x77ef918  281L
[30] 0x77efc90  89L
[31] 0x77efe44  setField: [0xdf8]=arg (setter)
[32] 0x77efe4c  switch getter (cmp 0xf, mov 0xc)
[33] 0x77efe6c  small getter (10L)
[34] 0x77efe78  277L
[35] 0x77efeb8  deleteProgram: glDeleteProgram+glDeleteProgramPipelines
[36] 0x77f01fc  getter: [0x2e9]?[0x2ec]:0
[37] 0x77f0210  277L
[38] 0x77f0250  322L
[39] 0x77f0660  compileShader: glCreateShader,glShaderSource,glCompileShader,glGetShaderiv,glGetShaderInfoLog
[40] 0x77f0840  276L (big stack 0x310)
[41] 0x77f0ad4  createProgram+attach+deleteShader
[42] 0x77f0c50  bindAttribs (dipanggil default linkShaderObjects & programFromBinary)
[43] 0x77f0ee4  small (18L)
[44] 0x77f0fc8  createProgram-from-shaders (glCreateProgram,glAttachShader)
[45] 0x77f10d0  = DEFAULT linkShaderObjects: {p=slot44(); slot42(p,bindings,count)}
[46] 0x77f1120  getProgramBinary: glGetProgramiv+glGetProgramBinary
[47] 0x77f12b8  programFromBinaryInternal (7L tail)
[48] 0x77f1330  = DEFAULT programFromBinary: {p=slot47(); slot42(p,bindings,count)}
[49] 0x77f1380  useProgramStages: glGenProgramPipelines,glGenProgramPipelines? glUseProgramStages,glBindProgramPipeline,glUseProgram
[50] 0x77f1438  uniform4fv/UBO: glGetUniformLocation,glUniform4fv (211L)
[51] 0x77f1698  113L
[52] 0x77f1880  small (19L)
[53] 0x77f1900  small (19L)
[54] 0x77f1978  64L
[55] 0x77f1ab4  drawElements+BaseVertex variants: glDrawElements,glDrawElementsBaseVertex,glDrawElementsInstanced(BaseVertex),glDrawRangeElements(BaseVertex)
[56] 0x77f1e08  155L
[57] 0x77f2020  drawElements: glBindBuffer+glDrawElements (303L)
[58] 0x77f2448  45L
[59] 0x77f25f4  viewport/VAO/depth: glBindVertexArray,glDepthRangef,glViewport (382L)
[60] 0x77f2c2c  49L
[61] 0x77f2c50  319L
[62] 0x77f30a8  invalidateFramebuffer: glInvalidateFramebuffer
[63] 0x77f3454  small (15L)
[64] 0x779f4fc  DEFAULT return-0 (8L: `mov w0,wzr; ret`) — default yang sama
                dipakai slot 64/77/78; kandidat nama lama (createOcclusionQuery/
                createTextureObject/adoptTexture) urutan belum pasti, perilaku identik
[65] 0x761b2a0  DEFAULT empty (ret)
[66] 0x761b2a0  DEFAULT empty (ret)
[67] 0x761b2a0  DEFAULT empty (ret)
[68] 0x77c8454  DEFAULT return-1 (8L: `mov w0,#1; ret`) — kandidat: occlusionLast/occlusionResult
[69] 0x77c8454  DEFAULT return-1 (8L)
[70] 0x77f370c  occlusion query mgmt: glGenQueries,glBeginQuery,glEndQuery,glGetQueryObjectuiv (426L, argc=3)
[71] 0x77f3c4c  getQueryObjectuiv (134L, argc=3)
[72] 0x77f3e70  ? (argc=3)
[73] 0x77f3ec4  46L (argc=8) — WR/MT: default 0x77c88a4 (return nullptr; kandidat beginUpload)
[74] 0x77f3fe8  25L (argc=9) — WR/MT: default 0x77c88a4
[75] 0x77f40d0  15L (argc=2)
[76] 0x77f40fc  13L (argc=1)
[77] 0x77f4114  167L (argc=2) — WR slot17 (0x780adc8) panggil inner->slot77(inner,arg), abort jika return 0
[78] 0x77f4580  24L (argc=3)
[79] 0x77f45fc  8L (argc=3) — WR/MT: default 0x78076c8 (job->vtable[1](job); kandidat finishUpload)
[80] 0x77f46b4  ? (argc=2) — WR/MT: default 0x78076c8 (kandidat uploadOnCaller)
[81] 0x77f484c  45L (argc=2)
```
NOTE: indexing 0-based; slot 45/48 = defaults linkShaderObjects/programFromBinary
(bukti: simbol_WEAK + caller programCacheGet slot48=programFromBinary 6-arg).

## CALLER-SIDE SLOT USAGE (terkonfirmasi)
- programCacheGet: slot48(0x180)=programFromBinary(fmt,bin,size,bindings,count); slot35(0x118)=deleteProgram-style(int)
- programCacheStart: slot46(0x170)=getProgramBinary(prog,ptr,ptr)
- default linkShaderObjects: slot44=createProgram(vs,fs), slot42=bindAttribs
- default programFromBinary: slot47=loadBinary(fmt,bin,size), slot42=bindAttribs
- default bindContext: slot59 (WR=empty, ST=viewport/VAO func)

## ROADMAP 1:1 (urutan eksekusi)
1. ✅ Link GLESv3+EGL+z (commit e501626)
2. Rekonstruksi `gfx::Renderer` 82-slot interface header (dari simbol + caller mapping)
3. Port `GLES3Renderer` (82 method) + `QRenderer` (82 method) dari gles_funcs/*.c
4. Port shader translation: translatePS/VS, generateFFVS/PS, splitFxp, GLSL family
5. Port texture transcoding: decodeDXT, ASTC transcoders, conv*
6. Port programCache + preloadShaders + readBsa + sourceKey
7. Rebuild B_IDirect3D* bridge di atas QRenderer (ganti jalur dxvk)
8. PipelineState struct actual (0x50 bytes) + samePipe

Catatan: libdxvk_d3d9.so tetap ada di APK referensi (mungkin fallback), tapi jalur game
= libmain custom engine. Port kita saat ini pakai dxvk utk game path → BELUM 1:1.

---

# VERIFIKASI & TEMUAN BARU (2026-12-29, sesi lanjut)

## 1. VTABLE TERVERIFIKASI LANGSUNG DARI BINER
Dibaca dari .data.rel.ro libmain.so (segment2: file_off = vaddr - 0x4000):
- **ST** `gfx::(anon)::GLES3Renderer`: vtable 0x79f5090, ott=0, typeinfo 0x79f5330
  = `N3gfx12_GLOBAL__N_113GLES3RendererE`, 82 entri — COCOK 100% dgn dump di atas.
- **WR** `gfx::(anon)::QRenderer`: vtable 0x79f5660, ott=0, typeinfo 0x79f58f0
  = `N3gfx12_GLOBAL__N_19QRendererE`, 82 entri — COCOK 100%.
- **MT** `gfx::(anon)::MTRenderer`: vtable 0x79f53a8, ott=0, typeinfo 0x79f5638
  = `N3gfx12_GLOBAL__N_110MTRendererE`, 82 entri — **VTABLE KETIGA (temuan baru)**.
  Object 0x10 byte = {vtable, GLES3Renderer* inner @ +8}. Slot 4/5/... = tail-call
  delegasi `inner->slotN(inner, ...)` (pola: ldr x0,[x0,8]; ldr x8,[x0]; ldr xN,[x8,8N]; br xN).
  Slot 59-81 pola default sama dgn WR (kecuali slot 72 = 0x780765c).
- Urutan entri destructor (abi NDK clang): slot 0 = D1 (complete: cleanup + panggil slot 3),
  slot 1 = D0 (deleting: { D1(); operator delete }). Diverifikasi dari isi 0x77e7800.
- KOREKSI: klasifikasi lama melfat slot 65-67 (3x empty) dan 68-69 (2x return-1)
  masing-masing jadi 1 entri → indeks bergeser -2 setelah slot 65. Sudah diperbaiki di atas.

## 2. FACTORY + MTRenderer + ENV VARS (baru)
`createGLES3RendererST()` @ 0x77e6ab8: operator new(0x4728) + memset + vtable 0x79f5090
+ init field (viewport -1 @ byte 0x44b0..0x4598 stride 0x30, +0x124 = dua float 1.0, dll).
TIDAK memanggil slot 2 — caller yang panggil initialize() setelah factory (3 caller, no-arg).

`createGLES3Renderer()` @ 0x78040e0:
```
if (getenv("GFX_NO_GL_THREAD") == NULL) {
    wr = new QRenderer();            // 0x6a0, vtable 0x79f5660
    wr->inner = createGLES3RendererST();   // @ +0x260  (puVar2[0x4c])
    wr->[0x2e0] = getenv("GFX_NO_OCCLUSION")  != NULL;
    wr->[0x460] = getenv("GFX_NO_PASS_HINTS") == NULL;
    wr->[0x228] = *0x8b01110;        // global
    ... init banyak field ...
} else {
    mt = new MTRenderer();           // 0x10, vtable 0x79f53a8
    mt->inner = createGLES3RendererST();   // @ +8
    *0x8b01128 = mt;                 // global
}
```
Artinya: QRenderer = wrapper GL-thread (queue), MTRenderer = pass-through main-thread
(thin delegation), GLES3Renderer = implementasi GLES3 murni.

ENV VARS referensi (semua terverifikasi via strings + xref):
- `GFX_SHADER_CACHE`  (0x386d4) — path file shader cache
- `GFX_NO_SHADER_CACHE` (0x308d6) — matikan cache
- `GFX_FORCE_NO_ERROR` (0x46934) — paksa error-checking off
- `GFX_VSYNC` (0x2f1c3) → SDL_GL_SetSwapInterval
- `GFX_NO_GL_THREAD` (0x308c5) → MTRenderer path
- `GFX_NO_OCCLUSION` (0x47265) → QRenderer+0x2e0
- `GFX_NO_PASS_HINTS` (0x33e89) → QRenderer+0x460
- `GFX_NO_UBO` (0x50f14) → ST+0x703; log "shader constants: uniform arrays"
  (jika no-UBO) / "uniform blocks from the stream ring" (jika UBO)

## 3. SLOT 2 (initialize, ST 0x77e7824, 1621L) — DETAIL
1. SDL_GL_CreateContext(*(this+0x45a8)) → simpan di +0x45b0; gagal → log
   "could not create an OpenGL ES 3 context: %s" (0x43153), return 0.
2. Log "startup: context current: %s / %s / %s" (0x50eed) dgn
   glGetString(0x1F00/0x1F01/0x1F02) = GL_VENDOR/GL_RENDERER/GL_VERSION.
3. SDL_GL_GetAttribute(0x1a = SDL_GL_CONTEXT_NO_ERROR); jika context dibuat
   dgn NO_ERROR && renderer BUKAN Adreno (strstr "Adreno" @ 0x397e8, func 0x78497e0=strstr)
   && !getenv("GFX_FORCE_NO_ERROR") → recreate context TANPA NO_ERROR
   (SetAttribute(0x1a,0); fallback SetAttribute(0x12 = MINOR_VERSION, 0));
   log "GL error checking kept on (%s is not Adreno)" (0x3c539).
4. SDL_GL_SetSwapInterval(getenv("GFX_VSYNC") != NULL).
5. Isi blob driverInfo: snprintf(this+0x45b8/+0x45f8/+0x4678, 0x40, "%s",
   glGetString(VENDOR/RENDERER/VERSION) ?: str@0x2bb8d).
6. Init buffer/pool, +0x684 = glGetIntegerv-ish(0x8a34) clamp min 0x10,
   +0x703 = !getenv("GFX_NO_UBO"), log "shader constants: %s". Return 1.

## 4. SLOT 4 (driverInfo) + SHADER CACHE KEY
- ST slot4 = return this+0x45b8; WR slot4 = return this+0x330 (blob sendiri).
- Blob = 3 string 0x40 byte: [0x00]=VENDOR, [0x40]=RENDERER, [0xC0]=VERSION.
- programCacheStart (0x783c028): mutex; cek getenv("GFX_SHADER_CACHE") +
  !getenv("GFX_NO_SHADER_CACHE"); key = "SGLPB3\n" + blob[0] + "|" + blob[0x40]
  + "|" + blob[0xc0] + "|ubo=" + ("0"|"1" via *0x79f60d8) + str@0x47336;
  fopen(path,"r+b") else "w+b" (+log "(new file)" 0x5713c); log
  "gles3: shader cache: %s, %zu saved programs%s" (0x38235) /
  "gles3: shader cache: cannot write %s" (0x36a99).
- Magic cache header: "SGLPB3\n" (0x57134).

## 5. PROGRAM CACHE (0x783c028 start / 0x783d064 get / 0x783d61c put)
- Hash map: bucket array *0x8b01bb8, count *0x8b01bc0 (memory), + second map
  *0x8b01b90/*0x8b01b98 (file-offset map). Entry: [1]=hashLo, [2]=hashHi,
  [3..5]=binary {offset in file, size}, [6..7]=bindings vector (byte*, 3 B/elem).
- programCacheGet(key): cari map; jika ada + file terbuka: fseek(file, offset),
  fread(blob), lalu **slot48(programFromBinary)(this, format, blob, size, bindings, count/3)**;
  sukses → insert ke memory map; jika insert duplikat → **slot35(deleteProgram)(handle)**.
  Count bindings = byte_diff * -0x5555555555555555 (high-mul /3 → binding 3 byte!).
- programCachePut(key, prog, bindings, count): **slot46(getProgramBinary)(this, prog,
  &buffer, &format)**; tulis ke file: key(8B) + format(4B) + count(4B) +
  bindings(3B/elem, loop arg4+3i) + data binary; update map + counter *0x8b01c00.
- sourceKey (0x783bf48): FNV-1a (prime 0x100000001b3): hash string1, string2,
  lalu bindings 3 byte/elem; empty-string seed 0x8a5276090cd77f96 vs non-empty
  0x14650fb0739d0383; final xor 0x9e3779b97f4a7c15.

## 6. ATTRIB BINDING = 3 BYTE (terverifikasi 3 independen)
1. bindAttribs (slot42, 0x77f0c50): func_0x077fded4(&dst, src, src+3*count, count).
2. sourceKey: hash 3 byte/elem (puVar1 = arg3+2; [-2],[-1],[0]; stride 3).
3. programCacheGet: count = bytes/3 (magic 0x5555555555555555).
Field names belum pasti → runtime/gfx/renderer.h: AttribBinding{location,format,usage}
(UNVERIFIED); consumer func_0x077fe490 belum didecompile (kerjakan saat port slot 42).

## 7. SLOT SIGNATURE TERKONFIRMASI (ringkas)
- 2  `bool initialize()` — no-arg caller, return 1/0
- 3  `void releaseGLResources()` — this only; D1 panggil langsung
- 4  `const char* driverInfo()` — blob vendor/renderer/version
- 5  `void getSurfaceSize(int* w, int* h)` — baca +0x470c/+0x4710
- 6  `bool checkSurfaceSize(unsigned w, unsigned h)` — cmp +0x470c/+0x4710/+0x4704
- 7  `void querySurfaceSize(int* w, int* h)` — eglQuerySurface live (P)
- 8  `void endPass()` — ST: occlusion resolve; WR/MT: empty
- 35 `void deleteProgram(unsigned)` — glDeleteProgram+glDeleteProgramPipelines
- 39 `unsigned compileShader(...)` — glCreateShader..glGetShaderInfoLog (argc=5)
- 42 `unsigned bindAttribs(unsigned, const AttribBinding*, int)` — return !=0 sukses
- 44 `unsigned createProgram(unsigned vs, unsigned fs, const AttribBinding*, int)`
- 45 `void linkShaderObjects(uint,uint,const AttribBinding*,int)` — default {p=44; 42(p,..)}
- 46 `bool getProgramBinary(unsigned, ProgramBinary*, unsigned* format)` — 0x8741+glGetProgramBinary
- 47 `unsigned loadProgramBinary(unsigned fmt, const void*, uint64)` — glCreateProgram+glProgramBinary+GL_LINK_STATUS(0x8B82)
- 48 `unsigned programFromBinary(uint, const void*, uint64, const AttribBinding*, int)` — default {p=47; return 42(p,..)}
- 59 `void applyContextState()` — this only (bindContext default clobber x1!); ST: VAO/viewport/depth
- 60 `void bindContext(void*)` — default 0x7807650: tail-call slot 59
- 62 `void slot62()` — glInvalidateFramebuffer
- 64/77/78 default `return 0`; 68/69 default `return 1`; 73/74 default `return nullptr`
- 79/80 default 0x78076c8: `if (job) job->vtable[1](job)` — UploadJob polimorfik!
Ghidra argc lengkap per slot: runtime/gfx/renderer.h (komentar per slot).

## 8. DEFAULT KECIL (perilaku pasti, dari disasm)
- 0x761b2a0 (4B) = `ret` — void empty
- 0x779f4fc (8B) = `mov w0, wzr; ret` — return 0
- 0x77c8454 (8B) = `mov w0, #1; ret` — return 1
- 0x77c88a4 (8B) = `mov x0, xzr; ret` — return nullptr
- 0x7807650 (12B) = tail-call vtable[59] (x1 clobber)
- 0x78076c8 (40B) = `if (job) job->vtable[1](job)`

## 9. Direct3DCreate9 (0x77c826c) + EGL lifecycle
- Direct3DCreate9: log 42B "D3D9: host implementation on OpenGL ES 3.0\n" (0x368be)
  ke *0x79f5e08 (log FILE) jika **0x79f5e00 > 0; lalu `new 0x10`:
  {vtable 0x79f3e08 (IDirect3D9 custom), 0, 1}.
- releaseThreadContext (0x7803f04): TLS per-thread {EGLContext[0], EGLSurface[1],
  EGLDisplay[4], token[0x14]}; __cxa_thread_atexit(0x7803d4c,...); eglMakeCurrent(dpy,0,0,0)
  + eglDestroyContext + eglDestroySurface; global list 0x8b010f0/f8 = array triple
  {display, context, surface} (stride 24B) vs display *0x8b01150; token cmp *0x8b01120
  → func_0x0780441c. Referensi pakai EGL mentah utk lifecycle context ini.

## 10. ARSITEKTUR JALUR PROGRAM (terpetakan penuh, 2026-12-29)
Dependency chain slot 42/44-48 sudah didecompile (func_77fe490.c, func_77fd940.c,
func_77f4934.c di gles_funcs/):

**Entry program = 0x188 byte** (pool di +0xda8 program / +0xdd8 pipeline):
- +0x00: handle program (uint; 0=null; >=0xC0000000 = pipeline pool)
- +0x08: GL program name (glCreateProgram/glLoadProgramBinary result)
- +0x10: pointer array binding (3 byte/elem; disalin oleh slot 42)
- +0x40/+0x44/+0x48/+0x4c/+0x50/+0x54: lokasi uniform lb_vc/lb_pc/lb_vi/lb_pi/lb_vb/lb_pb
- +0x58..+0x6c: ukuran uniform tsb. (glGetActiveUniform)
- +0x88/+0x90/+0x94/+0x98/+0xa0/+0xa4/+0xa8: lokasi lb_srgb/lb_clip/lb_clipW/lb_clipN/lb_bgra/lb_vp/lb_atest
- +0x180/+0x184: lokasi lb_vB/lb_pB (hanya jika flag renderer +0x4703)
- +0xe8/+0x110/+0x128/+0x140/+0x158: vektor/list internal (dibebaskan dtor entri)

**Alur program path:**
1. slot 44 createProgram(vs, fs, bindings, count): glCreateProgram + glAttachShader x2
   + loop key binding (mulai bindings+2, stride 3 — pola hash sourceKey).
2. slot 42 bindAttribs(program, bindings, count): salin array binding (3*count byte,
   func_0x077fded4) → func_0x077fe490 resolve LOKASI UNIFORM light-buffer ke entry
   (glGetUniformLocation per nama lb_*; glGetProgramiv GL_ACTIVE_UNIFORMS=0x8B86 +
   glGetActiveUniform utk ukuran; strncmp "lb_ps_s%d"/"lb_vs_s%d" → func_0x077fe854
   register sampler) → func_0x077fd940 insert entry ke pool → func_0x077f4934 cleanup.
   Return != 0 sukses.
3. slot 46 getProgramBinary(handle, buf, fmt): resolve entry via pool (handle-1)*0x188;
   cek +8 != 0 && +0x5c == 0; glGetProgramiv(0x8741)+glGetProgramBinary; *fmt = format.
4. slot 47 loadProgramBinary(fmt, bin, size): glCreateProgram+glProgramBinary+
   glGetProgramiv(GL_LINK_STATUS 0x8B82); gagal → glDeleteProgram, return 0.
5. slot 35 deleteProgram(h): glDeleteProgram + glDeleteProgramPipelines.
6. default 45/48: {p = 44/47; return 42(p, bindings, count)}.

**Pool allocator (func_0x077fd940, 434L):** free-list 0x188-byte entry;
vector di {base=*arg1, +8=end, +0x10=cap, +0x18=?, +0x20=free-head}; TLS caching
per-thread (tpidr_el0, key *0x79f6388, flag +0x48); grow via func_0x077fe21c;
copy entry via func_0x077fe02c. D1 destructor iterasi pool dgn stride 0x188
(puVar6 - 0x31 int64 = 0x188 byte) memanggil func_0x077f4934 per entry.

**func_0x077f4934 (54L) = dtor entry/objek generik:** bebaskan vektor di
+0x158/+0x140/+0x128/+0x110/+0xe8 (linked list, flag bit0 di +0x10)/+0xd8/+0x28/+8
via operator delete (0x79f6f50 vtable[?]).

**Uniform light-buffer (string terverifikasi):** lb_vB, lb_pB, lb_bgra, lb_vp,
lb_atest, lb_srgb, lb_clip, lb_clipW, lb_clipN, lb_vc, lb_pc, lb_vi, lb_pi,
lb_vb, lb_pb, lb_ps_s%d, lb_vs_s%d. Flag +0x4703 gate lb_vB/lb_pB.

PLT helper (belum di plt_map.json, teridentifikasi dari konteks):
0x784b230=glGetUniformLocation, 0x784b690=glGetProgramiv, 0x784bb10=glGetActiveUniform,
0x784bae0/0x784baf0/0x784bb00=glGetUniform-family (0x8a40), 0x784a230=strncmp-ish,
0x7849700=strchr, 0x78496d0=snprintf, 0x7849870=fwrite-ish, 0x784ac60=operator delete,
0x784ac90=operator new, 0x784a2d0=getenv, 0x78497a0=memset.

## 11. STATUS ROADMAP (update)
1. ✅ Link GLESv3+EGL+z (e501626) + fix link error sisa (8417dc7: dt_* libm wrappers,
   dt_state/dt_screen, base dtor, hapus tabel shim skse_1_9_32 fabrikasi)
2. ✅ Interface 82-slot → `runtime/gfx/renderer.h` (compile-checked: vtable 0x2a0 =
   16 + 82*8; semua slot terdokumentasi + status verifikasi)
3. ⬜ Port GLES3Renderer + QRenderer + MTRenderer dari gles_funcs/*.c
   (mulai dari slot terkonfirmasi: 2,3,35,39,42,44-48; lalu draw/state slots)
4. ⬜ Shader translation: translatePS/VS, generateFFVS/PS, splitFxp, GLSL family
5. ⬜ Texture transcoding: decodeDXT, ASTC transcoders, conv*
6. ⬜ programCache + preloadShaders + readBsa + sourceKey (format file: §5)
7. ⬜ Rebuild B_IDirect3D* bridge di atas QRenderer (ganti jalur dxvk)
8. ⬜ PipelineState struct actual + samePipe (0x77d6aac: cmp field byte-offset
   0x00..0x4c — Ghidra nge-type int64* tapi offset unaligned (0x1d dst) → struct byte-level)