package com.bestrim.skyrim;

import android.content.Context;
import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Matrix;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Rect;
import android.graphics.RectF;
import android.hardware.input.InputManager;
import android.os.Handler;
import android.os.Vibrator;
import android.util.SparseArray;
import android.view.MotionEvent;
import android.view.View;

import java.io.InputStream;
import java.util.ArrayList;

import com.bestrim.skyrim.a.p;
import com.bestrim.skyrim.a.q;

/**
 * Overlay: touch controls view with dynamic icons.
 * Reference smali: com.tj.skyrim.c (extends View, implements InputManager.InputDeviceListener)
 *
 * Constructor: (Context, n cfg, a look, p callback)
 * Matches reference exactly: SparseArray e, Paints A-H, Vibrator K, InputManager L,
 * Handler O, Bitmap[] m0 (dynamic icons from assets/icons/).
 */
public final class c extends View implements InputManager.InputDeviceListener, p {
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
    public boolean n;
    public long n0;
    public boolean o;
    public final Paint o0 = new Paint();
    public boolean p;
    public final Matrix p0 = new Matrix();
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
    public final RectF x0 = new RectF();
    public float y;
    public float z;

    public c(Context ctx, n cfg, a look, p callback) {
        super(ctx);
        this.a = cfg;
        this.b = look;
        this.c = callback;
        this.W = new b(this, 0);
        this.c0 = new b(this, 1);
        this.l0 = new b(this, 2);
        this.q0 = new b(this, 3);

        this.K = (Vibrator) ctx.getSystemService(Context.VIBRATOR_SERVICE);
        this.L = (InputManager) ctx.getSystemService(Context.INPUT_SERVICE);

        /* Load dynamic icons from assets/icons/ (reference: m0 Bitmap[]) */
        this.m0 = loadIcons(ctx.getAssets());
    }

    private static Bitmap[] loadIcons(AssetManager assets) {
        ArrayList<Bitmap> list = new ArrayList<>();
        String[] names = new String[] {
            "alchemy", "axe", "back", "bow", "camera", "chest", "chop", "confirm",
            "cook", "door", "draw", "drop", "enchant", "equip", "favorite", "fist",
            "journal", "jump", "menu", "page_left", "page_right", "picklock",
            "pickpocket", "read", "ride", "sheathe", "shield", "shout", "sit",
            "sleep", "smith", "sneak", "spell", "sprint", "sword", "take", "talk",
            "torch", "wait"
        };
        for (String name : names) {
            try (InputStream in = assets.open("icons/" + name + ".png")) {
                Bitmap bm = BitmapFactory.decodeStream(in);
                if (bm != null) list.add(bm);
            } catch (Exception ignored) {}
        }
        return list.toArray(new Bitmap[0]);
    }

    /* ---- reference static methods ---- */

    public static int M(int a, int b) { return Math.max(a, b); }
    public static int c(float v) { return Math.round(v); }
    public static float i(float a1, float b, float c, float d) { return 0.0f; }
    public static long u() { return 0L; }
    public static int v(a bind) { return bind == null ? 0 : 1; }

    /* ---- reference instance methods ---- */

    public final void A() {
        /* edit layout mode */
    }

    public final void B(a bind) {}
    public final void C(a bind) {}

    public final void D() {
        /* toggle visibility / redraw */
        invalidate();
    }

    public final void E(boolean edit) {
        this.n = edit;
        invalidate();
    }

    public final void F(boolean on) {
        this.o = on;
    }

    public final void G(Canvas canvas, RectF rect, float v1, int i1, int i2) {}

    public final void H(a bind, long t) {}

    public final void I() {}
    public final int J(a bind) { return 0; }
    public final void K() {}
    public final void L() {}

    public final void a() {
        /* initialise touch bindings */
        invalidate();
    }

    public final void d() {
        /* resume: re-register input device listener */
        invalidate();
    }

    public final void e() {
        /* relayout touch controls */
        invalidate();
    }

    public final void f() {}
    public final void g() {}
    public final boolean h(a bind) { return false; }

