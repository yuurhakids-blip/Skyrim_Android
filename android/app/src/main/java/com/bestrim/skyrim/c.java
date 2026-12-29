package com.bestrim.skyrim;
import a.a;

import a.a0;
import a.m;
import a.n;
import a.p;
import a.q;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.DashPathEffect;
import android.graphics.Matrix;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Rect;
import android.graphics.RectF;
import android.graphics.Typeface;
import android.hardware.input.InputManager;
import android.os.Build;
import android.os.Handler;
import android.os.Looper;
import android.os.SystemClock;
import android.os.VibrationEffect;
import android.os.Vibrator;
import android.util.SparseArray;
import android.view.DisplayCutout;
import android.view.InputDevice;
import android.view.MotionEvent;
import android.view.RoundedCorner;
import android.view.View;
import android.view.WindowInsets;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.Iterator;
import org.libsdl.app.SDLActivity;

public final class c extends View implements InputManager.InputDeviceListener {
    public static final String[] E0 = {null, "sword", "axe", "bow", "shield", "torch", "fist", "spell", "spell", "draw", "sheathe", "shout", "talk", "take", "chest", "door", "sit", "read", "back", "confirm", "favorite", "drop", "page_left", "page_right", "equip", "equip", "jump", "sprint", "sneak", "camera", "wait", "menu", "journal", "ride", "chop", "sleep", "smith", "alchemy", "enchant", "cook", "picklock", "pickpocket"};
    public static final int[] F0 = {0, 0, 0, 0, 26, 31, 0, 27, 28, 29, 30, 32};
    public final Paint A;
    public final RectF A0;
    public final Paint B;
    public final RectF[] B0;
    public final Paint C;
    public final Path C0;
    public final Paint D;
    public final RectF D0;
    public final Paint E;
    public final Paint F;
    public final Paint G;
    public final Paint H;
    public final RectF I;
    public final Rect J;
    public final Vibrator K;
    public final InputManager L;
    public float M;
    public float N;
    public final Handler O;
    public q P;
    public float Q;
    public float R;
    public float S;
    public float T;
    public float U;
    public float V;
    public final b W;

        public final n f24a;
    public long a0x;
    public final com.bestrim.skyrim.a b;
    public boolean b0;
    public final p c;
    public final b c0;
    public final float d;
    public boolean d0;
    public final SparseArray e;
    public boolean e0;
    public a f;
    public String[] f0;
    public q g;
    public final m g0;
    public float h;
    public int h0;
    public float i;
    public int i0;
    public float j;
    public int j0;
    public float k;
    public int k0;
    public float l;
    public final b l0;
    public float m;
    public volatile Bitmap[] m0;
    public boolean n;
    public long n0;
    public boolean o;
    public final Paint o0;
    public boolean p;
    public final Matrix p0;
    public boolean q;
    public final b q0;
    public boolean r;
    public int r0;
    public boolean s;
    public int s0;
    public boolean t;
    public int t0;
    public a u;
    public int u0;
    public float v;
    public int v0;
    public float w;
    public int w0;
    public float x;
    public final RectF x0;
    public float y;
    public final RectF y0;
    public q z;
    public boolean z0;

    public c(Context context, n nVar, com.bestrim.skyrim.a aVar, p pVar) {
        super(context);
        this.e = new SparseArray();
        this.A = new Paint(1);
        this.B = new Paint(1);
        this.C = new Paint(1);
        this.D = new Paint(1);
        this.E = new Paint(1);
        this.F = new Paint(1);
        this.G = new Paint(1);
        this.H = new Paint(1);
        this.I = new RectF();
        this.J = new Rect();
        this.M = -1.0f;
        this.N = -1.0f;
        this.O = new Handler(Looper.getMainLooper());
        this.U = -1.0f;
        this.V = -1.0f;
        this.W = new b(this, 1);
        this.c0 = new b(this, 2);
        this.g0 = new m();
        this.l0 = new b(this, 3);
        this.o0 = new Paint(3);
        this.p0 = new Matrix();
        this.q0 = new b(this, 0);
        this.x0 = new RectF();
        this.y0 = new RectF();
        this.A0 = new RectF();
        this.B0 = new RectF[a.x.length];
        int i = 0;
        while (true) {
            RectF[] rectFArr = this.B0;
            if (i >= rectFArr.length) {
                break;
            }
            rectFArr[i] = new RectF();
            i++;
        }
        this.C0 = new Path();
        this.D0 = new RectF();
        this.f24a = nVar;
        this.b = aVar;
        this.c = pVar;
        float f = context.getResources().getDisplayMetrics().density;
        this.d = f;
        setFocusable(false);
        setFocusableInTouchMode(false);
        setClickable(false);
        setWillNotDraw(false);
        setLayerType(0, null);
        this.A.setStyle(Paint.Style.FILL);
        this.B.setStyle(Paint.Style.STROKE);
        this.C.setStyle(Paint.Style.STROKE);
        this.D.setStyle(Paint.Style.STROKE);
        this.D.setStrokeCap(Paint.Cap.ROUND);
        this.C.setPathEffect(new DashPathEffect(new float[]{6.0f * f, f * 5.0f}, 0.0f));
        this.E.setTextAlign(Paint.Align.CENTER);
        this.G.setTextAlign(Paint.Align.LEFT);
        this.G.setTypeface(Typeface.create(Typeface.MONOSPACE, 1));
        this.E.setTypeface(Typeface.create(Typeface.DEFAULT, 1));
        this.F.setTextAlign(Paint.Align.CENTER);
        this.F.setTypeface(Typeface.create("sans-serif-condensed", 0));
        this.H.setTypeface(a0.f(context));
        // final field K is assigned exactly once via a local (javac rejects a
        // blank final assigned in both try and catch — jadx artifact).
        Vibrator k = null;
        try {
            k = (Vibrator) context.getSystemService("vibrator");
        } catch (Throwable unused) {
        }
        this.K = k;
        this.L = (InputManager) context.getSystemService("input");
        this.o = nVar.K;
        this.f = this.f24a.a("stick");
        invalidate();
        d();
    }

    public static int M(int i, int i2) {
        return (i & 16777215) | (i2 << 24);
    }

    /* JADX WARN: Code duplicated, block: B:28:0x0030 A[EXC_TOP_SPLITTER, SYNTHETIC] */
    public static void a(Context context, String str, File file) throws IOException {
        InputStream inputStreamOpen = context.getAssets().open(str);
        try {
            FileOutputStream fileOutputStream = new FileOutputStream(file);
            try {
                byte[] bArr = new byte[16384];
                while (true) {
                    int i = inputStreamOpen.read(bArr);
                    if (i <= 0) {
                        fileOutputStream.close();
                        inputStreamOpen.close();
                        return;
                    }
                    fileOutputStream.write(bArr, 0, i);
                }
            } catch (Throwable th2) {
                try {
                    fileOutputStream.close();
                } catch (Throwable th3) {
                    th2.addSuppressed(th3);
                }
                throw th2;
            }
        } catch (Throwable th4) {
            if (inputStreamOpen != null) {
                inputStreamOpen.close();
            }
            throw th4;
        }
    }

    public static Bitmap b(InputStream inputStream, long j) throws IOException {
        try {
            ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream((j <= 0 || j >= 16777216) ? 16384 : (int) j);
            byte[] bArr = new byte[16384];
            while (true) {
                int i = inputStream.read(bArr);
                if (i <= 0) {
                    break;
                }
                byteArrayOutputStream.write(bArr, 0, i);
            }
            byte[] byteArray = byteArrayOutputStream.toByteArray();
            BitmapFactory.Options options = new BitmapFactory.Options();
            int i2 = 1;
            options.inJustDecodeBounds = true;
            BitmapFactory.decodeByteArray(byteArray, 0, byteArray.length, options);
            if (options.outWidth > 0 && options.outHeight > 0) {
                while (true) {
                    int i3 = i2 * 2;
                    if (Math.max(options.outWidth, options.outHeight) / i3 < 256) {
                        BitmapFactory.Options options2 = new BitmapFactory.Options();
                        options2.inSampleSize = i2;
                        return BitmapFactory.decodeByteArray(byteArray, 0, byteArray.length, options2);
                    }
                    i2 = i3;
                }
            }
            return null;
        } finally {
            inputStream.close();
        }
    }

    public static int c(float f) {
        return Math.round(Math.max(0.0f, Math.min(1.0f, f)) * 255.0f);
    }

    public static float i(float f, float f2, float f3, float f4) {
        float f5 = f - f3;
        float f6 = f2 - f4;
        return (float) Math.sqrt((f6 * f6) + (f5 * f5));
    }

    public static long u() {
        float fA = Native.a();
        if (fA <= 0.0f) {
            fA = 34.0f;
        }
        return (long) Math.max(60.0f, Math.min(180.0f, fA * 2.5f));
    }

    public static int v(a aVar) {
        if (aVar.b != 0) {
            return -1;
        }
        int i = aVar.f;
        if (i == 2) {
            return 0;
        }
        if (i == 1) {
            return 1;
        }
        int i2 = aVar.e;
        if (i2 == 16) {
            return 11;
        }
        if (i2 == 32) {
            return 10;
        }
        if (i2 == 64) {
            return 8;
        }
        if (i2 == 128) {
            return 9;
        }
        if (i2 == 256) {
            return 7;
        }
        if (i2 == 512) {
            return 6;
        }
        if (i2 == 4096) {
            return 2;
        }
        if (i2 == 8192) {
            return 5;
        }
        if (i2 != 16384) {
            return i2 != 32768 ? -1 : 4;
        }
        return 3;
    }

    public final void A() {
        int i = 0;
        if (this.t || this.r) {
            synchronized (Pad.class) {
                Pad.b = 0;
                Pad.c = 0;
                Pad.d = 0;
                Pad.g = 0;
                Pad.h = 0;
                Pad.b();
            }
            return;
        }
        boolean zS = s();
        int i2 = 0;
        int i3 = 0;
        int i4 = 0;
        while (true) {
            n nVar = this.f24a;
            if (i >= nVar.N.size()) {
                break;
            }
            a aVar = (a) nVar.N.get(i);
            if (aVar.b == 0) {
                if ((aVar.o ? aVar.s : aVar.r) && !zS) {
                    i2 |= aVar.e;
                    int i5 = aVar.f;
                    if ((i5 & 1) != 0) {
                        i3 = 255;
                    }
                    if ((i5 & 2) != 0) {
                        i4 = 255;
                    }
                }
            }
            i++;
        }
        if (this.n) {
            i2 |= 256;
        }
        if (this.a0x != 0) {
            long jUptimeMillis = SystemClock.uptimeMillis() - this.a0x;
            if (jUptimeMillis < 950) {
                i2 &= -257;
                if (jUptimeMillis < 700) {
                    i2 &= -32769;
                    if (this.b0) {
                        i2 |= 32768;
                    }
                }
            } else {
                this.a0x = 0L;
            }
        }
        int iRound = Math.round(this.l * 32767.0f);
        int iRound2 = Math.round((-this.m) * 32767.0f);
        synchronized (Pad.class) {
            Pad.b = i2;
            Pad.c = iRound;
            Pad.d = iRound2;
            Pad.g = i3;
            Pad.h = i4;
            Pad.b();
        }
    }

    public final float B(a aVar) {
        return aVar.l * this.d * this.f24a.o * 0.5f;
    }

    /* JADX WARN: Code duplicated, block: B:32:0x004f  */
    public final void C(a aVar) {
        int i = aVar.b;
        if (i != 0) {
            if (i == 2) {
                aVar.t = Math.max(0, aVar.t - 1);
                I();
            } else if (i == 3 && aVar.r) {
                aVar.r = false;
                int i2 = aVar.h;
                p pVar = this.c;
                if (i2 == 1) {
                    pVar.openSettings();
                } else if (i2 == 2) {
                    pVar.toggleKeyboard();
                } else if (i2 == 3) {
                    boolean z = this.p;
                    n nVar = this.f24a;
                    if (!z || !nVar.x || this.q || this.o) {
                        boolean z2 = !this.o;
                        this.o = z2;
                        nVar.K = z2;
                    } else {
                        this.q = true;
                    }
                    if (s()) {
                        e();
                    }
                }
                invalidate();
            }
        } else if (aVar.o) {
            aVar.r = false;
        } else {
            aVar.t = Math.max(0, aVar.t - 1);
            I();
        }
        invalidate();
    }

