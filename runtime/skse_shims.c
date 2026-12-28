/* SKSE (Skyrim Script Extender) shims.
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk libmain.so skse_shims_init (0x767d6e4).
 *
 * skse_shims_init() registers SKSE plugin-API functions as host shims so
 * recompiled Skyrim code that imports skse_1_9_32.dll resolves to stubs.
 * Runtime code-patching (rt_code_written) is a no-op in the static
 * recompiler — all code is pre-compiled to C/AArch64.
 */
#include "rt.h"
#include <string.h>

/* ---- rt_code_written: mark guest code as written (no-op for static recompiler) ---- */
void rt_code_written(uint32_t addr, uint32_t size) {
    (void)addr;
    (void)size;
    /* No instruction-cache invalidation needed: all guest code was lifted
     * to C and compiled natively. Kept for symbol compatibility. */
}

/* ---- SKSE plugin API stubs ---- */

/* SKSEPlugin_Query: called by SKSE loader to query plugin version/ABI. */
SHIM(skse_plugin_query) {
    RET(1, 2);   /* success */
}

/* SKSEPlugin_Load: called after Query succeeds. */
SHIM(skse_plugin_load) {
    RET(1, 1);   /* success */
}

/* SKSEPlugin_Version: returns plugin version info. */
SHIM(skse_plugin_version) {
    RET(0, 0);
}

/* SKSE_GetRuntimeVersion: returns Skyrim runtime version. */
SHIM(skse_get_runtime_version) {
    RET(0x01090320, 0);   /* 1.9.32.0 */
}

/* SKSE_GetEditorVersion: returns CK editor version. */
SHIM(skse_get_editor_version) {
    RET(0x01020416, 0);
}

/* SKSE_AllocTrampoline: allocate trampoline memory (stub: return 0). */
SHIM(skse_alloc_trampoline) {
    RET(0, 1);
}

/* SKSE_WriteRelJump: write a relative jump (stub: success). */
SHIM(skse_write_rel_jump) {
    RET(1, 2);
}

/* SKSE_WriteRelCall: write a relative call (stub: success). */
SHIM(skse_write_rel_call) {
    RET(1, 2);
}

/* SKSE_GetCaller: return calling thread/context (stub: 0). */
SHIM(skse_get_caller) {
    RET(0, 0);
}

/* ---- Shim definition table for skse_1_9_32.dll ----
 *
 * Order matches what libmain.so's skse_shims_init registers via
 * rt_register_shims(defs) at g_dll_modules+0x4f0.
 */

#define SKSE_SHIM(name) { "skse_1_9_32", #name, shim_##name }

static const ShimDef g_skse_defs[] = {
    SKSE_SHIM(skse_plugin_query),
    SKSE_SHIM(skse_plugin_load),
    SKSE_SHIM(skse_plugin_version),
    SKSE_SHIM(skse_get_runtime_version),
    SKSE_SHIM(skse_get_editor_version),
    SKSE_SHIM(skse_alloc_trampoline),
    SKSE_SHIM(skse_write_rel_jump),
    SKSE_SHIM(skse_write_rel_call),
    SKSE_SHIM(skse_get_caller),
    { NULL, NULL, NULL },
};

void skse_shims_init(void) {
    rt_register_shims(g_skse_defs);
}
