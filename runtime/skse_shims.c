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
 */

#include "rt.h"
#include "game.h"
#include "x86.h"
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <dlfcn.h>
#include <dirent.h>
#include <pthread.h>

extern uint8_t *MEM;
extern int dt_screen[2];

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

/* math functions used by shader shims */
extern double dt_acos(double);
extern double dt_atan2(double, double);
extern double dt_log(double);
extern double dt_fmod(double, double);
extern double dt_pow(double, double);

/* Shim ABI: void fn(CPU *c); c->r[0]=eax/ret, c->r[4]=esp */
#define SHIM_ESP(c) ((uint32_t)((CPU *)c)->r[4])
#define SHIM_RET(c, v) do { ((CPU *)c)->r[0] = (uint32_t)(v); } while (0)
#define SHIM_ADV(c, n) do { ((CPU *)c)->r[4] += 4 + 4 * (n); } while (0)
#define SHIM_ARG(c, n) rd32(SHIM_ESP(c) + 4 + 4 * (n))

typedef struct {
    const char *dll;
    const char *name;
    void (*fn)(void *);
} shim_entry_t;

/* Forward declarations for functions defined later in this file */
static void register_version_shims(void);
static void register_misc_shims(void);

static inline uint8_t *guest_mem(void) { return MEM; }

static inline uint32_t rd32(uintptr_t a) {
    return (uint32_t)MEM[a] | ((uint32_t)MEM[a+1] << 8) |
           ((uint32_t)MEM[a+2] << 16) | ((uint32_t)MEM[a+3] << 24);
}

static inline void wr32(uintptr_t a, uint32_t v) {
    MEM[a]   = (uint8_t)(v & 0xFF);
    MEM[a+1] = (uint8_t)((v >> 8) & 0xFF);
    MEM[a+2] = (uint8_t)((v >> 16) & 0xFF);
    MEM[a+3] = (uint8_t)((v >> 24) & 0xFF);
}

/* =========================================================================
 * SKSE host interface (interface version 1)
 * ---------------------------------------------------------------- */

#define SKSE_INTERFACE_VERSION_1 0x00010000

typedef uint32_t UInt32;
typedef uint16_t UInt16;
typedef uint8_t UInt8;
typedef void* PluginHandle;

typedef void (*CommandCallback)(void *commandParams);

typedef struct SKSEInterface {
    UInt32 interfaceVersion;
    UInt32 runtimeVersion;
    UInt32 editorVersion;
    PluginHandle (*GetPluginHandle)(void);
    void (*RegisterPlugin)(UInt32);
    void (*RegisterCommand)(UInt32 pluginHandle, const char *cmdName, CommandCallback cb);
    void (*SetOpcodeBase)(UInt32);
    void (*GetOpcodeBase)(UInt32 *);
} SKSEInterface;

/* SKSE plugin function signatures */
typedef bool (*SKSEPlugin_Query)(SKSEInterface *skse);
typedef bool (*SKSEPlugin_Load)(SKSEInterface *skse);

/* Runtime symbols resolved by the linker / runtime */
extern char g_game_dir[];
extern int rt_plugin_disabled(const char *name);
extern void plus_guards_init(void);

/* Stubs for runtime functions not yet implemented elsewhere */
int rt_plugin_disabled(const char *name) {
    (void)name;
    return 0; /* nothing disabled by default */
}

void rt_load_dll_file(const char *path, const char *name) {
    (void)path; (void)name;
    /* Stub: real DLL loading would use dlopen + import resolution */
}

void plus_guards_init(void) {
    /* No-op for static recompiler: all guest code pre-compiled */
}

/* =========================================================================
 * SKSE Plugin Preloader
 * ---------------------------------------------------------------- */

static void preload_log_line(const char *log_path, const char *s) {
    void *f = fopen(log_path, "a");
    if (!f) return;
    fwrite(s, 1, strlen(s), f);
    fwrite("\n", 1, 1, f);
    fclose(f);
}

