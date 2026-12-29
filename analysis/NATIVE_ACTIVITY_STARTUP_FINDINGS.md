# NativeActivity startup reconstruction

Reference: `libmain.so`, arm64-v8a, MD5 `72957d797c83dea358fb8f91e8d6f570`.

## Confirmed from disassembly

- `ANativeActivity_onCreate` entry: `0x77c7734`; standard signature matches `runtime/android_main.cpp`.
- It installs callback pointers, creates a state object, initializes mutex/condition, copies saved state when supplied, creates a pipe, starts a detached worker thread, waits for the worker ready flag at state `+0x100`, then stores the state pointer in `activity->instance`.
- Pipe read/write FDs live at state `+0xc0/+0xc4`. Callback bodies write one-byte event codes to the write FD. Observed examples: input `8`, focus `5`, destroy `15`, window-created `12`, resume `11`, pause `13`.
- Callback pointer slots/targets and initialization ordering are recorded in `analysis/decompiled/dis_ANativeActivity_nativeStartup.txt`. Focused callback pseudocode exists for input (`analysis/decompiled/pseudoc_activity_input.txt`), window-created (`analysis/decompiled/pseudoc_activity_windowCreated.txt`), and destroy (`analysis/decompiled/pseudoc_activity_destroy.txt`). Input callback writes byte `8` to activity instance `+0x38` state write FD `+0xc4`; a short write logs an error. Window-created takes state from activity `+0x38`, locks state mutex, clears a lifecycle marker, writes/reads one-byte command data through pipe FD `+0xc4`, waits on condition, then calls an unresolved indirect handler. Destroy writes command `15`, waits for state `+0x108`, unlocks, closes both pipe FDs, destroys condition/mutex, then calls an unresolved indirect handler.
- Worker starts at `0x77c8014`; saved pseudocode is `analysis/decompiled/pseudoc_nativeStartup_worker.txt`. It creates/loads `AConfiguration`, starts another thread using state FDs, signals ready, calls `0x77ba360`, and cleans up configuration/thread resources. The latter function is saved as `analysis/decompiled/pseudoc_nativeStartup_dispatch.txt`.

## Additional callback evidence

Ghidra run `52606379319` exports all 16 callback targets from `ANativeActivity_onCreate`; private result: `/data/data/com.termux/files/usr/tmp/opencode/ghidra-actions-52606379319/functions.txt`. Confirmed callback bodies include input byte `8` (`0x77c7950`), focus state copy + byte `5` (`0x77c79bc`), destroy byte `15` and wait/cleanup (`0x77c7a58`), and window-created byte `12` with condition wait/saved-state transfer (`0x77c7c8c`). Other callbacks forward event bytes through helpers or write bytes `9`, `4`, `3`, `6`, `10`, `14`, `13`, `11`; input-queue callbacks include synchronized queue state/acknowledgment. Event-byte meanings in dispatch still unresolved. This extends static evidence only; no runtime behavior observed. Run `52606673441` exported dispatcher thread functions `0x77bb014` and `0x77ba64c` plus callback helpers. Dispatcher `0x77bb014` handles Android app command integers (including 1,2,11,15), EGL teardown, and marks destroy state; `0x77ba64c` handles `AInputEvent` types and launcher UI controls. Full source is private at `/data/data/com.termux/files/usr/tmp/opencode/ghidra-actions-52606673441/functions.txt`. This is an EGL/launcher event dispatcher, not proof that SDL_main owns startup; worker->game startup linkage remains unresolved.

## Current port gap

`runtime/android_main.cpp` exports matching symbol/signature but assigns renderer as `activity->instance`, installs no callbacks, creates no pipe, starts no worker, skips saved-state copy and ready handshake. It is not equivalent to reference startup and remains unverified.

## Unknown / next evidence

Worker follow-up: `analysis/decompiled/pseudoc_nativeStartup_worker.txt` captures `0x77c8014`; `analysis/decompiled/pseudoc_nativeStartup_dispatch.txt` and new local disassembly `analysis/decompiled/pseudoc_dispatch_loop.txt` capture `0x77ba360`. The dispatcher prepares two 0x400-byte event buffers, then loops through `ALooper_pollOnce` (`0x784b0e0`) using state at `0x8af95f8` and globals under `0x8afc000`. PLT mapping identifies `0x784b0a0` as `eglMakeCurrent`, `0x784b0b0` as `eglDestroyContext`, `0x784b0c0` as `eglDestroySurface`, and `0x784b0d0` as `eglTerminate`. Each returned event can invoke an indirect callback at event-object `+0x10`; event-loop exit clears global handles and invokes a state object's vtable entry at `+0x28`. Poll registration, returned event types, and lifecycle transitions still need call-site mapping before equivalent loop is safe.

Do not replace it with a guessed loop. Recover callback behavior and complete worker/event dispatch before implementing startup parity. Then build only via GitHub Actions and run on Android to verify startup.
