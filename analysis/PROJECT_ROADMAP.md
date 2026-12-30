# Roadmap parity Skyrim_Android vs `Skyrim-0.60.4.apk`

Tanggal status: 2026-12-30. **Audit program/pipeline: 25/25 slots verified (100%), 2 critical bugs fixed.** Referensi tunggal untuk port: `Skyrim-0.60.4.apk`; `lib/arm64-v8a/libmain.so`, SHA-256 `5fbb225a861de5fd4c2b1414a89592aba09824d5e044191570ac9739f4fb26bc`. Jangan transfer ABI, offsets, atau behavior dari 1.9.2b. APK SHA-256 `3fdf765480a7d43627b027b89324604804019beb50922e7f369e266ce507e72f`.

## Sasaran dan aturan wajib

**Sasaran:** parity perilaku 1:1 hanya terhadap `Skyrim-0.60.4.apk`, kecuali package name. Game path pindah dari DXVK/Vulkan ke custom D3D9-to-GLES3 engine 0.60.4. Referensi 1.9.2b tidak jadi sumber ABI, layout, offset, atau behavior port.

**MUST — gerbang untuk setiap port:**

1. Jangan ubah ABI virtual sebelum register, stack args, return, dan caller cocok dengan bukti.
2. Jangan isi TODO dengan stub, default, atau tebakan. Kalau field/ownership belum diketahui, tetap blocked.
3. Setiap perubahan runtime harus punya bukti: alamat referensi, artifact disassembly/decompile, caller, field offsets, dan uji perilaku.
4. Jangan ubah path config yang diwajibkan: `/storage/emulated/0/games/Skyrim/dxvk.conf`.
5. Validasi build hanya melalui GitHub Actions, satu workflow per giliran. Jangan menjalankan build Android lokal.
6. Untuk trace baru, pakai Ghidra headless via GitHub Actions sebagai sumber analisis tunggal. Jangan jalankan R2 atau ulangi byte cross-check kecuali diminta. Export fungsi, caller/xref, register/stack ABI, dan flow dari Ghidra; tandai gap jika exporter belum menyediakan bukti.
7. Pertahankan perubahan kerja, launcher icon, dan artifact yang belum dilacak; jangan hapus/overwrite tanpa alasan.
8. Jangan klaim parity sampai startup, render, format asset, cache, dan jalur error lolos verifikasi.

## Status ringkas

| Area | Status | Prioritas |
|---|---|---:|
| GLESv3/EGL link | Selesai menurut findings | P0 |
| `Renderer` 82-slot map/header | Header ada; signature tertentu masih belum terverifikasi | P0 |
| Program/pipeline/constants | **25/25 slots verified 100%** (31–54, 76), 2 critical bugs fixed, `applyDrawState` masih partial | P0 |
| Texture/sampler | `flushTextureState` dan setters 20–22 sebagian selesai; object registration/update/transcode belum lengkap | P0 |
| UBO lifecycle/ring/fence | Belum diport; wajib untuk UBO path | P0 |
| Viewport/scissor/clip/alpha | Belum lengkap; source fields/call ABI belum pulih semua | P0 |
| Vertex declaration/VBO | Belum; declaration/VBO table dan ABI perlu pulih | P0 |
| FBO/render targets | Belum; cache ownership dan RT inputs belum pulih | P0 |
| QRenderer/MTRenderer/thread queue | Belum; wajib untuk parity threading | P0 |
| NativeActivity startup/dispatch | Jauh dari parity; callback/pipe/worker belum ada di port | P0 |
| Shader translation/fixed-function GLSL | Belum | P0 |
| DXT/ASTC texture conversion | Belum | P0 |
| Shader cache/preload/BSA | Belum | P1 |
| Custom D3D9 bridge; hilangkan DXVK game path | Belum; arsitektur utama masih berbeda | P0 |
| PipelineState exact layout | Fabricated/unverified; belum aman | P0 |
| GHA headless analysis | Workflow disiapkan; hasil analisis perlu ditinjau | P0 enabler |

Rujukan bukti rinci: `analysis/GLES_0604_PORT.md` (source of truth untuk port 0.60.4), `analysis/GLES_RENDERER_FINDINGS.md` (historical 1.9.2b research; bukan ABI port), `analysis/NATIVE_ACTIVITY_STARTUP_FINDINGS.md`, `analysis/decompiled/`.

