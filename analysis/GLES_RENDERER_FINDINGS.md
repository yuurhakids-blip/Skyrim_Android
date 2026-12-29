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
- 31 `void setVertexDecl(unsigned)` — `this+0xdf8 = arg`
- 32 `void setVertexAttribDesc(unsigned,uint,uint,uint)` — idx<16 store {a,b,c} @+0xe08+idx*12
- 33 `void setVertexState(unsigned,bool)` — `+0xe00=v1; byte +0xe04=v2`
- 34 `unsigned createProgramFromSources(vs,fs,bindings,count)` — tail-call: p=slot41(vs,fs,..); return slot42(p,..)
- 35 `void deleteProgram(unsigned)` — glDeleteProgram + glDeleteProgramPipelines; entry active=0; free-list push handle-1 (mode normal); clear current handle if equal
- 36 `unsigned slot36()` — `return *(u8*)(this+0x2e9) ? *(u32*)(this+0x2ec) : 0`
- 37 `unsigned createProgramSeparate(type,source,bindings,count)` — p=slot39(type,..); return slot40(type,p,..)
- 38 `unsigned createPipeline(vsHandle,fsHandle)` — requires +0x2e9 && both active; entry: program=0,active=1,pipelineFlag(+0x170)=1,vs(+0x174),fs(+0x178),id(+0x17c)=++this+0x2f0; copy VS bindings; ++this+0x2f8; insert pool; **no resolver call**
- 39 `unsigned compileSeparateProgram(type,source,bindings,count)` — glCreateShader(type 0→VERTEX else FRAGMENT); shader source/compile; on fail log "separate %s shader error: %s" (vertex/fragment), source dump gate ≤3; glCreateProgram; **glProgramParameteri(prog, 0x8258/GL_PROGRAM_SEPARABLE, 1)** BEFORE attach; attach; bind "lb_a%d" per binding byte[2]; link; detach+delete shader; on link fail log "separate program link error: %s" + glDeleteProgram, return 0; else return raw GL program name
- 40 `unsigned registerProgram(type,program,bindings,count)` — program==0 → 0; ++this+0x2f4; build entry active=1,pipelineFlag=0; resolveProgramUniforms(0x77fe490); insert pool; return handle. (type ignored by body)
- 41 `unsigned linkProgramFromSources(vs,fs,bindings,count)` — helper (this unused): compile VS+FS via 0x77fe8ec; glCreateProgram; attach both; bind "lb_a%d" per binding byte[2]; **glProgramParameteri(prog, 0x8257/GL_PROGRAM_BINARY_RETRIEVABLE_HINT, 1)**; link; detach+delete BOTH shaders; on link fail log "program link error: %s" + glDeleteProgram, return 0; else return raw GL program
- 42 `unsigned bindAttribs(program,bindings,count)` — program==0 → 0; ++this+0x2fc; build entry active=1,pipelineFlag=0, copy bindings; resolveProgramUniforms; insert pool; return handle
- 43 `unsigned compileShaderObject(type,source)` — compile single; on fail glGetShaderInfoLog(1024), log "preload: %s shader error" (gate ≤7), delete shader, return 0; else return shader
- 44 `unsigned createProgramObjects(vs,fs,bindings,count)` — if !vs||!fs → 0; glCreateProgram; attach vs/fs; bind "lb_a%d" per binding byte[2]; glProgramParameteri(0x8257,1); link; detach both; **does NOT delete shader objects**; on link fail glDeleteProgram, return 0; else return raw GL program
- 45 `unsigned linkShaderObjects(vs,fs,bindings,count)` — DEFAULT WEAK body 0x77f10d0: p=slot44(vs,fs,bindings,count); return slot42(this,p,bindings,count). (returns unsigned)
- 46 `bool getProgramBinary(unsigned, ProgramBinary*, unsigned* format)` — resolve entry (pipeline-range → +0xdd8 vector; else h-1 → +0xda8 vector); require active(+4!=0) && pipelineFlag(+0x170)==0; glGetProgramiv(0x8741); grow buffer; glGetProgramBinary; *format=fmt; return written>0
- 47 `unsigned loadProgramBinary(fmt,binary,size)` — glCreateProgram; glProgramBinary; GL_LINK_STATUS(0x8B82); fail → glDeleteProgram, return 0; else return prog
- 48 `unsigned programFromBinary(fmt,binary,size,bindings,count)` — DEFAULT WEAK body 0x77f1330: p=slot47(fmt,binary,size); return slot42(this,p,bindings,count)
- 49 `void useProgram(handle)` — resolve entry; valid&&active → this+0xdfc=handle else 0; then applyCurrentProgram(0x77fe9e0)
- 50 `void setUniform4fv(name,values,count)` — resolve current (+0xdfc); valid && pipelineFlag==0; lookup name in entry+0xd8 unordered_map<string,int>; miss → glGetUniformLocation + insert; loc>=0 → glUniform4fv(loc,count,values). (NO active check; currentHandle only ever set for active entries)
- 51 `void setFloatConstants(type,reg,values,count)` — limit type?0xe0:0x100; reg>=limit||count==0 return; clamp count; dst=this+(type?0x1000:0)+reg*16+0xedc; memcmp equal → ++this+0x230 return; else memcpy; ++this+(type?4:0)+0x4268; minDirty=this+(type?4:0)+0x67c=min(minDirty,reg*16); epoch64=++this+0x2ee0; regStamp=this+(type?0x800:0)+0x2ee8+reg*8=epoch; blockStamp=this+(type?0x80:0)+0x3ee8+(reg>>4)*8=epoch
- 52 `void setBoolConstants(type,reg,values,count)` — reg>15 return; clamp 16-reg; memcpy count*16 → this+(type?0x100:0)+reg*16+0x3fe8; ++this+(type?0xc:0x8)+0x4268 (+0x4270 VS / +0x4274 PS)
- 53 `void setIntConstants(type,reg,values,count)` — reg>15 return; clamp 16-reg; memcpy count*4 → this+(type?0x40:0)+reg*4+0x41e8; ++this+(type?0x14:0x10)+0x4268 (+0x4278 VS / +0x427c PS)
- 54 `void draw(mode,first,count)` — flushTextureState(0x77ff544); count==0||no entry → return; applyVertexAttributes(0x77ffd50); postApplyProgram(0x77ffbc4); prim/n mapping: 1→(0,count),2→(1,count*2),3→(3,count+1),4→(4,count*3),5→(5,count+2),6→(6,count+2),default→(4,count+2); recordDraw(0x7800398); glDrawArrays(prim,first,n)
- 59 `void applyContextState()` — this only (bindContext default clobber x1!); ST: VAO/viewport/depth
- 60 `void bindContext(void*)` — default 0x7807650: tail-call slot 59
- 62 `void slot62()` — glInvalidateFramebuffer
- 64/77/78 default `return 0`; 68/69 default `return 1`; 73/74 default `return nullptr`
- 76 `void slot76()` — set pipelineMode(+0xdf0)=1, +0xda0=1, +0xd50=1, +0x900=1 (enables secondary pipeline pool)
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
Dependency chain slot 31-54+76 sudah didecompile/dianalisis (dis_*.txt di tmp/opencode):