    public final void D() {
        a aVar;
        for (int i = 0; i < this.e.size(); i++) {
            q qVar = (q) this.e.valueAt(i);
            if (qVar.b == 1 && (aVar = qVar.c) != null && aVar.b == 3) {
                aVar.r = false;
            } else {
                q(qVar, true);
            }
        }
        this.e.clear();
        com.bestrim.skyrim.a aVar2 = this.b;
        synchronized (aVar2.d) {
            aVar2.k = 0;
        }
        this.g = null;
        this.m = 0.0f;
        this.l = 0.0f;
        this.n = false;
        this.z = null;
        p();
        long jUptimeMillis = SystemClock.uptimeMillis();
        for (a aVar3 : this.f24a.N) {
            aVar3.t = 0;
            int i2 = aVar3.b;
            if (i2 == 2 || (i2 == 0 && !aVar3.o)) {
                if (this.t || this.r) {
                    aVar3.u = 0L;
                }
                H(aVar3, jUptimeMillis);
            } else {
                aVar3.r = false;
            }
        }
        if (this.t || this.r) {
            this.a0x = 0L;
            this.b0 = false;
        }
        I();
        invalidate();
    }

    public final void E(boolean z) {
        this.r = z;
        this.z0 = false;
        try {
            this.c.setGamePaused(z);
        } catch (Throwable unused) {
        }
        this.u = null;
        D();
        invalidate();
    }

    public final void F(boolean z) {
        if (z == this.d0) {
            return;
        }
        this.d0 = z;
        Handler handler = this.O;
        b bVar = this.l0;
        handler.removeCallbacks(bVar);
        this.f0 = null;
        m mVar = this.g0;
        mVar.f10a = 0L;
        mVar.d = 0;
        mVar.e = 0;
        mVar.h.clear();
        if (z) {
            handler.post(bVar);
        }
        invalidate();
    }

    public final void G(Canvas canvas, RectF rectF, float f, int i, float f2) {
        float fX = x();
        Paint paint = this.A;
        paint.setColor(M(-16250869, Math.round(f2 * 255.0f)));
        RectF rectF2 = this.I;
        float f3 = 0.088f * fX;
        float f4 = fX * 0.118f;
        rectF2.set(rectF.left + f3, rectF.top + f4, rectF.right + f3, rectF.bottom + f4);
        canvas.drawRoundRect(rectF2, f, f, paint);
        paint.setColor(i);
        canvas.drawRoundRect(rectF, f, f, paint);
    }

    public final void H(a aVar, long j) {
        int i = aVar.b;
        if (i == 2 || (i == 0 && !aVar.o)) {
            boolean z = aVar.t > 0 || j < aVar.u;
            if (z == aVar.r) {
                return;
            }
            aVar.r = z;
            if (i == 2) {
                try {
                    if (z) {
                        SDLActivity.onNativeKeyDown(aVar.g);
                    } else {
                        SDLActivity.onNativeKeyUp(aVar.g);
                    }
                } catch (Throwable unused) {
                }
            }
            invalidate();
        }
    }

    public final void I() {
        long jUptimeMillis = SystemClock.uptimeMillis();
        long jMin = Long.MAX_VALUE;
        int i = 0;
        while (true) {
            n nVar = this.f24a;
            if (i >= nVar.N.size()) {
                break;
            }
            a aVar = (a) nVar.N.get(i);
            H(aVar, jUptimeMillis);
            int i2 = aVar.b;
            if ((i2 == 2 || (i2 == 0 && !aVar.o)) && aVar.t == 0) {
                long j = aVar.u;
                if (j > jUptimeMillis) {
                    jMin = Math.min(jMin, j);
                }
            }
            i++;
        }
        A();
        Handler handler = this.O;
        b bVar = this.W;
        handler.removeCallbacks(bVar);
        if (jMin != Long.MAX_VALUE) {
            handler.postAtTime(bVar, jMin + 1);
        }
    }

    public final int J(a aVar) {
        if (this.f24a.F) {
            return aVar.i;
        }
        return -856348;
    }

    public final void K() {
        float fMin;
        int iRound;
        int iRound2;
        if (this.P == null) {
            return;
        }
        float fY = y();
        float f = this.S - this.Q;
        float f2 = this.T - this.R;
        float fSqrt = (float) Math.sqrt((f2 * f2) + (f * f));
        if (fSqrt > fY) {
            float f3 = this.S;
            float f4 = f3 - ((f / fSqrt) * fY);
            this.Q = f4;
            float f5 = this.T;
            float f6 = f5 - ((f2 / fSqrt) * fY);
            this.R = f6;
            f = f3 - f4;
            f2 = f5 - f6;
            fSqrt = fY;
        }
        float fMin2 = Math.min(fSqrt / Math.max(fY, 1.0f), 1.0f);
        n nVar = this.f24a;
        float f7 = nVar.q;
        if (fMin2 <= f7) {
            fMin = 0.0f;
        } else {
            float f8 = nVar.r;
            fMin = Math.min(1.0f, ((1.0f - f8) * ((fMin2 - f7) / (1.0f - f7))) + f8);
        }
        if (fSqrt <= 0.001f || fMin <= 0.0f) {
            iRound = 0;
            iRound2 = 0;
        } else {
            iRound = Math.round((f / fSqrt) * fMin * 32767.0f);
            iRound2 = Math.round(((-f2) / fSqrt) * fMin * 32767.0f);
        }
        Pad.i(iRound, iRound2);
    }

    public final void L() {
        a aVar = this.f;
        if (aVar == null) {
            return;
        }
        float fB = B(aVar);
        float f = this.j - this.h;
        float f2 = this.k - this.i;
        float fSqrt = (float) Math.sqrt((f2 * f2) + (f * f));
        n nVar = this.f24a;
        if (nVar.p && !nVar.t && fSqrt > fB) {
            float f3 = this.j;
            float f4 = f3 - ((f / fSqrt) * fB);
            this.h = f4;
            float f5 = this.k;
            float f6 = f5 - ((f2 / fSqrt) * fB);
            this.i = f6;
            f = f3 - f4;
            f2 = f5 - f6;
            fSqrt = fB;
        }
        this.n = nVar.t && fSqrt > 1.2f * fB;
        float f7 = 1.0f;
        float fMin = Math.min(fSqrt / Math.max(fB, 1.0f), 1.0f);
        float f8 = nVar.q;
        if (fMin <= f8) {
            f7 = 0.0f;
        } else {
            float f9 = nVar.r;
            float f10 = ((1.0f - f9) * ((fMin - f8) / (1.0f - f8))) + f9;
            if (f10 <= 1.0f) {
                f7 = f10;
            }
        }
        if (fSqrt < 0.001f || f7 == 0.0f) {
            this.m = 0.0f;
            this.l = 0.0f;
        } else {
            this.l = (f / fSqrt) * f7;
            this.m = (f2 / fSqrt) * f7;
        }
    }

    public final void d() {
        boolean z = false;
        try {
            int[] deviceIds = InputDevice.getDeviceIds();
            int length = deviceIds.length;
            int i = 0;
            while (true) {
                if (i >= length) {
                    z = false;
                } else {
                    InputDevice device = InputDevice.getDevice(deviceIds[i]);
                    if (device != null && !device.isVirtual()) {
                        int sources = device.getSources();
                        if ((sources & 1025) == 1025 || (sources & 16777232) == 16777232) {
                            z = true;
                        }
                    }
                    i++;
                }
                if (z != this.p) {
                    if (z) {
                        this.q = false;
                    }
                    this.p = z;
                    if (s()) {
                        D();
                        e();
                    }
                    invalidate();
                    return;
                }
                return;
            }
        } catch (Throwable unused) {
        }
    }

    public final void e() {
        Iterator it = this.f24a.N.iterator();
        while (it.hasNext()) {
            ((a) it.next()).s = false;
        }
        A();
        invalidate();
    }

    public final void f() {
        float width = getWidth();
        float height = getHeight();
        float fX = x();
        float f = 3.0f * fX;
        float f2 = 1.1f * fX;
        float f3 = height * 0.5f;
        float f4 = (fX * 0.3f * 0.5f) + (width * 0.5f);
        float f5 = f2 * 0.5f;
        float f6 = f3 + f5;
        RectF rectF = this.x0;
        rectF.set(f4, f3 - f5, f + f4, f6);
        float width2 = getWidth() * 0.5f;
        this.y0.set(width2 - (rectF.right - width2), rectF.top, width2 - (rectF.left - width2), rectF.bottom);
    }

    public final void g() {
        float width = getWidth();
        float height = getHeight();
        float fX = x();
        Object[][] objArr = a.v;
        float f = 0.55f * fX;
        float f2 = 1.45f * fX;
        float f3 = fX * 0.12f;
        float f4 = this.d;
        float fMin = Math.min(width * 0.94f, 780.0f * f4);
        float f5 = (fMin - (2.0f * f)) / 15.0f;
        float f6 = 6;
        float fMin2 = Math.min(0.92f * f5, ((((0.94f * height) - f2) - f) - f3) / f6);
        float f7 = width * 0.5f;
        float f8 = height * 0.5f;
        float f9 = fMin * 0.5f;
        float f10 = ((0.7f * f) + (f6 * fMin2) + f2 + f3) * 0.5f;
        RectF rectF = this.A0;
        rectF.set(f7 - f9, f8 - f10, f7 + f9, f8 + f10);
        float fMax = Math.max(f4 * 3.0f, Math.min(f5, fMin2) * 0.12f);
        float f11 = rectF.top + f2;
        for (int i = 0; i < a.x.length; i++) {
            float f12 = (a.z[i] * f5) + rectF.left + f;
            int i2 = a.y[i];
            float f13 = (i2 * fMin2) + f11 + (i2 > 0 ? f3 : 0.0f);
            float f14 = fMax * 0.5f;
            this.B0[i].set(f12 + f14, f13 + f14, ((a.A[i] * f5) + f12) - f14, (f13 + fMin2) - f14);
        }
    }

    public final boolean h(a aVar) {
        int i;
        if (!this.f24a.D || this.r) {
            return false;
        }
        long j = this.n0;
        if (j == 0 || aVar.r || (i = (int) ((j >>> 35) & 3)) == 0) {
            return false;
        }
        if (i == 3) {
            int i2 = aVar.b;
            return i2 == 0 || i2 == 1 || i2 == 2;
        }
        int iV = v(aVar);
        if (iV < 0) {
            return false;
        }
        if (iV == 10 && ((this.n0 >>> 37) & 1) != 0) {
            return false;
        }
        int iO = o(iV);
        if (i != 1) {
            return iO == 0;
        }
        if (iO == 0) {
            return iV == 2 || iV == 6;
        }
        return false;
    }

