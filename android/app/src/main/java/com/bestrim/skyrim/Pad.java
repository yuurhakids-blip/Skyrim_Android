package com.bestrim.skyrim;

import android.view.InputDevice;
import android.view.MotionEvent;

abstract class Pad {

        public static boolean f21a = false;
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

    /* JADX WARN: Code duplicated, block: B:83:0x00da  */
    /* JADX WARN: Code duplicated, block: B:95:0x0100 A[PHI: r5
      0x0100: PHI (r5v4 int) = (r5v3 int), (r5v8 int) binds: [B:91:0x00f5, B:94:0x00fe] A[DONT_GENERATE, DONT_INLINE]] */
    public static void a(MotionEvent motionEvent) {
        int i2;
        int i3;
        int i4;
        boolean zE;
        if (motionEvent.getActionMasked() != 2) {
            return;
        }
        if (!f21a) {
            synchronized (Pad.class) {
                zE = f21a;
                if (!zE && !v) {
                    v = true;
                    zE = e();
                }
            }
            if (!zE) {
                return;
            }
        }
        InputDevice device = motionEvent.getDevice();
        if (device == null || device.isVirtual()) {
            return;
        }
        int sources = device.getSources();
        if ((sources & 1025) == 1025 || (sources & 513) == 513 || device.getMotionRange(15) != null) {
            int deviceId = motionEvent.getDeviceId();
            if (deviceId != q) {
                boolean z = c(device, 11) && c(device, 14);
                boolean z2 = c(device, 12) && c(device, 13);
                boolean z3 = z && f(device, 11) && f(device, 14);
                boolean z4 = z2 && f(device, 12) && f(device, 13);
                boolean z5 = c(device, 17) || c(device, 23);
                u = -1;
                t = -1;
                s = -1;
                r = -1;
                if (z && !z3 && (z5 || !z2 || z4)) {
                    r = 11;
                    s = 14;
                } else if (z2 && !z4) {
                    r = 12;
                    s = 13;
                } else if (z) {
                    r = 11;
                    s = 14;
                }
                if (c(device, 17)) {
                    t = 17;
                } else if (c(device, 23)) {
                    t = 23;
                }
                int i5 = 18;
                if (c(device, 18)) {
                    u = i5;
                } else {
                    i5 = 22;
                    if (c(device, 22)) {
                        u = i5;
                    }
                }
                if (t < 0 && u < 0) {
                    int i6 = r;
                    if (i6 == 11 && z2) {
                        t = 12;
                        u = 13;
                    } else if (i6 == 12 && z) {
                        t = 11;
                        u = 14;
                    }
                }
                q = deviceId;
            }
            float axisValue = motionEvent.getAxisValue(0);
            float axisValue2 = motionEvent.getAxisValue(1);
            int i7 = r;
            float axisValue3 = i7 >= 0 ? motionEvent.getAxisValue(i7) : 0.0f;
            int i8 = s;
            float axisValue4 = i8 >= 0 ? motionEvent.getAxisValue(i8) : 0.0f;
            float fJ = j(device, motionEvent, t);
            float fJ2 = j(device, motionEvent, u);
            float axisValue5 = motionEvent.getAxisValue(15);
            float axisValue6 = motionEvent.getAxisValue(16);
            if (deviceId != p) {
                if (!(Math.abs(axisValue) > 0.5f || Math.abs(axisValue2) > 0.5f || Math.abs(axisValue3) > 0.5f || Math.abs(axisValue4) > 0.5f || fJ > 0.5f || fJ2 > 0.5f || Math.abs(axisValue5) > 0.5f || Math.abs(axisValue6) > 0.5f) && (i4 = p) >= 0 && InputDevice.getDevice(i4) != null) {
                    return;
                } else {
                    p = deviceId;
                }
            }
            try {
                int iH = h(axisValue);
                int iH2 = h(axisValue2);
                int iH3 = h(axisValue3);
                int iH4 = h(axisValue4);
                int iH5 = h(fJ);
                int iH6 = h(fJ2);
                if (axisValue5 > 0.5f) {
                    i2 = 1;
                } else {
                    i2 = axisValue5 < -0.5f ? -1 : 0;
                }
                if (axisValue6 > 0.5f) {
                    i3 = 1;
                } else {
                    i3 = axisValue6 < -0.5f ? -1 : 0;
                }
                nAxes(iH, iH2, iH3, iH4, iH5, iH6, i2, i3);
            } catch (Throwable unused) {
            }
        }
    }