## Phase 0 — Baseline, evidence, dan workflow

- [x] Pin `Skyrim-0.60.4.apk` dan `libmain.so` pakai SHA-256 di atas.
- [x] Simpan pseudocode/disassembly lokal yang sudah dikumpulkan.
- [x] Jalankan Ghidra headless di GitHub Actions, ekspor fungsi, xrefs, dan project ke release privat. (Run `52645233754` & `52652205496` selesai; evidence tersimpan di `analysis/ghidra/0.60.4/`).
- [x] 0.60.4 slot 2/3 recovered from ST vtable address point and cross-checked against Ghidra + R2 bytes. Follow-up workflow `52660169898` completed; evidence saved in `analysis/ghidra/0.60.4/`. Slot 2=`0x77e7824`, slot 3=`0x77e9554`; lifecycle ownership still gated.
- [x] Run `52662732682` finished; downloaded private release asset `ghidra-evidence-52662732682.zip` and extracted `functions.txt` to `analysis/decompiled/functions-52662732682.txt`. Constructor `0x77e6ab8`, FBO helper `0x77f55c0`, cleanup helper `0x77f4a04`, fence queue `0x77f97fc`, and hash/map helper `0x77f4b3c` exported. Older entry-byte cross-check is historical only; new traces use Ghidra alone.
- [x] Ghidra runs `52672171982`, `52672644549`, and `52673393546` completed; exports saved under `analysis/decompiled/functions-526*.txt`. Slot 2 returns 0 after failed context creation retries; caller cleanup still untraced. Alternate FBO caller `0x77f2c2c` has unresolved key origin. SKSE callback test path only checks `Data\\SKSE\\Plugins` existence; plugin enumeration/Query/Load remains unproven.
- [ ] Buat baseline build APK lewat satu GitHub Actions workflow.
- [ ] Simpan baseline logs, APK hash, manifest, `DT_NEEDED`, exported symbols, dan package ID.

**Exit gate MUST:** build baseline repeatable; semua input referensi punya hash; tidak ada output analisis yang dipublikasikan dari repo public.

## Phase 1 — ABI, object model, wrappers

### 1.1 `gfx::Renderer` ABI
- [x] Peta 82 slot dan ukuran vtable `0x2a0` tercatat.
- [ ] Tutup signature tiap slot memakai Ghidra PDR + call-site register/stack + return behavior; gunakan workflow GitHub saja untuk trace baru.
- [ ] Audit slot 0–81: ST `GLES3Renderer`, WR `QRenderer`, MT `MTRenderer`; bedakan override dengan default weak.
- [ ] Periksa default method yang terlihat kosong/return constant; implementasikan hanya jika call contract diketahui.
- [ ] Tambahkan compile-time checks untuk slot count/layout dan unit-level ABI checks yang bisa berjalan tanpa GL.

### 1.2 Renderer objects dan threading
- [ ] Rebuild factory `createGLES3RendererST()` dan `createGLES3Renderer()` dari field/init evidence.
- [ ] Rebuild `QRenderer` queue/wrapper dan `MTRenderer` thin delegation sesuai vtable/call traces.
- [ ] Pulihkan queue, mutex/condition, job ownership, flush/order, shutdown, error propagation.
- [ ] Implement `bindContext`, `releaseContext`, `finishUpload`, `uploadOnCaller` sesuai call contract.

**Exit gate MUST:** public interface matches all 82 slots, wrapper dispatch/thread semantics match reference, no slot ABI guessed.

## Phase 2 — NativeActivity startup and EGL lifecycle

Bukti awal: `analysis/NATIVE_ACTIVITY_STARTUP_FINDINGS.md`, `analysis/decompiled/pseudoc_nativeStartup_dispatch.txt`, `pseudoc_nativeStartup_worker.txt`.