**Entry program = 0x188 byte** (pool utama +0xda8 / pipeline sekunder +0xdd8):
- +0x00: GL program name (0 = null; handle-1 index utama, 0x40000000+idx pipeline)
- +0x04: active (bool)
- +0x08: vector<AttribBinding> (3 byte/elem: {b0,b1,location}; location=b[2])
- +0x20: int32 -1 (unknown)
- +0x40/+0x44/+0x48/+0x4c/+0x50/+0x54: lokasi uniform lb_vc/lb_pc/lb_vi/lb_pi/lb_vb/lb_pb
- +0x58..+0x6c: ukuran uniform tsb. (glGetActiveUniform)
- +0x80: field (packed dengan srgb)
- +0x88/+0x90/+0x94/+0x98/+0xa0/+0xa4/+0xa8: lokasi lb_srgb/lb_clip/lb_clipW/lb_clipN/lb_bgra/lb_vp/lb_atest
- +0xc0/+0xc4..: float konstanta default (0.0f, -1.0f×4)
- +0xd0: float field (disalin oleh slot 38)
- +0xd8: unordered_map<string,int> cache lokasi uniform (nama→loc)
- +0xf8/+0x100: float field (1.0f / 0.0f)
- +0x110/+0x128/+0x140/+0x158: vektor internal kosong (diset null dtor)
- +0x170: pipeline flag (bool)
- +0x174/+0x178: stage handle vs / fs (pipeline entry)
- +0x17c: pipeline id (uint; ++this+0x2f0)
- +0x180/+0x184: ukuran UBO lb_vB/lb_pB (hanya jika flag renderer +0x4703)

