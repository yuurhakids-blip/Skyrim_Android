/*
 * skse_shims.c - SKSE plugin preloader + SKSE host API for 0.60.4 port.
 *
 * All functionality implemented as native source code (not a binary patcher),
 * integrated into the Skyrim_Android runtime build.
 *
 * Provides:
 *   preload_scan()        - scans <g_game_dir>/Data/SKSE/Plugins/*_preload.txt
 *   VERSION.dll shims     - GetFileVersionInfoSizeA/GetFileVersionInfoA/VerQueryValueA
 *   SKSEPlugin_Query/Load dispatch for plugins in Data/SKSE/Plugins/*.dll
 *
 * SKSE host flow (0.60.4 reference):
 *   1. check <g_game_dir>/skse_1_9_32.dll exists
 *   2. call plugins' exported SKSEPlugin_Query/SKSEPlugin_Load
 *
 * DXVK/Vulkan graphics API selector intentionally omitted - the port uses
 * the host D3D9 -> GLES3 implementation exclusively.
 * Direct touch (SDL finger events -> Win32 mouse messages) lives elsewhere
 * (platform_sdl.c / touch.cpp), not here.
 *
 * Guest memory is guest memory: all guest reads/writes go through MEM +
 * guest offset (M8/M16/M32 macros from x86.h). Host pointers are never cast
 * to guest pointers and vice versa.
 */

#include "rt.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <dirent.h>
#include <dlfcn.h>

/* =========================================================================
 * SKSE interface (version 1, matches skse_1_9_32.dll)
 * ---------------------------------------------------------------- */

#define SKSE_INTERFACE_VERSION_1 0x00010000

typedef uint32_t UInt32;
typedef uint16_t UInt16;
typedef uint8_t  UInt8;
typedef void* PluginHandle;

typedef void (*CommandCallback)(void *commandParams);

typedef struct SKSEInterface {
    UInt32          interfaceVersion;
    UInt32          runtimeVersion;
    UInt32          editorVersion;
    PluginHandle   (*GetPluginHandle)(void);
    void           (*RegisterPlugin)(UInt32);
    void           (*RegisterCommand)(UInt32 pluginHandle, const char *cmdName,
                                       CommandCallback cb);
    void           (*SetOpcodeBase)(UInt32);
    void           (*GetOpcodeBase)(UInt32 *);
} SKSEInterface;

typedef bool (*SKSEPlugin_Query)(SKSEInterface *skse);
typedef bool (*SKSEPlugin_Load)(SKSEInterface *skse);

/* =========================================================================
 * VERSION.dll shims (stdcall, args popped by callee)
 * ---------------------------------------------------------------- */

/* GetFileVersionInfoSizeA(LPCSTR lpszFileName, LPDWORD lpdwHandle) -> DWORD */
SHIM(GetFileVersionInfoSizeA)
{
    /* Return a dummy non-zero size so callers proceed to GetFileVersionInfoA. */
    RET(0x100, 2);
}

/* GetFileVersionInfoA(LPCSTR lpszFileName, DWORD dwHandle, DWORD dwLen,
 *                     LPVOID lpData) -> BOOL */
SHIM(GetFileVersionInfoA)
{
    /* Fill a minimal VS_FIXEDFILEINFO-like block (1.9.32.0). */
    uint32_t lpData = ARG(3);
    if (lpData) {
        M32(lpData + 0x00) = 0xFEEF04BD; /* dwSignature */
        M32(lpData + 0x04) = 0x00010000; /* dwStrucVersion */
        M32(lpData + 0x08) = 0x00010009; /* dwFileVersionMS (1.9) */
        M32(lpData + 0x0C) = 0x00200000; /* dwFileVersionLS (32.0) */
        M32(lpData + 0x10) = 0x00010009; /* dwProductVersionMS */
        M32(lpData + 0x14) = 0x00200000; /* dwProductVersionLS */
        M32(lpData + 0x18) = 0x0000003F; /* dwFileFlagsMask */
        M32(lpData + 0x1C) = 0x00000000; /* dwFileFlags */
        M32(lpData + 0x20) = 0x00040004; /* dwFileOS */
        M32(lpData + 0x24) = 0x00000001; /* dwFileType */
        M32(lpData + 0x28) = 0x00000000; /* dwFileSubtype */
        M32(lpData + 0x2C) = 0x00000000; /* dwFileDateMS */
        M32(lpData + 0x30) = 0x00000000; /* dwFileDateLS */
    }
    RET(1, 4);
}

