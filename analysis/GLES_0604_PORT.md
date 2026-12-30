# GLES port evidence — Skyrim Android 0.60.4

Date: 2026-12-30. This is sole reference baseline for renderer port. Do not import 1.9.2b ABI, offsets, field layouts, or behavior without independently finding same evidence in 0.60.4.

## Pinned input

- APK: `Skyrim-0.60.4.apk`
- APK SHA-256: `3fdf765480a7d43627b027b89324604804019beb50922e7f369e266ce507e72f`
- `lib/arm64-v8a/libmain.so`: SHA-256 `5fbb225a861de5fd4c2b1414a89592aba09824d5e044191570ac9739f4fb26bc`
- Ghidra runs: [52645233754](https://github.com/yuurhakids-blip/Skyrim_Android/actions/runs/52645233754), [52652205496](https://github.com/yuurhakids-blip/Skyrim_Android/actions/runs/52652205496)
- Workflow commit: `b7d44bafe3eb399df12d35fedb5dbea33b70e0a1`; Ghidra `12.1.3`
- Exports/archive: ignored `analysis/ghidra/0.60.4/`; extracted APK/JADX trees: ignored `analysis/apk_contents/0.60.4/`, `analysis/apk_java/0.60.4/`.

## Ghidra Actions artifact retrieval


Workflow `.github/workflows/ghidra-headless.yml` writes to private GitHub Release, not Actions artifacts. `gh run download` therefore returns no artifact. Run `52662732682` uploaded `ghidra-analysis-52662732682.zip` to release `ref-1.9.2b` in `yuurhakids-blip/skyrim-reference-artifacts`; ZIP holds saved Ghidra project and `functions.txt`, not reference binary. Retrieve with:

```bash
gh release download ref-1.9.2b -R yuurhakids-blip/skyrim-reference-artifacts -p ghidra-analysis-52662732682.zip -D /data/data/com.termux/files/usr/tmp/opencode/ghidra-actions-52662732682
```

Requires private-repo authorization. Default empty `reuse_run_id` downloads `libmain.so`, performs fresh import/analysis/export, then uploads project ZIP. Nonempty `reuse_run_id` downloads prior project ZIP, skips analysis (`-noanalysis`), exports requested functions, and uploads an evidence ZIP.

Run `52662732682` completed successfully. Correct release asset is `ghidra-evidence-52662732682.zip` (not `ghidra-analysis-...`); `gh release view` confirmed asset list. Downloaded and extracted `functions.txt` to `analysis/decompiled/functions-52662732682.txt`. ZIP SHA-256: `539dc6b9240b1836d30ce60f17406257fa34d39fffcf75a6df8970223194fe85`. It contains only requested evidence, no saved project. Targets: constructor `0x77e6ab8`, FBO helper `0x77f55c0`, container cleanup helper `0x77f4a04`, fence queue `0x77f97fc`, hash/map helper `0x77f4b3c`. Ghidra image base is `0x100000`; mapped addresses and initial bytes match the requested ELF addresses.

## Roadmap order and gates

1. `initialize/release`
2. `UBO/fence`
3. `draw state`
4. `FBO/vertex`
5. remaining slots

New traces use Ghidra headless through GitHub Actions as single analysis source. Export callers/xrefs, register/stack ABI, object fields, GL context requirements, and cleanup/error path from Ghidra; do not run redundant R2 checks unless requested. Keep unknowns explicitly blocked when Ghidra export lacks evidence. Do not edit Vulkan/DXVK path as part of renderer port. `analysis/patch/build/scanner.c` remains untouched.

## Current verified surface

### Critical blocker: applyVertexAttributes stub (run 52681442711, 52681747698, 52682650233, 52682880746, 52684586569, 52684923340)

**Problem:** Runtime `applyVertexAttributes` returns 0 (stub). Reference 0x77ffd50 (1608 bytes) maps program vertex layout → buffer descriptors → `glVertexAttribPointer` + enable/divisor. **Without vertex binding, game cannot render any frame.**

**Evidence obtained:**
- Vertex buffer pool confirmed: `+0xd08` and `+0xd38` (stride 0x40 = 64 bytes), cleanup 0x78e9554 lines 597-694
- Slot 13 (0x77ebf1c) `createVertexBuffer`: `glGenBuffers` → insert to pool `+0xd08` via `FUN_078fb5a0`
- Slot 14 (0x77ec470) `updateBuffer`: access pool `+0xd38`/`+0xd08`, update buffer data, handle fence/sync queue
- Pool insert helper `FUN_078fb5a0` (0x77fb5a0): vector grow + record copy, record struct 64 bytes
- Helper `FUN_07901830` (0x7801830): vertex attribute binding called by applyVertexAttributes, maps semantic → buffer descriptor → GL setup
- **AttribState `+0xe08` is renderer-internal**, populated by D3D9 bridge or caller via direct field write (not vtable setter)
- Slot 21-30 audit: all texture/render surface operations (setTextureStageState, setTextureHandle, setRenderTarget, setScissor, texture copy/resolve), **no vertex buffer setters**

**AttribState population:**
Slot 54 `draw` (0x77f1978) line 2060 calls `applyVertexAttributes(param_1, lVar2, param_1 + 0xe08, 0, 0)`. AttribState `+0xe08` is populated by caller (D3D9 bridge or game engine) via direct member access, not through renderer vtable. Renderer consumes attribState but does not expose setter slot.

**Status:** BLOCKED. Cannot port 1:1 without D3D9 bridge evidence showing attribState `+0xe08` layout and population. Current stub returns 0 (no attributes bound) with comment documenting blocker. Buffer pool infrastructure can be ported independently.

**Remaining evidence gap:**
1. Slot 2 `initialize` (0x77e7824, 7348 bytes) — buffer pool zero-init by constructor memset (no explicit pool init logic)
2. D3D9 bridge or caller evidence for attribState `+0xe08` population (stride, field semantics, lifecycle)
3. ProgramEntry vertex input layout (param_2, 3-byte stride per attribute) — referenced by helper FUN_07901830

### Draw mode dispatch fix (run 52678844428)

Slot 54 `draw` (0x77f1978) runtime had wrong mode transform. Fixed to match reference pseudocode:
- Mode 1: `glDrawArrays(0, first, count)` (GL_POINTS)
- Mode 2: `count <<= 1`, `glDrawArrays(1, ...)` (GL_LINES)
- Mode 3: `count += 1`, `glDrawArrays(3, ...)` (GL_LINE_STRIP)
- Mode 4: `count *= 3`, `glDrawArrays(4, ...)` (GL_TRIANGLES)
- Mode 5: `count += 2`, `glDrawArrays(5, ...)` (GL_TRIANGLE_STRIP)
- Mode 6: `count += 2`, `glDrawArrays(6, ...)` (GL_TRIANGLE_FAN)
- Default: `count += 2`, `glDrawArrays(4, ...)` (GL_TRIANGLES)

### Historical evidence

Ghidra follow-up runs `52672171982`, `52672644549`, `52673393546`, and `52677461600` completed for pinned 0.60.4 binary. Evidence exports: `analysis/decompiled/functions-52672171982.txt`, `analysis/decompiled/functions-52672644549.txt`, `analysis/decompiled/functions-52673393546.txt`, and `analysis/decompiled/functions-52677461600.txt`. Slot 2 (`0x77e7824`) can return 0 if all context creation retries fail. In its error-checking recreation branch, it deletes the original context, stores each retry result into `+0x45b0`, and returns 0 if both recreation attempts fail. Caller `0x77c9230` treats this false return as fatal; no cleanup dispatch occurs before `rt_fatal`. Alternate FBO caller function `0x77f2c2c` calls hash helper at `0x77f2c3c`, but Ghidra pseudocode shows no helper arguments; key origin remains unresolved. Slot-2 normal call at `0x77e9268` passes `[renderer + 0x45b0]` as the helper key.

Ghidra exports exist for `createGLES3Renderer` (`0x78040e0` symbol from `nm`), `SDL_main` (`0x7665048`), `platform_init` (`0x766d8a0`), `ANativeActivity_onCreate` (`0x77c7734`), and selected custom D3D9 functions. Follow-up run `52676241766` confirms alternate FBO caller `0x77f2c2c` has one visible argument and decompiles to `FUN_078f4b3c(); FUN_078f25f4(param_1);`; Ghidra emits no arguments at the hash call, so key origin remains unresolved. Do not infer hidden register state as FBO key without stronger dataflow evidence. R2 confirms `createGLES3Renderer` enters at ELF `0x78040e0`; first instructions check `GFX_NO_GL_THREAD`. When set, code allocates `0x10`, calls `createGLES3RendererST` at `0x77e6ab8`, and writes an `MTRenderer` vtable plus inner pointer. When unset, code allocates `0x6a0`, calls the same ST factory, and writes a `QRenderer` vtable plus inner pointer before initializing wrapper fields. Do not infer threading semantics from class/env names alone. `createGLES3RendererST` begins with allocation size `0x4728` and initializes internal fields. These are factory/object-size facts only; do not treat field offsets as complete ABI layout or equate factory with initialize/release slot behavior. `nm -D -C` confirms exported symbols:

- `gfx::createGLES3Renderer()` `0x78040e0`
- `gfx::createGLES3RendererST()` `0x77e6ab8`
- `gfx::releaseThreadContext()` `0x7803f04`
- `Direct3DCreate9` `0x77c826c`
- `B_IDirect3D9_CreateDevice(CPU*)` `0x76b97f8`
- `B_IDirect3DDevice9_Present(CPU*)` `0x76ba2bc`

Do not infer ABI from similarly named 1.9.2b functions. Address mapping is validated for this sample: Ghidra `0x78e7824` corresponds to ELF/R2 `0x77e7824` (Ghidra adds image base `0x100000`), with matching first 16 bytes. Although R2 `-A` named this `virtual_16`, the 0.60.4 ST vtable table content independently places it at slot 2. Prior exports targeted 1.9.2b offsets and must not be treated as 0.60.4 evidence.

Initial R2 first-16-byte checks against Ghidra `functions-52645233754.crosschecked.txt` match for these 0.60.4 addresses: `0x77c826c`, `0x76b97f8`, `0x779e42c`, `0x779dc70`, `0x779c31c`, `0x779e4cc`, `0x779e594`, `0x76ba2bc`. This only confirms entry bytes; not full function extent, ABI, caller, or fields.

## 0.60.4 renderer vtable and D3D9 bridge evidence

Ghidra run `52678661191` dumped the pinned 0.60.4 `.data.rel.ro` table at `0x79f5090`; its 82 entries independently reproduce slot 2 `0x77e7824`, slot 3 `0x77e9554`, slots 31–54 at `0x77efe44..0x77f1978`, and slot 76 `0x77f40fc`. QRenderer table at `0x79f5660` also exported. Ghidra run `52678844428` decompiled all currently implemented program/pipeline slot entry addresses against 0.60.4. This confirms 0.60.4 entry addresses and provides function bodies for parity audit; it does not certify current C++ methods as identical.

Run `52678306980` exported custom D3D9 interpreter shims. `B_IDirect3D9_CreateDevice(CPU*)` resolves guest COM object, reads guest presentation parameters, gets platform window, and invokes host `IDirect3D9` vtable offset `+0x80` (CreateDevice); successful output may pass through `nu_setup` and wraps device pointer. Device shims delegate to host device vtable: CreateTexture `+0xb8`, SetRenderTarget `+0x128`, DrawPrimitive `+0x288`, DrawIndexedPrimitive `+0x290`. This proves current bridge boundary and selected call marshalling, not the complete interface contract. Reference `Direct3DCreate9` creates its own 0x10-byte guest COM object/vtable; project bridge currently routes through host D3D9/DXVK, so GLES parity requires replacing backend while retaining verified guest ABI and adding evidence for every used D3D9 operation.

Required exact-parity audit: compare each current `runtime/gfx/gles3_renderer.cpp` method and D3D9 shim against the corresponding 0.60.4 Ghidra pseudocode; mark unmatched methods blocked and do not copy 1.9.2b semantics. Keep intentional Bestrim identity and Direct Touch changes outside this renderer parity scope.

## Constructor/resource ownership map — workflow `52662732682`

Evidence: `analysis/decompiled/functions-52662732682.txt`; requests map by Ghidra image base `+0x100000`. Function entries/first 16 bytes match pinned 0.60.4 ELF via R2. Constructor `0x77e6ab8` is 2404 bytes, allocates and zeroes `0x4728`, writes vptr at `+0`, initializes inline fields/arrays and container triples. This proves reference allocation size and initialization writes, not a C++ layout for this port.

| Reference range/field | Evidence and interpretation | Port status |
|---|---|---|
| `+0x45a8`, `+0x45b0` | Slot 2 writes SDL window/context; slot 3 uses context as GL cleanup guard, then deletes it. | Port owns `window_`/`glContext_` independently; internal object offsets need not match because callers use renderer virtual interface. |
| `+0x4704`, `+0x4708` | Slot 2 backbuffer helper writes color texture/renderbuffer; slot 3 deletes both; FBO helper `0x77f55c0` reattaches them. | Header no longer labels `surfaceSizeValid_` as this reference offset. Port-side surface validity remains separate state; backbuffer resources still unimplemented. |
| `+0x808..+0x830` | `0x77f4b3c` owns hash table: buckets `+0x808`, bucket count `+0x810`, node head `+0x818`, entry count `+0x820`, max-load factor `+0x828`. It allocates 0xa0-byte nodes keyed by 64-bit `param_2` at node `+0x10` (hash at `+0x08`). Node embeds four FBO names at node `+0x18..+0x24`, VAO at `+0x28`; renderer `+0x830` points to node `+0x18`. `0x77f55c0` reads attachment-cache marker at owner `+0x14` (node `+0x2c`) and refreshes attachments when it differs from `this+0x83c + this+0x838*4`. Release iterates nodes, deletes 4 FBOs and VAO, frees hash nodes/buckets. | Reference uses custom chained hash; port may use its own safer container once 64-bit key meaning and lifecycle are recovered. Internal layout does not need to match. |
| `+0x8b8..+0x8c8` | Registered texture vector begin/end/capacity; entries stride `0x2c`, active byte `+0x20`; release deletes active GL texture names then frees storage. | `textures_` has matching logical stride but not enclosing-object offsets guaranteed. |
| `+0xc30..+0xc48`, `+0xc40` | Sampler cache: bucket array `+0xc30`, bucket count `+0xc38`, chained-node head `+0xc40`, entry count `+0xc48`. Slot 3 traverses nodes; each node stores next pointer at `+0`, GL sampler name at `+0x18`; deletes each sampler, frees nodes, zeroes buckets and resets count. | Current `samplerCache_` is port-owned `unordered_map`; behavioral ownership is reasonable, but not reference layout. Exact sampler key encoding and GL parameter translation are already documented/implemented for `flushTextureState` in `analysis/GLES_RENDERER_FINDINGS.md` and `runtime/gfx/gles3_renderer.cpp`; this helper evidence only establishes independent node/resource ownership. Retain GL-context-gated deletion. |
| `+0x1e8/+0x1f0/+0x1f8` | Fence record vector begin/end/capacity; each record 16 bytes `(GLsync, uint32 value + padding)`. `0x77f97fc` requires `+0x1d0 != 0` and pending `+0x1e4 != 0`, calls `glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0)`, appends sync and pending value, then clears `+0x1e4`. | No matching port members; not implemented. |
| `+0xec8`, `+0xecc` | Two buffer names deleted during release; slot 2 evidence identifies dynamic vertex/index buffers. | No matching owned buffer fields in class. |
| constructor `+0xedc..+0x2edc` | Zeroed `0x2000` float constant storage; constructor also initializes vector/container state elsewhere. | Current float constants comment starts `+0xedc`; only that array correspondence is plausible until real layout proven. |

Caller trace: R2 `-A` cross-reference run found `0x77f4b3c` callers `0x77e9268` (slot 16) and `0x77f2c3c` (slot 480); the latter tail-calls `0x77f25f4`. The hash helper accepts 64-bit `param_2`, hashes/matches that exact value, and inserts one zero-initialized resource node on miss. Caller `0x77e9268` loads `x1 = [renderer + 0x45b0]` immediately before `0x77f4b3c`; thus this call keys the cache by the stored context-object pointer, not dimensions or RT ID. A second caller function at `0x77f2c2c` calls the helper at `0x77f4b3c` from `0x77f2c3c`, then calls `0x77f25f4`; Ghidra pseudocode does not expose actual helper arguments at this site, so its key origin remains untraced. `0x77f55c0` callers: `0x77e9db0` (slot 56), `0x77f2498` (slot 464), `0x77f51e4` (backbuffer helper), and `0x77f9d38`/`0x77f9da0` inside `0x77f9c88` (framebuffer state). `0x77f97fc` callers: `0x77eb4f8` (slot 56) and `0x7801578` (allocator `0x78013e4`). Both consume records from `+0x1e8`, poll each sync with `glClientWaitSync(sync, 0, timeout)`, delete completed syncs, and compact records while updating `+0x1e0` from record values. `0x7801578` invokes allocator `0x78013e4`: ring allocation rounds cursor up to alignment (`(cursor + alignment - 1) & -alignment`), wraps to zero when request crosses ring capacity, and rejects requests larger than capacity/4. It reserves space only when `used + required <= capacity`, updates used bytes `+0x1e0`, pending fence value `+0x1e4`, ring cursor `+0x1dc`, and stream offset `+0x688`. On pressure it polls oldest sync with `glClientWaitSync(sync, 0, 0)`; `GL_ALREADY_SIGNALED`/`GL_CONDITION_SATISFIED` (`0x911a/0x911c`) retire it and subtract recorded bytes. If still full, it calls producer when queue empty, then blocks on oldest with `glClientWaitSync(sync, 1, 1000000000)` (1 second), deletes/retire it, increments `+0x20c`; loop cap is 64 attempts. Return false if a full loop still cannot reserve. This establishes bounded 1s blocking per forced retirement and zero-time polling first. Fence producer `0x77f97fc` appends `(GLsync, pending-byte-count)` only when ring exists and pending count nonzero, then clears pending count; vector growth is ordinary geometric allocation, not ring wrap. Behavior ties fences to stream-ring retirement, not generic frame pacing. Do not name FBO key as dimensions/RT ID without full caller dataflow.

Critical result: C++ member offsets do not need to match reference offsets; renderer is reached through virtual interface. Port must reproduce behavior and own each GL resource safely, not overlay object memory. Header's false `+0x4704` surface-valid comment is removed, and FBO helper no longer claims a flat map is binary-compatible. Remaining implementation blockers are behavioral evidence: FBO key/RT inputs and full sampler lookup semantics. Slot-2 failure ownership is traced: reference startup terminates through `rt_fatal` without cleanup dispatch, while port rollback remains required for recoverable failures. Fence allocator timeout/wrap behavior is now recovered and documented above. Then add independent port-side state and test without pretending class is binary overlay.

## Slot 2/3 lifecycle evidence — 0.60.4

R2 `-A` output identifies ST vtable at `0x79f5090` (factory writes this address into ST instance). ELF `.data.rel.ro` contents at that table (file offset `VA - 0x4000`) give slot 2 → `0x77e7824` and slot 3 → `0x77e9554`. Ghidra exports at mapped addresses `0x78e7824` and `0x78e9554` have matching first bytes against R2 raw ELF disassembly:

- Slot 2 `0x77e7824`: bytes `ff4304d1fd7b0ba9fc6f0ca9fa670da9`; entry uses `(this, SDL_Window*, width, height)`. Stores window at `this+0x45a8`, creates/makes current SDL GL context at `this+0x45b0`, queries capabilities, creates backbuffer with width/height, creates stream buffers, and initializes stream-ring/UBO capability/alignment state. Returns failure on context or backbuffer failure. This proves ABI and broad lifecycle, not safety of current C++ state layout.
- Slot 3 `0x77e9554`: bytes `08d862f9282f00b4ff4301d1fd7b01a9`; entry takes `this` only. Entire 1516-byte Ghidra function reviewed. All GL cleanup is guarded by non-null context at `this+0x45b0`; deletes 4 framebuffers + 1 VAO from object `+0x830`, registered textures (`+0x8b8` table, records stride `0x2c`) and sampler nodes (`+0xc40`), program/VBO pools, sync records, stream buffer mapping/buffer, additional buffer IDs, backbuffer texture/renderbuffer at `+0x4704/+0x4708`, then SDL context. Current project has no matching object layout/ownership, so function evidence does not authorize a direct field-by-field port yet.

This confirms prior 1.9.2b signature happened to match, but new implementation must be driven by these 0.60.4 addresses/fields. Current `GLES3Renderer::initialize` has same public signature but incomplete init: no proven matching 0.60.4 pool layouts or full backbuffer/stream allocation. Current `releaseGLResources` also uses different C++ containers and is not equivalent to slot 3. Do not replace fields or claim initialize/release parity until every accessed object offset/ownership and cleanup path is modeled. Next gate: model allocation/ownership for the first proven ranges from constructor, slot 2 and slot 3; then port minimal lifecycle with failure-path and GL-context tests.

### Slot 2 dependent initialization

- Caller `0x77c9230` gets platform window, calls `gfx::createGLES3Renderer`, dispatches virtual slot 2 with `(renderer, window, width, height)`, and calls slot 4 after success. A missing window or failed init reaches `rt_fatal` with `g_initError` (or `no window`). Ghidra run `52677461600` confirms this caller and slot 2 (`0x77e7824`); the export is `analysis/decompiled/functions-52677461600.txt`.
- Context policy: requests ES 3.1 with error-checking disabled by default; retries checked context, then ES 3.0. Non-Adreno may recreate with error checking unless `GFX_FORCE_NO_ERROR` is set. `GFX_VSYNC` controls swap interval. Context creation failure writes `g_initError` and returns false.
- After capability checks, helper `0x77f4ff8` is called with backbuffer dimensions. It allocates RGBA8 color texture and depth/stencil renderbuffer, attaches/checks FBO through helper `0x77f55c0`, clears buffers, initializes viewport/scaling state, and writes dimensions/IDs at offsets including `+0x4704/+0x4708`. On incomplete FBO, writes `g_initError`, returns false.
- Slot 2 creates two 4 MiB dynamic vertex/index buffers (`+0xec8/+0xecc`). Unless `GFX_NO_STREAM_RING`, it may create a 48 MiB persistent ring with flags `0xc2`; failed map deletes buffer. UBO use requires mapped ring and no `GFX_NO_UBO`; alignment at `+0x684` clamps to at least 16.
- Failure path resolved by run `52677461600`: backbuffer helper `0x77f4ff8` generates/stores color texture and depth/stencil renderbuffer before FBO completeness check. On incomplete FBO it records `g_initError` and returns false without deleting those names. Slot 2 immediately returns false; it does not call slot 3. Caller `0x77c9230` sends failed initialization or missing window to non-returning `rt_fatal`; no caller cleanup dispatch appears before fatal. Therefore reference startup failure is terminal, not a recoverable renderer state. Port must still clean partial GL resources if its API permits continued execution or retry; do not imitate reference leaks as a required lifecycle behavior.

These findings are 0.60.4 evidence only. Offsets describe reference object; do not apply directly to the current class until constructor allocation and ownership are reconciled.

R2 full-vtable query timed out at 120 seconds; direct ELF table and factory disassembly still provide slot 2/3 entries above. Ghidra follow-up Actions run `52660169898` completed successfully. Exported `functions-52660169898.txt` and ZIP are saved in `analysis/ghidra/0.60.4/`. SHA-256: text `1832544b0d06b45d9c882a567fd3d02d67d0bb65cf86aaff6471958b7116312b`; ZIP `99b2e0d5544960d4e8be80e31265127d9b44c20f20da9a6191db1c719bb077ef`. All seven requested entries have matching first 16 bytes against ELF/R2: slot 2 `0x77e7824`, slot 3 `0x77e9554`, QRenderer slot candidates `0x7808800`/`0x7808a58`, backbuffer helper `0x77f4ff8`, `releaseThreadContext` `0x7803f04`, and renderer caller `0x77c9230`. Caller `0x77c9230` gets SDL window and dimensions, calls `createGLES3Renderer`, then initializes returned renderer. QRenderer target `0x7808800` is thread/job construction and `0x7808a58` is its companion; slot mapping still needs vtable/call-site confirmation. No runtime lifecycle port until helper field ownership and failure cleanup are verified.
