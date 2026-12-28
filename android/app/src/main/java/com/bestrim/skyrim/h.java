package com.bestrim.skyrim;

import android.content.Context;
import android.content.ContextThemeWrapper;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ScrollView;

/**
 * Panel: settings panel view.
 * Reference smali: La/h (extends FrameLayout)
 *   fields: a:La/n (Cfg), b:La/g (callback), c:LinearLayout, d:ScrollView
 *   static: e:[String] tabs {"Gyro","Controls","Layout","Look"}, f:int tab index
 */
public final class h extends FrameLayout {
    public static final String[] e = { "Gyro", "Controls", "Layout", "Look" };
    public static int f = 0;

    public Paint A = new Paint();
    public Paint B = new Paint();
    public Paint C = new Paint();
    public Paint D = new Paint();
    public Paint E = new Paint();
    public android.graphics.RectF F = new android.graphics.RectF();
    public android.graphics.RectF G = new android.graphics.RectF();
    public android.graphics.Rect H = new android.graphics.Rect();
    public int I;
    public int J;
    public int K;
    public int L;
    public int M;
    public int N;
    public int O;
    public int P;
    public int Q;
    public int R;
    public int S;
    public int T;
    public int U;
    public int V;
    public int W;
    public int a;
    public int b;
    public int c;
    public int d;
    public int ee;
    public int f2;
    public int g;
    public boolean h;
    public boolean i;
    public boolean j;
    public boolean k;
    public boolean l;
    public boolean m;
    public boolean n;
    public boolean o;
    public boolean p;
    public boolean q;
    public boolean r;
    public boolean s;
    public boolean t;
    public boolean u;
    public boolean v;
    public boolean w;
    public boolean x;
    public boolean y;
    public boolean z;

    public final n a_cfg;
    public final g b_cb;
    public final LinearLayout c_layout;
    public ScrollView d_scroll;

    public h(Context context) {
        this(context, null, null);
    }

    public h(ContextThemeWrapper context, n cfg, g callback) {
        super(context);
        this.a_cfg = cfg;
        this.b_cb = callback;
        this.c_layout = new LinearLayout(context);
        this.c_layout.setOrientation(LinearLayout.VERTICAL);
        this.c_layout.setClickable(false);
        this.d_scroll = new ScrollView(context);
        this.d_scroll.setVerticalScrollBarEnabled(false);
        this.d_scroll.setClipToPadding(false);
        addView(this.d_scroll);
        this.d_scroll.addView(this.c_layout);
        setVisibility(View.INVISIBLE);
        setClickable(false);
    }

    /**
     * Open settings panel (called by SkyrimActivity.openSettings).
     * Reference: builds full settings UI with gyro, look sensitivity, FPS, etc.
     */
    public void a() {
        setVisibility(VISIBLE);
        invalidate();
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        // Draw settings panel background
        canvas.drawColor(0xCC000000);

        int w = getWidth();
        int h = getHeight();
        if (w <= 0 || h <= 0) return;

        Paint title = new Paint();
        title.setAntiAlias(true);
        title.setTextSize(40f);
        title.setColor(Color.WHITE);
        canvas.drawText("Settings", w / 2f - 100f, h / 3f, title);

        Paint sub = new Paint();
        sub.setAntiAlias(true);
        sub.setTextSize(24f);
        sub.setColor(Color.LTGRAY);
        canvas.drawText("Menu Files / Graphics / Input / Output", w / 2f - 180f, h / 2f, sub);
    }
}