**Alur program path (slot):**
1. slot 44 createProgram(vs, fs, bindings, count): glCreateProgram + glAttachShader(vs,fs)
   + loop i<count: snprintf("lb_a%d", bindings[i].location); glBindAttribLocation(prog, bindings[i].location, name);
   glProgramParameteri(prog, 0x8257/RETRIEVABLE_HINT, 1); glLinkProgram; glDetachShader x2;
   **tidak** delete shader objek (pemanggil pemilik); on link fail: glDeleteProgram, return 0; else return raw GL program.
2. slot 41 linkProgramFromSources(vsSource,fsSource,bindings,count): compileSeparateShader(VS) + compileSeparateShader(FS)
   (0x77fe8ec: glCreateShader/ShaderSource/CompileShader/GetShaderiv; on fail glGetShaderInfoLog(2048),
   log "%s shader error (sh %u): %s", optional source dump gate ≤7, delete shader, return 0);
   glCreateProgram; attach VS+FS; bind "lb_a%d" per binding byte[2]; glProgramParameteri(0x8257,1);
   glLinkProgram; detach+delete BOTH shaders; on fail log "program link error: %s" + glDeleteProgram, return 0; else return raw GL program.
3. slot 39 compileSeparateProgram(type,source,bindings,count): requires +0x2e9!=0.
   type 0→GL_VERTEX_SHADER(0x8b31) else GL_FRAGMENT_SHADER(0x8b30); compile shader (logs
   "separate %s shader error: %s", vertex/fragment, source dump gate ≤3);
   glCreateProgram; **glProgramParameteri(prog, 0x8258/GL_PROGRAM_SEPARABLE, 1)** before attach;
   attach; bind "lb_a%d" per binding byte[2]; link; detach+delete shader; on link fail log
   "separate program link error: %s" + glDeleteProgram, return 0; else return raw GL program name.
4. slot 43 compileShaderObject(type,source): single shader compile; on fail glGetShaderInfoLog(1024),
   log "preload: %s shader error" (gate ≤7), delete shader, return 0; else return shader.
5. slot 40 registerProgram(type,program,bindings,count): program==0→0; ++this+0x2f4; entry active=1,pipelineFlag=0,
   bindings copy, resolveProgramUniforms(0x77fe490), insert pool; return handle.
6. slot 42 bindAttribs(program,bindings,count): program==0→0; ++this+0x2fc; entry active=1,pipelineFlag=0,
   copy bindings, resolveProgramUniforms, insert pool; return handle.
7. slot 37 createProgramSeparate(type,source,bindings,count): p=slot39(type,..); return slot40(type,p,..).
8. slot 34 createProgramFromSources(vs,fs,bindings,count): p=slot41(vs,fs,..); return slot42(p,..).
9. slot 38 createPipeline(vsHandle,fsHandle): requires +0x2e9 && both entries active; entry program=0,active=1,
   pipelineFlag=1,vs=+0x174,fs=+0x178,id=++this+0x2f0,copy VS bindings,++this+0x2f8; insert pool; return handle.
   **no resolver call**; +0xc0=0.0f/+0xf8=1.0f field set.
10. slot 35 deleteProgram(handle): resolve entry; pipeline→erase pipeline-cache node+glDeleteProgramPipelines;
    else glDeleteProgram; active=0; free-list push handle-1 (mode normal); clear current handle if equal.
11. slot 46 getProgramBinary(handle,buf,fmt): resolve entry; active && !pipelineFlag; glGetProgramiv(0x8741);
    grow buffer; glGetProgramBinary; *format=fmt; return written>0.
12. slot 47 loadProgramBinary(fmt,bin,size): glCreateProgram+glProgramBinary+GL_LINK_STATUS(0x8B82);
    fail → glDeleteProgram, return 0; else return prog.