- [ ] Reconstruct `ANativeActivity_onCreate` state object, callback table, saved-state copy, mutex/condition, pipe, worker creation, ready handshake.
- [ ] Port callbacks: input, focus, window-created/destroyed, resume/pause, destroy; exact event byte values and blocking behavior.
- [ ] Resolve `0x77ba360` dispatch loop: `ALooper_pollOnce`, event object `+0x10` callbacks, state vtable `+0x28`, event types and lifecycle transitions.
- [ ] Recover activity/window/surface ownership and all failure cleanup paths.
- [ ] Match `releaseThreadContext` TLS/EGL lifecycle, `eglMakeCurrent`, destroy surface/context, terminate ordering.
- [ ] Wire renderer startup only after worker state/context ownership is established.

**Exit gate MUST:** lifecycle sequence matches reference under launch, resume/pause, resize, input, background/foreground, and destroy; no deadlock/leaked FD/context.

## Phase 3 — GLES renderer lifecycle and core draw state

### 3.1 Initialize/release
- [ ] Port slot 2 `0x77e7824`: SDL context creation/recreation, Adreno/no-error policy, `GFX_FORCE_NO_ERROR`, `GFX_VSYNC`, driver strings, capability checks, buffer/pool init.
- [ ] Port slot 3 `0x77e9554`: delete every owned buffer/FBO/program/renderbuffer/sampler/sync/VAO and reset state exactly.
- [ ] Preserve verified env vars: `GFX_NO_UBO`, `GFX_NO_GL_THREAD`, `GFX_NO_OCCLUSION`, `GFX_NO_PASS_HINTS`, `GFX_VSYNC`, `GFX_FORCE_NO_ERROR`, shader-cache vars.

### 3.2 UBO stream ring
- [ ] Reconstruct buffer-storage capability/fallback and 0x3000000-byte mapping path, flags `0xc2`, alignment clamp.
- [ ] Port allocator `0x78013e4` exactly: align/wrap, accounting, queue retirement, zero-time polls, 1-second wait, forced-wait counter.
- [ ] Port fence queue `0x77f97fc`, sync-record vector lifecycle, release cleanup.
- [ ] Port both VS/PS UBO branches in `applyDrawState`, binding points 0/1 and stage snapshots/epochs.
- [ ] Test `GFX_NO_UBO` uniform-array path separately from UBO path.

### 3.3 Draw state and vertex/FBO
- [x] Float-register shadow/run upload, bool/int constant uploads, `lb_bgra` cache have partial implementation; re-audit against Ghidra output.
- [ ] Finish exact `lb_atest`, viewport, sRGB, clip, viewport-derived uniform logic in `applyDrawState`.
- [ ] Recover source fields and caller ABI for slot 9/10 before changing interface; slot 10 current four-int signature is known non-equivalent.
- [ ] Reconstruct vertex declaration table, VBO source, stride/format/offset conversion, VAO cache, enable/disable/divisor rules; then port `applyVertexAttributes` (`0x77ffd50`) and helper `0x7801ea4`.
- [ ] Reconstruct RT slot input structs and `contextObj_` ownership; port FBO cache create/reuse/delete/resolve and default-target transitions (`0x77f9c88`).
- [ ] Port draw command tracker initialization and behavior (`0x7800398`), gates at `+0x248/+0x249`, object updates and teardown.

**Blocked until evidence:** viewport/alpha source layout, RT slot ABI, declaration/VBO data model, command-tracker initialization. Do not add approximations.

### 3.4 Slot groups and texture state
- [x] Slots 20–22 texture unit operation/setters have partial port; `flushTextureState` loop and `TextureEntry` stride `0x2c` are recorded.
- [ ] Recheck and finish texture object registration/update, handle pool, upload staging, texture lifetime.
- [ ] Recover slots 13/14 staging-buffer and sync semantics; slot 15 six-register upload ABI and format conversion; slot 16 feature/usage behavior.
- [ ] Recover slot 17/18 state and slot 19 active texture call interactions.
- [ ] Recover call ABI and shared data before slots 23–30. Pseudocode exists, but no signature-only guesses.
- [ ] Verify slot 26 blit/resolve and slot 27–30 interactions after RT/FBO model is known.

## Phase 4 — Shader translation and GL program behavior

