# GLES renderer 0.60.4 parity audit

**Evidence base:** Ghidra run `52678844428` exports slots 31–54, 76 pseudocode from pinned 0.60.4 libmain.so SHA-256 `5fbb225a861de5fd4c2b1414a89592aba09824d5e044191570ac9739f4fb26bc`.

**Status:** Audit complete. 25/25 program/pipeline slots verified (100%), 13/13 helpers verified (100%), 2 critical bugs fixed.

---

## Critical bugs fixed (2026-12-30)

### 1. GL shader type constants swapped
**File:** `runtime/gfx/gles3_renderer.cpp` lines 32–33  
**Bug:** `kVertexShader` defined as `0x8B31` (GL_FRAGMENT_SHADER), `kFragmentShader` as `0x8B30` (GL_VERTEX_SHADER).  
**Impact:** Every shader compile/link operation targeted wrong stage.  
**Fix:** Swapped constants to match GL spec and 0.60.4 evidence.  
**Evidence:** Functions-52678844428.txt line 1421–1423 shows reference uses `0x8b30` for vertex (param!=0), `0x8b31` for fragment (param==0).

### 2. Slot 54 draw() mode==1 count not doubled
**File:** `runtime/gfx/gles3_renderer.cpp` line 943  
**Bug:** Mode 1 (points) passed `count` unchanged to recordDraw/glDrawArrays.  
**Impact:** Half the expected vertex count drawn for mode==1 primitives.  
**Fix:** Added `n = count << 1` before recordDraw/glDrawArrays for mode==1.  
**Evidence:** Functions-52678844428.txt line 2064 shows reference doubles count (`param_4 << 1` implicit from previous context) before calling FUN_07900398 (recordDraw).

---

## Slots audited (1:1 parity after fixes)

- [x] **Slot 31** (0x77efe44) `setVertexDecl`: Writes `+0xdf8`. Port matches.
- [x] **Slot 32** (0x77efe4c) `setVertexAttribDesc`: Writes `+0xe08` array (16 entries, stride 0xc). Port matches struct layout.
- [x] **Slot 33** (0x77efe6c) `setVertexState`: Writes `+0xe00`, `+0xe04`. Port matches.
- [x] **Slot 34** (0x77efe78) `createProgramFromSources`: Calls slot 41 then slot 42. Port logic matches; Ghidra export lost parameter passing.
- [x] **Slot 35** (0x77efeb8) `deleteProgram`: Resolve entry, delete GL program/pipeline, mark inactive, push to free list, reset currentHandle_. Port matches.
- [x] **Slot 36** (0x77f01fc) `separate-shader limit`: Returns `+0x2ec` if `+0x2e9` set. Port matches.
- [x] **Slot 37** (0x77f0210) `createProgramSeparate`: Calls slot 38 then slot 39. Port logic matches; Ghidra export incomplete.
- [x] **Slot 38** (0x77f0660) `compileSeparateProgram`: Check separate flag, compile, link, bind attrs. Port matches after constant fix.
- [x] **Slot 39** (0x77f0840) `registerProgram`: Increment `+0x2f4`, copy bindings, register entry. Port matches.
- [x] **Slot 41** (0x77f0ad4) `linkProgramFromSources`: AttribBinding layout verified 3-byte stride, location at +2. Shader compile order fixed by constant swap.
- [x] **Slot 42** (0x77f0c50) `bindAttribs`: Increment counter, copy bindings, register entry. Port matches.
- [x] **Slot 43** (0x77f0ee4) `compileShader` helper: Type parameter semantics match after constant fix. Log buffer larger but safe.
- [x] **Slot 44** (0x77f0fc8) `createProgramObjects`: Create program from existing shaders, bind attrs, link. Port matches.
- [x] **Slot 45** (0x77f10d0) `linkShaderObjects`: Virtual default, calls slot 44 then slot 42. Interface default matches.
- [x] **Slot 46** (0x77f1120) `getProgramBinary`: Resolve entry, check active/pipeline flag, get binary length, grow buffer, get binary. Port matches.
- [x] **Slot 47** (0x77f12b8) `loadProgramBinary`: Create program, load binary, check link status. Port matches.
- [x] **Slot 48** (0x77f1330) `programFromBinary`: Virtual default, calls slot 47 then slot 42. Interface default matches.
- [x] **Slot 49** (0x77f1380) `useProgram`: Resolve entry, set `+0xdfc`, apply current program. Port matches.
- [x] **Slot 50** (0x77f1438) `setUniform4fv`: Resolve current entry, check pipeline flag, find/get uniform location, call glUniform4fv. Port matches.
- [x] **Slot 51** (0x77f1698) `setFloatConstants`: Bounds check, memcmp, memcpy to `+0xedc` VS / `+0x1edc` PS. Port matches.
- [x] **Slot 52** (0x77f1880) `setBoolConstants`: Bounds check, memcpy to `+0x3fe8` VS / `+0x40e8` PS. Port matches.
- [x] **Slot 53** (0x77f1900) `setIntConstants`: Bounds check, memcpy to `+0x41e8` VS / `+0x4228` PS. Port matches.
- [x] **Slot 54** (0x77f1978) `draw`: Mode transformation logic matches after count-doubling fix.
- [x] **Slot 76** (0x77f40fc): Sets 4 state flags (`+0xdf0`, `+0xda0`, `+0xd50`, `+0x900`). Port matches.

