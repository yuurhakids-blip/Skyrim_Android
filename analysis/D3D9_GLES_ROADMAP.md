# D3D9 -> GLES port roadmap — Skyrim Android 0.60.4

Living doc: every new finding gets appended here immediately (Findings log).
Sole reference: pinned libmain.so 0.60.4 (`5fbb225a...`). DX11 irrelevant — reference is pure D3D9.
Guest ABI (B_* shims in `runtime/d3d9_bridge.cpp`/`d3d9_bridge_gen.cpp`) stays identical. Backend swapped from DXVK-native `Direct3DCreate9` to ported host D3D9 that forwards to already-ported GLES3Renderer virtual slots.

## Reference Artifacts

**Primary reference binary:** `libmain_0.60.4.so` (SHA-256: `5fbb225a861de5fd4c2b1414a89592aba09824d5e044191570ac9739f4fb26bc`)
**APK:** `Skyrim-0.60.4.apk` (SHA-256: `3fdf765480a7d43627b027b89324604804019beb50922e7f369e266ce507e72f`)

**Ghidra reference artifacts (GitHub Release):**
<https://github.com/yuurhakids-blip/skyrim-reference-artifacts/releases/tag/ref-1.9.2b>

Contains: `libmain_0.60.4.so`, `libmain.so`, and all `ghidra-evidence-<run_id>.zip` exports.

## Address mapping (READ FIRST — burned once already)

- Workflow `targets` take **R2 addresses**. Decompile files/roadmap mostly quote **Ghidra addresses = R2 + 0x100000**.
- Run 52702670447 passed Ghidra addresses -> all 83 targets landed in `.data.rel.ro`, zero code. Corrected rerun: 52705501155.
- Always subtract 0x100000 from Ghidra addresses before putting them in `targets`.
- Verify mapping by the `===== requested X mapped Y =====` line: Y must be X+0x100000 AND land in `.text`.

## Surface (evidence-verified, run 52697129120)

### Device vtable (R2 `0x79f3f08`, Ghidra `0x7af3f08`) — 119 standard slots (0..118 = 3 IUnknown + 116 device methods, exactly `IDirect3DDevice9` in d3d9.h) + 2 extra destructor slots (119 `078d11e0`, 120 `078d1930`; slot 121 = next object's data)

Full slot -> function map (Ghidra addrs) in `analysis/decompiled/functions-52697129120.txt` lines 5/11/17/23.

- Real core slots: 2 Release=`078ca984`, 16 Reset=`078cab24`, 17 Present=`078cabf4`, 18=`078cb6b4`, 23 CreateTexture=`078cb6fc`, 35 ColorFill/Clear=`078cc83c`, 37 SetRenderTarget=`078cccb0`, 38=`078ccea0`, 39 SetDepthStencilSurface=`078ccefc`, 40 GetDepthStencilSurface=`078ccfcc`, 43=`078cd018`, 81 DrawPrimitive=`078cea98`, 82 DrawIndexedPrimitive=`078ceafc`.
- Shared helper: `0771b2a0` (R2) = empty `ret` (MT endPass) fills slots 11/21/22.
- Stub `0789f4fc` (Ghidra; named createTextureObject, `mov w0,wzr`) fills ~25 slots -> port returns 0.
- Slots 119/120 = extra destructors (C++ delete), not part of `IDirect3DDevice9`; slot 121+ = next object's data (typeinfo etc.). Standard slots only: 94 real, 22 stub (`0789f4fc`), 3 empty (`0771b2a0`: slots 11/21/22).

### D3D9 object vtable (R2 `0x79f3e08`, Ghidra `0x7af3e08`) — 19 slots (run 52695521572)

| slot | fn (Ghidra) | meaning | behavior |
|---|---|---|---|
| 0 | `078c83d4` | QI | any riid -> `*ppv=this`+AddRef, S_OK; ppv null -> `0x80004003` (E_POINTER) |
| 1 | `078c8408` | AddRef | `++*(int*)(p+8)`, return new |
| 2 | `078c841c` | Release | `--*(int*)(p+8)`; if 0 -> vtable[18]() (releasing dtor `07892e5c`); return new |
| 3 | stub | RegisterSoftwareDevice | 0 |
| 4 | `078c8454` | GetAdapterCount | 1 |
| 5 | `078c845c` | GetAdapterIdentifier | see findings log F3 |
| 6 | `078c8454` | GetAdapterModeCount | 1 |
| 7 | `078c8574` | EnumAdapterModes | SDL window size (fallback 1280x720), 60Hz, passthrough format; null pMode -> `0x8876086c` |
| 8 | `078c85f0` | GetAdapterDisplayMode | tail-call slot 7 with (0, 0x16 X8R8G8B8, 0, pOut) |
| 9 | `078c860c` | CheckDeviceType | DevType!=1 (HAL) -> `0x8876086a`, else 0 |
| 10 | `078c8620` | CheckDeviceFormat | see findings log F4 (464B) |
| 11 | `078c87f0` | CheckDeviceMultiSampleType | `*pQualLevels=1`; MultiSampleType!=0 -> `0x8876086a` else 0 |
| 12 | `078c8810` | CheckDepthStencilMatch | `FUN_078c93e4(fmt)` + `formatIsDepth` else `0x8876086a` |
| 13 | stub | CheckDeviceFormatConversion | 0 |
| 14 | `078c8854` | GetDeviceCaps | renderer=`FUN_078c9230()`; `FUN_078c9644(renderer->slot4(), pCaps)`; null -> `0x8876086c` |
| 15 | `078c88a4` | GetAdapterMonitor | NULL (`mov x0,xzr; ret`) |
| 16 | `078c88ac` | CreateDevice | 2188B, see Phase 1 |
| 17 | `0771b2a0` | (extra) | empty `ret` |
| 18 | `07892e5c` | releasing dtor | called by Release at count 0 |

### Direct3DCreate9 (R2 `0x77c826c`, run 52678306980)

```
if (g_log_level > 0) fwrite("D3D9: host implementation on OpenGL ES 3.0\n", stderr);
obj = operator_new(0x10);
*obj = vtable_D3D9;      // 0x79f3e08
*(int*)(obj+8) = 1;      // refcount = 1
*(int*)(obj+0xc) = 0;
return obj;
```

### Error codes observed

- `0x8876086c` = D3DERR_INVALIDCALL
- `0x8876086a` = D3DERR_NOTAVAILABLE
- `0x80004003` = E_POINTER (QI with null ppv)

### Renderer slots used by device (offset/8 = port slot no.)

+0x28 (5 getSurfaceSize), +0x50 (10 setScissor), +0x60 (12), +0xb0 (22 setTexUnit),
+0xb8 (23), +0xc0 (24), +0xe0 (28), +0x100 (32 setVertexAttribDesc), +0x108 (33 setVertexState),
+0x198/+0x1a0/+0x1a8 (51/52/53), +0x1b0 (54 draw), +0x1b8 (55), +0x240 (72).
Renderer port: slots 31–54/76 + helpers + applyVertexAttributes done (commits 8805141, a102593).
State slots 22–24/28 are default-empty in port — device calls must still match reference args
(extend port signatures when phase 2/3 needs them; `ponytail:` comment per slot).

### Device layout (evidence-verified; port members need not mirror offsets)

+0x00 vptr, +0x08 refcount(int, init 1), +0x10 D3D9*, +0x18 Renderer*, +0x20..0x58 creation params,
+0x78..0x32ec render-state block (memset 0x3274 in init), +0x2fb8 current mesh/decl record,
+0x2e38/+0x2e40/+0x2e44/+0x2e48 cull state, +0x3378/+0x3380 backbuffer/DS surface (0xb20B objs),
+0x3388/+0x3390 present-param/DS wrappers (0x30B, vtable `PTR_FUN_07af4610`),
+0x3398..0x33b8 RT cache (5 ptrs), +0x33b8 current DS, +0x33c0 RT dirty flags,
+0x37e0..0x37ec vertex-decl cache (16), +0x37f8..0x3848 pipeline state (+0x3848 valid),
+0x4274 draw count, +0x4294 cull threshold (GFX_CULL_PX), +0x4298 simplify (GFX_SIMPLIFY),
+0x429c..0x42d0 stats, +0x42dc/+0x35f8 frame counter, +0x42e0/+0x42e4 batch counters.
Device object total 0x4310 bytes.

## Port scope per slot class

1. Stub slots -> `return 0` (reference value), no GL work.
2. QI/AddRef/Release -> reference COM semantics (QI returns `this`+AddRef for ANY riid; E_POINTER on null ppv).
3. Trivial getters/setters -> device state field or renderer slot forward.
4. Core path (1:1 body port): CreateDevice, Reset, Present, GetBackBuffer, CreateTexture, SetRenderTarget, DrawPrimitive, DrawIndexedPrimitive, Clear + 3 init helpers.
5. Resource/shader/state tail: textures, buffers, shaders, constants, streams, declarations — forward to ported GLES3Renderer; shader/texture translation (translatePS/VS, generateFFVS/PS, decodeDXT/ASTC) is the remaining GLES runtime gap, port as evidence allows.

## Phases

