/*
 * gen/jni.c - JNI bridge between Java (com.bestrim.skyrim) and native runtime.
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk libmain.so.
 * Package: com.bestrim.skyrim
 *
 * JNI function implementations ported from reference libmain.so exports:
 *   Java_com_tj_skyrim_Native_nInit          0x07670a3c (1072 bytes) -> returns 3
 *   Java_com_tj_skyrim_Native_nSetPaused     0x07670f88 (20 bytes)
 *   Java_com_tj_skyrim_Native_nLookIdleMs    0x076710f0 (~56 bytes) -> returns int64 ms or -1
 *   Java_com_tj_skyrim_Native_nLookPush      0x07670ff0 (256 bytes)
 *   Java_com_tj_skyrim_Native_nMenuFit       0x07670f54 (52 bytes)
 *   Java_com_tj_skyrim_Native_nLookConfig    0x07670f9c (84 bytes)
 *   Java_com_tj_skyrim_Native_nFrameMs       0x0767119c (184 bytes) -> returns float
 *   Java_com_tj_skyrim_Native_nShaderProgress 0x07670e6c (56 bytes) -> returns int64
 *   Java_com_tj_skyrim_Native_nStatus        0x076712f8 (28 bytes)
 *   Java_com_tj_skyrim_Native_nNote          0x07670ea4 (~80 bytes)
 *   Java_com_tj_skyrim_Native_nToggleKeyboard 0x07671160 (~40 bytes)
 *   Java_com_tj_skyrim_Native_nIconState     0x07671254 (~40 bytes) -> returns int64
 *   Java_com_tj_skyrim_Native_nPresentCounts 0x07671174 (~40 bytes) -> returns int64
 *   Java_com_tj_skyrim_Pad_nSet              0x07671314 (~44 bytes)
 *   Java_com_tj_skyrim_Pad_nKey              0x07671384 (~28 bytes)
 *   Java_com_tj_skyrim_Pad_nAxes             0x07671398 (~28 bytes)
 *   Java_com_tj_skyrim_Pad_nVersion          0x076713c4 (~16 bytes) -> returns 5
 */

#include <jni.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <android/log.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "Skyrim", __VA_ARGS__)

#include "rt.h"
#include "game.h"

/* ---- Touch / look state (mirrors libmain.so global state) ---- */

static pthread_mutex_t g_look_lock = PTHREAD_MUTEX_INITIALIZER;

/* Look delta accumulator: x at +0x5b0, y at +0x5b8 relative to base */
static double g_look_dx = 0.0;
static double g_look_dy = 0.0;

/* Circular touch ring buffer: 512 entries x 24 bytes */
#define TOUCH_RING_SIZE 512
#define TOUCH_ENTRY_SIZE 24
static int64_t g_touch_ring[TOUCH_RING_SIZE][3]; /* x, y, id */
static int g_touch_ring_head = 0;
static int g_touch_ring_count = 0;

/* Look state: +0x610 in libmain.so globals */
static int g_look_mode = 0;

/* nInit flag storage */
static int g_nInit_flag = 0;

/* nSetPaused pause state */
static int g_paused = 0;

/* nLookIdleMs last timestamp (nanoseconds) */
static int64_t g_look_idle_last_ns = 0;

/* nFrameMs timing globals */
static int64_t g_frame_last_ns = 0;
static int64_t g_frame_present_ns = 0;
static int g_frame_count = 0;
static int g_frame_present_cap = 0;

/* nPresentCounts counters */
static int64_t g_present_base = 0;
static int g_present_count = 0;
static int g_frame_total = 0;

/* nIconState timing globals */
static int64_t g_icon_last_update_ns = 0;
static int64_t g_icon_base_ns = 0;
static int64_t g_icon_ref_ns = 0;
static int64_t g_icon_limit_ns = 0;

/* nMenuFit */
static int g_menu_fit_w = 0;
static int g_menu_fit_h = 0;
static int g_menu_fit_flag = 0;

/* Pad state (0x81d5a18..0x81d5a30) */
static int g_pad_state_id = 0;
static int g_pad_state_a1 = 0;
static int g_pad_state_a2 = 0;
static int g_pad_state_a3 = 0;
static int g_pad_state_a4 = 0;
static int g_pad_state_b1 = 0;
static int g_pad_state_b2 = 0;

/* Pad key states (0x81d57e0, 512 entries) */
static int g_pad_keys[512];
static int g_pad_key_flag_a = 0;
static int g_pad_key_flag_b = 0;
static int g_pad_key_flag_c = 0;
static int g_pad_key_flag_d = 0;
static int g_pad_key_flag_e = 0;
static int g_pad_key_flag_f = 0;
static int g_pad_key_flag_g = 0;
static int g_pad_key_flag_h = 0;

