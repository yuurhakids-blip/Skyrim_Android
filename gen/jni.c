/*
 * gen/jni.c - JNI bridge between Java (com.bestrim.skyrim) and native runtime.
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk libmain.so.
 * Package: com.bestrim.skyrim
 *
 * These stubs mirror functions that exist in the reference APK's libmain.so
 * but are not (yet) in the Skyrim_Android source tree. They are linked
 * against the dxvk_d3d9 and runtime libraries.
 *
 * JNI function addresses (from libmain.so symbol table):
 *   Java_com_tj_skyrim_Native_nInit          0x07670a3c (1072 bytes)
 *   Java_com_tj_skyrim_Native_nSetPaused     0x07670f88 (20 bytes)
 *   Java_com_tj_skyrim_Native_nLookIdleMs    0x076710f0 (~56 bytes)
 *   Java_com_tj_skyrim_Native_nLookPush      0x07670ff0 (256 bytes)
 *   Java_com_tj_skyrim_Native_nMenuFit       0x07670f54 (52 bytes)
 *   Java_com_tj_skyrim_Native_nLookConfig    0x07670f9c (84 bytes)
 *   Java_com_tj_skyrim_Native_nFrameMs       0x0767119c (184 bytes)
 *   Java_com_tj_skyrim_Native_nShaderProgress 0x07670e6c (56 bytes)
 *   Java_com_tj_skyrim_Native_nStatus        0x076712f8 (28 bytes)
 *   Java_com_tj_skyrim_Native_nNote          0x07670ea4 (~80 bytes)
 *   Java_com_tj_skyrim_Native_nToggleKeyboard 0x07671160 (~40 bytes)
 *   Java_com_tj_skyrim_Native_nIconState     0x07671254 (~40 bytes)
 *   Java_com_tj_skyrim_Native_nVerifySig     0x0767050c (~80 bytes)
 *   Java_com_tj_skyrim_Native_nPresentCounts 0x07671174 (~40 bytes)
 *   Java_com_tj_skyrim_Pad_nSet              0x07671314 (~44 bytes)
 *   Java_com_tj_skyrim_Pad_nKey              0x07671384 (~28 bytes)
 *   Java_com_tj_skyrim_Pad_nAxes             0x07671398 (~28 bytes)
 *   Java_com_tj_skyrim_Pad_nVersion          0x076713c4 (~16 bytes)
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
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nInit(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    rt_init_shims();
    g_look_dx = 0.0;
    g_look_dy = 0.0;
    g_look_mode = 0;
    g_touch_ring_head = 0;
    g_touch_ring_count = 0;
    memset(g_touch_ring, 0, sizeof(g_touch_ring));
}

/*
 * nSetPaused: Set pause state (20 bytes - minimal).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nSetPaused(JNIEnv *env, jclass clazz, jboolean paused) {
    (void)env; (void)clazz;
    (void)paused;
    /* Pause state handled by runtime/platform */
}

/*
 * nLookIdleMs: Report idle time in ms (~56 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookIdleMs(JNIEnv *env, jclass clazz, jint ms) {
    (void)env; (void)clazz;
    (void)ms;
    /* Idle time tracking */
}

/*
 * nLookPush: Touch/look input handler (256 bytes).
 * Disassembly shows: mutex lock, accumulate dx/dy doubles,
 * write touch point to ring buffer (24 bytes/entry, 512 entries),
 * update look mode counter at +0x610.
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookPush(JNIEnv *env, jclass clazz, jfloat x, jfloat y) {
    (void)env; (void)clazz;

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
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nMenuFit(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Menu fit adjustment */
}

/*
 * nLookConfig: Look configuration (84 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookConfig(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Look configuration */
}

/*
 * nFrameMs: Report frame timing in ms (184 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nFrameMs(JNIEnv *env, jclass clazz, jint ms) {
    (void)env; (void)clazz;
    (void)ms;
    /* Frame timing - updates plus_present_tick counter */
    extern void plus_present_tick(void);
    plus_present_tick();
}