    /* JADX WARN: Code duplicated, block: B:120:0x03e8 A[DONT_INVERT] */
    /* JADX WARN: Code duplicated, block: B:121:0x03ea  */
    /* JADX WARN: Code duplicated, block: B:122:0x03ec  */
    /* JADX WARN: Code duplicated, block: B:129:0x041d  */
    /* JADX WARN: Code duplicated, block: B:131:0x0429  */
    /* JADX WARN: Code duplicated, block: B:134:0x043b  */
    /* JADX WARN: Code duplicated, block: B:135:0x043e  */
    /* JADX WARN: Code duplicated, block: B:138:0x0460  */
    public final void j(Canvas canvas, a aVar, boolean z) {
        int iM;
        int i;
        int iO = 0;
        int i2;
        float fMeasureText;
        String str;
        float fHeight;
        int i3;
        Bitmap bitmap;
        int iV;
        float fMax = this.f24a.n * aVar.m;
        if (z) {
            fMax = Math.min(fMax, 0.35f);
        }
        if (this.r) {
            fMax = Math.max(fMax, 0.45f);
        }
        boolean z2 = aVar.r || (aVar.o && aVar.s);
        float width = aVar.j * getWidth();
        float height = aVar.k * getHeight();
        float fB = B(aVar);
        float f = 0.62f;
        if (this.r) {
            float f2 = aVar.n ? 0.6f : 0.25f;
            this.A.setColor(M(aVar.i, c(f2 * 0.5f)));
            canvas.drawCircle(width, height, fB, this.A);
            this.B.setStrokeWidth(this.d * 1.8f);
            this.B.setColor(M(aVar.i, c(f2)));
            canvas.drawCircle(width, height, fB - (this.B.getStrokeWidth() * 0.5f), this.B);
            int iC = c(Math.min(1.0f, f2 * 1.5f));
            String str2 = aVar.c;
            String str3 = str2 == null ? "" : str2;
            if (str3.startsWith("@")) {
                m(canvas, str3, width, height, fB, M(-856348, iC));
            } else if (str3.length() > 0) {
                float f3 = this.d;
                float fMax2 = Math.max(11.0f * f3, Math.min(f3 * 22.0f, fB * 0.62f));
                this.E.setTextSize(fMax2);
                float fMeasureText2 = this.E.measureText(str3);
                if (fMeasureText2 > fB * 1.5f) {
                    this.E.setTextSize(((fMax2 * fB) * 1.5f) / fMeasureText2);
                }
                this.E.setColor(M(-856348, iC));
                this.E.getTextBounds(str3, 0, str3.length(), this.J);
                canvas.drawText(str3, width, (this.J.height() * 0.5f) + height, this.E);
            }
            float f4 = 0.6f * fB;
            if (!aVar.q) {
                k(canvas, width - f4, height + f4, fB, aVar.n);
                return;
            }
            float f5 = width - f4;
            float f6 = height + f4;
            float f7 = this.d;
            float fMin = Math.min(fB * 0.42f, 13.0f * f7);
            Paint paint = this.A;
            paint.setColor(-421968838);
            canvas.drawCircle(f5, f6, fMin, paint);
            Paint paint2 = this.B;
            paint2.setStrokeWidth(2.0f * f7);
            paint2.setColor(-1186090);
            canvas.drawCircle(f5, f6, fMin, paint2);
            Paint paint3 = this.D;
            paint3.setColor(-1);
            paint3.setStrokeWidth(f7 * 2.4f);
            paint3.setStyle(Paint.Style.STROKE);
            float f8 = fMin * 0.5f;
            float f9 = f5 - f8;
            float f10 = f6 - f8;
            float f11 = f5 + f8;
            float f12 = f6 + f8;
            canvas.drawLine(f9, f10, f11, f12, paint3);
            canvas.drawLine(f9, f12, f11, f10, paint3);
            return;
        }
        int iJ = J(aVar);
        Paint paint4 = this.A;
        if (z2) {
            iM = M(iJ, c(Math.min(1.0f, ((this.f24a.F ? 0.85f : 0.45f) * fMax) + 0.2f)));
        } else {
            iM = M(-16053491, c(0.55f * fMax));
        }
        paint4.setColor(iM);
        canvas.drawCircle(width, height, fB, this.A);
        this.B.setStrokeWidth(((aVar.o && aVar.s) ? 3.2f : 1.8f) * this.d);
        this.B.setColor(M(iJ, c(Math.min(1.0f, fMax * 1.25f))));
        canvas.drawCircle(width, height, fB - (this.B.getStrokeWidth() * 0.5f), this.B);
        float f13 = this.d;
        float fMax3 = Math.max(11.0f * f13, Math.min(f13 * 22.0f, fB * 0.62f));
        this.E.setTextSize(fMax3);
        int iC2 = c(Math.min(1.0f, (fMax * 1.5f) + 0.1f));
        this.E.setColor(M(z2 ? -1 : -856348, iC2));
        String str4 = aVar.c;
        if (str4 == null) {
            str4 = "";
        }
        if (this.n0 != 0 && this.f24a.C && (iV = v(aVar)) >= 0) {
            i = iC2;
            if (iV != 10 || ((this.n0 >>> 37) & 1) == 0) {
                iO = o(iV);
                if (iO == 0) {
                    iO = F0[iV];
                }
            }
            Bitmap[] bitmapArr = this.m0;
            if (iO > 0 || iO >= 42 || bitmapArr == null || (bitmap = bitmapArr[iO]) == null) {
                i2 = i;
                if (str4.startsWith("@")) {
                    if (z2) {
                        i3 = -1;
                    } else {
                        i3 = -856348;
                    }
                    m(canvas, str4, width, height, fB, M(i3, i2));
                    if (aVar.o || !aVar.s) {
                        return;
                    }
                    this.A.setColor(M(-1, i2));
                    canvas.drawCircle(width, height - (fB * 0.72f), this.d * 2.6f, this.A);
                    return;
                }
                fMeasureText = this.E.measureText(str4);
                if (fMeasureText > fB * 1.5f) {
                    this.E.setTextSize(((fMax3 * fB) * 1.5f) / fMeasureText);
                }
                Paint paint5 = this.E;
                if (str4.length() == 0) {
                    str = "A";
                } else {
                    str = str4;
                }
                paint5.getTextBounds(str, 0, Math.max(1, str4.length()), this.J);
                fHeight = ((this.J.height() * 0.5f) + height) - 0.0f;
                if (str4.length() > 0) {
                    canvas.drawText(str4, width, fHeight, this.E);
                }
                if (aVar.o || !aVar.s) {
                }
                this.A.setColor(M(-1, i2));
                canvas.drawCircle(width, height - (fB * 0.72f), this.d * 2.6f, this.A);
                return;
            }
            float fMax4 = (1.25f * fB) / Math.max(bitmap.getWidth(), bitmap.getHeight());
            this.p0.reset();
            this.p0.postTranslate((-bitmap.getWidth()) * 0.5f, (-bitmap.getHeight()) * 0.5f);
            this.p0.postScale((iO == 8 || iO == 25) ? -fMax4 : fMax4, fMax4);
            this.p0.postTranslate(width, height);
            int i4 = i;
            this.o0.setAlpha(i4);
            canvas.drawBitmap(bitmap, this.p0, this.o0);
            if (this.f24a.E && !str4.startsWith("@") && str4.length() > 0) {
                float fMax5 = Math.max(this.d * 9.0f, 0.36f * fB);
                float f14 = (0.98f * fB) + height;
                this.A.setColor(M(-15724526, c(Math.min(1.0f, fMax * 1.6f))));
                canvas.drawCircle(width, f14, fMax5, this.A);
                float strokeWidth = this.B.getStrokeWidth();
                this.B.setStrokeWidth(this.d * 1.4f);
                this.B.setColor(M(J(aVar), c(Math.min(1.0f, fMax * 1.4f))));
                canvas.drawCircle(width, f14, fMax5 - (this.d * 0.7f), this.B);
                this.B.setStrokeWidth(strokeWidth);
                if (str4.length() <= 2) {
                    f = str4.length() > 1 ? 0.85f : 1.05f;
                }
                float f15 = fMax5 * f;
                this.E.setTextSize(f15);
                float fMeasureText3 = this.E.measureText(str4);
                if (fMeasureText3 > fMax5 * 1.6f) {
                    this.E.setTextSize(((f15 * fMax5) * 1.6f) / fMeasureText3);
                }
                this.E.setColor(M(-856348, i4));
                this.E.getTextBounds(str4, 0, str4.length(), this.J);
                canvas.drawText(str4, width, (this.J.height() * 0.5f) + f14, this.E);
            }
            if (aVar.o && aVar.s) {
                this.A.setColor(M(-1, i4));
                canvas.drawCircle(width, height - (fB * 0.72f), this.d * 2.6f, this.A);
                return;
            }
            return;
        }
        i = iC2;
        iO = 0;
        Bitmap[] bitmapArr2 = this.m0;
        if (iO > 0) {
        }
        i2 = i;
        if (str4.startsWith("@")) {
            if (z2) {
                i3 = -1;
            } else {
                i3 = -856348;
            }
            m(canvas, str4, width, height, fB, M(i3, i2));
            if (aVar.o) {
                return;
            } else {
                return;
            }
        }
        fMeasureText = this.E.measureText(str4);
        if (fMeasureText > fB * 1.5f) {
            this.E.setTextSize(((fMax3 * fB) * 1.5f) / fMeasureText);
        }
        Paint paint6 = this.E;
        if (str4.length() == 0) {
            str = "A";
        } else {
            str = str4;
        }
        paint6.getTextBounds(str, 0, Math.max(1, str4.length()), this.J);
        fHeight = ((this.J.height() * 0.5f) + height) - 0.0f;
        if (str4.length() > 0) {
            canvas.drawText(str4, width, fHeight, this.E);
        }
        if (aVar.o) {
        }
    }

    public final void k(Canvas canvas, float f, float f2, float f3, boolean z) {
        float f4 = this.d;
        float fMin = Math.min(f3 * 0.42f, 13.0f * f4);
        RectF rectF = this.D0;
        rectF.set(f - fMin, f2 - fMin, f + fMin, f2 + fMin);
        Paint paint = this.A;
        paint.setColor(z ? -432159638 : 1711276032);
        float f5 = 0.3f * fMin;
        canvas.drawRoundRect(rectF, f5, f5, paint);
        Paint paint2 = this.B;
        paint2.setStrokeWidth(2.0f * f4);
        paint2.setColor(-1186090);
        canvas.drawRoundRect(rectF, f5, f5, paint2);
        if (z) {
            Paint paint3 = this.D;
            paint3.setColor(-1);
            paint3.setStrokeWidth(f4 * 2.6f);
            paint3.setStyle(Paint.Style.STROKE);
            Path path = this.C0;
            path.reset();
            path.moveTo(f - (0.45f * fMin), f2);
            float f6 = 0.4f * fMin;
            path.lineTo(f - (0.1f * fMin), f2 + f6);
            path.lineTo((fMin * 0.5f) + f, f2 - f6);
            canvas.drawPath(path, paint3);
            paint3.setStyle(Paint.Style.STROKE);
        }
    }

    public final void l(Canvas canvas, a aVar) {
        String[] strArr = this.f0;
        if (strArr == null) {
            strArr = new String[]{"-- FPS", "CPU --", "GPU --", "RAM --", "API --"};
        }
        if (!this.e0 && strArr.length > 1) {
            strArr = new String[]{strArr[0]};
        }
        float fB = B(aVar);
        Paint paint = this.G;
        paint.setTextSize(Math.max(this.d * 9.0f, fB * 0.58f));
        float textSize = paint.getTextSize();
        float f = 0.45f * textSize;
        float f2 = textSize * 1.3f;
        float fMax = 0.0f;
        for (String str : strArr) {
            fMax = Math.max(fMax, paint.measureText(str));
        }
        float fMax2 = (f * 2.0f) + Math.max(fMax, paint.measureText(this.e0 ? "CPU 100%" : "000 FPS"));
        float length = (strArr.length * f2) + f;
        float f3 = fMax2 / 2.0f;
        float fMax3 = Math.max(this.h0 + f3, Math.min((getWidth() - this.j0) - f3, aVar.j * getWidth()));
        float f4 = length / 2.0f;
        float fMax4 = Math.max(this.i0 + f4, Math.min((getHeight() - this.k0) - f4, aVar.k * getHeight()));
        boolean z = this.r;
        float fMax5 = aVar.m;
        if (z) {
            fMax5 = Math.max(fMax5, 0.6f);
        }
        RectF rectF = this.D0;
        rectF.set(fMax3 - f3, fMax4 - f4, f3 + fMax3, f4 + fMax4);
        Paint paint2 = this.A;
        paint2.setColor(M(-16053491, c((this.r ? 0.5f : fMax5) * 0.55f)));
        float f5 = 1.3f * f;
        canvas.drawRoundRect(rectF, f5, f5, paint2);
        if (this.r) {
            k(canvas, fMax3, fMax4, Math.min(fMax2, length) * 0.3f, this.d0);
            return;
        }
        paint.setColor(M(-856348, c(fMax5)));
        for (int i = 0; i < strArr.length; i++) {
            canvas.drawText(strArr[i], rectF.left + f, ((i + 0.75f) * f2) + (f / 2.0f) + rectF.top, paint);
        }
    }