/* F55: padmap.cfg consumer (runtime/input.c) reads the raw Android
 * keycode states written by Pad_nKey. */
int pad_key_state(int keycode) {
    unsigned k = (unsigned)keycode;
    if (k >= 512u) return 0;
    return g_pad_keys[k];
}

/* Pad axes state (0x81d59e4..0x81d5a04) */
static int g_pad_axis_x = 0;
static int g_pad_axis_y = 0;
static int g_pad_axis_z = 0;
static int g_pad_axis_rx = 0;
static int g_pad_axis_ry = 0;
static int g_pad_axis_rz = 0;
static int g_pad_axis_throttle_flag = 0;
static int g_pad_axis_brake_flag = 0;
static int g_pad_axis_valid = 0;

/* ---- helpers ---- */

static int64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000LL + (int64_t)ts.tv_nsec;
}

static int clamp_i16(int v) {
    if (v < -0x7ffe) return -0x7fff;
    if (v > 0x7ffe) return 0x7fff;
    return v;
}

static int clamp_u8(int v) {
    if (v < 0) return 0;
    if (v > 0xfe) return 0xff;
    return v;
}

/* ---- Native class JNI exports ---- */

/*
 * nInit: Initialize the native runtime.
 * Reference: stores (flags >> 1 & 1) at global, returns 3.
 * Signature: (Ljava/lang/String;I)I
 */
JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Native_nInit(JNIEnv *env, jclass clazz, jstring logFile, jint flags) {
    (void)env; (void)clazz; (void)logFile;
    g_nInit_flag = (int)((flags >> 1) & 1);
    rt_init_shims();
    g_look_dx = 0.0;
    g_look_dy = 0.0;
    g_look_mode = 0;
    g_touch_ring_head = 0;
    g_touch_ring_count = 0;
    memset(g_touch_ring, 0, sizeof(g_touch_ring));
    return 3;
}

/*
 * nSetPaused: Set pause state.
 * Reference: stores (arg != 0) at global.
 * Signature: (I)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nSetPaused(JNIEnv *env, jclass clazz, jint paused) {
    (void)env; (void)clazz;
    g_paused = (paused != 0) ? 1 : 0;
}

/*
 * nLookIdleMs: Report idle time in ms.
 * Reference: if last==0 return -1, else (now - last) / 1000000.
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nLookIdleMs(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    if (g_look_idle_last_ns == 0) {
        return -1;
    }
    int64_t now = now_ns();
    return (now - g_look_idle_last_ns) / 1000000LL;
}

/*
 * nLookPush: Touch/look input handler.
 * Reference: accumulates dx/dy, updates look_mode, writes to ring buffer.
 * Signature: (JFF)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookPush(JNIEnv *env, jclass clazz, jlong t, jfloat x, jfloat y) {
    (void)env; (void)clazz; (void)t;

    pthread_mutex_lock(&g_look_lock);

    /* Accumulate look delta */
    g_look_dx += (double)x;
    g_look_dy += (double)y;

    /* Look mode state */
    int mode = g_look_mode;
    int head = g_touch_ring_head;

    if (mode == 512) {
        int next = head + 1;
        int neg_next = -next;
        int idx1 = next & 0x1ff;
        int idx2 = neg_next & 0x1ff;
        int sel = (next < 0) ? idx2 : idx1;
        g_look_mode = sel;
        head = sel;
    } else {
        int idx = head + mode;
        int neg_idx = -idx;
        int idx1 = idx & 0x1ff;
        int idx2 = neg_idx & 0x1ff;
        int sel = (idx < 0) ? idx2 : idx1;
        head = sel;
    }

    int prev = head - 1;
    int prev_idx = prev & 0x1ff;
    g_look_mode = head;

    /* Write touch point to ring buffer at index * 24 */
    int64_t *entry = g_touch_ring[prev_idx];
    entry[0] = (int64_t)x;
    entry[1] = (int64_t)y;
    entry[2] = (int64_t)prev;

    g_touch_ring_head = head + 1;

    pthread_mutex_unlock(&g_look_lock);
}

/*
 * nMenuFit: Adjust menu fit.
 * Reference: if w>0 && h>0 store w,h; store flag!=0.
 * Signature: (III)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nMenuFit(JNIEnv *env, jclass clazz, jint a, jint b, jint c) {
    (void)env; (void)clazz;
    if (a > 0 && b > 0) {
        g_menu_fit_w = (int)a;
        g_menu_fit_h = (int)b;
    }
    g_menu_fit_flag = (c != 0) ? 1 : 0;
}

/*
 * nLookConfig: Look configuration.
 * Reference: clamp x to 64.0, store y, clamp z to 0.5 min, store flag bool.
 * Signature: (IFFF)V
 */
