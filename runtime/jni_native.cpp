/* JNI bridges for the Java overlay/HUD/pad UI classes (com.bestrim.skyrim.Native
 * and com.bestrim.skyrim.Pad).
 *
 * Reference 0.60.4 libmain.so exports these as Java_com_tj_skyrim_Native_* /
 * Java_com_tj_skyrim_Pad_* (nm -D: 0x7670a3c nInit .. 0x76713c4 Pad_nVersion).
 * Semantics recovered from Ghidra/r2 evidence in analysis/decompiled/
 * (func_0_7670*.txt, native_nInit.txt, native_nLookConfig_r2dec.txt,
 * native_nLookPush_r2dec.txt). Reference globals 0x79fcxxx / 0x8315xxx map to
 * the state block below; deviations documented in analysis/D3D9_GLES_ROADMAP.md.
 *
 * Not exported: nVerifySig (0x767050c, signature check - not referenced by the
 * ported Java). The virtual-pad state stored here is not yet injected into the
 * guest dinput (follow-up); Java-side behavior matches the reference.
 */

#include <jni.h>
#include <stdint.h>
#include <time.h>
#include <android/log.h>

#define SKYRIM_LOG(...) __android_log_print(ANDROID_LOG_INFO, "SkyrimNative", __VA_ARGS__)

static int64_t jni_now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000000ll + (int64_t)ts.tv_nsec;
}

/* ---- ported reference state (ref global -> field) ---- */
static struct {
    int      plus_on;       /* ref **0x79f5f78  = (mode>>1)&1     (nInit)        */
    float    look_a;        /* ref *0x79fc14c   = min(a, 60.0f)   (nLookConfig)  */
    float    look_b;        /* ref *0x79fc150   = b                               */
    float    look_c;        /* ref *0x79fc154   = max(c, 0.5f)                    */
    int      look_on;       /* ref *0x8315584   = (on!=0)         (nStatus src)   */
    int      menu_w;        /* ref *0x83154c8                          (nMenuFit) */
    int      menu_h;        /* ref *0x83154cc                           (  "  )   */
    int      menu_fit;      /* ref *0x79fc140   = (fit!=0)                     */
    int      paused;        /* ref *0x8315554   = (z!=0)         (nSetPaused)     */
    int      kbd_on;        /* ref **0x79f5f70  = 1          (nToggleKeyboard)    */
    double   look_ax;       /* ref *0x83155b0                          (nLookPush) */
    double   look_ay;       /* ref *0x83155b8                           (  "    )  */
    int64_t  look_last_ns;  /* ref *0x83155c0  (0 = never)     (nLookIdleMs src)  */
    uint64_t frames;        /* ref *0x8315570                       (nPresentCounts hi) */
    uint64_t swaps;         /* ref *0x8315574                        (nPresentCounts lo) */
    int64_t  last_frame_ns; /* port: last present timestamp (nFrameMs window)    */
    int64_t  prev_frame_ns; /* port: previous present timestamp                   */
    int      pad_set[7];    /* ref Pad_nSet state (axes clamped +/-32767)         */
    int      pad_key;       /* ref Pad_nKey state (key, -1 = released)            */
    int      pad_key_down;  /* ref Pad_nKey state                                  */
    int      pad_axes[8];   /* ref Pad_nAxes state                                 */
} g_jni;

