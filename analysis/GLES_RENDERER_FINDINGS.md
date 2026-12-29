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
[64] 0x779f4fc  DEFAULT createOcclusionQuery/createTextureObject/adoptTexture (8L)
[65] 0x761b2a0  DEFAULT empty
[66] 0x77c8454  DEFAULT occlusionLast/occlusionResult (8L)
[67] 0x77f370c  occlusion query mgmt: glGenQueries,glBeginQuery,glEndQuery,glGetQueryObjectuiv (426L)
[68] 0x77f3c4c  getQueryObjectuiv (134L)
[69] 0x77f3e70  ?
[70] 0x77f3ec4  46L
[71] 0x77f3fe8  25L
[72] 0x77f40d0  15L
[73] 0x77f40fc  13L
[74] 0x77f4114  167L
[75] 0x77f4580  24L
[76] 0x77f45fc  8L
[77] 0x77f46b4  ?
[78] 0x77f484c  45L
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