    public final void m(Canvas canvas, String str, float f, float f2, float f3, int i) {
        float f4 = 0.0f;
        float f5 = 0.0f;
        float f6 = f3 * 0.42f;
        Paint paint = this.A;
        paint.setColor(i);
        Paint paint2 = this.D;
        paint2.setColor(i);
        paint2.setStyle(Paint.Style.STROKE);
        paint2.setStrokeWidth(Math.max(this.d * 1.6f, 0.08f * f3));
        boolean zEquals = str.equals("@up");
        Path path = this.C0;
        if (zEquals || str.equals("@down") || str.equals("@left") || str.equals("@right")) {
            path.reset();
            if (str.equals("@up")) {
                path.moveTo(f, f2 - f6);
                float f7 = (0.6f * f6) + f2;
                path.lineTo(f + f6, f7);
                path.lineTo(f - f6, f7);
            } else {
                if (str.equals("@down")) {
                    path.moveTo(f, f2 + f6);
                    f5 = f2 - (0.6f * f6);
                    path.lineTo(f + f6, f5);
                    f4 = f - f6;
                } else if (str.equals("@left")) {
                    path.moveTo(f - f6, f2);
                    float f8 = (0.6f * f6) + f;
                    path.lineTo(f8, f2 - f6);
                    path.lineTo(f8, f2 + f6);
                } else {
                    path.moveTo(f + f6, f2);
                    f4 = f - (0.6f * f6);
                    path.lineTo(f4, f2 - f6);
                    f5 = f2 + f6;
                }
                path.lineTo(f4, f5);
            }
            path.close();
            canvas.drawPath(path, paint);
            return;
        }
        int i2 = 0;
        if (str.equals("@gear")) {
            float f9 = 1.18f * f6;
            float f10 = 0.84f * f6;
            float f11 = f6 * 0.42f;
            path.reset();
            path.setFillType(Path.FillType.EVEN_ODD);
            while (i2 < 8) {
                Paint paint3 = paint2;
                double d = (((double) i2) * 6.283185307179586d) / 8.0d;
                double d2 = 0.1649336f;
                double d3 = d - d2;
                double d4 = d + d2;
                double d5 = (d + 0.7853981633974483d) - d2;
                float fCos = (((float) Math.cos(d3)) * f9) + f;
                float fSin = (((float) Math.sin(d3)) * f9) + f2;
                float fCos2 = (((float) Math.cos(d4)) * f9) + f;
                float fSin2 = (((float) Math.sin(d4)) * f9) + f2;
                float fCos3 = (((float) Math.cos(d4)) * f10) + f;
                float fSin3 = (((float) Math.sin(d4)) * f10) + f2;
                float fCos4 = (((float) Math.cos(d5)) * f10) + f;
                float fSin4 = (((float) Math.sin(d5)) * f10) + f2;
                if (i2 == 0) {
                    path.moveTo(fCos, fSin);
                } else {
                    path.lineTo(fCos, fSin);
                }
                path.lineTo(fCos2, fSin2);
                path.lineTo(fCos3, fSin3);
                path.lineTo(fCos4, fSin4);
                i2++;
                paint2 = paint3;
            }
            Paint paint4 = paint2;
            path.close();
            path.addCircle(f, f2, f11, Path.Direction.CCW);
            paint4.setStyle(Paint.Style.FILL);
            canvas.drawPath(path, paint4);
            path.setFillType(Path.FillType.WINDING);
            paint4.setStyle(Paint.Style.STROKE);
            return;
        }
        boolean zEquals2 = str.equals("@kbd");
        RectF rectF = this.D0;
        if (!zEquals2) {
            if (str.equals("@eye")) {
                float f12 = 1.15f * f6;
                float f13 = f - f12;
                float f14 = 0.7f * f6;
                float f15 = f12 + f;
                rectF.set(f13, f2 - f14, f15, f14 + f2);
                path.reset();
                path.moveTo(f13, f2);
                float f16 = 1.3f * f6;
                path.quadTo(f, f2 - f16, f15, f2);
                path.quadTo(f, f2 + f16, f13, f2);
                path.close();
                canvas.drawPath(path, paint2);
                canvas.drawCircle(f, f2, 0.38f * f6, paint);
                if (s()) {
                    float f17 = 0.8f * f6;
                    canvas.drawLine(f - f6, f2 + f17, f + f6, f2 - f17, paint2);
                    return;
                }
                return;
            }
            return;
        }
        float f18 = 1.2f * f6;
        float f19 = 0.75f * f6;
        rectF.set(f - f18, f2 - f19, f18 + f, f19 + f2);
        float f20 = 0.2f * f6;
        canvas.drawRoundRect(rectF, f20, f20, paint2);
        float f21 = f6 * 0.32f;
        for (int i3 = 0; i3 < 2; i3++) {
            for (int i4 = 0; i4 < 4; i4++) {
                float f22 = (i4 * f6 * 0.52f) + (f - (0.78f * f6));
                float f23 = (i3 * f6 * 0.42f) + (f2 - (f6 * 0.35f));
                float f24 = 0.35f * f21;
                float f25 = 0.3f * f21;
                canvas.drawRect(f22 - f24, f23 - f25, f22 + f24, f25 + f23, paint);
            }
        }
        float f26 = 0.55f * f6;
        canvas.drawRect(f - f26, (f6 * 0.42f) + f2, f + f26, f26 + f2, paint);
    }

    public final void n(Canvas canvas, RectF rectF, int i, String str, boolean z, boolean z2) {
        float fX = x();
        float fHeight = rectF.height();
        G(canvas, rectF, x() * 0.176f, M(i, z2 ? 255 : 110), z2 ? 1.0f : 0.4f);
        Paint paint = this.H;
        paint.setTextSize(0.46f * fHeight * 1.08f);
        paint.setTextAlign(Paint.Align.LEFT);
        paint.setColor(M(-1, z2 ? 255 : 140));
        float fMeasureText = paint.measureText(str);
        float f = z ? 0.45f * fHeight : 0.0f;
        float f2 = z ? 0.2f * fX : 0.0f;
        float fCenterX = rectF.centerX() - (((f + f2) + fMeasureText) * 0.5f);
        if (z) {
            float f3 = f * 0.5f;
            float f4 = fCenterX + f3;
            float fCenterY = rectF.centerY();
            Paint paint2 = this.D;
            paint2.setStyle(Paint.Style.STROKE);
            paint2.setStrokeWidth(Math.max(this.d * 2.0f, fHeight * 0.07f));
            paint2.setColor(paint.getColor());
            canvas.drawLine(f4 - f3, fCenterY, f4 + f3, fCenterY, paint2);
            canvas.drawLine(f4, fCenterY - f3, f4, fCenterY + f3, paint2);
        }
        Rect rect = this.J;
        paint.getTextBounds("Dg", 0, 1, rect);
        canvas.drawText(str, fCenterX + f + f2, (rect.height() * 0.5f) + rectF.centerY(), paint);
    }

    public final int o(int i) {
        int i2;
        if (i >= 7) {
            return 0;
        }
        return (i != 2 || (i2 = (int) ((this.n0 >>> 40) & 255)) == 0 || i2 >= 42) ? (int) ((this.n0 >>> (i * 5)) & 31) : i2;
    }

    /* JADX WARN: Code duplicated, block: B:101:0x0206  */
    /* JADX WARN: Code duplicated, block: B:102:0x020a  */
    /* JADX WARN: Code duplicated, block: B:104:0x0210  */
    /* JADX WARN: Code duplicated, block: B:86:0x0164  */
    /* JADX WARN: Code duplicated, block: B:87:0x0169  */
    /* JADX WARN: Code duplicated, block: B:89:0x016d  */
    /* JADX WARN: Code duplicated, block: B:90:0x0172  */
    /* JADX WARN: Code duplicated, block: B:93:0x017b  */
    /* JADX WARN: Code duplicated, block: B:95:0x017f  */
    /* JADX WARN: Code duplicated, block: B:96:0x0182  */
    /* JADX WARN: Code duplicated, block: B:99:0x01c6  */
    @Override // android.view.View
    public final void onDraw(Canvas canvas) {
        Paint paint;
        n nVar;
        boolean z;
        int i;
        q qVar;
        boolean z2 = false;
        int i2 = 0;
        float f = 0.0f;
        float f2 = 0.0f;
        float f3;
        int iJ;
        float f4;
        boolean z3 = this.s;
        n nVar2 = this.f24a;
        if (z3) {
            a aVarA = nVar2.a("fps");
            if (aVarA != null && this.d0) {
                l(canvas, aVarA);
            }
            a aVarA2 = nVar2.a("kbd");
            if (aVarA2 != null) {
                j(canvas, aVarA2, false);
                return;
            }
            return;
        }
        int i3 = 1;
        boolean z4 = s() && !this.r;
        boolean z5 = this.r;
        Paint paint2 = this.A;
        float f5 = this.d;
        if (z5 && nVar2.H > 0) {
            float f6 = nVar2.H * f5;
            float width = getWidth();
            float height = getHeight();
            if (f6 >= 4.0f) {
                paint2.setColor(654311423);
                float f7 = 0.0f;
                while (f7 <= width) {
                    canvas.drawRect(f7 - 0.5f, 0.0f, f7 + 0.5f, height, paint2);
                    f7 += f6;
                    width = width;
                }
                float f8 = width;
                for (float f9 = 0.0f; f9 <= height; f9 += f6) {
                    canvas.drawRect(0.0f, f9 - 0.5f, f8, f9 + 0.5f, paint2);
                }
            }
        }
        int i4 = 0;
        while (true) {
            int size = nVar2.N.size();
            paint = this.B;
            if (i4 >= size) {
                break;
            }
            a aVar = (a) nVar2.N.get(i4);
            if (aVar.b != 4) {
                if ((!z4 || "hide".equals(aVar.f0a)) && ((aVar.n || this.r) && !h(aVar))) {
                    if (aVar.b == i3) {
                        float fMax = nVar2.n * aVar.m;
                        if (this.r) {
                            fMax = Math.max(fMax, 0.45f);
                        }
                        float fB = B(aVar);
                        boolean z6 = (this.g == null || this.r) ? false : true;
                        float width2 = z6 ? this.h : aVar.j * getWidth();
                        float height2 = z6 ? this.i : aVar.k * getHeight();
                        float f10 = z6 ? this.j : width2;
                        float f11 = z6 ? this.k : height2;
                        if (z6) {
                            float f12 = f10 - width2;
                            float f13 = f11 - height2;
                            i2 = i4;
                            float fSqrt = (float) Math.sqrt((f13 * f13) + (f12 * f12));
                            if (fSqrt > fB) {
                                f = ((f13 / fSqrt) * fB) + height2;
                                f2 = ((f12 / fSqrt) * fB) + width2;
                            }
                            if (z6) {
                                f3 = 1.0f;
                            } else if (nVar2.p) {
                                f3 = 0.6f;
                            } else {
                                f3 = 0.85f;
                            }
                            if (this.r) {
                                if (aVar.n) {
                                    f4 = 0.6f;
                                } else {
                                    f4 = 0.25f;
                                }
                                paint2.setColor(M(-16053491, c(f4 * 0.5f)));
                                canvas.drawCircle(width2, height2, fB, paint2);
                                paint.setStrokeWidth(2.0f * f5);
                                paint.setColor(M(aVar.i, c(f4)));
                                canvas.drawCircle(width2, height2, fB - f5, paint);
                                float f14 = 0.6f * fB;
                                k(canvas, width2 - f14, height2 + f14, fB, aVar.n);
                            } else {
                                boolean z7 = z4;
                                paint2.setColor(M(-16053491, c(0.45f * fMax * f3)));
                                canvas.drawCircle(width2, height2, fB, paint2);
                                paint.setStrokeWidth(2.0f * f5);
                                paint.setColor(M(J(aVar), c(fMax * 1.1f * f3)));
                                canvas.drawCircle(width2, height2, fB - f5, paint);
                                float f15 = fB * 0.42f;
                                if (this.n) {
                                    iJ = -1653696;
                                } else {
                                    iJ = J(aVar);
                                }
                                paint2.setColor(M(iJ, c(Math.min(1.0f, fMax * (z6 ? 1.1f : 0.8f) * f3))));
                                canvas.drawCircle(f2, f, f15, paint2);
                                this.M = f2;
                                this.N = f;
                                z2 = z7;
                            }
                        } else {
                            i2 = i4;
                        }
                        f = f11;
                        f2 = f10;
                        if (z6) {
                            f3 = 1.0f;
                        } else if (nVar2.p) {
                            f3 = 0.6f;
                        } else {
                            f3 = 0.85f;
                        }
                        if (this.r) {
                            if (aVar.n) {
                                f4 = 0.6f;
                            } else {
                                f4 = 0.25f;
                            }
                            paint2.setColor(M(-16053491, c(f4 * 0.5f)));
                            canvas.drawCircle(width2, height2, fB, paint2);
                            paint.setStrokeWidth(2.0f * f5);
                            paint.setColor(M(aVar.i, c(f4)));
                            canvas.drawCircle(width2, height2, fB - f5, paint);
                            float f16 = 0.6f * fB;
                            k(canvas, width2 - f16, height2 + f16, fB, aVar.n);
                        } else {
                            boolean z8 = z4;
                            paint2.setColor(M(-16053491, c(0.45f * fMax * f3)));
                            canvas.drawCircle(width2, height2, fB, paint2);
                            paint.setStrokeWidth(2.0f * f5);
                            paint.setColor(M(J(aVar), c(fMax * 1.1f * f3)));
                            canvas.drawCircle(width2, height2, fB - f5, paint);
                            float f17 = fB * 0.42f;
                            if (this.n) {
                                iJ = -1653696;
                            } else {
                                iJ = J(aVar);
                            }
                            paint2.setColor(M(iJ, c(Math.min(1.0f, fMax * (z6 ? 1.1f : 0.8f) * f3))));
                            canvas.drawCircle(f2, f, f17, paint2);
                            this.M = f2;
                            this.N = f;
                            z2 = z8;
                        }
                    } else {
                        z2 = z4;
                        nVar2 = nVar2;
                        i2 = i4;
                        j(canvas, aVar, z2);
                    }
                    i4 = i2 + 1;
                    z4 = z2;
                    nVar2 = nVar2;
                    i3 = 1;
                }
                z2 = z4;
                i4 = i2 + 1;
                z4 = z2;
                nVar2 = nVar2;
                i3 = 1;
            } else if (this.d0 || this.r) {
                l(canvas, aVar);
            }
            nVar2 = nVar2;
            i2 = i4;
            z2 = z4;
            i4 = i2 + 1;
            z4 = z2;
            nVar2 = nVar2;
            i3 = 1;
        }
        boolean z9 = z4;
        n nVar3 = nVar2;
        if (this.P == null || this.r) {
            nVar = nVar3;
        } else {
            float fY = y();
            nVar = nVar3;
            float fMax2 = Math.max(0.35f, nVar.n);
            float f18 = this.S - this.Q;
            float f19 = this.T - this.R;
            float fSqrt2 = (float) Math.sqrt((f19 * f19) + (f18 * f18));
            float f20 = this.S;
            float f21 = this.T;
            if (fSqrt2 > fY) {
                f20 = this.Q + ((f18 / fSqrt2) * fY);
                f21 = ((f19 / fSqrt2) * fY) + this.R;
            }
            paint2.setColor(M(-16053491, c(fMax2 * 0.45f)));
            canvas.drawCircle(this.Q, this.R, fY, paint2);
            paint.setStrokeWidth(f5 * 2.0f);
            float f22 = fMax2 * 1.1f;
            paint.setColor(M(-10508064, c(Math.min(1.0f, f22))));
            canvas.drawCircle(this.Q, this.R, fY - f5, paint);
            paint2.setColor(M(-10508064, c(Math.min(1.0f, f22))));
            canvas.drawCircle(f20, f21, fY * 0.42f, paint2);
            this.U = this.S;
            this.V = this.T;
        }
        if (nVar.g == 1 && this.P == null && !this.r && !z9) {
            int i5 = 0;
            while (true) {
                SparseArray sparseArray = this.e;
                if (i5 >= sparseArray.size()) {
                    qVar = null;
                    break;
                }
                qVar = (q) sparseArray.valueAt(i5);
                if (qVar != null && qVar.b == 3 && qVar.i) {
                    break;
                } else {
                    i5++;
                }
            }
            if (qVar != null) {
                float fY2 = y();
                float fMax3 = Math.max(0.35f, nVar.n);
                float f23 = qVar.f;
                float f24 = qVar.g;
                float f25 = qVar.d - f23;
                float f26 = qVar.e - f24;
                float fSqrt3 = (float) Math.sqrt((f26 * f26) + (f25 * f25));
                float f27 = qVar.d;
                float f28 = qVar.e;
                if (fSqrt3 > fY2) {
                    f27 = ((f25 / fSqrt3) * fY2) + f23;
                    f28 = ((f26 / fSqrt3) * fY2) + f24;
                }
                paint2.setColor(M(-16053491, c(0.45f * fMax3)));
                canvas.drawCircle(f23, f24, fY2, paint2);
                paint.setStrokeWidth(f5 * 2.0f);
                paint.setColor(M(-856348, c(fMax3 * 1.0f)));
                canvas.drawCircle(f23, f24, fY2 - f5, paint);
                paint2.setColor(M(-856348, c(Math.min(1.0f, fMax3 * 1.1f))));
                canvas.drawCircle(f27, f28, fY2 * 0.42f, paint2);
            }
        }
        if (!this.r) {
            return;
        }
        f();
        int i6 = 0;
        while (true) {
            if (i6 >= a.x.length) {
                z = false;
                break;
            } else {
                if (nVar.a(a.e(i6)) == null) {
                    z = true;
                    break;
                }
                i6++;
            }
        }
        n(canvas, this.y0, -13739404, "Add key", true, z);
        RectF rectF = this.x0;
        n(canvas, rectF, -13929660, "Done", false, true);
        float fX = x();
        Paint paint3 = this.H;
        paint3.setTextSize(0.4f * fX * 1.08f);
        paint3.setTextAlign(Paint.Align.CENTER);
        float fMeasureText = (fX * 0.6f) + paint3.measureText("Drag to move · pinch to resize · tap the box to turn a control on or off");
        float f29 = 0.75f * fX;
        float width3 = (getWidth() * 0.5f) - (fMeasureText * 0.5f);
        float f30 = (fX * 0.35f) + rectF.bottom;
        RectF rectF2 = this.D0;
        rectF2.set(width3, f30, fMeasureText + width3, f29 + f30);
        G(canvas, rectF2, x() * 0.176f, -350478038, 0.6f);
        paint3.setColor(-4606548);
        Rect rect = this.J;
        paint3.getTextBounds("Dg", 0, 2, rect);
        canvas.drawText("Drag to move · pinch to resize · tap the box to turn a control on or off", rectF2.centerX(), rectF2.centerY() - rect.exactCenterY(), paint3);
        if (!this.z0) {
            return;
        }
        g();
        float fX2 = x();
        float fX3 = 0.176f * x();
        paint2.setColor(-1728053248);
        canvas.drawRect(0.0f, 0.0f, getWidth(), getHeight(), paint2);
        RectF rectF3 = this.A0;
        G(canvas, rectF3, fX3 * 1.6f, -15461865, 0.85f);
        float f31 = 0.55f * fX2;
        float f32 = (0.95f * fX2) + rectF3.top;
        paint3.setTextAlign(Paint.Align.LEFT);
        paint3.setTextSize(fX2 * 0.8f * 1.08f);
        paint3.setColor(-1);
        canvas.drawText("Add a key", rectF3.left + f31, f32, paint3);
        paint3.setTextAlign(Paint.Align.RIGHT);
        paint3.setTextSize(fX2 * 0.42f * 1.08f);
        paint3.setColor(-7038559);
        canvas.drawText("Tap outside to cancel", rectF3.right - f31, f32, paint3);
        paint3.setTextAlign(Paint.Align.CENTER);
        int i7 = 0;
        while (true) {
            RectF[] rectFArr = this.B0;
            if (i7 >= rectFArr.length) {
                return;
            }
            String str = a.x[i7][0];
            boolean z10 = nVar.a(a.e(i7)) != null;
            RectF rectF4 = rectFArr[i7];
            float f33 = 0.088f * fX2 * 0.6f;
            float f34 = 0.118f * fX2 * 0.6f;
            n nVar4 = nVar;
            Rect rect2 = rect;
            rectF2.set(rectF4.left, rectF4.top, rectF4.right - f33, rectF4.bottom - f34);
            paint2.setColor(M(-16250869, z10 ? 70 : 200));
            RectF rectF5 = this.I;
            rectF5.set(rectF2.left + f33, rectF2.top + f34, rectF2.right + f33, rectF2.bottom + f34);
            canvas.drawRoundRect(rectF5, fX3, fX3, paint2);
            paint2.setColor(M(-14933718, z10 ? 90 : 255));
            canvas.drawRoundRect(rectF2, fX3, fX3, paint2);
            if (a.f(i7)) {
                i = -13929660;
            } else {
                int iD = a.d(i7);
                i = iD == 68 ? -4680145 : ((iD < 7 || iD > 16) && (iD < 29 || iD > 56) && (iD < 69 || iD > 76)) ? -9735040 : -9529656;
            }
            paint2.setColor(M(i, z10 ? 70 : 255));
            float fMax4 = Math.max(2.0f, 0.06f * fX2);
            float f35 = rectF2.left + fX3;
            float f36 = rectF2.bottom - (0.11f * fX2);
            rectF5.set(f35, f36, rectF2.right - fX3, f36 + fMax4);
            float f37 = fMax4 * 0.5f;
            canvas.drawRoundRect(rectF5, f37, f37, paint2);
            float fHeight = rectF2.height() * 0.42f * 1.08f;
            paint3.setTextSize(fHeight);
            float fMeasureText2 = paint3.measureText(str);
            if (fMeasureText2 > rectF2.width() * 0.8f) {
                paint3.setTextSize(((rectF2.width() * fHeight) * 0.8f) / fMeasureText2);
            }
            paint3.setColor(M(-920844, z10 ? 90 : 255));
            paint3.getTextBounds("A", 0, 1, rect2);
            canvas.drawText(str, rectF2.centerX(), (rect2.height() * 0.5f) + (rectF2.height() * 0.46f) + rectF2.top, paint3);
            i7++;
            rect = rect2;
            nVar = nVar4;
        }
    }