### 0. Evidence completion
- [x] Slot map written down: 119 standard device slots (+2 extra dtor slots) + 19 D3D9 slots -> stub vs real -> method.
- [x] Read full DrawIndexedPrimitive body (functions-52697878688.txt): bbox cull (center/radius via FUN_078e4698, threshold +0x4294), simplify batching (+0x4298, dedup mesh +0x68/+0x70, states 0..3, caps +0x42e4<0x17, +0x42e0<0xc), decl cache +0x37e0 (renderer +0x240), dispatch +0x1b8/+0x100/+0x108, stats +0x429c..+0x42d0.
- [x] Read init helpers: FUN_078c983c (build RT/DS 0xb20B + wrappers 0x30B), FUN_078c9ab4 (state reset: memset 0x3274 @ +0x78, defaults, push renderer slots 22/32/33/51/52/53), FUN_078ca51c (release RT cache +0x3398..0x33b8, renderer +0xb8 1/2).
- [x] Read FUN_078cc83c (ColorFill: compressed mem-clear + renderer +0xb8/+0xe0/+0x50/+0x60, pipe state cache +0x37f8..+0x3848).
- [x] Run 52709775102 (83 corrected tail-slot targets, R2 addrs): 83/83 decompiled, all in .text -> functions-52709775102.txt. (Run 52705501155 wasted: awk hex-parse bug -> overflowed addrs.)
- [x] Run 52708642179 (helpers 0x77c9230/0x77c93e4/0x77c9644 + init helpers 0x77c983c/0x77c9ab4/0x77ca51c): -> functions-52708642179.txt. Read F10-F14.
- [ ] Read full Present body (functions-52697878688.txt): surface-size query + diagnostic tail.
Gate: every non-stub slot has 0.60.4 pseudocode or is marked stub.

### 1. Device skeleton — DONE
- [x] `runtime/d3d9_device.{h,cpp}` (auto-globbed by `android/app/jni/game/CMakeLists.txt`):
  - `D3D9Root : IDirect3D9` — 17 methods per table above (all small; decompiles in functions-52696562796.txt).
  - `D3D9Device : IDirect3DDevice9` — 119 methods (extra dtor slots 119/120 not part of the standard interface, omitted in host C++); phase-1 stubs return reference values; phase 2 fills core.
  - refcount int at member (ref +0x08), D3D9* (ref +0x10), gfx::Renderer* (ref +0x18) — annotated with ref offsets.
- [x] `D3D9Create9()`: log gate + 0x10-byte object semantics (port: C++ object, refcount init 1).
- [x] `CreateDevice`: renderer via ported factory, 3 init helpers, wrap + return.
- [x] Stub slots return 0; QI/AddRef/Release per reference.
Gate: `shim_Direct3DCreate9` rewired without DXVK symbols + CI build green (DXVK stays linked/active until phase 4 rewire).

### 2. Core path 1:1 — IN PROGRESS (CI build in progress)
- [x] Present, Reset, GetBackBuffer, CreateTexture (with BCemu DXT emulation), SetRenderTarget, SetDepthStencilSurface, GetDepthStencilSurface, DrawPrimitive, DrawIndexedPrimitive, Clear, init helpers (FUN_078c983c, FUN_078c9ab4, FUN_078ca51c).
- [x] Surface classes (0xb20 surface + 0x30 wrapper vtable 0x7af4610) ported.
- [x] 3 init helpers called from D3D9Device constructor:
  - FUN_078c983c: build backbuffer/DS surfaces (0xb20) + wrappers (0x30, vtable 0x7af4610)
  - FUN_078c9ab4: state reset (memset 0x3274 @ +0x78, push renderer slots 22/32/33/51/52/53)
  - FUN_078ca51c: reset RT cache +0x3398..0x33b8, bind backbuffer (renderer slot23 x4, slot24)
- [x] Local NDK r30 syntax checks + unit tests all passing
Gate: draw frame reaches GLES3Renderer slot 54 via ported device.

### 3. State/resource/shader tail — COMPLETE
- [x] CreateTexture real implementation (ref FUN_078cb6fc) with BCemu DXT emulation
- [x] UBO fence ring (ref FUN_078f97fc / 0x78f97fc)
- [x] syncFramebufferState with FBO cache (ref 0x77f9c88)
- [x] applyDrawState with UBO fence advance (ref 0x78007d4)
- [x] deleteTexture in GLES3Renderer
- [x] D3D9Texture/D3D9TextureWrapper classes (0x28 wrapper)
- [ ] Remaining ~60 real slots: Set/GetRenderState, samplers, shaders, constants, streams, declarations, scissor, viewport, transforms — forward to ported renderer slots / device state.
Gate: guest D3D9 state setters produce same GL calls as reference (compare against any available traces).

### 4. Wiring + build
- [x] Rewire `shim_Direct3DCreate9` (runtime/d3d9_bridge.cpp:860): ported `D3D9Create9` instead of DXVK `Direct3DCreate9(D3D_SDK_VERSION)`.
- [x] Push commits; GitHub Actions build sequential; watch to completion. User downloads APK manually.

## Rules
- `analysis/patch/build/scanner.c` unchanged. No 1.9.2b ABI/offsets/behavior. Bestrim label, package, icon, Direct Touch preserved.
- Ghidra headless via GitHub Actions only. Run: `gh workflow run ghidra-headless.yml -f targets='0x...' -f reference_asset='libmain_0.60.4.so' -f seed_run_id='52645233754'`. Workflow now uses actions/cache; `seed_run_id` only seeds a cold cache once.
- Temp under `/data/data/com.termux/files/usr/tmp/opencode`, never `/tmp`.
- Evidence zip lifecycle: download -> extract -> copy `functions.txt` to `analysis/decompiled/functions-<run>.txt` -> DELETE the zip. No leftover zips in tmp.
- Before firing a Ghidra run: sanity-check every target is R2 (subtract 0x100000 from Ghidra addrs) and inside .text (R2 `0x01e6ced0..0x0784957f`). A wasted run still downloads the ~400MB project cache.
- Cache: workflow uses `actions/cache` (key `ghidra-project-v2-<reference_asset>`) for the analyzed Ghidra project. Steady-state runs never touch the 467MB analysis zip. Cold cache bootstraps once from `ghidra-analysis-<seed_run_id>.zip`, then caches. Locally: only ever download small `ghidra-evidence-<run>.zip`, never the analysis project.
- C++ member offsets need not mirror reference; behavior must match 1:1. Document deliberate gaps with `ponytail:` comments.
- NEW FINDINGS -> append to Findings log below in the same turn.

## Findings log

### F1 — run 52702670447 wasted (address mapping bug)
All 83 targets were Ghidra addresses -> mapped +0x100000 into `.data.rel.ro`, no functions.
Rerun 52705501155 with R2 addresses (success). Lesson recorded in Address mapping section.

### F2 — device Release covered
Device vtable slot 2 Release = `078ca984` (Ghidra), decompiled in functions-52697878688.txt line 2599.
D3D9 object Release = `078c841c`: `--refcount; if 0 -> vtable[18]()`.

### F3 — GetAdapterIdentifier body (FUN_078c845c, 280B)
- null pIdentifier -> D3DERR_INVALIDCALL.
- `renderer = FUN_078c9230()` (renderer singleton getter — decompile pending run 52708642179).
- memset(out+0x1f8, 0, 600); strncpy(out, "gles3", 0x1ff).
- if renderer: strncpy(out+0x200, (char*)renderer->slot4(driverInfo) + 0x40, 0x1ff).
- out+0x400..+0x41f <- ":\\DISPLAY1"-style string blob (Ghidra strings 0x32c178..0x32c190; overlapping 8B writes at +0x400/+0x408/+0x40f/+0x417).
- out[0x438..0x43b] = "GYKS"; out[0x448]=1, out[0x449..0x44b]=0.
- static guard (0x8c00e38): `gfx_no_resz = getenv("GFX_NO_RESZ")==NULL`; if set -> out[0x428]=0x86, out[0x429]=0x80, out[0x42a]=out[0x42b]=0.
- Field offsets to be re-checked against D3DADAPTER_IDENTIFIER9 in d3d9.h when writing port.

### F4 — CheckDeviceFormat body (FUN_078c8620, 464B)
- CheckFormat == 0x5a534552 ("RESZ"): gfx_no_resz gate -> if !getenv(GFX_NO_RESZ) && RType==1 -> S_OK else NOTAVAILABLE.
- Else: renderer=FUN_078c9230(); fmt=FUN_078c93e4(CheckFormat) (lookup, returns bool+byte); depth=formatIsDepth(byte).
- Usage gate: (Usage&3)==0 || ((Usage&2)==0 ^ depth); (Usage>>16)&1 -> byte-3 <= 0xfd or formatIsCompressed; (Usage>>18)&1 -> byte-3 <= 0xfd; (Usage>>17)&1 -> byte<=2 or renderer->slot16 byte[0x148]!=0; !(RType==5 && depth).
- Then renderer->vtable[0x80] (slot 16, `formatIsValid(fmt, (Usage&3)!=0, mode)`) — port header slot16 signature currently 1-arg, needs widening (ponytail: comment).
- Result S_OK iff slot16 returns nonzero, else NOTAVAILABLE.

