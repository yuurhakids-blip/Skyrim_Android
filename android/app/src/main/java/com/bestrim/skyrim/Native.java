package com.bestrim.skyrim;

public class Native {
    static {
        System.loadLibrary("main");
    }

    public static boolean a;
    public static int b;

    public static float a() {
        if (!a) return 0.0f;
        try { return nFrameMs(); } catch (Exception ignored) {}
        return 0.0f;
    }

    public static long b() {
        if (!a) return 0L;
        try { return nIconState(); } catch (Exception ignored) {}
        return 0L;
    }

    public static synchronized void c(String gameDir) {
        synchronized (Native.class) {
            if (a) return;
            nInit(gameDir, 2);
            a = true;
        }
    }

    public static void d(float x, float y, boolean z) {
        if (!a) return;
        try { nLookConfig(z ? 1 : 0, x, y, 0.097f); } catch (Exception ignored) {}
    }

    public static long e() {
        if (!a) return 0xFFFFFFFFFFFFFFFFL;
        try { return nLookIdleMs(); } catch (Exception ignored) {}
        return 0xFFFFFFFFFFFFFFFFL;
    }

    public static void f(long t, float x, float y) {
        if (!a) return;
        try { nLookPush(t, x, y); } catch (Exception ignored) {}
    }

    public static void g(int w, int h) {
        if (!a) return;
        try { nMenuFit(w, h, 1); } catch (Exception ignored) {}
    }

    public static void h(String note) {
        if (!a) return;
        try { nNote(note); } catch (Exception ignored) {}
    }

    public static long i() {
        try { return nPresentCounts(); } catch (Exception ignored) {}
        return 0L;
    }

    public static void j(boolean paused) {
        if (!a) return;
        try { nSetPaused(paused ? 1 : 0); } catch (Exception ignored) {}
    }

    public static long k() {
        try { return nShaderProgress(); } catch (Exception ignored) {}
        return 0L;
    }

    public static void l() {
        if (!a) return;
        try { nToggleKeyboard(); } catch (Exception ignored) {}
    }

    private static native int nInit(String logFile, int flags);
    private static native void nSetPaused(int paused);
    private static native long nLookIdleMs();
    private static native void nLookPush(long t, float x, float y);
    private static native void nMenuFit(int a, int b, int c);
    private static native void nLookConfig(int flag, float x, float y, float z);
    private static native float nFrameMs();
    private static native long nShaderProgress();
    private static native void nNote(String note);
    private static native void nToggleKeyboard();
    private static native long nIconState();
    private static native long nPresentCounts();
}