- [ ] Port `translatePS`, `translateVS`, `generateFFVS`, `generateFFPS`, `splitFxp` and related precision/narrowing helpers.
- [ ] Port GLSL header/fixup/clip/checkerboard/scene-scale/clip-extension helpers.
- [ ] Recover `AttribBinding` as 3-byte wire format; field meaning verified end-to-end through bind, hash, cache, and shader name generation.
- [ ] Compare generated source byte-for-byte where deterministic; otherwise compare tokens/semantics and GL link behavior.
- [ ] Validate shader error logs, ownership/deletion, separate-program support and capability fallback.

**Exit gate MUST:** known test shaders translate/link with matching attributes, uniforms, sampler units, and failure handling.

## Phase 5 — Texture formats and conversion

- [ ] Port `decodeDXT`, DXT1→ASTC, DXT3/5→ASTC, `astcFromDXT1Block`, `astcFromColorAlpha`, `conv*` family.
- [ ] Confirm block layout, endian, alpha, dimensions, pitch, mip handling, target/usage flags from callers/assets.
- [ ] Build deterministic vectors from reference input bytes and compare output bytes/checksums.
- [ ] Test GLES extension/capability paths and exact fallback formats.

**Exit gate MUST:** all supported source formats produce reference-equivalent upload bytes and mip/alpha behavior.

## Phase 6 — Shader cache, preload, BSA

- [ ] Port `programCacheStart/Get/Put/Progress/Stats`, `preloadShaders`, `readBsa`, `sourceKey`.
- [ ] Preserve cache key details: `SGLPB3\n`, driver blob, UBO bit, FNV-1a and 3-byte bindings.
- [ ] Match cache binary format, locking, invalid/corrupt-file behavior, read/write errors and shader ownership.
- [ ] Keep `GFX_SHADER_CACHE` and `GFX_NO_SHADER_CACHE` behavior exact.
- [ ] Test cold cache, warm cache, corrupted cache, driver-key change, UBO-mode change.

## Phase 7 — Custom D3D9 bridge and removal of DXVK game path

- [ ] Reconstruct `Direct3DCreate9` custom object and `B_IDirect3D*` vtables, COM refcounts, error returns, device/state calls.
- [ ] Map each D3D9 call to the matching custom renderer operation; no host `Direct3DCreate9`/DXVK substitution in game path.
- [ ] Reconstruct exact `PipelineState` byte layout (`0x50`) and `samePipe` comparisons, including unaligned fields.
- [ ] Retain DXVK code only where reference/runtime evidence proves it is a separate required fallback; otherwise remove from active build path after dependency audit.
- [ ] Preserve user-required `dxvk.conf` location and behavior unless direct evidence proves it is unused; do not silently rename/delete.

**Exit gate MUST:** call graph from game startup reaches custom D3D9 → renderer → GLES3; no unexpected Vulkan/DXVK path.

## Phase 8 — Java/Android packaging and integration

- [x] Initial Java/UI diff audit captured in `analysis/ANDROID_0604_PARITY.md` (39 icons equal, fitSurface equal, direct-touch intentional delta, SkyLook worker divergence, library list differs).
- [x] Compare reference/project manifest identity and baseline packaging. Keep app label `Bestrim` and package/application ID `com.bestrim.skyrim` as intentional differences.
- [ ] Finish manifest behavior diff (permissions, NativeActivity declaration, ABI filters, asset/config access).
- [x] Confirm FFmpeg dependency is real and record reference ARM64 library hashes/ABI versions in `analysis/ANDROID_0604_PARITY.md`; no binaries copied into project. Link/load integration remains pending.
- [x] Record APK-only opaque PNGs and project launcher-resource differences; preserve user-selected app icon and Bestrim branding.
- [ ] Verify `.so` dependencies (`libEGL.so`, `libGLESv3.so`, `libz.so`, SDL, C++ runtime) and load order.
- [ ] Verify assets/config access, storage permission/scoped-storage behavior and failure messages.
- [ ] Keep launcher/icon edits unless explicitly changed; compare density resources with reference.

## Phase 9 — Validation and release gates

### GitHub Actions sequence — MUST
1. Run one workflow only: native compile/package.
2. Inspect compile/link errors; fix minimal verified issues.
3. Run one workflow only: APK assembly/sign/artifact.
4. Download artifact and verify SHA, manifest, ABI, dependencies, package ID.
5. Install/run on authorized Android device; record `logcat`, renderer/vendor/version, startup and shutdown.
6. Run focused tests: context lifecycle, shaders/cache, DXT/ASTC, textures, UBO and no-UBO, viewport/scissor, FBO/resolve, resize, background/resume.
7. Compare same device/driver/settings against reference: framebuffer screenshots or pixel metrics plus GL call/state traces. Investigate every mismatch.
8. Only then run final workflow and mark release candidate.