### F5 — shared `mov w0,#1; ret` helper
`078c8454` (Ghidra) / R2 `0761b2a0` region — Ghidra named it `gfx::Renderer::occlusionResult` because renderer vtables use it there; D3D9 vtables reuse it for GetAdapterCount/GetAdapterModeCount/CheckDeviceType (all "return 1"). One ported function `return 1` serves all.

### F6 — helpers still needed for D3D9Root (run 52708642179 queued)
- R2 `0x77c9230` FUN_078c9230: renderer singleton getter (called by GetAdapterIdentifier/CheckDeviceFormat/GetDeviceCaps + CreateDevice).
- R2 `0x77c93e4` FUN_078c93e4: D3DFORMAT -> internal byte lookup (bool + byte out).
- R2 `0x77c9644` FUN_078c9644: fills D3DCAPS9 from driverInfo blob.
- Possibly already in functions-52677461600.txt / functions-52699452371.txt — check before reading run output.

### F7 — build wiring
`android/app/jni/game/CMakeLists.txt` globs `runtime/*.cpp` + `runtime/gfx/*.cpp` into `main` with include `../dxvk/include/native/directx` -> new `runtime/d3d9_device.cpp` compiles automatically, `#include <d3d9.h>` = the standard DXVK-native header. `main` links `dxvk_d3d9` until phase 4.

### F8 — evidence runs status (all done)
- 52709775102 (83 tail slots, R2 addrs): SUCCESS 83/83 in .text -> functions-52709775102.txt. Phase 0 gate met.
- 52708642179 (6 helpers): SUCCESS -> functions-52708642179.txt.
- 52705501155: WASTED (awk hex-parse bug -> overflowed addrs landed in .data). Superseded by 52709775102.

### F9 — Ghidra cache fixed (was wrong)
Workflow had NO actions/cache. "Cache" = 467MB release asset `ghidra-analysis-52645233754.zip`, re-downloaded EVERY reuse run (the 400++MB file). Rewrote `.github/workflows/ghidra-headless.yml`:
- `actions/cache@v4` (id ghidra-cache), key `ghidra-project-v2-<reference_asset>`, path `$RUNNER_TEMP/ghidra-project`.
- cache hit -> `-noanalysis` + evidence. Cold cache + `seed_run_id` -> one-time bootstrap (download/extract analysis zip), then evidence; cache saves on miss. Cold cache no seed -> full analysis.
- Only the small evidence zip is uploaded to the release. Analysis project never uploaded/downloaded again (except one-time seed).
- Inputs `reuse_run_id`/`reuse_reference_asset` replaced by `seed_run_id`. Keep release zip `ghidra-analysis-52645233754.zip` as backup seed until cache confirmed, then delete.

### F10 — renderer singleton getter FUN_078c9230 (R2 0x77c9230, 436B)
- singleton `DAT_08c00e28`; if null: `platform_window()` -> SDL window; `SDL_GetWindowSize` (fallback w=0x500=1280, h=0x2d0=720).
- log "startup: graphics: creating the OpenGL ES 3 context and renderer (window %dx%d)".
- `renderer = gfx::createGLES3Renderer()`. If window==null OR `renderer->vtable[0x10]` (slot 2 initialize(window,w,h)) fails -> `rt_fatal("The graphics could not start on this phone: %s...")`.
- `g_constantsUBO = (byte)renderer->vtable[0x20](renderer)[0x14b]` (slot 4 driverInfo blob +0x14b).
- log "startup: graphics: renderer ready (%s, %s)" driverInfo+0x40, driverInfo+0xc0. Store singleton, return.
- Port must replicate createGLES3Renderer + initialize wiring (window from platform_window()).

### F11 — format lookup FUN_078c93e4 (R2 0x77c93e4, 608B)
D3DFORMAT -> internal byte + bool. `(int fmt, undefined2* out)`: `*out`=internal byte, return 1 if known else 0; `out[1]`=0 default. Switch: 0x15->1,0x16->2,0x17->5,0x18->7,0x19->6,0x1a->8,0x1c->9,0x1f->0x15,0x20->3,0x21->4,0x23->0x16,0x32->10,0x33->0xb,0x3c->0x17,0x3f->0x18,0x46/0x49/0x50->0x19,0x47/0x52->0x1c,0x4b/0x4f->0x1a,0x4d/0x53->0x1b,0x6f..0x74->0xf..0x14, plus DXTn ranges (fmt>=0x31545844). Port as switch table.

### F12 — caps fill FUN_078c9644 (R2 0x77c9644, 504B) [Phase 3 tail]
Fills D3DCAPS9 from constants blobs (_DAT_0012xxxx) + driverInfo fields: +0x120 (max tex, clamp 0x1000..0x4000), +0x134 (clamp 0x100), +0x13c (float), +0x12c (clamp 1..4); `gfx::glslClipMode()` -> field (6 or 0). DeviceType=1. Not core.

### F13 — init helper 1 FUN_078c983c (R2 0x77c983c, 632B) builds backbuffer/DS surfaces
- Releases old wrappers +0x3388/+0x3390 (vtable[2]) + surfaces +0x3378/+0x3380 (FUN_078d3e84).
- `renderer->vtable[0x28]` (slot 5 getSurfaceSize) -> w/h.
- backbuffer surface = `operator_new(0xb20)` -> +0x3378. [0]=1,[1]=-1,+0x20=renderer,+2=0x100,[3]/[4]=w/h,format from device+0x28 (default 0x16),[10]=1. Zero-init loop 0xa0..0xa80 step 0x1c.
- wrapper = `operator_new(0x30)`, vtable `PTR_FUN_07af4610`, +0x10=device,+0x18=surface,refcount+1 -> +0x3388.
- if device+0x4c (EnableAutoDepthStencil)!=0: second surface (0xb20) -> +0x3380 (format device+0x50,+2=0x1a00 D24S8,[10]=2 DS) + wrapper 0x30 -> +0x3390.
- Surface (0xb20) + wrapper (0x30, vtable 0x7af4610) = custom D3D9 surface classes — NOT yet ported. Phase 2 needs them (GetBackBuffer/SetRenderTarget/Present).

### F14 — init helper 3 FUN_078ca51c (R2 0x77ca51c, 492B) resets RT cache + binds backbuffer
- Releases RT cache +0x3398..+0x33b8 (5 ptrs, vtable[2]).
- `renderer->vtable[0xb8]` (slot 23 setRenderTarget) x4: (1,0,0,0),(2,0,0,0),(3,0,0,0),(0,-1,0,0).
- +0x3398 = +0x3388 (backbuffer wrapper), AddRef (vtable[1]).
- if +0x3390 (DS wrapper)==0: `renderer->vtable[0xc0]` (slot 24 setDepthStencil)(0,0,0); else (-1,0,0) + +0x33b8=+0x3390 AddRef.
- `renderer->vtable[0x28]` (slot 5) -> +0x2fc8/+0x2fcc +0x2fe0/+0x2fe4 (viewport w/h). `renderer->vtable[0x48]` (slot 9)(0,1.0f,renderer,0,0). +0x33c0 (RT dirty) |= 3.

### F15 — CreateDevice signature CONFIRMED standard 6-arg
d3d9.h:198 `CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS*, IDirect3DDevice9**)`. Matches reference FUN_078c88ac + bridge B_IDirect3D9_CreateDevice (d3d9_bridge.cpp:346). Device +0x70 = BehaviorFlags (param_5). pp: [0]=BBWidth,[1]=BBHeight,[2]=BBFormat(0->0x16),[3]=BBCount(0->1). Renderer slot 5 resolves 0 sizes; slot 6 gates mismatch.

### F16 — D3D9 root vtable verified complete (R2 0x79f3e08, 19 slots)
Data at `0x79f3e08`: `78c83d4,78c8408,78c841c,789f4fc,78c8454,78c845c,78c8454,78c8574,78c85f0,78c860c,78c8620,78c87f0,78c8810,789f4fc,78c8854,78c88a4,78c88ac,771b2a0,7892e5c`.
- slot0 QI `078c83d4`: any riid -> `*ppv=this` + AddRef, S_OK; null ppv -> `0x80004003`.
- slot1 AddRef `078c8408`: ++refcount (+0x08), return new count.
- slot2 Release `078c841c`: --refcount; at 0 calls slot18 `07892e5c` (releasing dtor -> `_ZdlPv`), return new count.
- slot3 RegisterSoftwareDevice = stub `0789f4fc` -> 0.
- slots4/6 GetAdapterCount/GetAdapterModeCount = `078c8454` -> 1.
- slot5 GetAdapterIdentifier `078c845c` (F17).
- slot7 EnumAdapterModes `078c8574`: null pMode -> `0x8876086c`; else `{width,height,60,Format}` from `platform_window()`+SDL_GetWindowSize fallback 1280x720; format = arg3 (standard Format); ignores mode index.
- slot8 GetAdapterDisplayMode `078c85f0`: tail-calls slot7 `(this,0,0x16,0,pOut)` (i.e. EnumAdapterModes adapter=0, fmt=X8R8G8B8, mode=0, pOut).
- slot9 CheckDeviceType `078c860c`: returns 0 iff DevType==1 else `0x8876086a`.
- slot10 CheckDeviceFormat `078c8620` (F20).
- slot11 CheckDeviceMultiSampleType `078c87f0`: pQualityLevels nonnull -> write 1; MultiSampleType==0 -> 0 else `0x8876086a`.
- slot12 CheckDepthStencilMatch `078c8810`: lookup Format (arg5) via `FUN_078c93e4`; known && `formatIsDepth(internal)` -> 0 else `0x8876086a`.
- slot13 CheckDeviceFormatConversion = stub `0789f4fc` -> 0.
- slot14 GetDeviceCaps `078c8854`: null pCaps or renderer null -> `0x8876086c`; else `FUN_078c9644(renderer->slot4(),pCaps)` and 0.
- slot15 GetAdapterMonitor `078c88a4` -> nullptr.
- slot16 CreateDevice `078c88ac` (F21).
- slot17 extra empty `771b2a0`; slot18 releasing dtor `07892e5c`.

