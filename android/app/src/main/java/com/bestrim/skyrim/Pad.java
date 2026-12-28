package com.bestrim.skyrim;

import android.view.InputDevice;
import android.view.MotionEvent;

public class Pad {
    static {
        System.loadLibrary("main");
    }

    public static boolean a = false;
    public static int b = 0;
    public static int c = 0;
    public static int d = 0;
    public static int e = 0;
    public static int f = 0;
    public static int g = 0;
    public static int h = 0;
    public static int i = -1;
    public static int j = 0;
    public static int k = 0;
    public static int l = 0;
    public static int m = 0;
    public static int n = 0;
    public static int o = 0;
    public static int p = -1;
    public static int q = -1;
    public static int r;
    public static int s;
    public static int t;
    public static int u;
    public static boolean v;

    public static void a(MotionEvent ev) {
        if (ev.getActionMasked() != MotionEvent.ACTION_MOVE) return;
    }

    public static void b() {
        if (a) return;
        if (b == i && c == j && d == k && e == l && f == m && g == n && h == o) return;
        i = b;
        j = c;
        k = d;
        l = e;
        m = f;
        n = g;
        o = h;
        try { nSet(b, c, d, e, f, g, h); } catch (Exception ignored) { a = false; }
    }

    public static boolean c(InputDevice dev, int axis) {
        return dev.getMotionRange(axis) != null;
    }

    public static void d(int key, boolean down) {
        if (a) return;
        try { nKey(key, down ? 1 : 0); } catch (Exception ignored) {}
    }

    public static boolean e() {
        synchronized (Pad.class) {
            if (a) return true;
            boolean result = false;
            try {
                int ver = nVersion();
                result = ver >= 1;
            } catch (Exception ignored) {}
            a = result;
            return a;
        }
    }

    public static boolean f(InputDevice dev, int axis) {
        InputDevice.MotionRange mr = dev.getMotionRange(axis);
        if (mr == null) return false;
        return mr.getMin() < 0.0f;
    }

    public static void g() {
        if (a) return;
        try { nKey(-1, 0); } catch (Exception ignored) {}
    }

    public static int h(float val) {
        int r = Math.round(val * 32767.0f);
        if (r < -32767) r = -32767;
        if (r > 32767) r = 32767;
        return r;
    }

    public static synchronized void i(int x, int y) {
        synchronized (Pad.class) {
            e = x;
            f = y;
            b();
        }
    }

    public static float j(InputDevice dev, MotionEvent ev, int axis) {
        if (axis < 0) return 0.0f;
        float v1 = ev.getAxisValue(axis);
        if (axis == 0x11) {
            float v2 = ev.getAxisValue(0x17);
            v1 = Math.max(v1, v2);
        } else if (axis == 0x12) {
            float v2 = ev.getAxisValue(0x16);
            v1 = Math.max(v1, v2);
        }
        InputDevice.MotionRange mr = dev.getMotionRange(axis);
        if (mr != null) {
            float mn = mr.getMin();
            float range = mr.getRange();
            if (mn >= 0.0f || range <= 0.0f) return 0.0f;
            v1 -= mn;
            v1 /= range;
        }
        if (v1 < 0.0f) return 0.0f;
        if (v1 > 1.0f) return 1.0f;
        return v1;
    }

    private static native void nSet(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    private static native void nKey(int key, int down);
    private static native void nAxes(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
    private static native int nVersion();
}