    @Override // android.hardware.input.InputManager.InputDeviceListener
    public final void onInputDeviceAdded(int i) {
        d();
    }

    @Override // android.hardware.input.InputManager.InputDeviceListener
    public final void onInputDeviceChanged(int i) {
        d();
    }

    @Override // android.hardware.input.InputManager.InputDeviceListener
    public final void onInputDeviceRemoved(int i) {
        d();
    }

    @Override // android.view.View
    public final void onLayout(boolean z, int i, int i2, int i3, int i4) {
        int safeInsetBottom = 0;
        int safeInsetTop;
        int safeInsetRight;
        super.onLayout(z, i, i2, i3, i4);
        float f = this.d;
        int i5 = (int) (6.0f * f);
        try {
            WindowInsets rootWindowInsets = getRootWindowInsets();
            if (rootWindowInsets == null || rootWindowInsets.getDisplayCutout() == null) {
                safeInsetBottom = i5;
                safeInsetTop = safeInsetBottom;
                safeInsetRight = safeInsetTop;
            } else {
                DisplayCutout displayCutout = rootWindowInsets.getDisplayCutout();
                int safeInsetLeft = displayCutout.getSafeInsetLeft() + i5;
                try {
                    safeInsetTop = displayCutout.getSafeInsetTop() + i5;
                    try {
                        safeInsetRight = displayCutout.getSafeInsetRight() + i5;
                        try {
                            safeInsetBottom = i5 + displayCutout.getSafeInsetBottom();
                            i5 = safeInsetLeft;
                        } catch (Throwable unused) {
                            safeInsetBottom = i5;
                            i5 = safeInsetLeft;
                        }
                    } catch (Throwable unused2) {
                        safeInsetRight = i5;
                    }
                } catch (Throwable unused3) {
                    safeInsetTop = i5;
                    safeInsetRight = safeInsetTop;
                }
            }
            if (rootWindowInsets != null) {
                try {
                    if (Build.VERSION.SDK_INT >= 31) {
                        int[] iArr = {0, 1, 3, 2};
                        int iMax = 0;
                        for (int i6 = 0; i6 < 4; i6++) {
                            RoundedCorner roundedCorner = rootWindowInsets.getRoundedCorner(iArr[i6]);
                            if (roundedCorner != null) {
                                iMax = Math.max(iMax, roundedCorner.getRadius());
                            }
                        }
                        int i7 = (int) (iMax * 0.3f);
                        i5 += i7;
                        try {
                            safeInsetTop += i7 / 2;
                            safeInsetBottom += i7 / 2;
                        } catch (Throwable unused4) {
                        }
                        safeInsetRight += i7;
                    }
                } catch (Throwable unused5) {
                }
            }
        } catch (Throwable unused6) {
            safeInsetBottom = i5;
            safeInsetTop = safeInsetBottom;
            safeInsetRight = safeInsetTop;
        }
        this.h0 = i5;
        this.i0 = safeInsetTop;
        this.j0 = safeInsetRight;
        this.k0 = safeInsetBottom;
        int i8 = i3 - i;
        int i9 = i4 - i2;
        ArrayList arrayList = new ArrayList();
        if (this.f24a.y) {
            int i10 = (int) (40.0f * f);
            int iMin = i9 - ((int) Math.min(i9, f * 200.0f));
            arrayList.add(new Rect(0, iMin, i10, i9));
            arrayList.add(new Rect(i8 - i10, iMin, i8, i9));
        }
        try {
            setSystemGestureExclusionRects(arrayList);
        } catch (Throwable unused7) {
        }
    }

