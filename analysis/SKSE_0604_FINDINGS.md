# SKSE host findings — Skyrim Android 0.60.4

Baseline: pinned `analysis/raw/0604/lib/arm64-v8a/libmain.so`, SHA-256 `5fbb225a861de5fd4c2b1414a89592aba09824d5e044191570ac9739f4fb26bc`. Ghidra exports: `analysis/ghidra/0.60.4/functions-52652205496.txt`, callback-focused `analysis/decompiled/functions-52672644549.txt`, loader functions `analysis/decompiled/functions-52676241766.txt`, and string-target export `analysis/decompiled/functions-52676632534.txt`; `SDL_main` entry ELF `0x7665048` / Ghidra `0x7765048`. Runs `52672644549`, `52676241766`, and `52676632534` completed successfully.

## Observed in reference

- `SDL_main` checks `port_flag("skse", ...)`; if enabled, calls `fopen("skse_1_9_32.dll", "rb")` (Ghidra export lines 4735–4745). Relative path uses process working directory, not an explicitly constructed `<g_game_dir>` path.
- If DLL exists, it closes file and validates guest TESV code at `0x00F56831` against expected `-0x18`. On match, it registers entry hook at guest `WinMain = image_base + 0x00F56836`, callback `0x07666f9c` (`rt_set_entry_hook`, referenced at `0x7666304` and called at `0x7666314`). On mismatch, it logs SKSE not loaded; absent DLL logs only when logging enabled.
- It reads `DefaultHeapInitialAllocMB` (default `0x200` MiB) and `ScrapHeapSizeMB` (default `0x100` MiB), caps values at `0x500` and `0x200`, then patches guest constants at `0x00687e89` and `0x00a4e6bf` (`scrap << 20`) and calls `rt_code_written` (lines 4754–4772).
- Ghidra exports `analysis/decompiled/functions-52672171982.txt` and `analysis/decompiled/functions-52672644549.txt` map callback `0x07666f9c` to `0x07766f9c`, size 3,348 bytes. It begins with `rt_load_library("skse_1_9_32.dll")`; callback then runs opt-in `LB_SKSE_TEST`, `LB_SKSE_TEST_TRUEHUD`, and `LB_SKSE_TEST_PATHS` branches. These exercise `rt_invoke` against `TrueHUD.dll` and Windows path/profile/heap APIs, then exit. The `LB_SKSE_TEST_PATHS` branch constructs and checks `Data\\SKSE\\Plugins`, but does not enumerate DLLs or dispatch `SKSEPlugin_Query/Load`.
- Follow-up Ghidra run `52676241766` exported `rt_resolve_proc` (`0x76584f4`), `rt_load_dll_file` (`0x7664294`), `SDL_main` (`0x7665048`), and `rt_plugin_guarded_invoke` (`0x7657f90`): `analysis/decompiled/functions-52676241766.txt`. In `rt_resolve_proc`, import resolution checks names `SKSEPlugin_Query` and `SKSEPlugin_Load`; for a matching name from a module whose name does not start `skse_`, it allocates a 16-byte guest trampoline that redirects through `rt_plugin_guarded_invoke`. This wraps an already-resolved imported address; it is not evidence of plugin discovery or a caller dispatching Query/Load.
- `rt_load_dll_file` opens one explicit path, validates a 32-bit x86 PE, maps/interprets it, invokes TLS callbacks and `DllMain`; it does not enumerate `Data/SKSE/Plugins` or look up SKSE exports in this function. `SDL_main`'s startup list loads configured `g_dll_modules`, then TESV.exe. No Query/Load dispatch appears in reviewed startup or callback code. Plugin enumeration, dependency policy, ABI/version checks, and rollback remain unproven.
- Established facts: detection, version gate, WinMain hook, heap overrides, callback's opt-in compatibility-test branches, and import-time guarded trampoline creation for matching export names. No plugin enumeration or Query/Load dispatch proven.

## Current port gap

- `runtime/skse_shims.c:167–179`: `rt_plugin_disabled` always returns 0; `rt_load_dll_file` is no-op; `plus_guards_init` no-op.
- `preload_scan()` scans `Data/SKSE/Plugins/*_preload.txt`, then calls no-op loader. Repository search finds no caller of `preload_scan()` outside its definition.
- `runtime/main.c:55–168` has PE loading logic, but it is `static`; it resolves imports/exports and runs no plugin lifecycle by itself. Main loads only generated `g_dll_modules` then TESV.exe (`main.c:461–480`). It does not provide proven SKSE dynamic-plugin load flow.
- Current input shims at `skse_shims.c:395–430` already read SDL key state; they are not permanent zero stubs. `GetAsyncKeyState` handles left mouse from `dt_state`; `GetKeyState` lacks that mouse special case. No claim yet that this exactly matches reference or KHAOS requirements.

## Fix order

1. Recover full reference hook callback `0x07666f9c`, its direct callees, and every plugin-load path before adding SKSE plugin dispatch. Confirm whether callback enumerates `Data/SKSE/Plugins`, invokes Query/Load, or routes through another guest loader.
2. Map `rt_set_entry_hook` and guest entry semantics in this port. Do not invent callback timing or pass an incompatible SKSE interface.
3. Replace no-op plugin loader only after PE relocation/import/export, module lifetime, DllMain, SKSE Query/Load and failure rollback contracts are known. Reuse/refactor `load_pe` only if its mapping and address allocation support multiple arbitrary DLLs safely.
4. Add regression checks for absent DLL, wrong TESV version, valid hook entry, config defaults/caps, and plugin Query/Load ordering; run device validation for real plugins.

No runtime changes made from incomplete callback evidence. `analysis/patch/build/scanner.c` unchanged.
