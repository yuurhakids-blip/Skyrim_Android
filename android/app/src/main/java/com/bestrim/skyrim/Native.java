package com.bestrim.skyrim;

import java.io.File;

abstract class Native {

        public static boolean f20a;
    public static int b;

    public static float a() {
        if (!f20a) {
            return 0.0f;
        }
        try {
            return nFrameMs();
        } catch (Throwable unused) {
            return 0.0f;
        }
    }

    public static long b() {
        if (!f20a) {
            return 0L;
        }
        try {
            return nIconState();
        } catch (Throwable unused) {
            return 0L;
        }
    }

    public static synchronized void c(String str) {
        String absolutePath = null;
        try {
            if (f20a) {
                return;
            }
            if (str != null) {
                try {
                    File file = new File(str, "port");
                    file.mkdirs();
                    absolutePath = new File(file, "plus_log.txt").getAbsolutePath();
                } catch (Throwable unused) {
                    f20a = false;
                    b = 0;
                }
            } else {
                absolutePath = null;
            }
            b = nInit(absolutePath, 2);
            f20a = true;
        } catch (Throwable th) {
            throw th;
        }
    }

    public static void d(float f, float f2, boolean z) {
        if (f20a) {
            try {
                nLookConfig(z ? 1 : 0, f, 2.8571428E-4f, f2);
            } catch (Throwable unused) {
            }
        }
    }

    public static long e() {
        if (!f20a) {
            return -1L;
        }
        try {
            return nLookIdleMs();
        } catch (Throwable unused) {
            return -1L;
        }
    }

    public static void f(long j, float f, float f2) {
        if (f20a) {
            try {
                nLookPush(j, f, f2);
            } catch (Throwable unused) {
            }
        }
    }

    public static void g(int i, int i2) {
        if (f20a) {
            try {
                nMenuFit(i, i2, 1);
            } catch (Throwable unused) {
            }
        }
    }

    public static void h(String str) {
        if (f20a) {
            try {
                nNote(str);
            } catch (Throwable unused) {
            }
        }
    }

    public static long i() {
        if (!f20a) {
            return 0L;
        }
        try {
            return nPresentCounts();
        } catch (Throwable unused) {
            return 0L;
        }
    }

    public static void j(boolean z) {
        if (f20a) {
            try {
                nSetPaused(z ? 1 : 0);
            } catch (Throwable unused) {
            }
        }
    }

    public static long k() {
        try {
            return nShaderProgress();
        } catch (Throwable unused) {
            return 0L;
        }
    }

    public static void l() {
        if (f20a) {
            try {
                nToggleKeyboard();
            } catch (Throwable unused) {
            }
        }
    }

    private static native float nFrameMs();

    private static native long nIconState();

    private static native int nInit(String str, int i);

    private static native void nLookConfig(int i, float f, float f2, float f3);

    private static native long nLookIdleMs();

    private static native void nLookPush(long j, float f, float f2);

    private static native void nMenuFit(int i, int i2, int i3);

    private static native void nNote(String str);

    private static native long nPresentCounts();

    private static native void nSetPaused(int i);

    private static native long nShaderProgress();

    private static native void nToggleKeyboard();
}
