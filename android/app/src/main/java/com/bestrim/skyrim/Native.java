package com.bestrim.skyrim;

public class Native {
    static {
        System.loadLibrary("main");
    }

    public static native void nInit();
    public static native void nSetPaused(boolean paused);
    public static native void nLookIdleMs(int ms);
    public static native void nLookPush(float x, float y);
    public static native void nMenuFit();
    public static native void nLookConfig();
    public static native void nFrameMs(int ms);
    public static native void nShaderProgress(int current, int total);
    public static native void nStatus(String status);
    public static native void nNote(String note);
    public static native void nToggleKeyboard(boolean show);
    public static native void nIconState(int state);
    public static native boolean nVerifySig();
    public static native void nPresentCounts(int presents, int frames);
    public static native void nativeRunMain(String[] args);
    public static native void nativeSetScreenResolution(int w, int h);
    public static native void nativeSetenv(String key, String value);
    public static native void nativeSetupJNI();
    public static native String nativeGetHint(String key);
    public static native boolean nativeGetHintBoolean(String key);
    public static native String nativeGetVersion();
}