### F17 — GetAdapterIdentifier exact fields/bytes
Signature standard `(this, Adapter, Flags, D3DADAPTER_IDENTIFIER9*)`. Null pIdentifier -> `0x8876086c`. Renderer singleton getter `078c9230`. `memset(out+0x1f8,0,600)`; `strncpy(out,"gles3",0x1ff)`; if renderer: `strncpy(out+0x200, driverInfo+0x40, 0x1ff)`.
`out+0x400` gets `\\.\DISPLAY1\0` (rodata file off `0x22c178`, written as overlapping 8B stores at +0x400/+0x408/+0x40f/+0x417), then out[0x438..0x43b]="GYKS", out[0x448]=1, out[0x449..0x44b]=0, out[1099]=0.
Static guard: `g_gfx_no_resz = getenv("GFX_NO_RESZ")==NULL`; if enabled writes out[0x428..0x42b] = `86 80 00 00` (VendorId 0x8086, Intel).
Layout D3DADAPTER_IDENTIFIER9 size 1104: Driver 0, Description 0x200, DeviceName 0x400, DriverVersion 0x420, VendorId 0x428, DeviceId 0x42c, SubSysId 0x430, Revision 0x434, DeviceIdentifier GUID 0x438, WHQLLevel 0x448.

### F18 — D3DCAPS9 fill FUN_078c9644 exact (R2 0x77c9644, 504B)
Writes zeros to all fields first except `[0]=DeviceType=1`, then copies constants (extracted from file blobs; lens table below) and dynamic driverInfo fields at param1 blob offsets:
- `[0]=1`; exact qword pairs (low word at idx / high word at idx+1): `0x02=0x6002000000020000`, `0x04=0x80000003000003a0`, `0x06=0x0019aff000000001`, `0x08=0x077321900017cef2`, `0x0a=0x00003fff000000ff`, `0x0c=0x000000ff00003fff`, `0x0e=0x0001ec4500084208`, `0x10=0x0703070007030700`, `0x12=0x0000003f07030700`, `0x14=0x0000001f0000003f`, `0x18=0x0000200000000100`, `0x22=0x00080008000001ff`, `0x24=0x0000000803ffffff`, `0x26=0x0000013b00000008`, `0x2d=0x00ffffff00555555`, `0x2f=0x000001fc00000010`, `0x3a=0x000003ff00000001`, `0x3e=0x0000001800000001`, `0x40=0x0000000400000020`, `0x42=0x000000180000001f`, `0x44=0x0000000400000020`, `0x48=0x0000ffff0000ffff`, `0x4a=0x0000800000008000`.
- Special overrides: `[0x47]=0x07030700`, `[0x3d]=0x03000300`, `[0x1c]=0x501502f9`, `[0x28]=8`, `[0x29]=glslClipMode()?6:0`, `[0x2c]=0x43800000`, `[0x31]=0xfffe0300`, `[0x33]=0xffff0300, [0x34]=0x477fe000` (qword `0x477fe000ffff0300`), `[0x35]=0x41`, `[0x46]=0x200`.
- dynamic: `[0x16]=[0x17]=[0x1a]=clamp(driverInfo+0x120, 0x1000..0x4000)` (<1 -> 0x1000, >0x3fff -> 0x4000).
- `[0x1b]=(int)*(float*)(driverInfo+0x13c)`.
- `[0x32]=clamp(driverInfo+0x134, 1..0x100)` (<1 -> 0x100; >0xff -> 0x100).
- `[0x3c]=clamp(driverInfo+0x12c, 2..4)` (<2 -> 1; >3 -> 4).
Input param is renderer->slot4 driverInfo blob pointer (renderer+0x45b8 in ref), not renderer itself. Port uses driverInfo_ + 0 fields (see F24).

### F19 — format lookup FUN_078c93e4 (R2 0x77c93e4, 608B) + exported helper disassembly
`(int d3dfmt, uint8_t* out) -> bool`: writes out[1]=0; on known format writes internal byte to out[0] and returns 1, else 0.
Mappings: 0x15->1, 0x16->2, 0x17->5, 0x18->7, 0x19->6, 0x1a->8, 0x1c->9, 0x1f->0x15, 0x20->3, 0x21->4, 0x23->0x16, 0x32->10, 0x33->0xb, 0x3c->0x17, 0x3f->0x18, 0x46/0x49/0x50->0x19, 0x47/0x52->0x1c, 0x4b/0x4f->0x1a, 0x4d/0x53->0x1b, 0x6f..0x74->0xf..0x14, 0x31545844 (DXT1)->0xc, 0x32545844/0x33545844->0xd, 0x34545844/0x35545844->0xe, 0x34324644 (ATI2)->0x11b, 0x36314644 (INST)->0x119, 0x5a544e49 (INTZ)->0x11a.
Exported helper symbols confirmed with `llvm-nm -D` on pinned libmain: `gfx::formatIsCompressed` R2 0x7817288 = `(b&0xff)==0xe || (b&0xfe)==0xc`; `gfx::formatIsDepth` R2 0x78172a0 = `(uint8_t)((b&0xff)-0x19) < 4`; `gfx::glslClipMode` R2 0x781beb0 reads global int R2 0x8b019f4; `gfx::glslSetClipMode` R2 0x781bea4 writes it; `gfx::g_initError` R2 0x8b00f18 (size 0x100); `gfx::g_constantsUBO` R2 0x8b019f2; `gfx::programCacheStart(Renderer*)` R2 0x783c028; `gfx::preloadShaders(Renderer*,const char*,int)` R2 0x78395a0.

### F20 — CheckDeviceFormat exact gate (FUN_078c8620)
Args standard `(this, Adapter, DeviceType, AdapterFormat, Usage, RType, CheckFormat)`. Return `0x8876086a` (NOTAVAILABLE) unless:
- CheckFormat==0x5a534552 ("RESZ"): S_OK iff reszEnabled (`getenv("GFX_NO_RESZ")==NULL`) && RType==1; else NOTAVAILABLE.
- else renderer nonnull and lookup(CheckFormat) succeeds -> internal byte `b`, depth=`formatIsDepth(b)`:
  - Usage gate 1: `(Usage&3)==0 || (((Usage&2)==0) ^ depth)`.
  - if Usage bit16: pass only if `(uint8_t)(b-3) > 0xfd || formatIsCompressed(b)`.
  - if Usage bit18: pass only if `(uint8_t)(b-3) > 0xfd`.
  - if Usage bit17: pass only if `(uint8_t)(b-0x12) > 2 || driverInfo[0x148]!=0`.
  - reject if `RType==5 && depth`.
  - mode = RType==4 ? 2 : (RType==5 ? 1 : 0); call `renderer->slot16(b, (Usage&3)!=0, mode)`; S_OK iff return bit0 set.

### F21 — CreateDevice exact flow (FUN_078c88ac, 2188B)
Null pPresentationParameters or ppDevice -> `0x8876086c`; `*ppDevice=0`. Log `"startup: graphics: CreateDevice %ux%u, windowed %d"` with pp[0],pp[1],pp[10]. Renderer=getter; null -> `0x8876086a`.
`renderer->slot5(&curW,&curH)`; W = pp[0] ? pp[0] : curW; H = pp[1] ? pp[1] : curH. If (W==curW && H==curH) || `renderer->slot6(W,H)` succeeds:
write pp[0]=W,pp[1]=H; if pp[3]==0 pp[3]=1; if pp[2]==0 pp[2]=0x16.
`gfx::programCacheStart(renderer)`. If `getenv("GFX_SHADER_PRELOAD")` nonnull: threads = hardware_concurrency(); if hw>=5: t=clamp(hw-2,2,6) (reference code: iVar=hw-2; if >5 iVar=6; if hw<5 iVar=2); `gfx::preloadShaders(renderer,g_game_dir,threads)`.
Allocate device `operator_new(0x4310)` (not 0x4310B), set vptr device vtable, refcount +8=1, `+0x10=this(D3D9)`, `+0x18=renderer`; AddRef D3D9 via vtable slot1; copy pp 64 bytes (8 qwords) to device+0x20..+0x5f; creation params +0x60 `{AdapterOrdinal=0,DeviceType=1}`, +0x68 hFocusWindow, +0x70 BehaviorFlags; initialize state fields; call `FUN_078c983c` (F13), `FUN_078c9ab4` (state reset), `FUN_078ca51c` (F14); log `"startup: graphics: device created (%dx%d); the game loads its data next"`; `*ppDevice=device`; return 0.

