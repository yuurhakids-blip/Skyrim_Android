# Roadmap parity Skyrim_Android vs `skyrim_gfx-1.9.2b.apk`

Tanggal status: 2026-12-30. Referensi native: `libmain.so`, arm64-v8a, MD5 `72957d797c83dea358fb8f91e8d6f570`, SHA-256 `0396c1066775a153879b6e26340fd5e7ba4de5879a83be69c97509aac70bd515`.

## Sasaran dan aturan wajib

**Sasaran:** parity perilaku 1:1 dengan referensi, kecuali package name. Hapus DXVK dan seluruh jalur Vulkan aktif dari app; jalur game gunakan custom D3D9-to-GLES3 engine referensi. Vulkan baru boleh ditambahkan lagi kelak sebagai implementasi mandiri, bukan DXVK.

**MUST — gerbang untuk setiap port:**

1. Jangan ubah ABI virtual sebelum register, stack args, return, dan caller cocok dengan bukti.
2. Jangan isi TODO dengan stub, default, atau tebakan. Kalau field/ownership belum diketahui, tetap blocked.
3. Setiap perubahan runtime harus punya bukti: alamat referensi, artifact disassembly/decompile, caller, field offsets, dan uji perilaku.
4. Jangan ubah path config yang diwajibkan: `/storage/emulated/0/games/Skyrim/dxvk.conf`.
5. Validasi build hanya melalui GitHub Actions, satu workflow per giliran. Jangan menjalankan build Android lokal.
6. Simpan dan cross-check hasil Ghidra dengan disassembly. Pseudocode Ghidra bukan bukti ABI tunggal.
7. Pertahankan perubahan kerja, launcher icon, dan artifact yang belum dilacak; jangan hapus/overwrite tanpa alasan.
8. Jangan klaim parity sampai startup, render, format asset, cache, dan jalur error lolos verifikasi.

## Status ringkas

| Area | Status | Prioritas |
|---|---|---:|
| GLESv3/EGL link | Selesai menurut findings | P0 |
| `Renderer` 82-slot map/header | Header ada; signature tertentu masih belum terverifikasi | P0 |
| Program/pipeline/constants | Sebagian besar slot 31–54 dan 76 sudah dipetakan/diport; `applyDrawState` masih partial | P0 |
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
| Custom D3D9 bridge; hapus DXVK/Vulkan aktif | Bridge GLES-compatible belum tersedia; port pengganti diperlukan sebelum runtime game dapat dirender | P0 |
| PipelineState exact layout | Fabricated/unverified; belum aman | P0 |
| GHA headless analysis | Workflow disiapkan; hasil analisis perlu ditinjau | P0 enabler |

Rujukan bukti rinci: `analysis/GLES_RENDERER_FINDINGS.md`, `analysis/NATIVE_ACTIVITY_STARTUP_FINDINGS.md`, `analysis/decompiled/`.

## Phase 0 — Baseline, evidence, dan workflow

- [x] Pin referensi pakai MD5/SHA-256 di atas.
- [x] Simpan pseudocode/disassembly lokal yang sudah dikumpulkan.
- [ ] Jalankan Ghidra headless di GitHub Actions, ekspor fungsi, xrefs, dan project ke release privat.
- [ ] Catat run ID, commit SHA, input hash, tool version, command, dan output artifact pada findings.
- [x] Buat baseline APK build lewat GitHub Actions run `52608029300` pada commit `559832f`; build/sign/artifact sukses. Ini belum validasi runtime GLES.
- [ ] Simpan baseline logs, APK hash, manifest, `DT_NEEDED`, exported symbols, dan package ID.

**Exit gate MUST:** build baseline repeatable; semua input referensi punya hash; tidak ada output analisis yang dipublikasikan dari repo public.

## Phase 1 — ABI, object model, wrappers

### 1.1 `gfx::Renderer` ABI
- [x] Peta 82 slot dan ukuran vtable `0x2a0` tercatat.
- [ ] Tutup signature tiap slot memakai PDR + call-site register/stack + return behavior.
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

## Phase 7 — Custom D3D9 bridge and complete DXVK/Vulkan removal

- [ ] Reconstruct `Direct3DCreate9` custom object and `B_IDirect3D*` vtables, COM refcounts, error returns, device/state calls. Current `runtime/d3d9_bridge.cpp` calls host `Direct3DCreate9`; `runtime/d3d9_bridge_gen.cpp` forwards D3D9 methods to host COM.
- [ ] Add custom D3D9 device/state-to-Renderer mapping. No existing bridge reaches `gfx::Renderer`; current `GLES3Renderer` lacks clear/present/RT/depth-stencil integration. Smallest candidate is `Clear`, but current marshaller still uses host D3D9 and requires a real renderer/context owner before conversion.
- [ ] Replace every active DXVK-backed D3D9 operation with custom D3D9 → GLES3 equivalent; track compile/link boundaries so DXVK can be removed cleanly.
- [ ] Remove DXVK library/subtree, Vulkan loader hooks, `SDL_WINDOW_VULKAN` path, DXVK HUD/cache plumbing, Vulkan manifest feature, and DXVK-only workflow steps. Do not leave Vulkan linked or loaded in APK; preserve `/storage/emulated/0/games/Skyrim/dxvk.conf` path as requested, even if renderer no longer reads it.
- [ ] Keep future Vulkan implementation out of current build; add later as separate backend only when explicitly started.
- [ ] Reconstruct exact `PipelineState` byte layout (`0x50`) and `samePipe` comparisons, including unaligned fields.
- [ ] Verify final APK has no `libvulkan` dependency, DXVK library, Vulkan manifest requirement, or DXVK runtime hooks; keep the required config file path intact but unused by the GLES backend.

**Exit gate MUST:** call graph from game startup reaches custom D3D9 → renderer → GLES3; no unexpected Vulkan/DXVK path.

## Phase 8 — Java/Android packaging and integration

- [ ] Compare manifest, permissions, NativeActivity declaration, ABI filters, SDL library order, asset paths, package/application metadata.
- [ ] Preserve package-name-only intentional difference; document all other manifest differences.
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
2. [x] Slot 2 ABI corrected: `initialize(SDL_Window*, uint32_t width, uint32_t height)`, verified through QRenderer wrapper, GL-thread worker, and backbuffer helper. Public header updated; implementation still blocked.
3. [x] Window caller traced: `SDL_main → platform_init (SDL_Init + SDL_CreateWindow) → FUN_078c9230 → createGLES3Renderer → slot 2(window,width,height)`. This is separate from `ANativeActivity_onCreate`; do not initialize renderer there.
4. [ ] Port/reconstruct the reference GLES platform window path and NativeActivity callback/event worker. Existing `runtime/platform_sdl.c` uses Vulkan and cannot supply renderer window as-is.
5. [ ] Recover remaining object ownership/layout for context/driver info, RT, VBO, declarations, staged uploads, and fence pools before lifecycle implementation.
6. Port lifecycle in dependency order: initialize/release → UBO ring/fences → draw state → RT/FBO and vertex tables → remaining slot groups.
7. Build only through GitHub Actions, one workflow at a time.