static void preload_log_begin(const char *log_path, const char *s) {
    void *f = fopen(log_path, "w");
    if (!f) return;
    fwrite(s, 1, strlen(s), f);
    fwrite("\n", 1, 1, f);
    fclose(f);
}

void preload_scan(void) {
    char dirbuf[512];
    char pathbuf[512];
    char namebuf[256];
    char name_dll[260];
    char log_path[512];
    char msg_buf[512];
    size_t plen;

    /* Log path: <g_game_dir>/skse_preloader.log */
    strcpy(log_path, g_game_dir);
    strcat(log_path, "/skse_preloader.log");
    preload_log_begin(log_path, "preload: start");

    /* Must be registered before preloaded plugins resolve their imports. */
    register_version_shims();
    preload_log_line(log_path, "preload: VERSION shims registered");
    register_misc_shims();
    preload_log_line(log_path, "preload: misc shims registered");

    /* --- SKSE host DLL loading (ref: skse_1_9_32.dll) --- */
    {
        char skse_path[512];
        strcpy(skse_path, g_game_dir);
        strcat(skse_path, "/skse_1_9_32.dll");
        void *skse_handle = dlopen(skse_path, RTLD_NOW | RTLD_GLOBAL);
        if (skse_handle) {
            preload_log_line(log_path, "preload: SKSE DLL loaded");
        } else {
            preload_log_line(log_path, "preload: SKSE DLL not found (optional)");
        }
        (void)skse_handle;
    }

    /* Dir path: <g_game_dir>/Data/SKSE/Plugins */
    strcpy(dirbuf, g_game_dir);
    strcat(dirbuf, "/Data/SKSE/Plugins");

    strcpy(msg_buf, "preload: scanning ");
    strcat(msg_buf, dirbuf);
    preload_log_line(log_path, msg_buf);

    void *dir = opendir(dirbuf);
    if (!dir) {
        preload_log_line(log_path, "preload: opendir failed");
        plus_guards_init();
        return;
    }

    struct dirent *ent;
    while ((ent = readdir(dir)) != NULL) {
        char *nm = ent->d_name;
        size_t l = strlen(nm);
        if (l < 12) continue;

        /* Check suffix "_preload.txt" */
        if (strcmp(nm + l - 12, "_preload.txt") != 0) continue;

        /* Extract plugin name */
        plen = l - 12;
        if (plen == 0 || plen >= sizeof(namebuf)) continue;
        memcpy(namebuf, nm, plen);
        namebuf[plen] = 0;

        /* Build name_dll: <name>.dll */
        strcpy(name_dll, namebuf);
        strcat(name_dll, ".dll");

        /* Check if disabled */
        if (rt_plugin_disabled(name_dll)) {
            strcpy(msg_buf, "preload: disabled: ");
            strcat(msg_buf, name_dll);
            preload_log_line(log_path, msg_buf);
            continue;
        }

        /* Build host path: <g_game_dir>/Data/SKSE/Plugins/<name>.dll */
        strcpy(pathbuf, dirbuf);
        strcat(pathbuf, "/");
        strcat(pathbuf, name_dll);

        strcpy(msg_buf, "preload: loading ");
        strcat(msg_buf, name_dll);
        preload_log_line(log_path, msg_buf);

        /* Load plugin DLL via dlopen */
        void *plugin_handle = dlopen(pathbuf, RTLD_NOW | RTLD_GLOBAL);
        if (!plugin_handle) {
            strcpy(msg_buf, "preload: dlopen failed: ");
            strcat(msg_buf, name_dll);
            preload_log_line(log_path, msg_buf);
            continue;
        }

        /* Call SKSEPlugin_Query */
        SKSEPlugin_Query query_fn = (SKSEPlugin_Query)dlsym(plugin_handle, "SKSEPlugin_Query");
        if (query_fn) {
            SKSEInterface skse_iface = {0};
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
                preload_log_line(log_path, msg_buf);
            } else {
                strcpy(msg_buf, "preload: query FAILED: ");
                strcat(msg_buf, name_dll);
                preload_log_line(log_path, msg_buf);
                dlclose(plugin_handle);
                continue;
            }
        } else {
            strcpy(msg_buf, "preload: no SKSEPlugin_Query: ");
            strcat(msg_buf, name_dll);
            preload_log_line(log_path, msg_buf);
        }

        /* Call SKSEPlugin_Load */
        SKSEPlugin_Load load_fn = (SKSEPlugin_Load)dlsym(plugin_handle, "SKSEPlugin_Load");
        if (load_fn) {
            SKSEInterface skse_iface = {0};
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
                preload_log_line(log_path, msg_buf);
            } else {
                strcpy(msg_buf, "preload: load FAILED: ");
                strcat(msg_buf, name_dll);
                preload_log_line(log_path, msg_buf);
            }
        } else {
            strcpy(msg_buf, "preload: no SKSEPlugin_Load: ");
            strcat(msg_buf, name_dll);
            preload_log_line(log_path, msg_buf);
        }
    }

    preload_log_line(log_path, "preload: done");
    closedir(dir);
    plus_guards_init();
}