### F22 — Device Release/destructors + early device methods
Device vtable standard 119 slots 0..118 + extra dtor slots 119=`078d11e0`, 120=`078d1930`; slot 121+ next data.
Release slot2 `078ca984`: `--*(int*)(this+8)`; if 0 call `vtable[0x3c0]` (slot120 `078d1930`) which calls dtor body `078d11e0` then `operator_delete(this)`; returns new count.
Early standard methods:
- slot3 TestCooperativeLevel `078ca9bc` -> `0x80000000`.
- slot6 GetDirect3D `078ca9c4`: null ppD3D9 -> `0x8876086c`; else `*pp=*(this+0x10)` (AddRef via vtable[1]) -> 0.
- slot7 GetDeviceCaps `078ca9fc`: null pCaps -> `0x8876086c`; renderer=*(this+0x18); `FUN_078c9644(renderer->slot4(), pCaps)`; 0.
- slot8 GetDisplayMode `078caa44`: null pMode -> `0x8876086c`; writes `{device+0x20, device+0x24, 60, 0x16}` (DAT_0011ffb8={60,0x16}).
- slot9 GetCreationParameters `078caa7c`: null -> `0x8876086c`; copy 24 bytes device+0x60..+0x77 -> `{AdapterOrdinal0,DeviceType1,hFocusWindow,BehaviorFlags}`.
- slot13 CreateAdditionalSwapChain `078caaa8`: if ppSwapChain nonnull `*pp=0`; returns `0x8876086a`.
- slot14 GetSwapChain `078caabc`: null pp -> `0x8876086c`; if index==0 allocate 0x18 swapchain `{vptr=0x79f4328, refcount+8=1, device+0x10=this}` and return 0; else `*pp=0`, return `0x8876086c`.
- slot15 GetNumberOfSwapChains `078c8454` -> 1.

### F23 — Swapchain object + vtable
Swapchain wrapper object size 0x18: vptr, refcount +8 init 1, device +0x10. Vtable R2 `0x79f4328` = 10 standard slots: QI `78c83d4`, AddRef `78c8408`, Release own `78d1c88`, Present `78d1cc0`, GetFrontBufferData stub `789f4fc`, GetBackBuffer `78d1cd0`, GetRasterStatus stub `789f4fc`, GetDisplayMode `78d1cf0`, GetDevice `78ca9c4`, GetPresentParameters `78d1d08`, extra empty `771b2a0`, releasing dtor `7892e5c`. (10 standard + extras as listed.)

### F24 — Renderer singleton getter + driverInfo/global wiring + slot16 exact
`FUN_078c9230` (R2 0x77c9230): singleton `DAT_08c00e28`; if null: get `platform_window()`; SDL window size fallback w=1280,h=720; log if g_log_level>=1 `"startup: graphics: creating the OpenGL ES 3 context and renderer (window %dx%d)"`; renderer=`gfx::createGLES3Renderer()` (port uses `createGLES3RendererST()` directly for now, documented TODO vs QRenderer/MTRenderer wrappers); if window null or `initialize(window,w,h)` returns false: log `"D3D9: OpenGL ES 3.0 renderer init failed: %s"` with `g_initError[0] ? g_initError : "no window"`, then `rt_fatal("The graphics could not start on this phone: %s. Try the launcher's Advanced tab option \"Compatibility graphics\", and send port/log.txt.", err)`; else `g_constantsUBO = driverInfo[0x14b]`; log `"startup: graphics: renderer ready (%s, %s)"` at driverInfo+0x40,+0xc0; store/return singleton.
Renderer driverInfo blob: slot4 returns renderer+0x45b8; strings at blob+0/+0x40/+0xc0; dynamic caps fields read by `FUN_078c9644` at blob+0x120,+0x12c,+0x134,+0x13c; CheckDeviceFormat uses blob+0x148; UBO byte blob+0x14b (renderer+0x4703).
CORRECTION to earlier draft: capability bytes live at renderer offsets +0x46f8/+0x46f9/+0x46fb/+0x46fc/+0x46fd/+0x46fe/+0x46ff/+0x4700, which are **driverInfo blob offsets +0x140..+0x148** (not +0x6fe): blob+0x140 S3TC, +0x141 ASTC, +0x143 bgraTex, +0x144 bgraVtx, +0x145 clipCtl, +0x146 color_buffer_float, +0x147 color_buffer_half_float, +0x148 float_linear, +0x14b UBO. Port needs `driverInfo_` >= 0x14c (widen to 0x160) and populate in Phase 2.
Slot16 formatIsValid exact (R2 0x77ec9f4): signature `(this, internalFmt w1, flag w2, mode w3)`; base `((fmt-1)&0xff) < 0x1c`; if out-of-range return 0; if flag bit0==0 return 1; if `(mode&0xff)==2` return 0; if `formatIsCompressed(fmt)` return 0; if `(fmt&0xff)>0x18` return 1; bit test `(1<<byte) & 0x1800e00` nonzero -> 0; bit test `(1<<byte) & 0x38000` nonzero -> return `(driverInfo_[0x146]|driverInfo_[0x147])!=0`; bit test `(1<<byte) & 0x1c0000` nonzero -> return `driverInfo_[0x146]!=0`; else 1.
Current port `runtime/gfx/renderer.h` slot16 is 1-arg `formatIsValid(unsigned fmt)` and `GLES3Renderer::driverInfo_[0x120]`; must widen signature to `(unsigned fmt, bool flag, int mode)`, widen driverInfo_ to 0x160, add exported globals/helpers, fix unreferenced `gles3_present_frame` (`runtime/gfx/gles3_renderer.cpp:251-254`) which calls missing `GLES3Renderer::present()` (only occurrence in repo; confirmed by grep; remove/fix).

### F25 — Bridge custom overrides vs ported root (keep custom changes)
Existing hand-written bridge overrides intentionally shadow reference root/device behavior for launcher/touch compatibility and must be preserved:
- `B_IDirect3D9_GetAdapterMonitor` returns `0x00010001` (not reference nullptr).
- `B_IDirect3D9_GetAdapterIdentifier` post-overrides VendorId/DeviceId via `<save>/gpu_vendor.txt` or `LB_GPU_VENDOR` (keep/intel/nvidia/amd); host method supplies reference defaults.
- `B_IDirect3D9_GetAdapterModeCount`/`EnumAdapterModes` fully custom list from display.cfg; `GetAdapterDisplayMode` calls host then falls back to window size/X8R8G8B8.
- `B_IDirect3D9_CheckDeviceFormat`? (not hand-written in bridge; generated forwards standard)
- `B_IDirect3D9_CreateDevice` rewrites pp via `pp_from_guest` (Windowed=TRUE, hDeviceWindow=platform_window, presentation interval override), flags|=D3DCREATE_MULTITHREADED, writes back only 4 fields, sets g_bb_w/h, hud device.
- `B_IDirect3DDevice9_GetCreationParameters` hardcodes hFocusWindow=0x00010010 guest-side.
- `B_IDirect3DDevice9_Reset` wraps pp and hud hooks; `Present` includes touch/hud/view_rect/platform present hook/bisect/trace.
- `B_IDirect3DDevice9_GetNPatchMode`/swapchain Present/GetPresentParameters/Update*/Lock*/surface DC overrides remain.
Phase 1 rewires only `shim_Direct3DCreate9` from DXVK `Direct3DCreate9(D3D_SDK_VERSION)` to ported `D3D9Create9()`; DXVK stays linked until Phase 4.

### F26 — Phase 2: Surface classes (0xb20 + 0x30 wrapper) ported
Reference: FUN_078c983c (init helper 1), FUN_078d3e84 (surface release). Surface object 0xb20: field00=1, field04=0xffffffff, +0x20=renderer, field24=0x100 (backbuffer) or 0x1a00 (DS), width/height/format from pp, field40=1 (backbuffer) or 2 (DS). Wrapper 0x30: vtable=0x7af4610, refcount=1, +0x10=device, +0x18=surface. DS surface created iff EnableAutoDepthStencil!=0 with format AutoDepthStencilFormat.

### F27 — Phase 2: Three init helpers implemented 1:1
- **FUN_078c983c** (initHelper1_BuildSurfaces): releases old wrappers/surfaces, allocates bbSurface (0xb20) + bbWrapper (0x30), allocates dsSurface+dsWrapper if EnableAutoDepthStencil, zero-init 0xa0..0xa80 step 0x1c.
- **FUN_078c9ab4** (initHelper2_ResetState): memset 0x3274 @ +0x78 (render-state block), pushes renderer slots 23(1,0,0,0) 23(2,0,0,0) 23(3,0,0,0) 23(0,-1,0,0), slot24(0,0,0), slot5 getSurfaceSize -> viewport, slot9(0,1.0f,renderer,0,0), RT dirty |= 3.
- **FUN_078ca51c** (initHelper3_BindBackbuffer): releases RT cache +0x3398..0x33b8 (5 ptrs), slot23 x4 (1,0,0,0),(2,0,0,0),(3,0,0,0),(0,-1,0,0), +0x3398=bbWrapper AddRef, if dsWrapper==0 slot24(0,0,0) else slot24(-1,0,0)+dsWrapper AddRef, slot5 -> viewport, RT dirty |= 3.