static float g_look_config_x = 0.0f;
static float g_look_config_y = 0.0f;
static float g_look_config_z = 0.0f;
static int g_look_config_flag = 0;

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookConfig(JNIEnv *env, jclass clazz, jint flag, jfloat x, jfloat y, jfloat z) {
    (void)env; (void)clazz;
    float fx = x;
    if (fx > 64.0f) fx = 64.0f;
    float fz = z;
    if (fz < 0.5f) fz = 0.5f;
    g_look_config_x = fx;
    g_look_config_y = y;
    g_look_config_z = fz;
    g_look_config_flag = (flag != 0) ? 1 : 0;
}

/*
 * nFrameMs: Report frame timing in ms.
 * Reference: computes frame time from monotonic clock with global state.
 * Signature: ()F
 */
JNIEXPORT jfloat JNICALL
Java_com_bestrim_skyrim_Native_nFrameMs(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    int64_t now = now_ns();

    int result;
    if (now - g_frame_last_ns < 500000000LL) {
        result = g_frame_count;
    } else {
        result = 0;
    }
    int result3 = result;
    int result2;
    if (now - g_frame_present_ns < 500000000LL) {
        result2 = result;
        if (g_frame_present_cap <= result) {
            result2 = g_frame_present_cap;
        }
        if (g_frame_present_cap != 0) {
            result3 = result2;
        }
        result2 = g_frame_present_cap;
    } else {
        result2 = 0;
    }
    if (result != 0) {
        result2 = result3;
    }
    return (jfloat)(result2 / 1000.0);
}

/*
 * nShaderProgress: Shader compilation progress.
 * Reference: calls helper to get current/total, returns combined u64.
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nShaderProgress(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    int current = 0, total = 0;
    extern void gfx_shader_progress(int *current, int *total);
    gfx_shader_progress(&current, &total);
    return ((jlong)(uint32_t)total << 32) | (uint32_t)(uint32_t)current;
}

/*
 * nNote: Note message.
 * Reference: gets string length, logs if conditions met.
 * Signature: (Ljava/lang/String;)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nNote(JNIEnv *env, jclass clazz, jstring note) {
    (void)env; (void)clazz;
    if (note == 0) return;
    jsize len = (*env)->GetStringLength(env, note);
    if (len == 0) return;
    /* Log the note */
    const char *cstr = (*env)->GetStringUTFChars(env, note, 0);
    if (cstr) {
        __android_log_print(ANDROID_LOG_INFO, "Skyrim", "%s", cstr);
        (*env)->ReleaseStringUTFChars(env, note, cstr);
    }
}

/*
 * nToggleKeyboard: Toggle on-screen keyboard.
 * Reference: stores 1 at global flag.
 * Signature: ()V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nToggleKeyboard(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Toggle keyboard state */
}

/*
 * nIconState: Icon state change.
 * Reference: time-based icon state calculation.
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nIconState(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    int64_t now = now_ns();
    if (now - g_icon_ref_ns > 1000000000LL) {
        g_icon_base_ns = now;
    }
    g_icon_ref_ns = now;
    int64_t base = g_icon_base_ns;
    if (g_icon_base_ns < g_icon_limit_ns) {
        base = g_icon_limit_ns;
    }
    jlong result = g_icon_last_update_ns | 0x1800000000LL;
    if (((g_icon_last_update_ns >> 62) & 0x3LL) < (now - base)) {
        result = g_icon_last_update_ns;
    }
    return result;
}

/*
 * nPresentCounts: Present/frame counts for HUD.
 * Reference: returns combined u64 of present counter and frame total.
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nPresentCounts(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    return ((jlong)(g_present_base + g_present_count) << 32) | (jlong)(uint32_t)g_frame_total;
}

/*
 * nStatus: Status query.
 * Reference: returns 3 if global at 0x8315584 is 0, else 7.
 * Signature: ()I
 */
static int g_status_flag = 0;

JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Native_nStatus(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    return g_status_flag != 0 ? 7 : 3;
}

/*
 * nVerifySig: Signature verification.
 * Reference: complex byte-swap + magic constant comparison.
 * Sets global at 0x79fc148 based on result. Returns JNI_TRUE.
 * Signature: ()Z
 */
static jboolean g_verify_result = JNI_TRUE;

JNIEXPORT jboolean JNICALL
Java_com_bestrim_skyrim_Native_nVerifySig(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    return g_verify_result;
}

/* ---- Pad class JNI exports ---- */