    /* JADX WARN: Code duplicated, block: B:109:0x020c  */
    /* JADX WARN: Code duplicated, block: B:206:0x03e5  */
    /* JADX WARN: Code duplicated, block: B:209:0x03f2 A[LOOP:4: B:208:0x03f0->B:209:0x03f2, LOOP_END] */
    /* JADX WARN: Code duplicated, block: B:212:0x0441  */
    /* JADX WARN: Code duplicated, block: B:214:0x044d  */
    /* JADX WARN: Code duplicated, block: B:215:0x044f  */
    /* JADX WARN: Code duplicated, block: B:219:0x0460  */
    /* JADX WARN: Code duplicated, block: B:220:0x0468  */
    /* JADX WARN: Code duplicated, block: B:222:0x0472  */
    /* JADX WARN: Code duplicated, block: B:224:0x0498  */
    /* JADX WARN: Code duplicated, block: B:227:0x04a8  */
    /* JADX WARN: Code duplicated, block: B:233:0x04c8  */
    /* JADX WARN: Code duplicated, block: B:235:0x04d7  */
    /* JADX WARN: Code duplicated, block: B:236:0x04da  */
    /* JADX WARN: Code duplicated, block: B:238:0x04e6  */
    /* JADX WARN: Code duplicated, block: B:240:0x04ec  */
    /* JADX WARN: Code duplicated, block: B:245:0x0514  */
    /* JADX WARN: Code duplicated, block: B:247:0x051e  */
    /* JADX WARN: Code duplicated, block: B:248:0x0541  */
    /* JADX WARN: Code duplicated, block: B:250:0x0549  */
    /* JADX WARN: Code duplicated, block: B:252:0x0551  */
    /* JADX WARN: Code duplicated, block: B:254:0x057f  */
    /* JADX WARN: Code duplicated, block: B:255:0x0588  */
    /* JADX WARN: Code duplicated, block: B:257:0x0593  */
    /* JADX WARN: Code duplicated, block: B:258:0x059c  */
    /* JADX WARN: Code duplicated, block: B:276:0x0600  */
    /* JADX WARN: Code duplicated, block: B:277:0x0602  */
    /* JADX WARN: Code duplicated, block: B:279:0x0605  */
    /* JADX WARN: Code duplicated, block: B:281:0x0610  */
    /* JADX WARN: Code duplicated, block: B:282:0x0633  */
    /* JADX WARN: Code duplicated, block: B:284:0x0657  */
    /* JADX WARN: Code duplicated, block: B:293:0x0671  */
    /* JADX WARN: Code duplicated, block: B:296:0x0675  */
    /* JADX WARN: Code duplicated, block: B:301:0x0686  */
    /* JADX WARN: Code duplicated, block: B:304:0x068b  */
    /* JADX WARN: Code duplicated, block: B:309:0x06b8  */
    /* JADX WARN: Code duplicated, block: B:312:0x06c3  */
    /* JADX WARN: Code duplicated, block: B:323:0x0708  */
    /* JADX WARN: Code duplicated, block: B:325:0x070d A[EDGE_INSN: B:325:0x070d->B:326:0x070e BREAK  A[LOOP:6: B:310:0x06b9->B:324:0x070a]] */
    /* JADX WARN: Code duplicated, block: B:327:0x0710  */
    /* JADX WARN: Code duplicated, block: B:330:0x072d  */
    /* JADX WARN: Code duplicated, block: B:359:0x0731 A[EDGE_INSN: B:359:0x0731->B:331:0x0731 BREAK  A[LOOP:5: B:225:0x04a3->B:232:0x04c5], SYNTHETIC] */
    /* JADX WARN: Code duplicated, block: B:364:0x070d A[SYNTHETIC] */
    @Override // android.view.View
    public final boolean onTouchEvent(MotionEvent motionEvent) {
        int actionIndex;
        q qVar;
        a aVarT;
        a aVar;
        boolean z;
        boolean z2;
        com.bestrim.skyrim.a aVar2;
        long j;
        int i;
        n nVar;
        a aVar3;
        int i2;
        boolean z3;
        boolean z4;
        long jE;
        float height;
        q qVar2;
        SparseArray sparseArray;
        q qVar3;
        a aVarT2;
        int i3 = 0;
        int i4;
        RectF[] rectFArr;
        boolean z5;
        int pointerId;
        SparseArray sparseArray2;
        q qVar4;
        char c;
        int i5;
        a aVarT3;
        int historySize;
        int i6;
        long j2;
        float f;
        float f2;
        int iRound;
        int iRound2;
        boolean z6;
        SparseArray sparseArray3;
        a aVarA;
        Vibrator vibrator;
        int source = motionEvent.getSource();
        if ((source & 8194) == 8194 || (source & 1048584) == 1048584) {
            return false;
        }
        int i7 = 2;
        if (this.s) {
            if (motionEvent.getActionMasked() == 0 && (aVarA = this.f24a.a("kbd")) != null) {
                float x = motionEvent.getX() - (aVarA.j * getWidth());
                float y = motionEvent.getY() - (aVarA.k * getHeight());
                if (Math.sqrt((y * y) + (x * x)) <= (this.d * 10.0f) + (B(aVarA) * 1.2f)) {
                    this.c.toggleKeyboard();
                    if (this.f24a.v && (vibrator = this.K) != null) {
                        try {
                            vibrator.vibrate(VibrationEffect.createPredefined(2));
                        } catch (Throwable unused) {
                        }
                    }
                    return true;
                }
            }
            return false;
        }
        int actionMasked = motionEvent.getActionMasked();
        if (actionMasked == 0) {
            D();
            if (Build.VERSION.SDK_INT >= 30) {
                try {
                    requestUnbufferedDispatch(motionEvent);
                } catch (Throwable unused2) {
                }
            }
        }
        if (this.t) {
            return true;
        }
        long j3 = 0;
        int i8 = 7;
        int i9 = 3;
        if (actionMasked == 0) {
            actionIndex = motionEvent.getActionIndex();
            if (this.r) {
                qVar2 = new q();
                qVar2.f13a = motionEvent.getPointerId(actionIndex);
                float x2 = motionEvent.getX(actionIndex);
                qVar2.d = x2;
                qVar2.f = x2;
                float y2 = motionEvent.getY(actionIndex);
                qVar2.e = y2;
                qVar2.g = y2;
                int i10 = qVar2.f13a;
                sparseArray = this.e;
                sparseArray.put(i10, qVar2);
                if (this.z0) {
                    g();
                    qVar2.b = 10;
                    qVar2.j = 0;
                    i4 = 0;
                    while (true) {
                        rectFArr = this.B0;
                        if (i4 >= rectFArr.length) {
                            break;
                        }
                        if (!rectFArr[i4].contains(qVar2.f, qVar2.g) && this.f24a.a(a.e(i4)) == null) {
                            qVar2.j = i4 + 1;
                            break;
                        }
                        i4++;
                    }
                } else {
                    f();
                    if (this.y0.contains(qVar2.f, qVar2.g)) {
                        i3 = 9;
                    } else if (this.x0.contains(qVar2.f, qVar2.g)) {
                        i3 = 8;
                    } else {
                        qVar3 = this.z;
                        if (qVar3 != null || this.u == null) {
                            aVarT2 = t(qVar2.f, qVar2.g, true);
                            if (aVarT2 != null) {
                                this.u = aVarT2;
                                qVar2.b = 5;
                                qVar2.c = aVarT2;
                                this.v = qVar2.f - (aVarT2.j * getWidth());
                                this.w = qVar2.g - (aVarT2.k * getHeight());
                                this.z = qVar2;
                            } else {
                                qVar2.b = 4;
                                if (sparseArray.size() == 1) {
                                    this.u = null;
                                }
                            }
                            invalidate();
                        } else {
                            qVar2.b = 6;
                            this.x = Math.max(i(qVar3.d, qVar3.e, qVar2.d, qVar2.e), 1.0f);
                            this.y = this.u.l;
                            this.z.b = 6;
                        }
                    }
                    qVar2.b = i3;
                }
            } else {
                qVar = new q();
                qVar.f13a = motionEvent.getPointerId(actionIndex);
                float x3 = motionEvent.getX(actionIndex);
                qVar.d = x3;
                qVar.f = x3;
                float y3 = motionEvent.getY(actionIndex);
                qVar.e = y3;
                qVar.g = y3;
                qVar.h = motionEvent.getEventTime();
                this.e.put(qVar.f13a, qVar);
                if (w(motionEvent, actionIndex)) {
                    qVar.b = 4;
                    this.t0++;
                } else {
                    aVarT = t(qVar.f, qVar.g, false);
                    if (aVarT != null) {
                        qVar.b = 1;
                        qVar.c = aVarT;
                        z(aVarT);
                    } else {
                        float f3 = qVar.f;
                        float f4 = qVar.g;
                        aVar = this.f;
                        if (aVar == null && aVar.n && this.g == null && !s()) {
                            n nVar2 = this.f24a;
                            if (!nVar2.p) {
                                float width = f3 - (this.f.j * getWidth());
                                float height2 = f4 - (this.f.k * getHeight());
                                if (Math.sqrt((height2 * height2) + (width * width)) <= B(this.f) * 1.3f) {
                                    z = true;
                                } else {
                                    z = false;
                                }
                            } else if (f3 >= nVar2.s * getWidth() || f4 <= getHeight() * 0.22f) {
                                z = false;
                            } else {
                                z = true;
                            }
                        } else {
                            z = false;
                        }
                        if (z) {
                            qVar.b = 2;
                            this.g = qVar;
                            if (this.f24a.p) {
                                float fB = B(this.f) * 0.6f;
                                this.h = Math.max(fB, qVar.f);
                                height = Math.min(getHeight() - fB, Math.max(fB, qVar.g));
                            } else {
                                this.h = this.f.j * getWidth();
                                height = this.f.k * getHeight();
                            }
                            this.i = height;
                            this.j = qVar.f;
                            this.k = qVar.g;
                            L();
                        } else {
                            if (this.f24a.z && this.P == null) {
                                this.b.getClass();
                                if (Native.f20a || (Native.b & 1) == 0) {
                                    z3 = false;
                                } else {
                                    z3 = true;
                                }
                                if (z3) {
                                    jE = Native.e();
                                    if (jE >= 0 || jE >= 300) {
                                        z4 = true;
                                    } else {
                                        z4 = false;
                                    }
                                } else {
                                    z4 = false;
                                }
                                if (z4) {
                                    qVar.b = 7;
                                    this.P = qVar;
                                    float f5 = qVar.f;
                                    this.S = f5;
                                    this.Q = f5;
                                    float f6 = qVar.g;
                                    this.T = f6;
                                    this.R = f6;
                                    this.b.p = true;
                                    K();
                                    this.v0++;
                                }
                            }
                            float f7 = qVar.f;
                            float f8 = qVar.g;
                            // Faithful to bytecode (smali 2012-2126 of reference
                            // classes.dex): loop runs while i < N.size(); enter the
                            // distance check when aVar3.n is TRUE; z2 = false on
                            // normal exit, z2 = true on hit. jadx rendered the loop
                            // condition and the n-check inverted and emitted an
                            // invalid `break` for the forward goto to the loop
                            // continuation — corrected here against the bytecode.
                            if (s()) {
                                z2 = false;
                            } else {
                                i = 0;
                                while (true) {
                                    nVar = this.f24a;
                                    if (i >= nVar.N.size()) {
                                        z2 = false;
                                        break;
                                    }
                                    aVar3 = (a) nVar.N.get(i);
                                    if (aVar3.n && (i2 = aVar3.b) != 1 && i2 != 4 && !h(aVar3)) {
                                        float fB2 = B(aVar3);
                                        float width2 = f7 - (aVar3.j * getWidth());
                                        float height3 = f8 - (aVar3.k * getHeight());
                                        float f9 = (height3 * height3) + (width2 * width2);
                                        float f10 = (this.d * 10.0f) + (fB2 * 1.6f);
                                        if (f9 <= f10 * f10) {
                                            z2 = true;
                                            break;
                                        }
                                    }
                                    i++;
                                }
                            }
                            if (z2) {
                                this.s0++;
                            }
                            qVar.b = 3;
                            qVar.i = true;
                            this.b.d(true);
                            aVar2 = this.b;
                            j = qVar.h * 1000000;
                            if (aVar2.f22a.g == 0) {
                                Native.f(j, 0.0f, 0.0f);
                            }
                        }
                        invalidate();
                    }
                }
            }
        } else if (actionMasked == 1) {
            int actionIndex2 = motionEvent.getActionIndex();
            if ((motionEvent.getFlags() & 32) != 0) {
                z5 = true;
            } else {
                z5 = false;
            }
            pointerId = motionEvent.getPointerId(actionIndex2);
            sparseArray2 = this.e;
            qVar4 = (q) sparseArray2.get(pointerId);
            if (qVar4 != null) {
                sparseArray2.remove(pointerId);
                q(qVar4, z5);
            }
        } else if (actionMasked != 2) {
            if (actionMasked == 3) {
                this.u0++;
                D();
            } else if (actionMasked == 5) {
                actionIndex = motionEvent.getActionIndex();
                if (this.r) {
                    qVar2 = new q();
                    qVar2.f13a = motionEvent.getPointerId(actionIndex);
                    float x4 = motionEvent.getX(actionIndex);
                    qVar2.d = x4;
                    qVar2.f = x4;
                    float y4 = motionEvent.getY(actionIndex);
                    qVar2.e = y4;
                    qVar2.g = y4;
                    int i11 = qVar2.f13a;
                    sparseArray = this.e;
                    sparseArray.put(i11, qVar2);
                    if (this.z0) {
                        g();
                        qVar2.b = 10;
                        qVar2.j = 0;
                        i4 = 0;
                        while (true) {
                            rectFArr = this.B0;
                            if (i4 >= rectFArr.length) {
                                break;
                            }
                            if (!rectFArr[i4].contains(qVar2.f, qVar2.g)) {
                            }
                            i4++;
                        }
                    } else {
                        f();
                        if (this.y0.contains(qVar2.f, qVar2.g)) {
                            i3 = 9;
                        } else if (this.x0.contains(qVar2.f, qVar2.g)) {
                            i3 = 8;
                        } else {
                            qVar3 = this.z;
                            if (qVar3 != null) {
                                aVarT2 = t(qVar2.f, qVar2.g, true);
                                if (aVarT2 != null) {
                                    this.u = aVarT2;
                                    qVar2.b = 5;
                                    qVar2.c = aVarT2;
                                    this.v = qVar2.f - (aVarT2.j * getWidth());
                                    this.w = qVar2.g - (aVarT2.k * getHeight());
                                    this.z = qVar2;
                                } else {
                                    qVar2.b = 4;
                                    if (sparseArray.size() == 1) {
                                        this.u = null;
                                    }
                                }
                                invalidate();
                            } else {
                                aVarT2 = t(qVar2.f, qVar2.g, true);
                                if (aVarT2 != null) {
                                    this.u = aVarT2;
                                    qVar2.b = 5;
                                    qVar2.c = aVarT2;
                                    this.v = qVar2.f - (aVarT2.j * getWidth());
                                    this.w = qVar2.g - (aVarT2.k * getHeight());
                                    this.z = qVar2;
                                } else {
                                    qVar2.b = 4;
                                    if (sparseArray.size() == 1) {
                                        this.u = null;
                                    }
                                }
                                invalidate();
                            }
                        }
                        qVar2.b = i3;
                    }
                } else {
                    qVar = new q();
                    qVar.f13a = motionEvent.getPointerId(actionIndex);
                    float x5 = motionEvent.getX(actionIndex);
                    qVar.d = x5;
                    qVar.f = x5;
                    float y5 = motionEvent.getY(actionIndex);
                    qVar.e = y5;
                    qVar.g = y5;
                    qVar.h = motionEvent.getEventTime();
                    this.e.put(qVar.f13a, qVar);
                    if (w(motionEvent, actionIndex)) {
                        qVar.b = 4;
                        this.t0++;
                    } else {
                        aVarT = t(qVar.f, qVar.g, false);
                        if (aVarT != null) {
                            qVar.b = 1;
                            qVar.c = aVarT;
                            z(aVarT);
                        } else {
                            float f11 = qVar.f;
                            float f12 = qVar.g;
                            aVar = this.f;
                            if (aVar == null) {
                                z = false;
                            } else {
                                z = false;
                            }
                            if (z) {
                                qVar.b = 2;
                                this.g = qVar;
                                if (this.f24a.p) {
                                    float fB3 = B(this.f) * 0.6f;
                                    this.h = Math.max(fB3, qVar.f);
                                    height = Math.min(getHeight() - fB3, Math.max(fB3, qVar.g));
                                } else {
                                    this.h = this.f.j * getWidth();
                                    height = this.f.k * getHeight();
                                }
                                this.i = height;
                                this.j = qVar.f;
                                this.k = qVar.g;
                                L();
                            } else {
                                if (this.f24a.z) {
                                    this.b.getClass();
                                    if (Native.f20a) {
                                        z3 = false;
                                    } else {
                                        z3 = false;
                                    }
                                    if (z3) {
                                        z4 = false;
                                    } else {
                                        jE = Native.e();
                                        if (jE >= 0) {
                                        }
                                        z4 = true;
                                    }
                                    if (z4) {
                                        qVar.b = 7;
                                        this.P = qVar;
                                        float f13 = qVar.f;
                                        this.S = f13;
                                        this.Q = f13;
                                        float f14 = qVar.g;
                                        this.T = f14;
                                        this.R = f14;
                                        this.b.p = true;
                                        K();
                                        this.v0++;
                                    }
                                }
                                float f15 = qVar.f;
                                float f16 = qVar.g;
                                // UNRESOLVED jadx garble — see analysis notes. This
                                // site's `if (s())` maps (by elimination: onTouchEvent
                                // has exactly 2 s() calls; the other maps to the loop
                                // above) to reference smali 1697, which is a
                                // single-element check (corner-region test on
                                // this.f24a.p/.s, else sqrt-distance to the `f`
                                // element <= B(f)*1.3) — NOT a loop. jadx rendered it
                                // as an empty N-loop and emitted an invalid `break`.
                                // Kept crash-safe here (loop condition fixed to
                                // i >= size; the jadx rendering would call N.get(i)
                                // on an empty list) and behaviorally inert (z2 =
                                // false), matching the rendered net effect. Faithful
                                // reconstruction needs the smali-field → renamed-Java-
                                // field mapping first (roadmap follow-up).
                                if (s()) {
                                    z2 = false;
                                } else {
                                    i = 0;
                                    while (true) {
                                        nVar = this.f24a;
                                        if (i >= nVar.N.size()) {
                                            z2 = false;
                                            break;
                                        }
                                        aVar3 = (a) nVar.N.get(i);
                                        if (!aVar3.n) {
                                        }
                                        i++;
                                    }
                                }
                                if (z2) {
                                    this.s0++;
                                }
                                qVar.b = 3;
                                qVar.i = true;
                                this.b.d(true);
                                aVar2 = this.b;
                                j = qVar.h * 1000000;
                                if (aVar2.f22a.g == 0) {
                                    Native.f(j, 0.0f, 0.0f);
                                }
                            }
                            invalidate();
                        }
                    }
                }
            } else if (actionMasked == 6) {
                int actionIndex3 = motionEvent.getActionIndex();
                if ((motionEvent.getFlags() & 32) != 0) {
                    z5 = true;
                } else {
                    z5 = false;
                }
                pointerId = motionEvent.getPointerId(actionIndex3);
                sparseArray2 = this.e;
                qVar4 = (q) sparseArray2.get(pointerId);
                if (qVar4 != null) {
                    sparseArray2.remove(pointerId);
                    q(qVar4, z5);
                }
            }
        } else if (this.r) {
            int pointerCount = motionEvent.getPointerCount();
            int i12 = 0;
            while (true) {
                sparseArray3 = this.e;
                if (i12 >= pointerCount) {
                    break;
                }
                q qVar5 = (q) sparseArray3.get(motionEvent.getPointerId(i12));
                if (qVar5 != null) {
                    qVar5.d = motionEvent.getX(i12);
                    qVar5.e = motionEvent.getY(i12);
                }
                i12++;
            }
            q qVar6 = null;
            q qVar7 = null;
            for (int i13 = 0; i13 < sparseArray3.size(); i13++) {
                q qVar8 = (q) sparseArray3.valueAt(i13);
                if (qVar8.b == 6) {
                    if (qVar6 == null) {
                        qVar6 = qVar8;
                    } else if (qVar7 == null) {
                        qVar7 = qVar8;
                    }
                }
            }
            if (qVar6 == null || qVar7 == null || this.u == null) {
                for (int i14 = 0; i14 < sparseArray3.size(); i14++) {
                    q qVar9 = (q) sparseArray3.valueAt(i14);
                    if (qVar9.b == 5 && qVar9.c != null) {
                        float fMax = Math.max(getWidth(), 1);
                        float fMax2 = Math.max(getHeight(), 1);
                        a aVar4 = qVar9.c;
                        float fRound = qVar9.d - this.v;
                        float f17 = this.f24a.H * this.d;
                        if (f17 > 0.0f) {
                            fRound = Math.round(fRound / f17) * f17;
                        }
                        aVar4.j = a.a(fRound / fMax, 0.0f, 1.0f);
                        a aVar5 = qVar9.c;
                        float fRound2 = qVar9.e - this.w;
                        float f18 = this.f24a.H * this.d;
                        if (f18 > 0.0f) {
                            fRound2 = Math.round(fRound2 / f18) * f18;
                        }
                        aVar5.k = a.a(fRound2 / fMax2, 0.0f, 1.0f);
                        invalidate();
                    }
                }
            } else {
                float fI = i(qVar6.d, qVar6.e, qVar7.d, qVar7.e);
                a aVar6 = this.u;
                float fMax3 = (this.y * fI) / this.x;
                n nVar3 = this.f24a;
                int i15 = nVar3.H;
                if (i15 > 0) {
                    float f19 = i15;
                    fMax3 = Math.max(f19, Math.round((fMax3 * nVar3.o) / f19) * f19) / Math.max(nVar3.o, 0.01f);
                }
                aVar6.l = a.a(fMax3, 24.0f, 260.0f);
                invalidate();
            }
        } else {
            int pointerCount2 = motionEvent.getPointerCount();
            long eventTime = motionEvent.getEventTime();
            int i16 = 0;
            while (i16 < pointerCount2) {
                q qVar10 = (q) this.e.get(motionEvent.getPointerId(i16));
                if (qVar10 != null) {
                    float x6 = motionEvent.getX(i16);
                    float y6 = motionEvent.getY(i16);
                    int i17 = qVar10.b;
                    if (i17 != 1) {
                        if (i17 == i7) {
                            c = 0;
                            this.j = x6;
                            this.k = y6;
                            L();
                            if (Math.abs(this.j - this.M) > this.d * 1.5f || Math.abs(this.k - this.N) > this.d * 1.5f) {
                            }
                            eventTime = eventTime;
                            i16 = i16;
                        } else if (i17 != i9) {
                            if (i17 == i8) {
                                this.b.getClass();
                                if (Native.f20a && (Native.b & 1) != 0) {
                                    long jE2 = Native.e();
                                    if (jE2 < j3 || jE2 >= 300) {
                                        z6 = true;
                                    } else {
                                        z6 = false;
                                    }
                                } else {
                                    z6 = false;
                                }
                                if (z6) {
                                    this.S = x6;
                                    this.T = y6;
                                    K();
                                    if (Math.abs(this.S - this.U) > this.d * 1.5f || Math.abs(this.T - this.V) > this.d * 1.5f) {
                                        c = 0;
                                    }
                                } else {
                                    p();
                                    qVar10.b = i9;
                                    c = 0;
                                    qVar10.i = true;
                                    qVar10.d = x6;
                                    qVar10.e = y6;
                                    qVar10.h = eventTime;
                                    this.b.d(true);
                                    j2 = eventTime * 1000000;
                                    if (this.b.f22a.g == 0) {
                                        Native.f(j2, 0.0f, 0.0f);
                                    }
                                    eventTime = eventTime;
                                    i16 = i16;
                                }
                            }
                        } else if (w(motionEvent, i16)) {
                            qVar10.b = 4;
                            this.b.d(false);
                            if (this.f24a.g == 1) {
                                com.bestrim.skyrim.a aVar7 = this.b;
                                aVar7.q = false;
                                if (!aVar7.p) {
                                    Pad.i(0, 0);
                                }
                            }
                        } else if (this.f24a.g == 1) {
                            qVar10.d = x6;
                            qVar10.e = y6;
                            qVar10.h = eventTime;
                            float fY = y();
                            float f20 = qVar10.d - qVar10.f;
                            float f21 = qVar10.e - qVar10.g;
                            float fSqrt = (float) Math.sqrt((f21 * f21) + (f20 * f20));
                            if (fSqrt > fY) {
                                f2 = 1.0f;
                                f = 0.0f;
                            } else {
                                f = 0.0f;
                                f2 = fY > 0.0f ? fSqrt / fY : 0.0f;
                            }
                            float f22 = fSqrt > f ? (f20 / fSqrt) * f2 : 0.0f;
                            float f23 = fSqrt > f ? f2 * (f21 / fSqrt) : 0.0f;
                            com.bestrim.skyrim.a aVar8 = this.b;
                            aVar8.getClass();
                            float fSqrt2 = (float) Math.sqrt((f23 * f23) + (f22 * f22));
                            float f24 = aVar8.f22a.q;
                            if (fSqrt2 > f24) {
                                c = 0;
                                float fMax4 = (fSqrt2 - f24) / Math.max(1.0f - f24, 0.001f);
                                if (fMax4 > 1.0f) {
                                    fMax4 = 1.0f;
                                }
                                n nVar4 = aVar8.f22a;
                                float f25 = fMax4 * nVar4.f11a;
                                if (f25 > 1.0f) {
                                    f25 = 1.0f;
                                }
                                float f26 = nVar4.r;
                                float f27 = ((1.0f - f26) * f25) + f26;
                                float f28 = nVar4.f ? -1.0f : 1.0f;
                                iRound2 = Math.round((f22 / fSqrt2) * f27 * 32767.0f);
                                iRound = Math.round(((-f23) / fSqrt2) * f27 * f28 * 32767.0f);
                            } else {
                                c = 0;
                                iRound = 0;
                                iRound2 = 0;
                            }
                            aVar8.q = (iRound2 == 0 && iRound == 0) ? false : true;
                            if (!aVar8.p) {
                                Pad.i(iRound2, iRound);
                            }
                        } else {
                            c = 0;
                            historySize = motionEvent.getHistorySize();
                            i6 = 0;
                            while (i6 < historySize) {
                                r(qVar10, motionEvent.getHistoricalX(i16, i6), motionEvent.getHistoricalY(i16, i6), motionEvent.getHistoricalEventTime(i6));
                                i6++;
                                y6 = y6;
                                i16 = i16;
                                eventTime = eventTime;
                                c = c;
                            }
                            eventTime = eventTime;
                            i16 = i16;
                            r(qVar10, x6, y6, eventTime);
                        }
                        invalidate();
                        eventTime = eventTime;
                        i16 = i16;
                    } else {
                        c = 0;
                        a aVar9 = qVar10.c;
                        if (aVar9 != null) {
                            if (qVar10.i || !this.f24a.u || aVar9.b != 0 || aVar9.o || (aVarT3 = t(x6, y6, false)) == null || aVarT3 == aVar9 || aVarT3.b != 0 || aVarT3.o) {
                                if (aVar9.q ? aVar9.p : this.f24a.G && ((i5 = aVar9.b) == 0 || i5 == i7)) {
                                    if (qVar10.i) {
                                        historySize = motionEvent.getHistorySize();
                                        i6 = 0;
                                        while (i6 < historySize) {
                                            r(qVar10, motionEvent.getHistoricalX(i16, i6), motionEvent.getHistoricalY(i16, i6), motionEvent.getHistoricalEventTime(i6));
                                            i6++;
                                            y6 = y6;
                                            i16 = i16;
                                            eventTime = eventTime;
                                            c = c;
                                        }
                                        eventTime = eventTime;
                                        i16 = i16;
                                        r(qVar10, x6, y6, eventTime);
                                    } else {
                                        float f29 = x6 - qVar10.f;
                                        float f30 = y6 - qVar10.g;
                                        float f31 = (f30 * f30) + (f29 * f29);
                                        float f32 = this.d;
                                        if (f31 > 9.0f * f32 * f32) {
                                            qVar10.i = true;
                                            qVar10.d = x6;
                                            qVar10.e = y6;
                                            qVar10.h = eventTime;
                                            this.b.d(true);
                                            j2 = eventTime * 1000000;
                                            if (this.b.f22a.g == 0) {
                                                Native.f(j2, 0.0f, 0.0f);
                                            }
                                        }
                                    }
                                }
                            } else {
                                C(aVar9);
                                qVar10.c = aVarT3;
                                z(aVarT3);
                                qVar10.f = x6;
                                qVar10.g = y6;
                            }
                        }
                        eventTime = eventTime;
                        i16 = i16;
                    }
                }
                i16++;
                eventTime = eventTime;
                i8 = 7;
                i9 = 3;
                i7 = 2;
                j3 = 0;
            }
        }
        A();
        return true;
    }

