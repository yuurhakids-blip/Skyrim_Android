/*
 * gen/jni.c - JNI bridge between Java (com.bestrim.skyrim) and native runtime.
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk libmain.so.
 * Package: com.bestrim.skyrim
 *
 * These stubs mirror the native methods exposed by the reference APK's
 * libmain.so, matched 1:1 to com.bestrim.skyrim.Native / com.bestrim.skyrim.Pad
 * Java declarations so JNI registration resolves by name/signature.
 *
 * JNI function addresses (from libmain.so symbol table):
 *   Java_com_bestrim_skyrim_Native_nInit          0x07670a3c (1072 bytes)
 *   Java_com_bestrim_skyrim_Native_nSetPaused     0x07670f88 (20 bytes)
 *   Java_com_bestrim_skyrim_Native_nLookIdleMs    0x076710f0 (~56 bytes)
 *   Java_com_bestrim_skyrim_Native_nLookPush      0x07670ff0 (256 bytes)
 *   Java_com_bestrim_skyrim_Native_nMenuFit       0x07670f54 (52 bytes)
 *   Java_com_bestrim_skyrim_Native_nLookConfig    0x07670f9c (84 bytes)
 *   Java_com_bestrim_skyrim_Native_nFrameMs       0x0767119c (184 bytes)
 *   Java_com_bestrim_skyrim_Native_nShaderProgress 0x07670e6c (56 bytes)
 *   Java_com_bestrim_skyrim_Native_nNote          0x07670ea4 (~80 bytes)
 *   Java_com_bestrim_skyrim_Native_nToggleKeyboard 0x07671160 (~40 bytes)
 *   Java_com_bestrim_skyrim_Native_nIconState     0x07671254 (~40 bytes)
 *   Java_com_bestrim_skyrim_Native_nPresentCounts 0x07671174 (~40 bytes)
 *   Java_com_bestrim_skyrim_Pad_nSet              0x07671314 (~44 bytes)
 *   Java_com_bestrim_skyrim_Pad_nKey              0x07671384 (~28 bytes)
 *   Java_com_bestrim_skyrim_Pad_nAxes             0x07671398 (~28 bytes)
 *   Java_com_bestrim_skyrim_Pad_nVersion          0x076713c4 (~16 bytes)
 */

#include <jni.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>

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

/* ---- Native class JNI exports ---- */

/*
 * nInit: Initialize the native runtime.
 * Disassembly: calls SDL_AndroidGetActivity, gets JNIEnv,
 * calls Java methods to set up touch/look state, then
 * initializes runtime shims.
 * Signature: (Ljava/lang/String;I)I
 */
JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Native_nInit(JNIEnv *env, jclass clazz, jstring logFile, jint flags) {
    (void)env; (void)clazz; (void)logFile; (void)flags;
    rt_init_shims();
    g_look_dx = 0.0;
    g_look_dy = 0.0;
    g_look_mode = 0;
    g_touch_ring_head = 0;
    g_touch_ring_count = 0;
    memset(g_touch_ring, 0, sizeof(g_touch_ring));
    return 0;
}

/*
 * nSetPaused: Set pause state (20 bytes - minimal).
 * Signature: (I)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nSetPaused(JNIEnv *env, jclass clazz, jint paused) {
    (void)env; (void)clazz;
    (void)paused;
    /* Pause state handled by runtime/platform */
}

/*
 * nLookIdleMs: Report idle time in ms (~56 bytes).
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nLookIdleMs(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Idle time tracking */
    return 0L;
}

/*
 * nLookPush: Touch/look input handler (256 bytes).
 * Disassembly shows: mutex lock, accumulate dx/dy doubles,
 * write touch point to ring buffer (24 bytes/entry, 512 entries),
 * update look mode counter at +0x610.
 * Signature: (JFF)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookPush(JNIEnv *env, jclass clazz, jlong t, jfloat x, jfloat y) {
    (void)env; (void)clazz; (void)t;

    pthread_mutex_lock(&g_look_lock);

    /* Accumulate look delta (matches d2/d3 loads at +0x5b0, +0x5b8) */
    g_look_dx += (double)x;
    g_look_dy += (double)y;

    /* Look mode state (matches w9 at +0x610, compared against 0x200=512) */
    int mode = g_look_mode;
    if (mode != 512) {
        int next = mode + 1;
        int neg_next = -next;
        int idx1 = next & 0x1ff;
        int idx2 = neg_next & 0x1ff;
        int sel = (next < 0) ? idx2 : idx1; /* csneg */
        int prev = sel - 1;
        int prev_idx = prev & 0x1ff;
        g_look_mode = sel;
        /* Write touch point to ring buffer at +0x588 base + index*24 */
        int64_t *entry = g_touch_ring[prev_idx];
        entry[0] = (int64_t)x;
        entry[1] = (int64_t)y;
        entry[2] = (int64_t)prev;
    } else {
        int idx = g_touch_ring_head & 0x1ff;
        int prev = idx - 1;
        int prev_idx = prev & 0x1ff;
        int64_t *entry = g_touch_ring[prev_idx];
        entry[0] = (int64_t)x;
        entry[1] = (int64_t)y;
        entry[2] = (int64_t)prev;
    }

    pthread_mutex_unlock(&g_look_lock);
}

