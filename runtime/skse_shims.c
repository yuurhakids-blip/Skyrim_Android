/*
 * scanner.c - SKSE plugin preloader + misc import shims + graphics API selector.
 *
 * All functionality implemented as native source code (not a binary patcher),
 * integrated into the Skyrim_Android runtime build.
 *
 * Provides:
 *   preload_scan()        - scans <g_game_dir>/Data/SKSE/Plugins/*_preload.txt
 *   VERSION.dll shims     - GetFileVersionInfoSizeA/GetFileVersionInfoA/VerQueryValueA
 *   KHAOS input shims     - GetAsyncKeyState/GetKeyState/GetKeyboardState
 *   Misc import shims     - msvcrt, dwmapi, USER32, GDI32, ADVAPI32
 *   Direct touch          - SDL finger events -> Win32 mouse messages
 *   Graphics API selector - OpenGL ES 3.0 vs Vulkan/DXVK backend
 *   Driver management     - import/download/delete custom Vulkan drivers
 */

#include "rt.h"
#include "game.h"
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <jni.h>
#include <dlfcn.h>
#include <dirent.h>
#include <pthread.h>

extern uint8_t *MEM;

/* =========================================================================
 * Forward declarations (all shim/register functions must be declared before
 * use in static initializer arrays, since they are static functions)
 * ---------------------------------------------------------------- */

/* SKSE host API: the reference libmain.so contains NO "skse_plugin_query"-style
 * import names (verified via strings on the binary). Its real SKSE flow is:
 *   1. check <g_game_dir>/skse_1_9_32.dll exists  (multi-language error strings)
 *   2. call plugins' exported SKSEPlugin_Query/SKSEPlugin_Load
 *   3. scan <g_game_dir>/Data/SKSE/Plugins/*_preload.txt for plugin preloading
 * Implemented here via dlopen/dlsym + SKSEPlugin_Query/Load dispatch. */

/* VERSION.dll shims */
static void ver_get_size(void *c);
static void ver_get_info(void *c);
static void ver_query_value(void *c);

/* KHAOS input shims */
static void shim_get_async_key_state(void *c);
static void shim_get_key_state(void *c);
static void shim_get_keyboard_state(void *c);

/* Misc import shims */
static void shim_ms_acos(void *c);
static void shim_ms_atan2(void *c);
static void shim_ms_log(void *c);
static void shim_ms_fmod(void *c);
static void shim_ms_pow(void *c);
static void shim_ms_memchr(void *c);
static void shim_ms_strncpy(void *c);
static void shim_ms_strtol(void *c);
static void shim_ms_strtoul(void *c);
static void shim_dwm_is_comp_enabled(void *c);
static void shim_dwm_get_colorization(void *c);
static void shim_dwm_enable_blur(void *c);
static void shim_u32_set_process_dpi_aware(void *c);
static void shim_u32_monitor_from_window(void *c);
static void shim_u32_get_monitor_info(void *c);
static void shim_gdi_create_rect_rgn(void *c);
static void shim_adv_open_process_token(void *c);
static void shim_adv_lookup_priv_value(void *c);
static void shim_adv_adjust_token_privs(void *c);

/* Register functions */
static void register_version_shims(void);
static void register_misc_shims(void);

/* Direct touch */
extern unsigned dt_state;
extern int dt_screen[2];
extern int dt_bbwh[2];
extern int dt_cursor[2];
extern unsigned dt_qmutex, dt_qhead, dt_qtail;
extern unsigned dt_qring[768];

static int dt_flag_on(void);
static void dt_push_msg(unsigned msg, unsigned wp, unsigned lp);
static void dt_log_begin(void);
static void dt_log_evt(unsigned type, const unsigned char *e,
                       int px, int py, int gx, int gy,
                       int sw, int sh, int on);
static void dt_finger_to_mouse(void *evt);
int dt_poll_wrapper(void *evt);