/* =========================================================================
 * VERSION.dll shims
 * ---------------------------------------------------------------- */

static void ver_get_size(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint8_t *gm = MEM;
    uint32_t phandle = rd32((uintptr_t)(gm + esp + 8));
    if (phandle) wr32((uintptr_t)(gm + phandle), 0);
    SHIM_RET(c, 0x100);
    SHIM_ADV(c, 3);
}

static void ver_get_info(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint8_t *gm = MEM;
    uint32_t data = rd32((uintptr_t)(gm + esp + 16));
    uint32_t len = rd32((uintptr_t)(gm + esp + 12));
    if (data && len >= 0x34) {
        uint8_t *p = gm + data;
        uint32_t i, z = len < 0x40 ? len : 0x40;
        for (i = 0; i < z; i++) p[i] = 0;
        /* VS_FIXEDFILEINFO: file 1.9.32.0 */
        wr32((uintptr_t)(p + 0x00), 0xFEEF04BD);
        wr32((uintptr_t)(p + 0x04), 0x00010000);
        wr32((uintptr_t)(p + 0x08), 0x00010009);
        wr32((uintptr_t)(p + 0x0C), 0x00200000);
        wr32((uintptr_t)(p + 0x10), 0x00010009);
        wr32((uintptr_t)(p + 0x14), 0x00200000);
        wr32((uintptr_t)(p + 0x18), 0x0000003F);
        wr32((uintptr_t)(p + 0x1C), 0x00000000);
        wr32((uintptr_t)(p + 0x20), 0x00040004);
        wr32((uintptr_t)(p + 0x24), 0x00000001);
        wr32((uintptr_t)(p + 0x28), 0x00000000);
        wr32((uintptr_t)(p + 0x2C), 0x00000000);
        wr32((uintptr_t)(p + 0x30), 0x00000000);
        SHIM_RET(c, 1);
    } else {
        SHIM_RET(c, 0);
    }
    SHIM_ADV(c, 5);
}

static void ver_query_value(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint8_t *gm = MEM;
    uint32_t block = rd32((uintptr_t)(gm + esp + 4));
    uint32_t outptr = rd32((uintptr_t)(gm + esp + 12));
    uint32_t outlen = rd32((uintptr_t)(gm + esp + 16));
    if (block) {
        if (outptr) wr32((uintptr_t)(gm + outptr), block);
        if (outlen) wr32((uintptr_t)(gm + outlen), 0x34);
        SHIM_RET(c, 1);
    } else {
        SHIM_RET(c, 0);
    }
    SHIM_ADV(c, 5);
}