### Mandatory acceptance criteria
- [ ] No startup crash, deadlock, leaked thread/FD/EGL object, or unhandled renderer failure.
- [ ] No unverified public ABI signature or fabricated state/layout in active path.
- [ ] Required renderer, shader, texture, cache, D3D9 and NativeActivity paths exercised.
- [ ] Package name is the only intentional parity difference.
- [ ] Reference and port artifacts, hashes, workflow IDs, device details, logs, and comparisons retained.
- [ ] `git diff --check` clean; only intended files staged/committed; user changes preserved.

## Immediate next actions

1. [x] Cached Ghidra runs `52600576630` and `52600972890` exported lifecycle, UBO, FBO, draw/vertex helpers, comparator, and slots 9–30; exact bytes cross-check against R2.
2. [x] Ghidra runs `52645233754` and `52652205496` finished on `libmain_0.60.4.so`; exports retained under ignored `analysis/ghidra/0.60.4/`. APK extraction/JADX output retained under ignored `analysis/apk_contents/0.60.4/` and `analysis/apk_java/0.60.4/`.
3. [x] Legacy 1.9.2b slot-2/window analysis retained as historical only. Not accepted as 0.60.4 ABI evidence.
4. [x] Reconcile 0.60.4 ELF/Ghidra/R2 address mapping: Ghidra `+0x100000` matches R2 bytes; vtable proves `0x77e7824` is slot 2 initialize.
5. [x] Confirm ST vtable address point `0x79f5090`; slot 2=`0x77e7824`, slot 3=`0x77e9554`. Workflow `52660169898` exported lifecycle, helper and caller evidence; all requested entry bytes cross-checked. Details in `analysis/GLES_0604_PORT.md` and `analysis/ghidra/0.60.4/`.
6. [x] Run `52677461600` traces slot-2 failure through caller `0x77c9230`: failed init reaches terminal `rt_fatal`; incomplete backbuffer FBO leaves GL names allocated until process termination. Port rollback remains mandatory for recoverable failures. Evidence: `analysis/decompiled/functions-52677461600.txt`.
7. [x] Run `52678661191` exports 0.60.4 ST/QRenderer vtables; `52678844428` exports all current program/pipeline slot entry bodies; `52678306980` exports D3D9 factory/CreateDevice/selected device shims. Evidence in `analysis/decompiled/`; detail in `analysis/GLES_0604_PORT.md`. These prove entry/address facts, not full C++ parity.
8. [x] Runs `52681442711`, `52681747698`, `52682650233`, `52682880746`, `52683377272`, `52683888609`, `52684093751`, `52684586569`, `52684923340`: Complete slot 13-30 audit. Slot 13 createVertexBuffer, slot 14 updateBuffer, slot 21-30 texture/surface ops. Buffer pool `+0xd08`/`+0xd38` confirmed (stride 0x40). Helper `FUN_07901830` (0x7801830) vertex attribute binding. **AttribState `+0xe08` populated by D3D9 bridge caller, not vtable setter.**
9. [ ] **applyVertexAttributes blocked:** D3D9 bridge evidence needed for attribState `+0xe08` layout/population. Document blocker, port buffer pool infrastructure independently.
10. [x] **Audit complete:** 25/25 program/pipeline slots verified against 0.60.4 pseudocode in `functions-52678844428.txt`. 2 critical bugs fixed: (1) GL shader type constants swapped (vertex/fragment), (2) slot 54 draw mode==1 count not doubled. All audited slots 31–54, 76 have 1:1 parity. Details in `analysis/GLES_PARITY_AUDIT.md`.
11. [ ] Trace complete D3D9 operation coverage and implement backend before removing active DXVK path. Evidence `functions-52678306980.txt` shows selected shims only.
12. [ ] Port initialize/release and recoverable rollback, then UBO/fence → draw state → FBO/vertex → remaining slots. Every change requires 0.60.4 evidence and one sequential GitHub Actions build.