/*
 * nShaderProgress: Shader compilation progress (56 bytes).
 * Calls gfx_shader_progress(), returns combined u64.
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nShaderProgress(JNIEnv *env, jclass clazz, jint current, jint total) {
    (void)env; (void)clazz;
    (void)current;
    (void)total;
    extern void gfx_shader_progress(int *current, int *total);
    int c = (int)current;
    int t = (int)total;
    gfx_shader_progress(&c, &t);
}

/*
 * nStatus: Status message (28 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nStatus(JNIEnv *env, jclass clazz, jstring status) {
    (void)env; (void)clazz;
    (void)status;
    /* Status message display */
}

/*
 * nNote: Note message (~80 bytes).
 * Disassembly: calls Java String.length() via JNI, checks log level.
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nNote(JNIEnv *env, jclass clazz, jstring note) {
    (void)env; (void)clazz;
    (void)note;
    /* Note message */
}

/*
 * nToggleKeyboard: Toggle on-screen keyboard (~40 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nToggleKeyboard(JNIEnv *env, jclass clazz, jboolean show) {
    (void)env; (void)clazz;
    (void)show;
    /* Toggle keyboard */
}

/*
 * nIconState: Icon state change (~40 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nIconState(JNIEnv *env, jclass clazz, jint state) {
    (void)env; (void)clazz;
    (void)state;
    /* Icon state */
}

/*
 * nVerifySig: Verify signature (~80 bytes).
 */
JNIEXPORT jboolean JNICALL
Java_com_bestrim_skyrim_Native_nVerifySig(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    return JNI_TRUE;
}

/*
 * nPresentCounts: Present/frame counts for HUD (~40 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nPresentCounts(JNIEnv *env, jclass clazz, jint presents, jint frames) {
    (void)env; (void)clazz;
    (void)presents;
    (void)frames;
    /* Present/frame counts */
}

/*
 * nativeRunMain: Run the main entry point with arguments.
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nativeRunMain(JNIEnv *env, jclass clazz, jobjectArray args) {
    (void)env; (void)clazz;
    (void)args;
    /* Called by SDLActivity to start SDL_main */
}

/*
 * nativeSetScreenResolution: Set screen resolution.
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nativeSetScreenResolution(JNIEnv *env, jclass clazz, jint w, jint h) {
    (void)env; (void)clazz;
    (void)w; (void)h;
    /* Screen resolution - maintained centered fullscreen (no change per requirements) */
}

/*
 * nativeSetenv: Set environment variable.
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nativeSetenv(JNIEnv *env, jclass clazz, jstring key, jstring value) {
    (void)env; (void)clazz;
    (void)key; (void)value;
    /* Set environment variable */
}

/*
 * nativeSetupJNI: Setup JNI references.
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nativeSetupJNI(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* Setup JNI */
}

/*
 * nativeGetHint: Get hint string.
 */
JNIEXPORT jstring JNICALL
Java_com_bestrim_skyrim_Native_nativeGetHint(JNIEnv *env, jclass clazz, jstring key) {
    (void)env; (void)clazz;
    (void)key;
    return (*env)->NewStringUTF(env, "");
}

/*
 * nativeGetHintBoolean: Get hint boolean.
 */
JNIEXPORT jboolean JNICALL
Java_com_bestrim_skyrim_Native_nativeGetHintBoolean(JNIEnv *env, jclass clazz, jstring key) {
    (void)env; (void)clazz;
    (void)key;
    return JNI_FALSE;
}

/*
 * nativeGetVersion: Get version string.
 */
JNIEXPORT jstring JNICALL
Java_com_bestrim_skyrim_Native_nativeGetVersion(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    return (*env)->NewStringUTF(env, "0.21");
}

/* ---- Pad class JNI exports ---- */

/*
 * Pad_nSet: Pad state change (~44 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nSet(JNIEnv *env, jclass clazz, jint padId, jint state) {
    (void)env; (void)clazz;
    (void)padId; (void)state;
}

/*
 * Pad_nKey: Pad key press (~28 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nKey(JNIEnv *env, jclass clazz, jint padId, jint key, jboolean down) {
    (void)env; (void)clazz;
    (void)padId; (void)key; (void)down;
}

/*
 * Pad_nAxes: Pad axes (~28 bytes).
 */
JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nAxes(JNIEnv *env, jclass clazz, jint padId, jint axisX, jint axisY) {
    (void)env; (void)clazz;
    (void)padId; (void)axisX; (void)axisY;
}

/*
 * Pad_nVersion: Pad API version (~16 bytes).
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