    public final void p() {
        if (this.P == null) {
            return;
        }
        this.P = null;
        Pad.i(0, 0);
        this.b.p = false;
        invalidate();
    }

    /* JADX WARN: Code duplicated, block: B:126:? A[RETURN, SYNTHETIC] */
    /* JADX WARN: Code duplicated, block: B:59:0x0155  */
    public final void q(q qVar, boolean z) {
        int i;
        a aVar;
        int i2;
        int i3 = qVar.b;
        com.bestrim.skyrim.a aVar2 = this.b;
        float f = this.d;
        n nVar = this.f24a;
        boolean z2 = false;
        switch (i3) {
            case 1:
                if (qVar.i) {
                    aVar2.d(false);
                }
                a aVar3 = qVar.c;
                if (aVar3 == null) {
                    return;
                }
                if (!z || aVar3.b != 3) {
                    C(aVar3);
                    return;
                }
                aVar3.r = false;
                break;
            case 2:
                if (this.g != qVar) {
                    return;
                }
                this.g = null;
                this.m = 0.0f;
                this.l = 0.0f;
                this.n = false;
                break;
            case 3:
                aVar2.d(false);
                if (nVar.g != 1) {
                    return;
                }
                aVar2.q = false;
                if (!aVar2.p) {
                    Pad.i(0, 0);
                }
                break;
            case 4:
            default:
                return;
            case 5:
                if (this.z == qVar) {
                    this.z = null;
                }
                if (qVar.c == null || z || i(qVar.f, qVar.g, qVar.d, qVar.e) >= 12.0f * f) {
                    return;
                }
                a aVar4 = qVar.c;
                if (!aVar4.q) {
                    if (aVar4.b == 4) {
                        F(!this.d0);
                        try {
                            this.c.onFpsToggled(this.d0);
                            break;
                        } catch (Throwable unused) {
                        }
                    } else {
                        aVar4.n = !aVar4.n;
                    }
                    nVar.c();
                    invalidate();
                    return;
                }
                float f2 = qVar.f;
                float f3 = qVar.g;
                float fB = B(aVar4);
                float f4 = 0.6f * fB;
                if (i(f2, f3, (aVar4.j * ((float) getWidth())) - f4, (aVar4.k * ((float) getHeight())) + f4) <= (f * 8.0f) + Math.min(fB * 0.42f, 13.0f * f)) {
                    a aVar5 = qVar.c;
                    aVar5.t = 0;
                    aVar5.r = false;
                    nVar.N.remove(aVar5);
                    if (this.u == aVar5) {
                        this.u = null;
                    }
                    nVar.c();
                    invalidate();
                    return;
                }
                return;
            case 6:
                if (this.z == qVar) {
                    this.z = null;
                    return;
                }
                return;
            case 7:
                if (this.P == qVar) {
                    p();
                    return;
                }
                return;
            case 8:
                if (z || i(qVar.f, qVar.g, qVar.d, qVar.e) >= f * 16.0f) {
                    return;
                }
                E(false);
                nVar.c();
                return;
            case 9:
                if (z || i(qVar.f, qVar.g, qVar.d, qVar.e) >= f * 16.0f) {
                    return;
                }
                for (int i4 = 0; i4 < a.x.length; i4++) {
                    if (this.f24a.a(a.e(i4)) == null) {
                        z2 = true;
                        if (z2) {
                            return;
                        } else {
                            this.z0 = true;
                        }
                    }
                    break;
                }
                if (z2) {
                    return;
                } else {
                    this.z0 = true;
                }
                break;
            case 10:
                if (!z && i(qVar.f, qVar.g, qVar.d, qVar.e) < f * 16.0f && (i = qVar.j) >= 1 && i <= a.x.length) {
                    int i5 = i - 1;
                    if (nVar.a(a.e(i5)) == null) {
                        int i6 = 0;
                        int i7 = 0;
                        while (true) {
                            String[][] strArr = a.x;
                            if (i6 < strArr.length) {
                                if (nVar.a(a.e(i6)) != null) {
                                    i7++;
                                }
                                i6++;
                            } else {
                                int i8 = i7 % 8;
                                if (a.f(i5)) {
                                    int iD = (a.d(i5) - 8) + 1;
                                    aVar = new a();
                                    aVar.f0a = "hk" + iD;
                                    aVar.b = 2;
                                    aVar.c = Integer.toString(iD);
                                    aVar.d = "";
                                    aVar.g = (iD - 1) + 8;
                                    aVar.i = Color.parseColor("#B98CD0");
                                    aVar.l = 46.0f;
                                    aVar.m = 1.0f;
                                    aVar.n = true;
                                    aVar.q = true;
                                } else {
                                    aVar = new a();
                                    aVar.f0a = a.e(i5);
                                    aVar.b = 2;
                                    aVar.c = strArr[i5][0];
                                    aVar.d = "";
                                    aVar.g = a.d(i5);
                                    if (a.f(i5)) {
                                        i2 = -4617008;
                                    } else {
                                        int iD2 = a.d(i5);
                                        i2 = iD2 == 68 ? -1517144 : ((iD2 < 7 || iD2 > 16) && (iD2 < 29 || iD2 > 56) && (iD2 < 69 || iD2 > 76)) ? -3158065 : -8411175;
                                    }
                                    aVar.i = i2;
                                    aVar.l = 46.0f;
                                    aVar.m = 1.0f;
                                    aVar.n = true;
                                    aVar.q = true;
                                }
                                float f5 = i8;
                                aVar.j = a.a((0.04f * f5) + 0.42f, 0.05f, 0.95f);
                                aVar.k = a.a((f5 * 0.03f) + 0.62f, 0.05f, 0.95f);
                                nVar.N.add(aVar);
                                this.u = aVar;
                                nVar.c();
                                invalidate();
                            }
                        }
                    }
                }
                this.z0 = false;
                break;
        }
        invalidate();
    }