extern "C" {

/* Called from D3D9Device::Present / D3D9SwapChain::Present (d3d9_device.cpp):
 * which 0 = device frame present, 1 = swapchain present. */
void rt_jni_note_present(int which) {
    int64_t now = jni_now_ns();
    if (which == 0) {
        g_jni.prev_frame_ns = g_jni.last_frame_ns;
        g_jni.last_frame_ns = now;
        g_jni.frames++;
    } else {
        g_jni.swaps++;
    }
}

/* Accessors for later wiring (look controls / pause / menu fit / pad -> guest). */
int rt_jni_look_on(void)  { return g_jni.look_on; }
int rt_jni_paused(void)   { return g_jni.paused; }
int rt_jni_menu_fit(void) { return g_jni.menu_fit; }
int rt_jni_menu_w(void)   { return g_jni.menu_w; }
int rt_jni_menu_h(void)   { return g_jni.menu_h; }

JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Native_nInit(JNIEnv *env, jclass clazz, jstring path, jint mode) {
    (void)clazz;
    /* ref 0x7670a3c: **0x79f5f78 = mode>>1 & 1; return 3;
     * Java stores the result in Native.b; overlay gates test (Native.b & 1). */
    g_jni.plus_on = (mode >> 1) & 1;
    const char *p = path ? env->GetStringUTFChars(path, nullptr) : nullptr;
    SKYRIM_LOG("nInit: plus_log=%s enabled=%d -> 3", p ? p : "(null)", g_jni.plus_on);
    if (p) env->ReleaseStringUTFChars(path, p);
    return 3;
}

JNIEXPORT jfloat JNICALL
Java_com_bestrim_skyrim_Native_nFrameMs(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x767119c: CLOCK_MONOTONIC frame-interval stats with a 500 ms window.
     * Port: interval between the last two presents; 0 when none within 500 ms. */
    int64_t now = jni_now_ns();
    if (g_jni.last_frame_ns && g_jni.prev_frame_ns &&
        now - g_jni.last_frame_ns < 500000000ll) {
        int64_t dt = g_jni.last_frame_ns - g_jni.prev_frame_ns;
        if (dt > 0) return (jfloat)((double)dt / 1000000.0);
    }
    return 0.0f;
}

JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nIconState(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x7671254 packs overlay icon/badge state (0x83155d0..e8, 0x1800000000
     * bit). Port: no icon state yet -> 0 (Java treats 0 as "no icon"). */
    return 0;
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookConfig(JNIEnv *env, jclass clazz,
                                           jint on, jfloat a, jfloat b, jfloat c) {
    (void)env; (void)clazz;
    /* ref 0x7670f9c: 0x79fc14c=min(a,60), 0x79fc150=b, 0x79fc154=max(c,0.5),
     * 0x8315584=(on!=0). */
    g_jni.look_a = a > 60.0f ? 60.0f : a;
    g_jni.look_b = b;
    g_jni.look_c = c < 0.5f ? 0.5f : c;
    g_jni.look_on = on != 0;
}

JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nLookIdleMs(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x76710f0: -1 when no look activity yet, else ms since last. */
    int64_t t = g_jni.look_last_ns;
    if (t == 0) return -1;
    return (jlong)((jni_now_ns() - t) / 1000000);
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nLookPush(JNIEnv *env, jclass clazz,
                                         jlong ts, jfloat dx, jfloat dy) {
    (void)env; (void)clazz; (void)ts;
    /* ref 0x7670ff0: lock, 0x83155b0 += dx, 0x83155b8 += dy (double accumulators,
     * 0x200 wrap). Port: accumulate + stamp the idle timer. */
    g_jni.look_ax += (double)dx;
    g_jni.look_ay += (double)dy;
    g_jni.look_last_ns = jni_now_ns();
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nMenuFit(JNIEnv *env, jclass clazz,
                                        jint w, jint h, jint fit) {
    (void)env; (void)clazz;
    /* ref 0x7670f54 */
    if (w > 0 && h > 0) {
        g_jni.menu_w = w;
        g_jni.menu_h = h;
    }
    g_jni.menu_fit = fit != 0;
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nNote(JNIEnv *env, jclass clazz, jstring note) {
    (void)clazz;
    /* ref 0x7670ea4: writes the note into the plus log (buffer + newline). */
    if (!note) return;
    const char *s = env->GetStringUTFChars(note, nullptr);
    SKYRIM_LOG("note: %s", s ? s : "");
    if (s) env->ReleaseStringUTFChars(note, s);
}

JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nPresentCounts(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x7671174: CONCAT44(**0x79f5f80 + *0x8315570, *0x8315574) */
    return (jlong)((g_jni.frames << 32) | (g_jni.swaps & 0xffffffffu));
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nSetPaused(JNIEnv *env, jclass clazz, jint z) {
    (void)env; (void)clazz;
    /* ref 0x7670f88: *0x8315554 = z != 0 */
    g_jni.paused = z != 0;
}

JNIEXPORT jlong JNICALL
Java_com_bestrim_skyrim_Native_nShaderProgress(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x7670e6c: fcn.077c8330(&done,&total); CONCAT44(done,total).
     * Java (b.java): hi=done, lo=total; lo<0 error flag; lo>0 && hi<lo busy.
     * Port: shader translation is synchronous on demand; nothing pending. */
    return 0;
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Native_nToggleKeyboard(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x7671160: **0x79f5f70 = 1 */
    g_jni.kbd_on = 1;
    SKYRIM_LOG("nToggleKeyboard: keyboard toggled");
}

JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Native_nStatus(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x76712f8: *0x8315584 != 0 ? 7 : 3 (not declared in the ported Java;
     * exported for reference parity). */
    return g_jni.look_on ? 7 : 3;
}

/* ---- Pad (com.bestrim.skyrim.Pad) ---- */

JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_Pad_nVersion(JNIEnv *env, jclass clazz) {
    (void)env; (void)clazz;
    /* ref 0x76713c4: constant 5 (Pad.e(): nVersion() >= 1 enables the pad). */
    return 5;
}

static int jni_clamp_axis(int v) {
    /* ref 0x7671314: < -32766 -> -32767; > 32766 -> 32767 */
    if (v < -32766) return -32767;
    if (v > 32766) return 32767;
    return v;
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nSet(JNIEnv *env, jclass clazz,
                                 jint a, jint b, jint c, jint d,
                                 jint e, jint f, jint g) {
    (void)env; (void)clazz;
    /* ref 0x7671314: clamp axes to +/-32767, store pad state. */
    g_jni.pad_set[0] = a;
    g_jni.pad_set[1] = b;
    g_jni.pad_set[2] = jni_clamp_axis(c);
    g_jni.pad_set[3] = jni_clamp_axis(d);
    g_jni.pad_set[4] = jni_clamp_axis(e);
    g_jni.pad_set[5] = jni_clamp_axis(f);
    g_jni.pad_set[6] = jni_clamp_axis(g);
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nKey(JNIEnv *env, jclass clazz, jint key, jint down) {
    (void)env; (void)clazz;
    g_jni.pad_key = key;
    g_jni.pad_key_down = down;
}

JNIEXPORT void JNICALL
Java_com_bestrim_skyrim_Pad_nAxes(JNIEnv *env, jclass clazz,
                                  jint a, jint b, jint c, jint d,
                                  jint e, jint f, jint g, jint h) {
    (void)env; (void)clazz;
    g_jni.pad_axes[0] = a;
    g_jni.pad_axes[1] = b;
    g_jni.pad_axes[2] = jni_clamp_axis(c);
    g_jni.pad_axes[3] = jni_clamp_axis(d);
    g_jni.pad_axes[4] = jni_clamp_axis(e);
    g_jni.pad_axes[5] = jni_clamp_axis(f);
    g_jni.pad_axes[6] = jni_clamp_axis(g);
    g_jni.pad_axes[7] = jni_clamp_axis(h);
}

} /* extern "C" */