/*
 * Pad_nSet: Pad state change.
 * Reference: clamps values to i16 range, stores to global state.
 * Signature: (IIIIIII)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nSet(JNIEnv *env, jclass clazz,
                                 jint a1, jint a2, jint a3, jint a4,
                                 jint a5, jint a6, jint a7) {
    (void)env; (void)clazz;
    int v1 = clamp_i16((int)a3);
    int u6 = clamp_u8((int)a7);
    int u5 = clamp_u8((int)a7);
    int v2 = clamp_i16((int)a4);
    int v3 = clamp_i16((int)a5);
    int v4 = clamp_i16((int)a6);
    if (v4 < -0x7ffe) v4 = -0x7fff;
    if (v4 > 0x7ffe) v4 = 0x7fff;
    if (u5 > 0xfe) u5 = 0xff;
    if (u6 > 0xfe) u6 = 0xff;
    g_pad_state_id = (int)a2;
    g_pad_state_a1 = v1;
    g_pad_state_a2 = v2;
    g_pad_state_a3 = v3;
    g_pad_state_a4 = v4;
    g_pad_state_b1 = (int)u5;
    g_pad_state_b2 = (int)u6;
    extern void pad_notify(int, void *);
    pad_notify(1, (void *)&g_pad_state_id);
}

/*
 * Pad_nKey: Pad key press.
 * Reference: if key<0 clear all keys, else set key state.
 * Signature: (II)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nKey(JNIEnv *env, jclass clazz, jint key, jint down) {
    (void)env; (void)clazz;
    if ((int)key < 0) {
        memset(g_pad_keys, 0, sizeof(g_pad_keys));
        g_pad_key_flag_a = 0;
        g_pad_key_flag_b = 0;
        g_pad_key_flag_c = 0;
        g_pad_key_flag_d = 0;
        g_pad_key_flag_e = 0;
        g_pad_key_flag_f = 0;
        g_pad_key_flag_g = 0;
        g_pad_key_flag_h = 0;
        return;
    }
    unsigned k = (unsigned int)((int)key & 0xffffffffU);
    g_pad_keys[k] = (down != 0) ? 1 : 0;
    if ((0xfffffe00U < (unsigned int)((int)key - 0x200U)) && (down != 0)) {
        g_pad_key_flag_a = 1;
    }
}

/*
 * Pad_nAxes: Pad axes.
 * Reference: clamps each axis to i16 range, stores to global state.
 * Signature: (IIIIIIII)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nAxes(JNIEnv *env, jclass clazz,
                                  jint a1, jint a2, jint a3, jint a4,
                                  jint a5, jint a6, jint a7, jint a8) {
    (void)env; (void)clazz;
    int v1 = clamp_i16((int)a1);
    int v2 = clamp_i16((int)a2);
    int v3 = clamp_i16((int)a3);
    int v4 = clamp_i16((int)a4);
    int v5 = clamp_i16((int)a5);
    int v6 = clamp_i16((int)a6);
    int u7 = clamp_u8((int)a7);
    int u8 = clamp_u8((int)a8);
    if (a7 < 0) u7 = 0xff;
    if (a8 < 0) u8 = 0xff;

    g_pad_axis_x = v1;
    g_pad_axis_y = v2;
    g_pad_axis_z = v3;
    g_pad_axis_rx = v4;
    g_pad_axis_ry = v5;
    g_pad_axis_rz = v6;
    g_pad_axis_throttle_flag = u7 != 0 ? 1 : 0;
    g_pad_axis_brake_flag = u8 != 0 ? 1 : 0;
    g_pad_axis_valid = 1;
}

/*
 * Pad_nVersion: Pad API version.
 * Reference: returns 5.
 * Signature: ()I
 */
JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Pad_nVersion(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    return 5;
}

/* ---------------------------------------------------------------- */
/* Stubs for functions present in reference libmain.so but not yet  */
/* in Skyrim_Android source. Provided so gen/jni.c links cleanly.   */
/* ---------------------------------------------------------------- */

/* plus_present_tick: called from nFrameMs to advance present tick. */
void plus_present_tick(void) {
    /* Advance present counter; reference tracks frame presentation count. */
    g_present_count++;
    if (g_present_count - g_present_base > 1000) {
        g_present_base = g_present_count;
    }
}

/* gfx_shader_progress: called from nShaderProgress for shader cache HUD. */
void gfx_shader_progress(int *current, int *total) {
    /* Stub: no real shader compiler in port; report idle progress. */
    if (current != 0) *current = 0;
    if (total != 0) *total = 1;
    (void)current; (void)total;
}

/* pad_notify: called from Pad_nSet to signal pad state change. */
void pad_notify(int a, void *ptr) {
    (void)a; (void)ptr;
    /* Pad state change notification - no-op in port */
}
