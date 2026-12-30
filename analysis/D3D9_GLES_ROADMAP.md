# D3D9 -> GLES port roadmap — Skyrim Android 0.60.4

Sole reference: pinned libmain.so 0.60.4 (`5fbb225a...`). DX11 irrelevant — reference is pure D3D9.
Guest ABI (B_* shims in `runtime/d3d9_bridge.cpp`/`d3d9_bridge_gen.cpp`) stays identical. Backend swapped from DXVK-native `Direct3DCreate9` to ported host D3D9 that forwards to already-ported GLES3Renderer virtual slots.

## Surface (evidence-verified, run 52697129120)

- Device object: 0x4310 bytes, vtable R2 `0x79f3f08`, 122 slots ≈ standard `IDirect3DDevice9` (d3d9.h).
  - slot 16 (+0x80) Reset = `0x78cab24`, 17 Present = `0x78cabf4`, 23 CreateTexture = `0x78cb6fc`, 37 SetRenderTarget = `0x78cccb0`, 81 DrawPrimitive = `0x78cea98`, 82 DrawIndexedPrimitive = `0x78ceafc`.
  - ~25 stub slots fill `0x789f4fc` (returns 0, e.g. TestCooperativeLevel, Begin/EndScene, SetClipStatus...).
  - ~97 real slots need ported behavior; most thin state setters forward to GLES3Renderer slots / device state.
- D3D9 object (17 slots, R2 `0x79f3e08`): slot 16 CreateDevice = `0x78c88ac`.
- Device layout: +0x00 vptr, +0x08 refcount, +0x10 D3D9 this, +0x18 Renderer*, +0x20..0x58 creation params, +0x3378 backbuffer, +0x3380 depth-stencil, +0x3388 present params, +0x3398..0x33b8 RT cache, +0x4274 draw count, +0x4294/0x4298 cull/simplify config.
- Renderer slots used by device: 54 draw (+0x1b0), SetRenderTarget +0xb8/+0x48, etc. Renderer slots 31–54/76 + 13 helpers + applyVertexAttributes already ported (commits 8805141, a102593).

## Port scope per slot class

1. Stub slots → `return 0` (reference value), no GL work.
2. QI/AddRef/Release → reference COM semantics (QI returns `this`+AddRef regardless of riid).
3. Trivial getters/setters → device state field or renderer slot forward.
4. Core path (1:1 body port): CreateDevice, Reset, Present, GetBackBuffer, CreateTexture, SetRenderTarget, DrawPrimitive, DrawIndexedPrimitive, Clear + 3 init helpers.
5. Resource/shader/state tail: textures, buffers, shaders, constants, streams, declarations — forward to ported GLES3Renderer; shader/texture translation (translatePS/VS, generateFFVS/PS, decodeDXT/ASTC) is the remaining GLES runtime gap, port as evidence allows.

## Phases

### 0. Evidence completion
- [ ] Slot map written down (done): all 122 slots → stub vs real, real → method name.
- [ ] Ghidra decompile remaining real slots not yet covered (FUN_078d38e0 texture helper + state/shader/resource setters).
- [ ] Read full DrawIndexedPrimitive body (functions-52697878688.txt lines 1093–2528): cull/simplify → renderer dispatch.
- [ ] Read full Present body (same file): surface-size query + diagnostic tail.
Gate: every non-stub slot has 0.60.4 pseudocode or is marked stub.

### 1. Device skeleton
- [ ] `runtime/d3d9_device.{h,cpp}`: `D3D9Device` implements standard `IDirect3D9`/`IDirect3DDevice9` (d3d9.h), reference layout fields where callers touch them (evidence-verified offsets annotated), refcount at +0x8, D3D9* at +0x10, Renderer* at +0x18.
- [ ] `D3D9Create9()` (replaces native `Direct3DCreate9`): logs `"D3D9: host implementation on OpenGL ES 3.0"`, creates 0x10-byte object `{vtable 0x79f3e08-equivalent, 0, 1}`.
- [ ] `CreateDevice`: allocate 0x4310 device, `createGLES3Renderer()` (ported factory), 3 init helpers, wrap + return guest handle.
- [ ] Stub slots return 0; QI/AddRef/Release per reference.
Gate: `shim_Direct3DCreate9` can be rewired without DXVK symbols.

### 2. Core path 1:1
- [ ] Present, Reset, GetBackBuffer, CreateTexture, SetRenderTarget, DrawPrimitive, DrawIndexedPrimitive, Clear, init helpers, GetDeviceState, GetBackBufferFMT.
Gate: draw frame reaches GLES3Renderer slot 54 via ported device.

### 3. State/resource/shader tail
- [ ] Remaining ~80 real slots: Set/GetRenderState, textures, samplers, shaders, constants, streams, declarations, scissor, viewport, transforms — forward to ported renderer slots / device state.
Gate: guest D3D9 state setters produce same GL calls as reference (compare against any available traces).

### 4. Wiring + build
- [ ] Rewire `shim_Direct3DCreate9` (runtime/d3d9_bridge.cpp:860): ported `D3D9Create9` instead of DXVK `Direct3DCreate9(D3D_SDK_VERSION)`.
- [ ] Push 6 local commits; GitHub Actions build sequential; watch to completion. User downloads APK manually.

## Rules
- `analysis/patch/build/scanner.c` unchanged. No 1.9.2b ABI/offsets/behavior. Bestrim label, package, icon, Direct Touch preserved.
- Ghidra headless via GitHub Actions only; `reuse_run_id='52645233754'`, reference `libmain_0.60.4.so`.
- Temp under `/data/data/com.termux/files/usr/tmp/opencode`, never `/tmp`.
- C++ member offsets need not mirror reference; behavior must match 1:1. Document deliberate gaps with `ponytail:` comments.

## Next action (now)
Phase 0: Ghidra batch decompile remaining real slots + `0x78d38e0`; then read DrawIndexedPrimitive remainder.