/*
 * nMenuFit: Adjust menu fit (52 bytes - minimal).
 * Signature: (III)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nMenuFit(JNIEnv *env, jclass clazz, jint a, jint b, jint c) {
    (void)env; (void)clazz; (void)a; (void)b; (void)c;
    /* Menu fit adjustment */
}

/*
 * nLookConfig: Look configuration (84 bytes).
 * Signature: (IFFF)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookConfig(JNIEnv *env, jclass clazz, jint flag, jfloat x, jfloat y, jfloat z) {
    (void)env; (void)clazz; (void)flag; (void)x; (void)y; (void)z;
    /* Look configuration */
}

/*
 * nFrameMs: Report frame timing in ms (184 bytes).
 * Signature: ()F
 */
JNIEXPORT jfloat JNICALL
Java_com_bestrim_skyrim_Native_nFrameMs(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Frame timing - updates plus_present_tick counter */
    extern void plus_present_tick(void);
    plus_present_tick();
    return 0.0f;
}

/*
 * nShaderProgress: Shader compilation progress (56 bytes).
 * Calls gfx_shader_progress(), returns combined u64.
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nShaderProgress(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    extern void gfx_shader_progress(int *current, int *total);
    int c = 0, t = 0;
    gfx_shader_progress(&c, &t);
    return ((jlong)t << 32) | (unsigned int)c;
}

/*
 * nNote: Note message (~80 bytes).
 * Disassembly: calls Java String.length() via JNI, checks log level.
 * Signature: (Ljava/lang/String;)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nNote(JNIEnv *env, jclass clazz, jstring note) {
    (void)env; (void)clazz; (void)note;
    /* Note message */
}

/*
 * nToggleKeyboard: Toggle on-screen keyboard (~40 bytes).
 * Signature: ()V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nToggleKeyboard(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Toggle keyboard */
}

/*
 * nIconState: Icon state change (~40 bytes).
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nIconState(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Icon state */
    return 0L;
}

/*
 * nPresentCounts: Present/frame counts for HUD (~40 bytes).
 * Signature: ()J
 */
JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nPresentCounts(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Present/frame counts */
    return 0L;
}

/* ---- Pad class JNI exports ---- */

/*
 * Pad_nSet: Pad state change (~44 bytes).
 * Signature: (IIIIIII)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nSet(JNIEnv *env, jclass clazz,
                                 jint a1, jint a2, jint a3, jint a4,
                                 jint a5, jint a6, jint a7) {
    (void)env; (void)clazz;
    (void)a1; (void)a2; (void)a3; (void)a4;
    (void)a5; (void)a6; (void)a7;
}

/*
 * Pad_nKey: Pad key press (~28 bytes).
 * Signature: (II)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nKey(JNIEnv *env, jclass clazz, jint key, jint down) {
    (void)env; (void)clazz;
    (void)key; (void)down;
}

/*
 * Pad_nAxes: Pad axes (~28 bytes).
 * Signature: (IIIIIIII)V
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nAxes(JNIEnv *env, jclass clazz,
                                  jint a1, jint a2, jint a3, jint a4,
                                  jint a5, jint a6, jint a7, jint a8) {
    (void)env; (void)clazz;
    (void)a1; (void)a2; (void)a3; (void)a4;
    (void)a5; (void)a6; (void)a7; (void)a8;
}

/*
 * Pad_nVersion: Pad API version (~16 bytes).
 * Signature: ()I
 */
JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Pad_nVersion(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    return 1;
}

/* ---------------------------------------------------------------- */
/* Stubs for functions present in reference libmain.so but not yet  */
/* in Skyrim_Android source. Provided so gen/jni.c links cleanly.   */
/* ---------------------------------------------------------------- */

/* plus_present_tick: called from nFrameMs to advance present tick. */
void plus_present_tick(void) {
    /* Stub: no-op until ported from reference implementation */
}

/* gfx_shader_progress: called from nShaderProgress for shader cache HUD. */
void gfx_shader_progress(int *current, int *total) {
    /* Stub: no-op until ported from reference implementation */
    (void)current; (void)total;
}