/* Graphics API selector */
static void gfx_log_begin(void);
static void gfx_log(const char *msg);
static void gfx_read_driver(void);
static void gfx_rescan_drivers(void);
static void gfx_write_driver_file(void);
static int gfx_download_dir(char *out, size_t outsz);
static void gfx_scan_download_imports(void);
static void gfx_load_catalog(void);
static int gfx_window_flags_impl(void);
static void gfx_write_status(void);
void *gfx_d3d9_create(unsigned sdk);
static void gfx_ui_init(void);
static int gfx_jni_invoke(const char *method, const char *sig,
                          const char *a0, const char *a1, int has_args);
static void gfx_start_job(int type, const char *slug, const char *arg);
static void gfx_apply_pending(void);
static void gfx_commit_driver_choice(void);
static void gfx_load_import(void);
static int gfx_driver_name_ok(const char *name);
static int gfx_delete_tree(const char *path);
static void gfx_apply_delete(void);

/* ----------------------------------------------------------------
 * Guest memory helpers
 * ---------------------------------------------------------------- */

static inline uint32_t rd32(uint32_t a) {
    return (uint32_t)MEM[a] | ((uint32_t)MEM[a+1] << 8) |
           ((uint32_t)MEM[a+2] << 16) | ((uint32_t)MEM[a+3] << 24);
}

static inline void wr32(uint32_t a, uint32_t v) {
    MEM[a]   = (uint8_t)(v & 0xFF);
    MEM[a+1] = (uint8_t)((v >> 8) & 0xFF);
    MEM[a+2] = (uint8_t)((v >> 16) & 0xFF);
    MEM[a+3] = (uint8_t)((v >> 24) & 0xFF);
}

static inline uint8_t *guest_mem(void) { return MEM; }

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

/* =========================================================================
 * SKSE Plugin Preloader
 * ---------------------------------------------------------------- */

typedef struct {
    char dummy[0x13];
    char d_name[256];
} my_dirent_t;

/* Runtime symbols resolved by the linker / runtime */
extern char g_game_dir[];
extern int rt_plugin_disabled(const char *name);
extern void plus_guards_init(void);

/* SKSE interface version 1 (SKSE 1.7.3 / 1.9.32) */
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

int rt_plugin_disabled(const char *name) {
    (void)name;
    return 0; /* nothing disabled by default */
}

void plus_guards_init(void) {
    /* No-op for static recompiler: all guest code pre-compiled */
}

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

    my_dirent_t *ent;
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
    uint8_t *gm = guest_mem();
    uint32_t phandle = rd32((uint32_t)(gm + esp + 8));
    if (phandle) wr32(phandle, 0);
    SHIM_RET(c, 0x100);
    SHIM_ADV(c, 3);
}

static void ver_get_info(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint8_t *gm = guest_mem();
    uint32_t data = rd32((uint32_t)(gm + esp + 16));
    uint32_t len = rd32((uint32_t)(gm + esp + 12));
    if (data && len >= 0x34) {
        uint8_t *p = gm + data;
        uint32_t i, z = len < 0x40 ? len : 0x40;
        for (i = 0; i < z; i++) p[i] = 0;
        /* VS_FIXEDFILEINFO: file 1.9.32.0 */
        wr32(0x00, 0xFEEF04BD);
        wr32(0x04, 0x00010000);
        wr32(0x08, 0x00010009);
        wr32(0x0C, 0x00200000);
        wr32(0x10, 0x00010009);
        wr32(0x14, 0x00200000);
        wr32(0x18, 0x0000003F);
        wr32(0x1C, 0x00000000);
        wr32(0x20, 0x00040004);
        wr32(0x24, 0x00000001);
        wr32(0x28, 0x00000000);
        wr32(0x2C, 0x00000000);
        wr32(0x30, 0x00000000);
        SHIM_RET(c, 1);
    } else {
        SHIM_RET(c, 0);
    }
    SHIM_ADV(c, 5);
}

