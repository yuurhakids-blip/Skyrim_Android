package com.bestrim.skyrim;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Rect;
import android.graphics.RectF;
import android.hardware.input.InputManager;
import android.os.Handler;
import android.os.Vibrator;
import android.util.SparseArray;
import android.view.View;

/**
 * Overlay: touch controls view.
 * Reference smali: com.tj.skyrim.c (extends View, implements InputManager.InputDeviceListener)
 */
public final class c extends View implements InputManager.InputDeviceListener {
    public static final String[] E0 = new String[0];
    public static final int[] F0 = new int[0];

    public final Paint A = new Paint();
    public final RectF A0 = new RectF();
    public final Paint B = new Paint();
    public RectF[] B0 = new RectF[0];
    public final Paint C = new Paint();
    public final Path C0 = new Path();
    public final Paint D = new Paint();
    public final RectF D0 = new RectF();
    public final Paint E = new Paint();
    public final Paint F = new Paint();
    public final Paint G = new Paint();
    public final Paint H = new Paint();
    public final RectF I = new RectF();
    public final Rect J = new Rect();
    public Vibrator K;
    public InputManager L;
    public float M, N;
    public final Handler O = new Handler();
    public q P;
    public float Q, R, S, T, U, V;
    public final b W;
    public n a;
    public long a0;
    public final a b;
    public boolean b0;
    public p c;
    public final b c0;
    public float d;
    public boolean d0;
    public final SparseArray e = new SparseArray();
    public boolean e0;
    public a f;
    public String[] f0 = new String[0];
    public q g;
    public final m g0 = new m();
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
    public int r0, s0, t0, u0, v0, w0;
    public final b q0;

    public c(Context ctx, n cfg, a look) {
        super(ctx);
        this.a = cfg;
        this.b = look;
        this.W = new b(this, 0);
        this.c0 = new b(this, 1);
        this.l0 = new b(this, 2);
        this.q0 = new b(this, 3);
    }

    public void A() {}
    public void D() {}
    public void E(boolean edit) {}
    public void F(boolean on) {}
    public void a() {}
    public void d() {}
    public void e() {}
    public long u() { return a0; }

    @Override
    public void onInputDeviceAdded(int id) {}
    @Override
    public void onInputDeviceChanged(int id) {}
    @Override
    public void onInputDeviceRemoved(int id) {}

    @Override
    protected void onDraw(android.graphics.Canvas canvas) {
        super.onDraw(canvas);
    }
}