static void register_version_shims(void) {
    shim_entry_t t[3];
    memset(t, 0, sizeof(t));

    t[0].dll = "VERSION.dll";
    t[0].name = "GetFileVersionInfoSizeA";
    t[0].fn = ver_get_size;
    t[1].dll = "VERSION.dll";
    t[1].name = "GetFileVersionInfoA";
    t[1].fn = ver_get_info;
    t[2].dll = "VERSION.dll";
    t[2].name = "VerQueryValueA";
    t[2].fn = ver_query_value;

    rt_register_shims((const ShimDef *)t);
}

/* =========================================================================
 * Misc import shims (0.60.4) — imports the port logs as "has no shim yet"
 * and aborts on first call (rt_call: "unimplemented import %s").
 *
 * CPU struct (x86.h): r[8] @0x00 (r[4]=esp @0x10), x87 double st[8] @0x30,
 * top @0x70. cdecl shims advance esp by 4 only (caller pops args); stdcall
 * shims by 4+4*nargs. Float math returns go to ST(0) = st[top], not eax.
 * ========================================================================= */

static u32 sh_esp(void *c) { return *(u32 *)((u8 *)c + 0x10); }

static float sh_farg(void *c, int n) {
    u32 bits = *(u32 *)(MEM + sh_esp(c) + 4 + 4 * n);
    float f;
    __builtin_memcpy(&f, &bits, 4);
    return f;
}

/* cdecl float-math return: ST(0) = st[top], esp += 4 (caller pops args). */
static void sh_ret_f(void *c, double v) {
    u32 top = *(u32 *)((u8 *)c + 0x70);
    ((double *)((u8 *)c + 0x30))[top & 7] = v;
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 4;
}

/* ---- msvcrt math (cdecl, float in / float out via ST0) ---- */
void shim_ms_acos(void *c) {
    sh_ret_f(c, (double)(float)dt_acos((double)sh_farg(c, 0)));
}
void shim_ms_atan2(void *c) {
    sh_ret_f(c, (double)(float)dt_atan2((double)sh_farg(c, 0), (double)sh_farg(c, 1)));
}
void shim_ms_log(void *c) {
    sh_ret_f(c, (double)(float)dt_log((double)sh_farg(c, 0)));
}
void shim_ms_fmod(void *c) {
    sh_ret_f(c, (double)(float)dt_fmod((double)sh_farg(c, 0), (double)sh_farg(c, 1)));
}
void shim_ms_pow(void *c) {
    sh_ret_f(c, (double)(float)dt_pow((double)sh_farg(c, 0), (double)sh_farg(c, 1)));
}

/* ---- msvcrt string/number (cdecl, integer return) ---- */
void shim_ms_memchr(void *c) {
    u8 *gm = MEM;
    u32 esp = sh_esp(c);
    u32 s = *(u32 *)(gm + esp + 4);
    u32 ch = *(u32 *)(gm + esp + 8);
    u32 n = *(u32 *)(gm + esp + 12);
    u32 i, ret = 0;
    for (i = 0; i < n; i++)
        if (gm[s + i] == (u8)ch) { ret = s + i; break; }
    *(u32 *)c = ret;
    *(u32 *)((u8 *)c + 0x10) = esp + 4;
}

void shim_ms_strncpy(void *c) {
    u8 *gm = MEM;
    u32 esp = sh_esp(c);
    u32 dst = *(u32 *)(gm + esp + 4);
    u32 src = *(u32 *)(gm + esp + 8);
    u32 n = *(u32 *)(gm + esp + 12);
    u32 i = 0;
    for (; i < n; i++) {
        u8 ch = gm[src + i];
        gm[dst + i] = ch;
        if (ch == 0) { i++; break; }
    }
    for (; i < n; i++) gm[dst + i] = 0;
    *(u32 *)c = dst;
    *(u32 *)((u8 *)c + 0x10) = esp + 4;
}