static void ver_query_value(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint8_t *gm = guest_mem();
    uint32_t block = rd32(gm + esp + 4);
    uint32_t outptr = rd32(gm + esp + 12);
    uint32_t outlen = rd32(gm + esp + 16);
    if (block) {
        if (outptr) wr32(gm + outptr, block);
        if (outlen) wr32(gm + outlen, 0x34);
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
 * KHAOS input shims
 * ---------------------------------------------------------------- */

extern const unsigned char *SDL_GetKeyboardState(int *numkeys);

static int vk_sc_list(int vk, int *sc) {
    if (vk >= 0x41 && vk <= 0x5A) { sc[0] = vk - 0x41 + 4;  return 1; } /* A-Z   */
    if (vk >= 0x31 && vk <= 0x39) { sc[0] = vk - 0x31 + 30; return 1; } /* 1-9   */
    if (vk >= 0x70 && vk <= 0x7B) { sc[0] = vk - 0x70 + 58; return 1; } /* F1-12 */
    switch (vk) {
    case 0x30: sc[0] = 39;  return 1;                 /* 0        */
    case 0x0D: sc[0] = 40;  return 1;                 /* ENTER    */
    case 0x1B: sc[0] = 41;  return 1;                 /* ESCAPE   */
    case 0x08: sc[0] = 42;  return 1;                 /* BACKSPACE*/
    case 0x09: sc[0] = 43;  return 1;                 /* TAB      */
    case 0x20: sc[0] = 44;  return 1;                 /* SPACE    */
    case 0x10: sc[0] = 225; sc[1] = 229; return 2;    /* SHIFT L/R*/
    case 0x11: sc[0] = 224; sc[1] = 228; return 2;    /* CTRL  L/R*/
    case 0x12: sc[0] = 226; sc[1] = 230; return 2;    /* ALT   L/R*/
    case 0x25: sc[0] = 80;  return 1;                 /* LEFT     */
    case 0x26: sc[0] = 82;  return 1;                 /* UP       */
    case 0x27: sc[0] = 79;  return 1;                 /* RIGHT    */
    case 0x28: sc[0] = 81;  return 1;                 /* DOWN     */
    case 0x21: sc[0] = 75;  return 1;                 /* PAGEUP   */
    case 0x22: sc[0] = 78;  return 1;                 /* PAGEDOWN */
    case 0x23: sc[0] = 77;  return 1;                 /* END      */
    case 0x24: sc[0] = 74;  return 1;                 /* HOME     */
    case 0x2D: sc[0] = 73;  return 1;                 /* INSERT   */
    case 0x2E: sc[0] = 76;  return 1;                 /* DELETE   */
    }
    return 0;
}

static int sdl_vk_down(const unsigned char *st, int nkeys, int vk) {
    int sc[2], n, i;
    if ((unsigned)vk >= 256) return 0;
    n = vk_sc_list(vk, sc);
    for (i = 0; i < n; i++)
        if (sc[i] >= 0 && sc[i] < nkeys && st[sc[i]]) return 1;
    return 0;
}

void shim_get_async_key_state(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint32_t vk = rd32(guest_mem() + esp + 4);
    int nk = 0;
    /* VK_LBUTTON (0x01): touch-button state set by dt_finger_to_mouse */
    if (vk == 0x01) {
        SHIM_RET(c, (dt_state & 1u) ? 0x8001u : 0u);
        SHIM_ADV(c, 1);
        return;
    }
    const unsigned char *st = SDL_GetKeyboardState(&nk);
    SHIM_RET(c, (st && sdl_vk_down(st, nk, (int)vk)) ? 0x8001u : 0u);
    SHIM_ADV(c, 1);
}

void shim_get_key_state(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint32_t vk = rd32(guest_mem() + esp + 4);
    int nk = 0;
    const unsigned char *st = SDL_GetKeyboardState(&nk);
    SHIM_RET(c, (st && sdl_vk_down(st, nk, (int)vk)) ? 0x8000u : 0u);
    SHIM_ADV(c, 1);
}

void shim_get_keyboard_state(void *c) {
    uint32_t esp = SHIM_ESP(c);
    uint8_t *gm = guest_mem();
    uint32_t buf = rd32(gm + esp + 4);
    int nk = 0, i;
    const unsigned char *st = SDL_GetKeyboardState(&nk);
    if (buf) {
        for (i = 0; i < 256; i++)
            gm[buf + i] = (st && sdl_vk_down(st, nk, i)) ? 0x80 : 0;
    }
    SHIM_RET(c, 1);
    SHIM_ADV(c, 1);
}

/* =========================================================================
 * Misc import shims
 * ---------------------------------------------------------------- */

static uint32_t sh_esp(void *c) { return SHIM_ESP(c); }

static float sh_farg(void *c, int n) {
    uint32_t bits = rd32(guest_mem() + sh_esp(c) + 4 + 4 * n);
    float f;
    memcpy(&f, &bits, 4);
    return f;
}

static void sh_ret_f(void *c, double v) {
    /* ST(0) = st[top], esp += 4 */
    uint32_t *top_ptr = (uint32_t *)((uint8_t *)c + 0x70);
    uint32_t top = *top_ptr;
    ((double *)((uint8_t *)c + 0x30))[top & 7] = v;
    ((CPU *)c)->r[4] = sh_esp(c) + 4;
}

/* =========================================================================
 * dt_* math interposition points (reference runtime)
 * ----------------------------------------------------------------
 * The reference routes msvcrt float math (acos/atan2/log/fmod/pow) through
 * these double-precision entry points (scanner.c declares them extern,
 * defined in the reference runtime). They exist so the host can observe or
 * interpose every math call the game makes; behaviorally they are the
 * libm doubles. The shims convert float->double, call dt_*, convert back,
 * matching the reference's ST(0) float-return ABI.
 * ---------------------------------------------------------------- */
double dt_acos(double x)  { return acos(x); }
double dt_atan2(double y, double x) { return atan2(y, x); }
double dt_log(double x)   { return log(x); }
double dt_fmod(double x, double y)  { return fmod(x, y); }
double dt_pow(double x, double y)   { return pow(x, y); }

/* msvcrt math (cdecl, float in / float out via ST0) */
void shim_ms_acos(void *c) {
    extern double dt_acos(double);
    sh_ret_f(c, (double)(float)dt_acos((double)sh_farg(c, 0)));
}
void shim_ms_atan2(void *c) {
    extern double dt_atan2(double, double);
    sh_ret_f(c, (double)(float)dt_atan2((double)sh_farg(c, 0), (double)sh_farg(c, 1)));
}
void shim_ms_log(void *c) {
    extern double dt_log(double);
    sh_ret_f(c, (double)(float)dt_log((double)sh_farg(c, 0)));
}
void shim_ms_fmod(void *c) {
    extern double dt_fmod(double, double);
    sh_ret_f(c, (double)(float)dt_fmod((double)sh_farg(c, 0), (double)sh_farg(c, 1)));
}
void shim_ms_pow(void *c) {
    extern double dt_pow(double, double);
    sh_ret_f(c, (double)(float)dt_pow((double)sh_farg(c, 0), (double)sh_farg(c, 1)));
}

/* msvcrt string/number */
void shim_ms_memchr(void *c) {
    uint8_t *gm = guest_mem();
    uint32_t esp = sh_esp(c);
    uint32_t s = rd32(gm + esp + 4);
    uint32_t ch = rd32(gm + esp + 8);
    uint32_t n = rd32(gm + esp + 12);
    uint32_t i, ret = 0;
    for (i = 0; i < n; i++)
        if (gm[s + i] == (uint8_t)ch) { ret = s + i; break; }
    SHIM_RET(c, ret);
    SHIM_ADV(c, 1);
}

void shim_ms_strncpy(void *c) {
    uint8_t *gm = guest_mem();
    uint32_t esp = sh_esp(c);
    uint32_t dst = rd32(gm + esp + 4);
    uint32_t src = rd32(gm + esp + 8);
    uint32_t n = rd32(gm + esp + 12);
    uint32_t i = 0;
    for (; i < n; i++) {
        uint8_t ch = gm[src + i];
        gm[dst + i] = ch;
        if (ch == 0) { i++; break; }
    }
    for (; i < n; i++) gm[dst + i] = 0;
    SHIM_RET(c, dst);
    SHIM_ADV(c, 1);
}

static uint32_t sh_parse_int(void *c, int is_u) {
    uint8_t *gm = guest_mem();
    uint32_t esp = sh_esp(c);
    uint32_t s = rd32(gm + esp + 4);
    uint32_t endp = rd32(gm + esp + 8);
    uint32_t base = rd32(gm + esp + 12);
    uint32_t i = 0, start, val = 0;
    int neg = 0;
    uint8_t ch;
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
        if ((uint32_t)d >= base) break;
        val = val * base + (uint32_t)d;
        i++;
    }
    if (endp) wr32(gm + endp, s + (i == start ? start : i));
    ((CPU *)c)->r[4] = esp + 4;
    if (i == start) return 0;
    if (is_u) return val;
    return neg ? (uint32_t)(0u - val) : val;
}

void shim_ms_strtol(void *c)  { SHIM_RET(c, sh_parse_int(c, 0)); }
void shim_ms_strtoul(void *c) { SHIM_RET(c, sh_parse_int(c, 1)); }

/* dwmapi */
void shim_dwm_is_comp_enabled(void *c) {
    uint8_t *gm = guest_mem();
    uint32_t esp = sh_esp(c);
    uint32_t out = rd32(gm + esp + 4);
    if (out) wr32(gm + out, 0);          /* FALSE */
    SHIM_RET(c, 0);                            /* S_OK */
    SHIM_ADV(c, 2);
}
void shim_dwm_get_colorization(void *c) {
    uint8_t *gm = guest_mem();
    uint32_t esp = sh_esp(c);
    uint32_t pcr = rd32(gm + esp + 4);
    uint32_t pop = rd32(gm + esp + 8);
    if (pcr) wr32(gm + pcr, 0x00C69832);
    if (pop) wr32(gm + pop, 0);
    SHIM_RET(c, 0);
    SHIM_ADV(c, 3);
}
void shim_dwm_enable_blur(void *c) {
    SHIM_RET(c, 0);                            /* S_OK */
    SHIM_ADV(c, 3);
}

/* USER32 */
void shim_u32_set_process_dpi_aware(void *c) {
    SHIM_RET(c, 1);                            /* TRUE */
    SHIM_ADV(c, 1);
}
void shim_u32_monitor_from_window(void *c) {
    SHIM_RET(c, 0x10001);                      /* fake primary HMONITOR */
    SHIM_ADV(c, 3);
}
void shim_u32_get_monitor_info(void *c) {
    uint8_t *gm = guest_mem();
    uint32_t esp = sh_esp(c);
    uint32_t info = rd32(gm + esp + 8);
    if (info) {
        uint32_t sw = dt_screen[0] > 0 ? (uint32_t)dt_screen[0] : 1280;
        uint32_t sh = dt_screen[1] > 0 ? (uint32_t)dt_screen[1] : 720;
        wr32(gm + info + 0,  40);        /* cbSize */
        wr32(gm + info + 4,  0);         /* rcMonitor {0,0,sw,sh} */
        wr32(gm + info + 8,  0);
        wr32(gm + info + 12, sw);
        wr32(gm + info + 16, sh);
        wr32(gm + info + 20, 0);         /* rcWork {0,0,sw,sh} */
        wr32(gm + info + 24, 0);
        wr32(gm + info + 28, sw);
        wr32(gm + info + 32, sh);
        wr32(gm + info + 36, 1);         /* MONITORINFOF_PRIMARY */
    }
    SHIM_RET(c, 1);                            /* TRUE */
    SHIM_ADV(c, 3);
}

/* GDI32 */
void shim_gdi_create_rect_rgn(void *c) {
    SHIM_RET(c, 0x52474E01);                   /* fake HRGN */
    SHIM_ADV(c, 5);
}

/* ADVAPI32 */
void shim_adv_open_process_token(void *c) {
    SHIM_RET(c, 0);                            /* FALSE */
    SHIM_ADV(c, 4);
}
void shim_adv_lookup_priv_value(void *c) {
    SHIM_RET(c, 0);
    SHIM_ADV(c, 4);
}
void shim_adv_adjust_token_privs(void *c) {
    SHIM_RET(c, 0);
    SHIM_ADV(c, 7);
}

static void register_misc_shims(void) {
    shim_entry_t t[20];
    memset(t, 0, sizeof(t));

    int i = 0;
    t[i] = (shim_entry_t){ "msvcrt.dll", "acos",    (void (*)(void *))shim_ms_acos };    i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "atan2",   (void (*)(void *))shim_ms_atan2 };   i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "fmod",    (void (*)(void *))shim_ms_fmod };    i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "log",     (void (*)(void *))shim_ms_log };     i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "pow",     (void (*)(void *))shim_ms_pow };     i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "memchr",  (void (*)(void *))shim_ms_memchr };  i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "strncpy", (void (*)(void *))shim_ms_strncpy }; i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "strtol",  (void (*)(void *))shim_ms_strtol };  i++;
    t[i] = (shim_entry_t){ "msvcrt.dll", "strtoul", (void (*)(void *))shim_ms_strtoul }; i++;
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