    public static void b() {
        if (f21a) {
            int i2 = b;
            if (i2 == i && c == j && d == k && e == l && f == m && g == n && h == o) {
                return;
            }
            i = i2;
            int i3 = c;
            j = i3;
            int i4 = d;
            k = i4;
            int i5 = e;
            l = i5;
            int i6 = f;
            m = i6;
            int i7 = g;
            n = i7;
            int i8 = h;
            o = i8;
            try {
                nSet(i2, i3, i4, i5, i6, i7, i8);
            } catch (Throwable unused) {
                f21a = false;
            }
        }
    }

    public static boolean c(InputDevice inputDevice, int i2) {
        return inputDevice.getMotionRange(i2, 16777232) != null;
    }

    public static void d(int i2, boolean z) {
        boolean zE;
        if (!f21a) {
            synchronized (Pad.class) {
                zE = f21a;
                if (!zE && !v) {
                    v = true;
                    zE = e();
                }
            }
            if (!zE) {
                return;
            }
        }
        try {
            nKey(i2, z ? 1 : 0);
        } catch (Throwable unused) {
        }
    }

    public static synchronized boolean e() {
        boolean z = true;
        if (f21a) {
            return true;
        }
        try {
            if (nVersion() < 1) {
                z = false;
            }
            f21a = z;
        } catch (Throwable unused) {
            f21a = false;
        }
        return f21a;
    }

    public static boolean f(InputDevice inputDevice, int i2) {
        InputDevice.MotionRange motionRange = inputDevice.getMotionRange(i2, 16777232);
        return motionRange != null && motionRange.getMin() >= 0.0f;
    }

    public static void g() {
        if (f21a) {
            try {
                nKey(-1, 0);
            } catch (Throwable unused) {
            }
        }
    }

    public static int h(float f2) {
        int iRound = Math.round(f2 * 32767.0f);
        int i2 = -32767;
        if (iRound >= -32767) {
            i2 = 32767;
            if (iRound <= 32767) {
                return iRound;
            }
        }
        return i2;
    }

    public static synchronized void i(int i2, int i3) {
        e = i2;
        f = i3;
        b();
    }

    public static float j(InputDevice inputDevice, MotionEvent motionEvent, int i2) {
        if (i2 < 0) {
            return 0.0f;
        }
        float axisValue = motionEvent.getAxisValue(i2);
        if (i2 == 17) {
            axisValue = Math.max(axisValue, motionEvent.getAxisValue(23));
        }
        if (i2 == 18) {
            axisValue = Math.max(axisValue, motionEvent.getAxisValue(22));
        }
        InputDevice.MotionRange motionRange = inputDevice.getMotionRange(i2, 16777232);
        if (motionRange != null && motionRange.getMin() < 0.0f && motionRange.getRange() > 0.0f) {
            axisValue = (axisValue - motionRange.getMin()) / motionRange.getRange();
        }
        if (axisValue < 0.0f) {
            return 0.0f;
        }
        if (axisValue > 1.0f) {
            return 1.0f;
        }
        return axisValue;
    }

    private static native void nAxes(int i2, int i3, int i4, int i5, int i6, int i7, int i8, int i9);

    private static native void nKey(int i2, int i3);

    private static native void nSet(int i2, int i3, int i4, int i5, int i6, int i7, int i8);

    private static native int nVersion();
}