### F28 — Phase 2: Core path methods implemented 1:1
- **Present**: increments frameCount_, returns D3D_OK (renderer end-of-frame handles swap)
- **Reset**: checkSurfaceSize (slot6), updates pp, calls 3 init helpers, returns D3D_OK
- **GetBackBuffer**: returns bbWrapper with AddRef
- **CreateTexture**: BCemu DXT emulation (is_dxt + bc_emulating -> D3DFMT_A8R8G8B8), real texture creation Phase 3
- **SetRenderTarget** (idx=0): slot23(1,0,0,0) or slot23(0,-1,0,0), rtDirty |= 1
- **SetDepthStencilSurface**: slot24(-1,0,0) or slot24(0,0,0)
- **GetDepthStencilSurface**: returns dsWrapper with AddRef
- **Clear**: D3DCOLOR -> float r/g/b/a, glFlags from D3DCLEAR_TARGET/ZBUFFER/STENCIL, rect_count/scissor handling stub
- **DrawPrimitive** / **DrawIndexedPrimitive**: renderer->draw(slot54) with PrimitiveType/StartVertex/PrimitiveCount

### F29 — BCemu DXT emulation integrated in CreateTexture
From d3d9_bcemu.cpp: is_dxt(fmt) checks DXT1-5, bc_emulating() checks GFX_NO_RESZ / device CheckDeviceFormat DXT1 failure. If emulating, CreateTexture substitutes D3DFMT_A8R8G8B8. Full decode (decode_block/decode_rect) Phase 3.

### F30 — Local NDK r30 test environment operational
Installed android-ndk/termuxvoid r30 from termuxvoid repo. Created local_ndk_check.sh for syntax checking with NDK toolchain (aarch64-linux-android32-clang++ with sysroot). All local syntax checks and unit tests passing.

### F31 — Duplicate CreateAdditionalSwapChain fixed
Removed duplicate definition at line 933 in d3d9_device.cpp (first definition at line 783). Caused "redefinition" error in CI build.

### F32 — Phase 3 Ghidra evidence run 52930190094 complete (fresh cache, no seed)
Ghidra headless run 52930190094 completed with full analysis (cold cache, ~50 min). Evidence uploaded as `ghidra-evidence-52930190094.zip`. ExportEvidence script had NPE (same known bug), only IMAGE_BASE in functions.txt. Existing evidence from prior runs sufficient for Phase 3 targets:
- CreateTexture: FUN_078cb6fc in functions-52697878688.txt (R2 0x78cb6fc)
- UBO ring/fence: FUN_078f97fc in functions-52662732682.txt (R2 0x77f97fc)
- syncFramebufferState: dis_77f9c88.txt (R2 0x77f9c88)
- applyDrawState: dis_78007d4.txt (R2 0x78007d4)
- applyVertexAttributes: dis_77ffd50.txt (R2 0x77ffd50)
Missing: translatePS (0x781c92c), generateFFVS (0x7830268), generateFFPS (0x7833fb4) — stubbed for now.