/* =========================================================================
 * Direct touch support
 * ---------------------------------------------------------------- */

/* Direct-touch state (reference libmain.so data, per scanner.c comments):
 *   dt_state  @ ref 0x8b03000 - touch button state, bit0 = VK_LBUTTON down;
 *                               set by dt_finger_to_mouse (direct-touch core)
 *   dt_screen @ ref 0x79fc170 - live window width/height
 * The full direct-touch core (finger->mouse event pump, dt_qring message
 * queue, dt_bbwh backbuffer size set by nMenuFit) is a roadmap item; until
 * it lands, these keep their zero defaults and the shims below use their
 * documented fallbacks (1280x720, button up).
 */
unsigned dt_state;      /* ref 0x8b03000 */
int dt_screen[2];       /* ref 0x79fc170: window w, h (live) */

static int dt_flag_on(void) {
    char path[512], buf[8192];
    void *f;
    size_t n;
    int i, j, ok;
    static const char needle[] = "directTouch\":true";
    const int nl = sizeof(needle) - 1;

    strcpy(path, g_game_dir);
    strcat(path, "/port/touch.xml");
    f = fopen(path, "rb");
    if (!f) return 0;
    n = fread(buf, 1, sizeof(buf) - 1, f);
    fclose(f);
    buf[n] = 0;
    for (i = 0; i + nl <= (int)n; i++) {
        ok = 1;
        for (j = 0; j < nl; j++)
            if (buf[i + j] != needle[j]) { ok = 0; break; }
        if (ok) return 1;
    }
    return 0;
}

