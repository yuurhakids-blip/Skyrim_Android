# D3D9 -> GLES port roadmap — Skyrim Android 0.60.4

Living doc: every new finding gets appended here immediately (Findings log).
Sole reference: pinned libmain.so 0.60.4 (`5fbb225a...`). DX11 irrelevant — reference is pure D3D9.
Guest ABI (B_* shims in `runtime/d3d9_bridge.cpp`/`d3d9_bridge_gen.cpp`) stays identical. Backend swapped from DXVK-native `Direct3DCreate9` to ported host D3D9 that forwards to already-ported GLES3Renderer virtual slots.

## Address mapping (READ FIRST — burned once already)

- Workflow `targets` take **R2 addresses**. Decompile files/roadmap mostly quote **Ghidra addresses = R2 + 0x100000**.
- Run 52702670447 passed Ghidra addresses -> all 83 targets landed in `.data.rel.ro`, zero code. Corrected rerun: 52705501155.
- Always subtract 0x100000 from Ghidra addresses before putting them in `targets`.
- Verify mapping by the `===== requested X mapped Y =====` line: Y must be X+0x100000 AND land in `.text`.

## Surface (evidence-verified, run 52697129120)

### Device vtable (R2 `0x79f3f08`, Ghidra `0x7af3f08`) — 122 slots = 3 IUnknown + 119 = exactly standard `IDirect3DDevice9` (d3d9.h)

Full slot -> function map (Ghidra addrs) in `analysis/decompiled/functions-52697129120.txt` lines 5/11/17/23.

- Real core slots: 2 Release=`078ca984`, 16 Reset=`078cab24`, 17 Present=`078cabf4`, 18=`078cb6b4`, 23 CreateTexture=`078cb6fc`, 35 ColorFill/Clear=`078cc83c`, 37 SetRenderTarget=`078cccb0`, 38=`078ccea0`, 39 SetDepthStencilSurface=`078ccefc`, 40 GetDepthStencilSurface=`078ccfcc`, 43=`078cd018`, 81 DrawPrimitive=`078cea98`, 82 DrawIndexedPrimitive=`078ceafc`.
- Shared helper: `0771b2a0` (R2) = empty `ret` (MT endPass) fills slots 11/21/22.
- Stub `0789f4fc` (Ghidra; named createTextureObject, `mov w0,wzr`) fills ~25 slots -> port returns 0.
- Slots 122+ = next object's data (typeinfo etc.), not vtable.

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
- [x] Slot map written down: all 122 device slots + 19 D3D9 slots -> stub vs real -> method.
- [x] Read full DrawIndexedPrimitive body (functions-52697878688.txt): bbox cull (center/radius via FUN_078e4698, threshold +0x4294), simplify batching (+0x4298, dedup mesh +0x68/+0x70, states 0..3, caps +0x42e4<0x17, +0x42e0<0xc), decl cache +0x37e0 (renderer +0x240), dispatch +0x1b8/+0x100/+0x108, stats +0x429c..+0x42d0.
- [x] Read init helpers: FUN_078c983c (build RT/DS 0xb20B + wrappers 0x30B), FUN_078c9ab4 (state reset: memset 0x3274 @ +0x78, defaults, push renderer slots 22/32/33/51/52/53), FUN_078ca51c (release RT cache +0x3398..0x33b8, renderer +0xb8 1/2).
- [x] Read FUN_078cc83c (ColorFill: compressed mem-clear + renderer +0xb8/+0xe0/+0x50/+0x60, pipe state cache +0x37f8..+0x3848).
- [x] Run 52709775102 (83 corrected tail-slot targets, R2 addrs): 83/83 decompiled, all in .text -> functions-52709775102.txt. (Run 52705501155 wasted: awk hex-parse bug -> overflowed addrs.)
- [x] Run 52708642179 (helpers 0x77c9230/0x77c93e4/0x77c9644 + init helpers 0x77c983c/0x77c9ab4/0x77ca51c): -> functions-52708642179.txt. Read F10-F14.
- [ ] Read full Present body (functions-52697878688.txt): surface-size query + diagnostic tail.
Gate: every non-stub slot has 0.60.4 pseudocode or is marked stub.

### 1. Device skeleton — IN PROGRESS
- [ ] `runtime/d3d9_device.{h,cpp}` (auto-globbed by `android/app/jni/game/CMakeLists.txt`):
  - `D3D9Root : IDirect3D9` — 17 methods per table above (all small; decompiles in functions-52696562796.txt).
  - `D3D9Device : IDirect3DDevice9` — 122 methods; phase-1 stubs return reference values; phase 2 fills core.
  - refcount int at member (ref +0x08), D3D9* (ref +0x10), gfx::Renderer* (ref +0x18) — annotated with ref offsets.
- [ ] `D3D9Create9()`: log gate + 0x10-byte object semantics (port: C++ object, refcount init 1).
- [ ] `CreateDevice`: renderer via ported factory, 3 init helpers, wrap + return.
- [ ] Stub slots return 0; QI/AddRef/Release per reference.
Gate: `shim_Direct3DCreate9` rewired without DXVK symbols + CI build green (DXVK stays linked/active until phase 4 rewire).

### 2. Core path 1:1
- [ ] Present, Reset, GetBackBuffer, CreateTexture, SetRenderTarget, DrawPrimitive, DrawIndexedPrimitive, Clear, init helpers, GetDeviceState, GetBackBufferFMT.
Gate: draw frame reaches GLES3Renderer slot 54 via ported device.

### 3. State/resource/shader tail
- [ ] Remaining ~80 real slots: Set/GetRenderState, textures, samplers, shaders, constants, streams, declarations, scissor, viewport, transforms — forward to ported renderer slots / device state.
Gate: guest D3D9 state setters produce same GL calls as reference (compare against any available traces).

### 4. Wiring + build
- [ ] Rewire `shim_Direct3DCreate9` (runtime/d3d9_bridge.cpp:860): ported `D3D9Create9` instead of DXVK `Direct3DCreate9(D3D_SDK_VERSION)`.
- [ ] Push commits; GitHub Actions build sequential; watch to completion. User downloads APK manually.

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

## Next action (now)
1. ~~Extract helper + 83-target evidence~~ DONE (F8). Phase 0 gate met except full Present body read.
2. Write `runtime/d3d9_device.{h,cpp}` phase-1 skeleton: D3D9Root (17 methods, all decompiled), D3D9Device (122 methods; QI/AddRef/Release/CreateDevice real, core+tail stubs return ref values). Surface classes (0xb20/0x30) deferred to phase 2.
3. Commit workflow + roadmap + evidence; push; verify cache workflow with a seeded run.
4. Phase 2: port surface classes + core path (Present/Reset/GetBackBuffer/CreateTexture/SetRenderTarget/Draw*/Clear).