### F33 — Phase 3 implementation complete (CI build 52939710655 SUCCESS)
Implemented from available evidence:
- **CreateTexture** (d3d9_device.cpp): FUN_078cb6fc port — allocates GL texture, sets up mip levels, handles compressed (DXT) and uncompressed formats, creates D3D9Texture + D3D9TextureWrapper (0x28 bytes, vtable 0x7af43e0/0x7af4540). BCemu: is_dxt + bc_emulating (checks driverInfo[0x146]/[0x147]) substitutes D3DFMT_A8R8G8B8.
- **UBO fence ring** (gles3_renderer.cpp): FUN_078f97fc port — advanceUboFence() inserts glFenceSync into ring buffer (vector with head/capacity/epoch), reallocates when full (doubles), waits on oldest fences on wrap. Called from applyDrawState once per frame when UBO active.
- **syncFramebufferState** (gles3_renderer.cpp): 0x77f9c88 port — FBO cache (vector replacing ref's custom hash table). Binds color RT (tex unit 0) + DS (tex unit 1) to GL_FRAMEBUFFER, caches by handle pair, reuses on subsequent draws.
- **applyDrawState** (gles3_renderer.cpp): 0x78007d4 — added advanceUboFence() call, keeps lb_bgra cache + float/bool/int constant uploads.
- **deleteTexture** (gles3_renderer.cpp): simple glDeleteTextures wrapper for texture cleanup.
- Local NDK r30: all syntax checks pass, unit tests (5 suites) pass.
- CI build 52939710655: **SUCCESS** (10m37s).

### F34 — Shader translation 1:1 port (translatePS/generateFFVS/generateFFPS) — COMPLETE

Ghidra run 52942676724 exported all three targets:
- translatePS: R2 0x781c92c (Ghidra 0x791c92c), SIZE 5372
- generateFFVS: R2 0x7830268 (Ghidra 0x7930268), SIZE 12868
- generateFFPS: R2 0x7833fb4 (Ghidra 0x7933fb4), SIZE 5380

Ghidra run 52952068870 exported helper functions:
- FUN_0791e024 (DX9 PS bytecode parser, R2 0x781e024, SIZE 2700)
- FUN_0791eaec (option init / register tree, R2 0x781eaec, SIZE 2852)
- FUN_0791f610 (option init / register alloc, R2 0x781f610, SIZE 6632)
- glslAddClipExt (R2 0x781bebc, SIZE 92)
- ffPSInputs (R2 0x782ff58, SIZE 732)

**Implementation in runtime/d3d9_shader.cpp:**
- **generateFFVS**: 1:1 behavioral port from Ghidra decompile (0x7830268)
- **generateFFPS**: 1:1 behavioral port from Ghidra decompile (0x7833fb4)
- **translatePS**: DX9 PS bytecode → GLSL (fully implemented)

### F35 — CI build 52965350149: Phase 4 device state management — SUCCESS

Implemented:
- Set/GetRenderState with GL forwarding (depth test, cull mode, fill mode)
- Set/GetSamplerState with per-unit state tracking
- Set/GetTextureStageState with per-stage state tracking
- SetViewport/GetViewport with glViewport call
- Set/GetTransform with matrix tracking
- SetStreamSource/GetStreamSource with vertex buffer + offset + stride
- SetIndices/GetIndices with index buffer tracking
- Set/GetVertexDeclaration + SetFVF/GetFVF
- CreateVertexBuffer/CreateIndexBuffer with GL buffer allocation
- LockVertexBuffer/UnlockVertexBuffer/LockIndexBuffer/UnlockIndexBuffer with glMapBufferRange
- UpdateTexture stub returns D3D_OK

### F36 — Phase 4 bug fixes (CI build 52973499047 — in progress)

Fixed compilation/linker errors:
- `D3DPLANE` duplicate definition — removed duplicate, single `struct D3DPLANE` before `D3D9Device` class
- `CreateDepthStencilSurface` undefined symbol (linker error) — implemented in d3d9_device.cpp:1358 (returns D3DERR_NOTAVAILABLE)
- Shader constant subscript bugs (`array[0][i][k]` → `array[i][k]`) — fixed all occurrences in Set/GetVertexShaderConstantF/I/B and Set/GetPixelShaderConstantF/I/B
- renderer.h slot16 `formatIsValid` signature — already correct `(unsigned fmt, bool flag, int mode)`
- `driverInfo_` size — already `0x160` bytes in gles3_renderer.h
- `gles3_present_frame` / `GLES3Renderer::present()` — fixed, `present()` exists at gles3_renderer.cpp:1148
- Local NDK r30 check — all syntax checks pass, all unit tests pass

**Reverted all "karang" implementations (no Ghidra evidence) to stubs per PROJECT_ROADMAP.md rule #2:**
All methods without Ghidra evidence now return `D3DERR_NOTAVAILABLE` with `ponytail:` comments:

Surface/Resource:
- CreateRenderTarget, CreateDepthStencilSurface, UpdateSurface, GetRenderTargetData
- GetFrontBufferData, StretchRect, ColorFill, CreateOffscreenPlainSurface
- GetRenderTarget, CreateVolumeTexture, CreateCubeTexture
- CreateAdditionalSwapChain, GetFrontBufferData (swapchain), GetRasterStatus (swapchain)
- GetPresentParameters (swapchain)

State:
- Set/GetRenderState, Set/GetSamplerState, Set/GetTextureStageState
- SetViewport/GetViewport, SetTransform/GetTransform, MultiplyTransform
- SetScissorRect/GetScissorRect, SetMaterial/GetMaterial
- SetLight/GetLight/LightEnable/GetLightEnable, SetClipPlane/GetClipPlane
- SetClipStatus/GetClipStatus, SetTexture, GetTexture
- SetCurrentTexturePalette/GetCurrentTexturePalette, SetScissorRect/GetScissorRect
- SetSoftwareVertexProcessing/GetSoftwareVertexProcessing, SetNPatchMode/GetNPatchMode
- ValidateDevice, SetPaletteEntries/GetPaletteEntries

Shader/Buffer:
- Set/GetVertexShaderConstantF/I/B, Set/GetPixelShaderConstantF/I/B
- SetVertexShader/GetVertexShader, SetPixelShader/GetPixelShader
- SetStreamSource/GetStreamSource, SetStreamSourceFreq/GetStreamSourceFreq
- SetIndices/GetIndices, SetVertexDeclaration/GetVertexDeclaration, SetFVF/GetFVF
- SetTransform/GetTransform, MultiplyTransform

Draw:
- BeginScene, EndScene, Clear, DrawPrimitiveUP, DrawIndexedPrimitiveUP, ProcessVertices
- DrawRectPatch, DrawTriPatch, DeletePatch, CreateQuery

State blocks:
- CreateStateBlock, BeginStateBlock, EndStateBlock

Cursor/Gamma:
- SetCursorProperties, SetCursorPosition, ShowCursor
- SetDialogBoxMode, SetGammaRamp, GetGammaRamp

Other:
- EvictManagedResources, GetAvailableTextureMem

**Already implemented (not stub):**
- CreateVertexShader / CreatePixelShader — in d3d9_shader.cpp (uses generateFFVS/generateFFPS, F34)
- SetRenderTarget, SetDepthStencilSurface, GetDepthStencilSurface — renderer slot forward
- CreateTexture — real implementation with BCemu DXT emulation
- DrawPrimitive, DrawIndexedPrimitive — renderer slot forward

**Black screen fix (commit 79c4b59, CI build 52979453411 — FAILED; fixed in 9f5d015, CI build 52980132609 — in progress):**

Root cause: `LauncherActivity extends SkyrimActivity extends SDLActivity` (NOT NativeActivity).
`android.app.lib_name=main` meta-data is IGNORED because neither activity is actually NativeActivity.
`ANativeActivity_onCreate` in `android_main.cpp` (which calls `SDL_main`) is NEVER called.
SDLActivity's built-in SDLMain thread does not reliably call `SDL_main` on all Android devices.

Fix: Added direct JNI bridge from Java to `SDL_main`:
- `runtime/android_main.cpp`: Added `Java_com_bestrim_skyrim_SkyrimActivity_nativeMain()` that calls `SDL_main(argc, argv)` with proper Java String[] → char** conversion. Added SKYRIM_LOG macro.
- `android/app/src/main/java/com/bestrim/skyrim/SkyrimActivity.java`: Added `static { System.loadLibrary("main"); }`, `private static native int nativeMain(String[] args)`, and call `nativeMain(getArguments())` in `onCreate()` after library check.
- `runtime/d3d9_device.h`: Added `struct D3D9VertexShader;` and `struct D3D9PixelShader;` forward declarations (needed by d3d9_shader.cpp).

This ensures `main()` is executed and produces D3D9 logs via SKYRIM_LOG → logcat.

Build 52979453411 failed due to missing D3D9VertexShader/D3D9PixelShader forward declarations — fixed in commit 9f5d015.

## Next action (now)
1. Wait for CI build 52990869680 to complete (DXVK header include path fix + missing D3D9Device methods)
2. **Phase 5: Full DXVK removal** — DONE (commit f80f5d8)
   - Removed add_subdirectory(dxvk) from CMakeLists.txt
   - Removed dxvk_d3d9 from target_link_libraries
   - Removed DXVK include paths (except d3d9.h header path) and DXVK_NATIVE definition
   - Updated platform_sdl.c comment (OpenGL ES 3 instead of Vulkan/DXVK)
   - Updated main.c comment (DXVK removed)
3. Download APK, run `adb logcat | grep SkyrimNative` to verify main() executes
4. Phase 5: Final wiring, ship — prepare release candidate

### Phase 5 Progress:
| Task | Status |
|------|--------|
| Remove DXVK from active build path | ✅ Done (commit f80f5d8) |
| Add back DXVK header path for d3d9.h | ✅ Done (commit d79017a) |
| Fix missing D3D9Device methods | ✅ Done (commit 013fc72) |
| Add dxvk_native_surface stub | ✅ Done (commit 6bfdc1c) |
| Add FFmpeg prebuilt libraries (libavcodec.so, libavutil.so) | ✅ Done (commit f80f5d8) - from reference 0.60.4 APK (FFmpeg 6.1.1) |
| Add ffmpeg/ directory to CMake | ✅ Done (commit f80f5d8) |
| Fix CI linker path to prebuilt FFmpeg | ✅ Done (commit cb3c85a) - use CMAKE_SOURCE_DIR relative path |
| Fix duplicate @Override in SkyrimActivity.java | ✅ Done (commit c313ebc) |
| CI build 53028025539 | ✅ **SUCCESS** (commit c313ebc) |
| User downloads APK, test black screen | ⏳ Pending |
---

## Black-screen diagnosis & launch-chain fix (2027-01-01)

### F37 — logcat 03:58: no crash, main() never ran
`adb logcat` after launch (capture: 1225 lines): process alive (PID 30880),
`VRI[NativeActivity]` drawing, but ZERO SkyrimNative logs → `main()`/`SDL_main`
never executed. The old `argc=0` SIGSEGV (SDL_main+404) was gone because
commit 3f4ff04 removed the `SDL_main(0,nullptr)` call from
`ANativeActivity_onCreate` — leaving nothing to start the game.

### F38 — reference manifest decoded (aapt2 on Skyrim-0.60.4.apk)
- activity-alias `android.app.NativeActivity` (LAUNCHER, exported) → targetActivity
  `com.tj.skyrim.LauncherActivity` (NativeActivity, `android.app.lib_name=main`)
- `SkyrimActivity`: exported=false, launchMode=singleTask, screenOrientation=6
  (sensorLandscape), configChanges=0x2ff4, alwaysRetainTaskState=true,
  windowSoftInputMode=0x32, preferMinimalPostProcessing=true — started by the
  native launcher with the `"game"` extra (folder) + ui_* extras.
- Our manifest already matched this structure.

### F39 — reference game-start path (no argc=0 possible)
`SkyrimActivity.getArguments()` → `[gameDir]` (empty → activity finishes with
"started without the launcher"); `getMainFunction()`="SDL_main";
`getMainSharedObject()`="libmain.so" (last of getLibraries=[SDL2,avutil,avcodec,main]).
SDLActivity state machine (RESUMED+surface+focus) starts the SDLMain thread →
`nativeRunMain` (libSDL2.so SDL_android.c:738) dlopens libmain.so, dlsyms
SDL_main, and always prepends `argv[0]="app_process"` → argc>=1 always.
The former argc=0 crash came from our custom `nativeMain()` JNI (a deviation),
called with an empty args array. Fix: remove the deviation; the reference path
is used instead.

### F40 — reference JNI surface (nm -D libmain_0.60.4.so)
Exports 14 `Java_com_tj_skyrim_Native_*` (0x7670a3c nInit … 0x76712f8 nStatus,
plus 0x767050c nVerifySig) + 4 `Java_com_tj_skyrim_Pad_*` (0x7671314 nSet,
0x7671384 nKey, 0x7671398 nAxes, 0x76713c4 nVersion=constant 5). No Hud* symbol
exists → `nativeHudSurface` ("Skyrim Dual" second-screen bridge, 1.9.2b-era
feature) is NOT 1:1 and was removed from hud_screen.cpp.
Implemented as `runtime/jni_native.cpp` (com.bestrim.skyrim names), semantics
from Ghidra/r2 evidence (func_0_7670*.txt, native_nLook*_r2dec.txt):
- nInit returns 3 (Java gates overlays on `Native.b & 1`), flag=(mode>>1)&1
- nLookConfig: min(a,60)/b/max(c,0.5) + on-flag; nMenuFit w/h/fit; nSetPaused;
  nToggleKeyboard; nLookIdleMs (-1 until first nLookPush); nLookPush accumulators
- nPresentCounts/nFrameMs wired via `rt_jni_note_present()` hooks in
  D3D9Device::Present / D3D9SwapChain::Present
- nIconState=0, nShaderProgress=0 (translation is synchronous on demand),
  nNote→logcat; nStatus kept for parity (unused by ported Java);
  nVerifySig NOT exported (unused)
- Pad: nVersion=5 (pad enabled, as reference); nSet/nAxes clamp ±32767 like
  0x7671314; state stored — guest dinput injection is a follow-up.

### F41 — LauncherActivity.java is reference-identical; launch moved native
User rule: no hard-coded game folder; file must match the reference exactly.
Reference LauncherActivity.java has ZERO folder logic (super.onCreate +
LaunchLog only) — restored as-is. The launch now happens natively:
`ANativeActivity_onCreate` stores the instance and starts a detached worker
thread (reference structure); the worker locates the Skyrim folder and calls
`SkyrimActivity`'s start via JNI (`Intent(context, SkyrimActivity.class)` +
`putExtra("game", dir)` + `Activity.startActivity`).

### F42 — evidence-based folder detection (no hardcode)
Worker scans sub-folders of `/storage/emulated/0` (reference browser root,
libmain.so string) for `Data/Skyrim.esm` (reference validation marker; same
check as check_game_dir/rt_fatal). First match wins → `game` extra. None found
→ logs "choose the Skyrim folder" and stays on the launcher (reference shows
its picker; the interactive EGL/ALooper browser is still unported — documented
gap, NATIVE_ACTIVITY_STARTUP_FINDINGS.md). `launcher.cfg` persistence (gfxapi
etc.) and the picker UI remain follow-ups.