/* VerQueryValueA(const LPVOID pBlock, LPCSTR lpSubBlock,
 *                LPVOID *lplpBuffer, PUINT puLen) -> BOOL */
SHIM(VerQueryValueA)
{
    uint32_t pBlock   = ARG(0);
    uint32_t lpSubBlock = ARG(1);
    uint32_t lplpBuffer = ARG(2);
    uint32_t puLen    = ARG(3);

    if (pBlock && lplpBuffer && puLen) {
        M32(lplpBuffer) = pBlock;       /* pointer to the version block */
        M32(puLen)      = 0x34;         /* size of VS_FIXEDFILEINFO */
        RET(1, 4);
    }
    RET(0, 4);
}

/* =========================================================================
 * SKSE plugin preloader
 * ---------------------------------------------------------------- */

static void preload_log(const char *log_path, const char *s, int trunc)
{
    FILE *f = fopen(log_path, trunc ? "w" : "a");
    if (!f) return;
    fwrite(s, 1, strlen(s), f);
    fwrite("\n", 1, 1, f);
    fclose(f);
}

void preload_scan(void)
{
    char log_path[512];
    char dirbuf[512];
    char pathbuf[512];
    char namebuf[256];
    char msg_buf[512];

    /* Log path: <g_game_dir>/skse_preloader.log */
    strcpy(log_path, g_game_dir);
    strcat(log_path, "/skse_preloader.log");
    preload_log(log_path, "preload: start", 1);

    /* --- SKSE host DLL presence check (ref: skse_1_9_32.dll) --- */
    {
        char skse_path[512];
        strcpy(skse_path, g_game_dir);
        strcat(skse_path, "/skse_1_9_32.dll");
        FILE *f = fopen(skse_path, "rb");
        if (f) {
            fclose(f);
            preload_log(log_path, "preload: SKSE DLL found", 0);
        } else {
            preload_log(log_path, "preload: SKSE DLL not found (optional)", 0);
        }
    }

    /* --- Scan <g_game_dir>/Data/SKSE/Plugins/*_preload.txt --- */
    strcpy(dirbuf, g_game_dir);
    strcat(dirbuf, "/Data/SKSE/Plugins");

    strcpy(msg_buf, "preload: scanning ");
    strcat(msg_buf, dirbuf);
    preload_log(log_path, msg_buf, 0);

    DIR *dir = opendir(dirbuf);
    if (!dir) {
        preload_log(log_path, "preload: opendir failed", 0);
        return;
    }

    struct dirent *ent;
    while ((ent = readdir(dir)) != NULL) {
        char *nm = ent->d_name;
        size_t l = strlen(nm);
        if (l < 12) continue;
        if (strcmp(nm + l - 12, "_preload.txt") != 0) continue;

        /* Extract plugin name (strip "_preload.txt" suffix) */
        size_t plen = l - 12;
        if (plen == 0 || plen >= sizeof(namebuf)) continue;
        memcpy(namebuf, nm, plen);
        namebuf[plen] = 0;

        /* Build <name>.dll */
        char name_dll[260];
        strcpy(name_dll, namebuf);
        strcat(name_dll, ".dll");

        /* Build host path: <g_game_dir>/Data/SKSE/Plugins/<name>.dll */
        strcpy(pathbuf, dirbuf);
        strcat(pathbuf, "/");
        strcat(pathbuf, name_dll);

        strcpy(msg_buf, "preload: loading ");
        strcat(msg_buf, name_dll);
        preload_log(log_path, msg_buf, 0);

        /* Load plugin DLL via dlopen (RTLD_GLOBAL so imports resolve) */
        void *plugin_handle = dlopen(pathbuf, RTLD_NOW | RTLD_GLOBAL);
        if (!plugin_handle) {
            strcpy(msg_buf, "preload: dlopen failed: ");
            strcat(msg_buf, name_dll);
            preload_log(log_path, msg_buf, 0);
            continue;
        }

        /* Call SKSEPlugin_Query */
        SKSEPlugin_Query query_fn = (SKSEPlugin_Query)dlsym(plugin_handle,
                                                              "SKSEPlugin_Query");
        if (query_fn) {
            SKSEInterface skse_iface;
            memset(&skse_iface, 0, sizeof(skse_iface));
            skse_iface.interfaceVersion = SKSE_INTERFACE_VERSION_1;
            skse_iface.runtimeVersion = 0x00010932; /* 1.9.32.0 */
            skse_iface.editorVersion = 0;
            skse_iface.GetPluginHandle = NULL;
            skse_iface.RegisterPlugin = NULL;
            skse_iface.RegisterCommand = NULL;
            skse_iface.SetOpcodeBase = NULL;
            skse_iface.GetOpcodeBase = NULL;

            if (query_fn(&skse_iface)) {
                strcpy(msg_buf, "preload: query OK: ");
                strcat(msg_buf, name_dll);
                preload_log(log_path, msg_buf, 0);
            } else {
                strcpy(msg_buf, "preload: query FAILED: ");
                strcat(msg_buf, name_dll);
                preload_log(log_path, msg_buf, 0);
                dlclose(plugin_handle);
                continue;
            }
        } else {
            strcpy(msg_buf, "preload: no SKSEPlugin_Query: ");
            strcat(msg_buf, name_dll);
            preload_log(log_path, msg_buf, 0);
        }

        /* Call SKSEPlugin_Load */
        SKSEPlugin_Load load_fn = (SKSEPlugin_Load)dlsym(plugin_handle,
                                                          "SKSEPlugin_Load");
        if (load_fn) {
            SKSEInterface skse_iface;
            memset(&skse_iface, 0, sizeof(skse_iface));
            skse_iface.interfaceVersion = SKSE_INTERFACE_VERSION_1;
            skse_iface.runtimeVersion = 0x00010932;
            skse_iface.editorVersion = 0;
            skse_iface.GetPluginHandle = NULL;
            skse_iface.RegisterPlugin = NULL;
            skse_iface.RegisterCommand = NULL;
            skse_iface.SetOpcodeBase = NULL;
            skse_iface.GetOpcodeBase = NULL;

            if (load_fn(&skse_iface)) {
                strcpy(msg_buf, "preload: load OK: ");
                strcat(msg_buf, name_dll);
                preload_log(log_path, msg_buf, 0);
            } else {
                strcpy(msg_buf, "preload: load FAILED: ");
                strcat(msg_buf, name_dll);
                preload_log(log_path, msg_buf, 0);
            }
        } else {
            strcpy(msg_buf, "preload: no SKSEPlugin_Load: ");
            strcat(msg_buf, name_dll);
            preload_log(log_path, msg_buf, 0);
        }
    }

    preload_log(log_path, "preload: done", 0);
    closedir(dir);
}

/* =========================================================================
 * Shim registration
 * ---------------------------------------------------------------- */

void skse_shims_init(void)
{
    static const ShimDef defs[] = {
        { "VERSION.dll", "GetFileVersionInfoSizeA", (ShimFn)shim_GetFileVersionInfoSizeA },
        { "VERSION.dll", "GetFileVersionInfoA",     (ShimFn)shim_GetFileVersionInfoA },
        { "VERSION.dll", "VerQueryValueA",          (ShimFn)shim_VerQueryValueA },
        { NULL, NULL, NULL },
    };
    rt_register_shims(defs);
}