13. default slot45 linkShaderObjects(vs,fs,bindings,count): p=slot44(vs,fs,bindings,count); return slot42(this,p,bindings,count). (WEAK body 0x77f10d0, returns unsigned)
14. default slot48 programFromBinary(fmt,bin,size,bindings,count): p=slot47(fmt,bin,size); return slot42(this,p,bindings,count). (WEAK body 0x77f1330)

**resolveProgramUniforms (0x77fe490):** jika flag +0x4703: glGetUniformBlockIndex("lb_vB")→glGetActiveUniformBlockiv(0x8a40,size)→glUniformBlockBinding(idx,0) → entry+0x180; "lb_pB"→binding 1 → entry+0x184.
glGetUniformLocation lb_bgra→+0xa0, lb_vp→+0xa4, lb_atest→+0xa8, lb_srgb→+0x88, lb_clip→+0x90, lb_clipW→+0x94, lb_clipN→+0x98.
glGetProgramiv(0x8B86)+loop glGetActiveUniform: strip '['; match 5-char prefix:
lb_vc→loc+0x40/size+0x58, lb_pc→+0x44/+0x5c, lb_vi→+0x48/+0x60, lb_pi→+0x4c/+0x64, lb_vb→+0x50/+0x68, lb_pb→+0x54/+0x6c;
sscanf "lb_ps_s%d"→setSampler(slot), "lb_vs_s%d"→setSampler(slot+0x10).

**setSamplerUniform (0x77fe854):** loc<0 return; if flag +0x2e8 → glProgramUniform1i(entry->program,loc,slot);
else glGetIntegerv(0x8B8d); glUseProgram(entry->prog) if different; glUniform1i(loc,slot); restore original.

**applyCurrentProgram (0x77fe9e0):** resolve current handle (+0xdfc); valid&&active: if !pipelineFlag → glUseProgram(entry->program) if != cached(+0x668); cache=entry->program. If pipeline → glUseProgram(0); cached=0; pipeline cache lookup (this+0x830 map id→GL pipe name); miss → glGenProgramPipelines(1); resolve vs(+0x174)/fs(+0x178) entries; glUseProgramStages(pipe,1,vsProg)/(pipe,2,fsProg); save map; glBindProgramPipeline(pipe). Invalid → glUseProgram(0), cached=0.

**Pool allocator (0x77fd940):** mode pipeline(+0xdf0) → push ke vektor sekunder +0xdd8, return 0x40000000+(count-1). Mode normal: pop free-list (+0xdc0) atau push utama +0xda8, return 1-based index. TLS forced-slot override (tpidr_el0, key *0x79f6388, flag +0x48): place at programs_[next-1], force mode=1, return next; zeroed on use.

**func_0x077fd940 grow via func_0x077fe21c; copy entry via func_0x077fe02c.**
**func_0x077f4934 (entry dtor):** free vectors +0x158/+0x140/+0x128/+0x110/+0xe8/+0xd8/+0x28/+0x08 via operator delete.

**Uniform light-buffer (string terverifikasi):** lb_vB, lb_pB, lb_bgra, lb_vp,
lb_atest, lb_srgb, lb_clip, lb_clipW, lb_clipN, lb_vc, lb_pc, lb_vi, lb_pi,
lb_vb, lb_pb, lb_ps_s%d, lb_vs_s%d, lb_a%d. Flag +0x4703 gate lb_vB/lb_pB.

**Log string (terverifikasi):** "separate %s shader error: %s" (0x3518a), "separate program link error: %s" (0x52b11),
"program link error: %s" (0x3afc1), "%s shader error (sh %u): %s" (0x4cd8f),
"---- source ----\n%s\n---- end ----" (0x43187), "preload: %s shader error" (0x5b6b4),
"draw with no program bound (skipped)" (0x5b6d1), "vertex" (0x5452f), "fragment" (0x2d475),
"GFX_BILINEAR" (0x54ced), "gles3: " prefix (0x31b24).