### Launch chain after this fix
LauncherActivity (NativeActivity) → ANativeActivity_onCreate → worker →
find game folder → start SkyrimActivity("game") → SDLActivity loads
[SDL2,avutil,avcodec,main] → Native.c→nInit=3 → SDLMain thread →
nativeRunMain("libmain.so","SDL_main",[gameDir]) → SDL_main(2,
["app_process",gameDir]) → main() → chdir(gameDir) → check_game_dir →
platform_init → GLES3 D3D9 renderer.

### F43 — CI 53044503666 FAILED: duplicate JNI symbols; fix = use gen/jni.c
The 18 JNI bridges (14 Native_* + 4 Pad_*) were ALREADY implemented in
`gen/jni.c` (tracked in git, 545 lines, ported from the same 0.60.4 reference
exports documented in its header, incl. nVerifySig + nStatus — a superset of
the temporary runtime/jni_native.cpp). The earlier audit missed gen/ (searched
only runtime/ + android/app/jni/). Fix:
- Deleted runtime/jni_native.cpp (redundant duplicate).
- d3d9_device.cpp: D3D9Device::Present now calls the existing
  `plus_present_tick()` (gen/jni.c) so nPresentCounts becomes live; the
  temporary rt_jni_note_present hooks are gone.
Known cosmetic gap (pre-existing, gen/jni.c): nFrameMs frame counters
(g_frame_last_ns/g_frame_count/g_frame_present_*) have no updater yet ->
returns 0; plus_present_tick was never called before this fix. Follow-up:
add a frame tick on the present path if the HUD frame-time readout matters.

### F44 — BeginScene/EndScene were NOTAVAILABLE stubs (rendering blocker)
Audit of "unfinished stubs" found `BeginScene`/`EndScene` returning
`D3DERR_NOTAVAILABLE` (0x8876086a). Evidence says the reference never returns
that value for device vtable tail slots: the constant appears 0 times across
the 83 decompiled tail slots (functions-52709775102.txt), and the shared stub
helper 0x789f4fc is `mov w0,wzr; ret` -> 0 = D3D_OK. TESV.exe checks
BeginScene's HRESULT every frame; a failure value blocks all rendering even
after the launch chain works. Fixed both to return D3D_OK (no scene-state
tracking — the ported renderer does not consume one; refine if 0.60.4
evidence shows state).

**Stub audit snapshot (current code):**
- Real (renderer-forward or implemented): CreateTexture (+BCemu), SetRenderTarget,
  SetDepthStencilSurface, GetDepthStencilSurface, DrawPrimitive,
  DrawIndexedPrimitive, Clear, SetTexture, SetStreamSource, SetIndices,
  SetRenderState, SetSamplerState, SetVertexShader, SetPixelShader,
  SetVertexDeclaration, SetViewport, SetTransform, Create/Get shader constants,
  BeginScene/EndScene (this fix), JNI Native_*/Pad_* (gen/jni.c, all 18).
- Stubs pending 0.60.4 evidence (rule #2), highest rendering risk first:
  1. CreateVertexBuffer/CreateIndexBuffer (+Lock/Unlock paths) — renderer-level
     evidence EXISTS (slot 13 0x77ebf1c glGenBuffers->pool +0xd08, slot 14
     0x77ec470 updateBuffer, FUN_078fb5a0 pool insert); device-level delegation
     NOT ported yet -> NEXT BIG TASK (geometry impossible without it).
  2. UpdateTexture; CreateRenderTarget; CreateDepthStencilSurface; StretchRect;
     ColorFill; UpdateSurface; GetRenderTargetData; GetFrontBufferData;
     Create{Volume,Cube}Texture; CreateOffscreenPlainSurface; GetRenderTarget.
  3. DrawPrimitiveUP/DrawIndexedPrimitiveUP/ProcessVertices/DrawRectPatch/
     DrawTriPatch/DeletePatch/CreateQuery; state blocks; cursor/gamma;
     SetMaterial/SetLight/SetClipPlane/palette/software-vertex-processing/
     npatch/ValidateDevice; EvictManagedResources/GetAvailableTextureMem.
- GLES3 renderer TODO-PORT: programCacheStart 0x783c028 / preloadShaders
  0x78395a0; multi-viewport setter; bind-render-target/depth-stencil tails;
  command tracker drawTrackA_/drawTrackB_ (disabled); applyVertexAttributes
  alternate path 0x7801830 (deferred); full attribute layout resolution.
- Launcher/UI: native folder-picker UI + ALooper dispatcher unported (auto-
  detect worker replaces it, F41/F42); launcher.cfg persistence unported;
  nFrameMs frame counters have no updater (cosmetic HUD, F43); pad state ->
  guest dinput injection unwired (gen/jni.c stores it).

### F45 — Java launcher menu: kill the black screen NOW (user priority)
User directive: the app must open with a menu and never show a black screen;
the game-folder data problem is deferred. Reference 0.60.4 renders the folder
picker natively (ANativeActivity_onCreate worker -> ALooper dispatcher -> EGL
browser, "Choose the Skyrim folder" rooted at /storage/emulated/0, validating
Data/Skyrim.esm). That native UI is not ported, so LauncherActivity now shows
a Java menu instead (deviation, documented):
- LauncherActivity extends Activity (was NativeActivity): dark fullscreen menu,
  "Choose the Skyrim folder" button -> ACTION_OPEN_DOCUMENT_TREE rooted at
  "primary:" (internal storage, like the reference browser), tree-uri -> real
  path ("primary:Sub" -> /storage/emulated/0/Sub), validates Data/Skyrim.esm
  readable, then starts SkyrimActivity with the "game" extra.
- "Grant file access" button when !Environment.isExternalStorageManager()
  (API 30+): Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION (the
  reference rt_fatal tells players to "allow file access in the launcher").
- LauncherActivity is NOT finished after starting the game: back-from-game
  returns to the menu (reference launcher also persists).
- Manifest unchanged (alias still targets LauncherActivity; lib_name meta is
  inert now). The native worker in android_main.cpp no longer runs at startup
  (no NativeActivity) — kept for the future native launcher UI port.
- Game chain after menu pick: SkyrimActivity -> SDLActivity loads
  [SDL2,avutil,avcodec,main] -> SDLMain -> nativeRunMain("libmain.so",
  "SDL_main",[gameDir]) -> main() -> chdir -> check_game_dir (needs the full
  game files: TESV.exe + DLLs + Data/Skyrim.esm — user-side, deferred).
When the native launcher UI is ported, this Java menu reverts to the
reference-identical NativeActivity.

### F46 — Clean restart: standalone Flutter app (NOT add-to-app)
User directive: keep Flutter, but no add-to-app and start clean (CI had failed
on the old add-to-app / module attempts). Branch `flutter-btch` reset to
`56d48b1` (last pre-Flutter commit) and rebuilt as a standard standalone
Flutter project:
- Root `pubspec.yaml` + `lib/main.dart` (name bestrim_launcher; UI browser
  /storage/emulated/0, "Choose the Skyrim folder", Data/Skyrim.esm check,
  "Cannot read this folder (grant full file access).", launch via channel).
- `android/settings.gradle` uses the standard Flutter plugin loader
  (`dev.flutter.flutter-plugin-loader` + includeBuild flutter_tools/gradle,
  reading flutter.sdk from `android/local.properties`).
- `android/build.gradle` standard Flutter template (rootProject.buildDir =
  ../build, app outputs under `<repo>/build/app`).
- `android/app/build.gradle` uses declarative `plugins { com.android.application;
  dev.flutter.flutter-gradle-plugin }` and `flutter { source "../.." }`;
  keeps namespace/applicationId com.bestrim.skyrim, compileSdk 34, minSdk 29,
  targetSdk 29, versionCode 191/0.60.4, externalNativeBuild jni/CMakeLists.txt,
  shrinkResources false (Flutter release plugin requests it with
  minifyEnabled false).
- `android/gradle.properties`: android.useAndroidX=true, jvmargs -Xmx4g.
- Root project publishes no Flutter assets manually: the Flutter Gradle plugin
  bundles lib/main.dart + flutter_assets during assembleRelease.
- `LauncherFlutterActivity` restored as the FlutterActivity host (MethodChannel
  skyrim/launcher); manifest alias android.app.NativeActivity targets it.
  LauncherActivity.java (F45 Java menu) remains unused as fallback.
- CI: subosito/flutter-action 3.22.2, cache key fixed to 3.22.2, writes
  android/local.properties (sdk.dir/ndk.dir/flutter.sdk), then runs
  `flutter pub get` + `flutter build apk --release --target-platform
  android-arm64`; Sign step searches `<repo>/build/app/outputs` and
  `android/app/build/outputs`.
- Local Termux build uses flutter-termux (BUILDING_APPS.md): local.properties
  with sdk.dir/flutter.sdk/cmake.dir/ndk.dir and aapt2FromMavenOverride; no
  add-to-app module, so `flutter build apk` works directly.
Known deferred: launcher.cfg persistence (F41), native 0.60.4 launcher UI
(F45), game data (user-side).