/* strtol/strtoul core: skip ws, sign, base auto/10/16, digits; *endptr. */
static u32 sh_parse_int(void *c, int is_u) {
    u8 *gm = MEM;
    u32 esp = sh_esp(c);
    u32 s = *(u32 *)(gm + esp + 4);
    u32 endp = *(u32 *)(gm + esp + 8);
    u32 base = *(u32 *)(gm + esp + 12);
    u32 i = 0, start, val = 0;
    int neg = 0;
    u8 ch;
    while ((ch = gm[s + i]) == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\v' || ch == '\f') i++;
    if (gm[s + i] == '-') { neg = 1; i++; }
    else if (gm[s + i] == '+') i++;
    if (base == 0) {
        if (gm[s + i] == '0') {
            i++;
            if (gm[s + i] == 'x' || gm[s + i] == 'X') { base = 16; i++; }
            else base = 8;
        } else base = 10;
    } else if (base == 16 && gm[s + i] == '0' &&
               (gm[s + i + 1] == 'x' || gm[s + i + 1] == 'X')) {
        i += 2;
    }
    start = i;
    for (;;) {
        int d;
        ch = gm[s + i];
        if (ch >= '0' && ch <= '9') d = ch - '0';
        else if (ch >= 'a' && ch <= 'z') d = ch - 'a' + 10;
        else if (ch >= 'A' && ch <= 'Z') d = ch - 'A' + 10;
        else break;
        if ((u32)d >= base) break;
        val = val * base + (u32)d;
        i++;
    }
    if (endp) *(u32 *)(gm + endp) = s + (i == start ? start : i);
    *(u32 *)((u8 *)c + 0x10) = esp + 4;
    if (i == start) return 0;
    if (is_u) return val;
    return neg ? (u32)(0u - val) : val;
}

void shim_ms_strtol(void *c)  { *(u32 *)c = sh_parse_int(c, 0); }
void shim_ms_strtoul(void *c) { *(u32 *)c = sh_parse_int(c, 1); }

/* ---- dwmapi (stdcall): composition not supported, answer safely ---- */
void shim_dwm_is_comp_enabled(void *c) {
    u8 *gm = MEM;
    u32 esp = sh_esp(c);
    u32 out = *(u32 *)(gm + esp + 4);
    if (out) *(u32 *)(gm + out) = 0;          /* FALSE */
    *(u32 *)c = 0;                            /* S_OK */
    *(u32 *)((u8 *)c + 0x10) = esp + 8;
}
void shim_dwm_get_colorization(void *c) {
    u8 *gm = MEM;
    u32 esp = sh_esp(c);
    u32 pcr = *(u32 *)(gm + esp + 4);
    u32 pop = *(u32 *)(gm + esp + 8);
    if (pcr) *(u32 *)(gm + pcr) = 0x00C69832;
    if (pop) *(u32 *)(gm + pop) = 0;
    *(u32 *)c = 0;
    *(u32 *)((u8 *)c + 0x10) = esp + 12;
}
void shim_dwm_enable_blur(void *c) {
    *(u32 *)c = 0;                            /* S_OK */
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 12;
}

/* ---- USER32 (stdcall) ---- */
void shim_u32_set_process_dpi_aware(void *c) {
    *(u32 *)c = 1;                            /* TRUE */
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 4;
}
void shim_u32_monitor_from_window(void *c) {
    *(u32 *)c = 0x10001;                      /* fake primary HMONITOR */
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 12;
}
void shim_u32_get_monitor_info(void *c) {
    u8 *gm = MEM;
    u32 esp = sh_esp(c);
    u32 info = *(u32 *)(gm + esp + 8);
    if (info) {
        u32 sw = dt_screen[0] > 0 ? (u32)dt_screen[0] : 1280;
        u32 sh = dt_screen[1] > 0 ? (u32)dt_screen[1] : 720;
        *(u32 *)(gm + info + 0)  = 40;        /* cbSize */
        *(u32 *)(gm + info + 4)  = 0;         /* rcMonitor {0,0,sw,sh} */
        *(u32 *)(gm + info + 8)  = 0;
        *(u32 *)(gm + info + 12) = sw;
        *(u32 *)(gm + info + 16) = sh;
        *(u32 *)(gm + info + 20) = 0;         /* rcWork {0,0,sw,sh} */
        *(u32 *)(gm + info + 24) = 0;
        *(u32 *)(gm + info + 28) = sw;
        *(u32 *)(gm + info + 32) = sh;
        *(u32 *)(gm + info + 36) = 1;         /* MONITORINFOF_PRIMARY */
    }
    *(u32 *)c = 1;                            /* TRUE */
    *(u32 *)((u8 *)c + 0x10) = esp + 12;
}

/* ---- GDI32 (stdcall) ---- */
void shim_gdi_create_rect_rgn(void *c) {
    *(u32 *)c = 0x52474E01;                   /* fake HRGN */
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 20;  /* 4 args */
}

/* ---- ADVAPI32 (stdcall): no token support, fail cleanly ---- */
void shim_adv_open_process_token(void *c) {
    *(u32 *)c = 0;                            /* FALSE */
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 16;
}
void shim_adv_lookup_priv_value(void *c) {
    *(u32 *)c = 0;
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 16;
}
void shim_adv_adjust_token_privs(void *c) {
    *(u32 *)c = 0;
    *(u32 *)((u8 *)c + 0x10) = sh_esp(c) + 28;  /* 6 args */
}

void register_misc_shims(void) {
    shim_entry_t t[20];
    memset(t, 0, sizeof(t));

    int i = 0;
    t[i] = (shim_entry_t){ "msvcrt.dll", "acos",    (void (*)(void *))shim_ms_acos };    i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "atan2",   (void (*)(void *))shim_ms_atan2 };   i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "fmod",    (void (*)(void *))shim_ms_fmod };    i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "log",     (void (*)(void *))shim_ms_log };     i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "pow",     (void (*)(void *))shim_ms_pow };     i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "memchr",  (void (*)(void *))shim_ms_memchr;  i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "strncpy", (void (*)(void *))shim_ms_strncpy; i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "strtol",  (void (*)(void *))shim_ms_strtol;  i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "strtoul", (void (*)(void *))shim_ms_strtoul; i++;
    t[i] = (shim_entry_t){ "dwmapi.dll", "DwmIsCompositionEnabled", (void (*)(void *))shim_dwm_is_comp_enabled }; i++;
    t[i] = (shim_entry_t){ "dwmapi.dll", "DwmGetColorizationColor", (void (*)(void *))shim_dwm_get_colorization }; i++;
    t[i] = (shim_entry_t){ "dwmapi.dll", "DwmEnableBlurBehindWindow", (void (*)(void *))shim_dwm_enable_blur }; i++;
    t[i] = (shim_entry_t){ "USER32.dll", "SetProcessDPIAware", (void (*)(void *))shim_u32_set_process_dpi_aware }; i++;
    t[i] = (shim_entry_t){ "USER32.dll", "MonitorFromWindow", (void (*)(void *))shim_u32_monitor_from_window }; i++;
    t[i] = (shim_entry_t){ "USER32.dll", "GetMonitorInfoA", (void (*)(void *))shim_u32_get_monitor_info }; i++;
    t[i] = (shim_entry_t){ "GDI32.dll",  "CreateRectRgn", (void (*)(void *))shim_gdi_create_rect_rgn }; i++;
    t[i] = (shim_entry_t){ "ADVAPI32.dll", "OpenProcessToken", (void (*)(void *))shim_adv_open_process_token }; i++;
    t[i] = (shim_entry_t){ "ADVAPI32.dll", "LookupPrivilegeValueA", (void (*)(void *))shim_adv_lookup_priv_value }; i++;
    t[i] = (shim_entry_t){ "ADVAPI32.dll", "AdjustTokenPrivileges", (void (*)(void *))shim_adv_adjust_token_privs }; i++;

    rt_register_shims((const ShimDef *)t);
}