    public final void r(q qVar, float f, float f2, long j) {
        float f3 = f - qVar.d;
        float f4 = f2 - qVar.e;
        long j2 = qVar.h;
        float f5 = j - j2;
        if (j < j2) {
            j = j2;
        }
        qVar.d = f;
        qVar.e = f2;
        qVar.h = j;
        if (f3 == 0.0f && f4 == 0.0f) {
            return;
        }
        long j3 = j * 1000000;
        com.bestrim.skyrim.a aVar = this.b;
        float f6 = aVar.b;
        float f7 = f3 / f6;
        float f8 = f4 / f6;
        n nVar = aVar.f22a;
        float fMin = nVar.f11a * 6.0f;
        if (nVar.e > 0.0f && f5 > 0.0f) {
            fMin *= (nVar.e * Math.min((((float) Math.sqrt((f8 * f8) + (f7 * f7))) / f5) / 1.2f, 2.5f)) + 1.0f;
        }
        aVar.b(j3, f7 * fMin, f8 * fMin * nVar.b * (nVar.f ? -1.0f : 1.0f));
    }

    public final boolean s() {
        return this.o || (this.p && this.f24a.x && !this.q);
    }

    public final a t(float f, float f2, boolean z) {
        int i = 0;
        boolean z2 = s() && !z;
        a aVar = null;
        float f3 = Float.MAX_VALUE;
        while (true) {
            n nVar = this.f24a;
            if (i >= nVar.N.size()) {
                return aVar;
            }
            a aVar2 = (a) nVar.N.get(i);
            int i2 = aVar2.b;
            if (((i2 != 1 && i2 != 4) || z) && ((z || aVar2.n) && ((z || !h(aVar2)) && (!z2 || "hide".equals(aVar2.f0a))))) {
                float fB = B(aVar2);
                float f4 = this.d * (z ? 10.0f : 5.0f);
                float width = f - (aVar2.j * getWidth());
                float height = f2 - (aVar2.k * getHeight());
                float fSqrt = (float) Math.sqrt((height * height) + (width * width));
                if (fSqrt <= (1.1f * fB) + f4) {
                    float fMax = fSqrt / Math.max(fB, 1.0f);
                    if (fMax < f3) {
                        aVar = aVar2;
                        f3 = fMax;
                    }
                }
            }
            i++;
        }
    }

    public final boolean w(MotionEvent motionEvent, int i) {
        if (motionEvent.getToolType(i) == 5) {
            return true;
        }
        n nVar = this.f24a;
        return nVar.w > 0.0f && motionEvent.getTouchMajor(i) > nVar.w * this.d;
    }

    public final float x() {
        return Math.min(getWidth(), getHeight()) / 16.0f;
    }

    public final float y() {
        float fB;
        a aVar = this.f;
        if (aVar != null) {
            fB = B(aVar);
        } else {
            fB = this.f24a.o * this.d * 75.0f;
        }
        return fB * 0.8f;
    }

    /* JADX WARN: Code duplicated, block: B:38:0x0087  */
    /* JADX WARN: Code duplicated, block: B:46:0x00a0  */
    public final void z(a aVar) {
        boolean z;
        Vibrator vibrator;
        long jUptimeMillis = SystemClock.uptimeMillis();
        int i = aVar.b;
        n nVar = this.f24a;
        if (i != 0) {
            if (i == 2) {
                int i2 = aVar.t + 1;
                aVar.t = i2;
                if (i2 == 1) {
                    aVar.u = Math.max(aVar.u, u() + jUptimeMillis);
                }
                H(aVar, jUptimeMillis);
            } else if (i == 3) {
                aVar.r = true;
            }
        } else if (aVar.o) {
            aVar.s = !aVar.s;
            aVar.r = true;
        } else {
            int i3 = aVar.t + 1;
            aVar.t = i3;
            if (i3 == 1) {
                aVar.u = Math.max(aVar.u, u() + jUptimeMillis);
            }
            H(aVar, jUptimeMillis);
            if (nVar.A && (aVar.e & 32768) != 0) {
                boolean z2 = this.n;
                int i4 = 0;
                while (true) {
                    ArrayList arrayList = nVar.N;
                    if (i4 >= arrayList.size() || z2) {
                        break;
                    }
                    a aVar2 = (a) arrayList.get(i4);
                    if (aVar2.b == 0 && (aVar2.e & 256) != 0) {
                        if (aVar2.o) {
                            if (aVar2.s) {
                                z2 = true;
                            }
                        } else if (aVar2.r) {
                            z2 = true;
                        }
                    }
                    i4++;
                }
                if (!z2 || this.g == null) {
                    z = false;
                } else {
                    float f = this.l;
                    float f2 = this.m;
                    if ((f2 * f2) + (f * f) > 0.25f) {
                        z = true;
                    } else {
                        z = false;
                    }
                }
                if (z) {
                    this.a0x = jUptimeMillis;
                    this.b0 = false;
                    this.w0++;
                    Handler handler = this.O;
                    b bVar = this.c0;
                    handler.removeCallbacks(bVar);
                    handler.post(bVar);
                }
            }
        }
        this.r0++;
        if (nVar.v && (vibrator = this.K) != null) {
            try {
                vibrator.vibrate(VibrationEffect.createPredefined(2));
            } catch (Throwable unused) {
            }
        }
        invalidate();
    }
}