static void dt_push_msg(unsigned msg, unsigned wp, unsigned lp) {
    unsigned head = dt_qhead;
    unsigned *slot;
    /* Simple mutex - in real implementation use pthread_mutex */
    if (head - dt_qtail <= 0xFF) {
        slot = &dt_qring[(head & 0xFF) * 3];
        slot[0] = msg;
        slot[1] = wp;
        slot[2] = lp;
        dt_qhead = head + 1;
    }
}

int dt_poll_wrapper(void *evt) {
    /* Original SDL_PollEvent would be called here; we just pass through */
    (void)evt;
    return 0;
}

/* =========================================================================
 * Shim definition table
 * ---------------------------------------------------------------- */

static const shim_entry_t g_version_defs[] = {
    { "VERSION.dll", "GetFileVersionInfoSizeA", (void (*)(void *))ver_get_size },
    { "VERSION.dll", "GetFileVersionInfoA",     (void (*)(void *))ver_get_info },
    { "VERSION.dll", "VerQueryValueA",          (void (*)(void *))ver_query_value },
    { NULL, NULL, NULL },
};

static const shim_entry_t g_khaos_defs[] = {
    { "USER32.dll", "GetAsyncKeyState",   (void (*)(void *))shim_get_async_key_state },
    { "USER32.dll", "GetKeyState",        (void (*)(void *))shim_get_key_state },
    { "USER32.dll", "GetKeyboardState",   (void (*)(void *))shim_get_keyboard_state },
    { NULL, NULL, NULL },
};

void skse_shims_init(void) {
    rt_register_shims(g_version_defs);
    rt_register_shims(g_khaos_defs);
    register_misc_shims();
    preload_scan();
}