**Counter/flag renderer:** +0x2e8 flag glProgramUniform1i; +0x2e9 flag separate shader pipeline support;
+0x2ec separate limit (slot36); +0x4703 flag UBO; +0x4701 flag aniso; +0x2f0 pipeline id counter;
+0x2f4 program register counter; +0x2f8 pipeline create counter; +0x2fc bind program counter;
+0xdfc current handle; +0x668 cached GL program (-1 none); +0xed8 warned-no-program flag;
+0xdf8 vertex decl handle; +0xe00/+0xe04 vertex state; +0xe08[16] attr desc 12B; +0xedc float consts base;
+0x1edc PS consts; +0x3fe8 bool consts; +0x41e8 int consts; +0x4268/0x426c float dirty count VS/PS;
+0x4270/0x4274 bool VS/PS; +0x4278/0x427c int VS/PS; +0x67c/0x680 minDirty; +0x230 float-const-same counter;
+0x2ee0 epoch64; +0x2ee8/+0x36e8 reg stamps; +0x3ee8/+0x3f68 block stamps; +0x900/+0xda0/+0xd50 flags (slot76).

PLT helper (belum di plt_map.json, teridentifikasi dari konteks):
0x784b230=glGetUniformLocation, 0x784b690=glGetProgramiv, 0x784bb10=glGetActiveUniform,
0x784bae0/0x784baf0/0x784bb00=glGetUniform-family (0x8a40), 0x784a230=sscanf, 0x7849700=strchr,
0x78496d0=snprintf, 0x784a2d0=getenv, 0x78497a0=memset, 0x7849610=memcpy, 0x7849a50=memcmp,
0x784ac60=operator delete, 0x784ac90=operator new, 0x7844f00=atomic fetch-add (log counter dump ≤8),
0x77f4a88=gfxLog("gles3: "+vfprintf+"\n").

## 11. STATUS ROADMAP (update)
1. ✅ Link GLESv3+EGL+z (e501626) + fix link error sisa (8417dc7: dt_* libm wrappers,
   dt_state/dt_screen, base dtor, hapus tabel shim skse_1_9_32 fabrikasi)
2. ✅ Interface 82-slot → `runtime/gfx/renderer.h` (compile-checked: vtable 0x2a0 =
   16 + 82*8; semua slot terdokumentasi + status verifikasi)
3. ✅ Port GLES3Renderer program/pipeline path → `runtime/gfx/gles3_renderer.{h,cpp}`
   (f47d482): slot 31-54 + slot 76 diimplementasikan 1:1 dari disassembly libmain.so;
   QRenderer/MTRenderer wrapper masih belum dikerjakan (roadmap lanjutan).
   - Selesai: pool insert/resolve (normal 1-based vs pipeline 0x40000000+idx,
     free-list, TLS forced-slot), compileSeparateShader (0x77fe8ec),
     resolveProgramUniforms (0x77fe490), setSamplerUniform (0x77fe854),
     applyCurrentProgram (0x77fe9e0, pipeline cache + glUseProgramStages VS=1/FS=2),
     slot31-33 (vertex decl/attrib/state), slot34/35/36/37/38/39/40/41/42/43/44,
     slot45/48 (Renderer default weak), slot46/47, slot49/50/51/52/53/54,
     slot76 (enable pipeline pool).
   - Belum (TODO-PORT, ditandai di kode): applyDrawState (0x78007d4),
     syncFramebufferState (0x77f9c88), applyVertexAttributes (0x77ffd50),
     postApplyProgram (0x77ffbc4, partially), flushTextureState per-unit loop,
     syncRasterState skeleton, draw command tracker (0x7800398 partially),
     0x77f6ba8/0x77f68e8/0x77f5660/0x77f648c, 0x77f9b20 (raster cap sync).
4. ⬜ Shader translation: translatePS/VS, generateFFVS/PS, splitFxp, GLSL family
5. ⬜ Texture transcoding: decodeDXT, ASTC transcoders, conv*
6. ⬜ programCache + preloadShaders + readBsa + sourceKey (format file: §5)
7. ⬜ Rebuild B_IDirect3D* bridge di atas QRenderer (ganti jalur dxvk)
8. ⬜ PipelineState struct actual + samePipe (0x77d6aac: cmp field byte-offset
   0x00..0x4c — Ghidra nge-type int64* tapi offset unaligned (0x1d dst) → struct byte-level)