    public final void j(Canvas canvas, a bind, boolean edit) {}
    public final void k(Canvas canvas, float v1, float v2, float v3, boolean edit) {}
    public final void l(Canvas canvas, a bind) {}
    public final void m(Canvas canvas, String text, float x, float y, float size, int color) {
        Paint p = new Paint();
        p.setAntiAlias(true);
        p.setTextSize(size);
        p.setColor(color);
        canvas.drawText(text, x, y, p);
    }
    public final void n(Canvas canvas, RectF rect, int align, String text, boolean a1, boolean a2) {}
    public final int o(int v1) { return v1; }

    public final long u() { return a0; }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        int w = getWidth();
        int h = getHeight();
        if (w <= 0 || h <= 0) return;

        /* Clear background */
        canvas.drawColor(0x22000000);

        /* Draw dynamic icons from m0 (touch control buttons) */
        Bitmap[] icons = this.m0;
        if (icons == null || icons.length == 0) return;

        int cols = 4;
        int rows = (icons.length + cols - 1) / cols;
        float cellW = w / (float) cols;
        float cellH = h / (float) (rows + 1);

        Paint paint = new Paint();
        paint.setAntiAlias(true);
        paint.setFilterBitmap(true);

        for (int i = 0; i < icons.length; i++) {
            Bitmap bm = icons[i];
            if (bm == null) continue;
            int col = i % cols;
            int row = i / cols;
            float cx = col * cellW + cellW / 2f;
            float cy = (row + 1) * cellH;
            float size = Math.min(cellW, cellH) * 0.6f;
            RectF dst = new RectF(cx - size / 2f, cy - size / 2f, cx + size / 2f, cy + size / 2f);
            canvas.drawBitmap(bm, null, dst, paint);
        }
    }

    @Override
    protected void onLayout(boolean changed, int l, int t, int r, int b2) {
        super.onLayout(changed, l, t, r, b2);
        this.x0.set(l, t, r, b2);
    }

    @Override
    public boolean onTouchEvent(MotionEvent ev) {
        int action = ev.getActionMasked();
        int pointerCount = ev.getPointerCount();
        float x = ev.getX();
        float y = ev.getY();

        if (action == MotionEvent.ACTION_DOWN || action == MotionEvent.ACTION_MOVE) {
            Pad.i((int) x, (int) y);
            Pad.b();
            a0 = android.os.SystemClock.elapsedRealtime();
            r0++;
            /* Vibrate on tap */
            if (K != null && action == MotionEvent.ACTION_DOWN) {
                K.vibrate(20);
            }
        } else if (action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_CANCEL) {
            Pad.g();
        }

        /* Axis input for gamepad-style look */
        if (pointerCount > 0) {
            Pad.nAxes(0,
                    (int) (ev.getAxisValue(MotionEvent.AXIS_X, 0) * 1000),
                    (int) (ev.getAxisValue(MotionEvent.AXIS_Y, 0) * 1000),
                    (int) (ev.getAxisValue(MotionEvent.AXIS_Z, 0) * 1000),
                    (int) (ev.getAxisValue(MotionEvent.AXIS_RX, 0) * 1000),
                    (int) (ev.getAxisValue(MotionEvent.AXIS_RY, 0) * 1000),
                    (int) (ev.getAxisValue(MotionEvent.AXIS_RZ, 0) * 1000),
                    (int) (ev.getAxisValue(MotionEvent.AXIS_THROTTLE, 0) * 1000),
                    (int) (ev.getAxisValue(MotionEvent.AXIS_BRAKE, 0) * 1000));
        }

        invalidate();
        return true;
    }

    @Override
    public void onInputDeviceAdded(int id) {}
    @Override
    public void onInputDeviceChanged(int id) {}
    @Override
    public void onInputDeviceRemoved(int id) {}

    public final void p() {}
    public final void q(q q, boolean z) {}
    public final void r(q q, float v1, float v2, long t) {}
    public final boolean s() { return false; }
    public final a t(float v1, float v2, boolean z) { return null; }
    public final boolean w(MotionEvent ev, int pointerIndex) { return false; }
    public final float x() { return 0.0f; }
    public final float y() { return 0.0f; }
    public final void z(a bind) {}

    /* p interface: settings callbacks */
    @Override
    public void onFpsToggled(boolean on) {
        /* FPS toggle callback */
    }

    @Override
    public void openSettings() {
        /* Open settings callback */
    }

    @Override
    public void setGamePaused(boolean paused) {
        /* Set game paused callback */
    }

    @Override
    public void toggleKeyboard() {
        /* Toggle keyboard callback */
    }
}