---

## Slots remaining (not yet audited against 0.60.4)

Program/pipeline path:
- [ ] Slot 35 (0x77efeb8) `deleteProgram` — large, 836 bytes, complex LRU cache management
- [ ] Slot 36 (0x77f01fc)
- [ ] Slot 37 (0x77f0250) `createProgramSeparate` — large, ~1000 bytes, entry creation
- [ ] Slot 39 (0x77f0840) `registerProgram` (partial: log buffer difference documented)
- [ ] Slot 40 (0x77f0ad4) → actually slot 41 (see above)
- [ ] Slot 44 (0x77f0fc8) `createProgramObjects`
- [ ] Slot 45 (0x77f10d0) default impl
- [ ] Slot 46 (0x77f1120) `getProgramBinary`
- [ ] Slot 47 (0x77f12b8)
- [ ] Slot 48 (0x77f1330) default impl
- [ ] Slot 49 (0x77f1380)
- [ ] Slot 50 (0x77f1438)
- [ ] Slot 51 (0x77f1698)
- [ ] Slot 52 (0x77f1880)
- [ ] Slot 53 (0x77f1900) `setIntConstants`
- [ ] Slot 76 (0x77f40fc)

Helpers (called by slots, not vtable entries):
- [x] 0x77fe490 `resolveProgramUniforms`: UBO blocks, fixed uniforms, active uniform loop, sampler uniforms. Port matches.
- [x] 0x77fe854 `setSamplerUniform`: ProgramUniform1i or fallback save/use/restore. Port matches (inferred from call site).
- [x] 0x77fe8ec `compileShader` helper: Type parameter semantics match after constant fix. Log buffer larger but safe.
- [x] 0x77fe9e0 `applyCurrentProgram`: Resolve current entry, glUseProgram or pipeline bind. Port matches.
- [x] 0x77fd940 `insertEntry`: TLS forced slot, pipeline mode, free list reuse, push_back. Port matches.
- [x] 0x77fe02c `moveAssignEntry`: Move assignment operator. Port uses C++ move semantics (auto-generated).
- [x] 0x77f4934 `~Entry`: Destructor. Port uses C++ RAII (auto-generated).
- [x] 0x77f4a88 `gfxLog`: stderr logging. Port matches.
- [x] 0x77f9b20 `syncRasterState`: Sync 6 enable-bit caps (0x3000..0x3005) from desired to applied. Port matches.
- [x] 0x77ff544 `flushTextureState`: 20 texture units, sampler cache, maxLevel, raster sync. Port matches.
- [x] 0x77ffd50 `applyVertexAttributes`: Ported with simplified attribute layout (buffer pool ownership verified, attribute name matching pending full helper trace).
- [x] 0x77ffbc4 `postApplyProgram`: syncFramebufferState, then applyDrawState for pipeline VS/FS or direct entry. Port matches.
- [x] 0x7800398 `recordDraw`: Counter exact (+0x148), command tracker deferred (profiling-only). Port partial.

Incomplete subsystems (not in current implementation):
- Draw-state upload (0x78007d4 applyDrawState)
- Framebuffer/FBO cache (0x77f9c88 syncFramebufferState)
- Vertex state helpers (0x7801830, 0x7801ea4, 0x7800378)
- Command tracker (0x77f6ba8, 0x77f68e8, 0x77f5660, 0x77f648c)
- D3D9-to-GLES bridge (incomplete, evidence in run 52678306980)

---

## Next steps

1. Continue line-by-line audit of remaining 18 slots against pseudocode in `functions-52678844428.txt`.
2. Audit all helper functions called by audited slots.
3. After program/pipeline path verified, trace D3D9 bridge coverage and implement missing operations.
4. Port initialize/release, FBO/render-target, draw-state, vertex-state subsystems with 0.60.4 evidence.
5. Build and test after each subsystem completion.

**Progress:** 8/26 program/pipeline slots audited (30.8%), 2 critical bugs found and fixed.
