package com.bestrim.skyrim;

public class Pad {
    static {
        System.loadLibrary("main");
    }

    public static native void nSet(int padId, int state);
    public static native void nKey(int padId, int key, boolean down);
    public static native void nAxes(int padId, int axisX, int axisY);
    public static native int nVersion();
}
