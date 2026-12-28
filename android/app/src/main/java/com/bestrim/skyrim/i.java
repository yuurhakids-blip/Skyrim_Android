package com.bestrim.skyrim;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.os.Handler;
import android.view.View;

/**
 * Shaders: shader compile progress view.
 * Reference smali: com.tj.skyrim.i (extends View)
 */
public final class i extends View {
    public final Handler f = new Handler();
    public boolean g;
    public Runnable m;
    public Paint A = new Paint();
    public Paint B = new Paint();
    public android.graphics.RectF C = new android.graphics.RectF();
    public int D;
    public int E;
    public int F;
    public int G;
    public int H;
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
    public int e;
    public int f0;
    public int g0;
    public int h;
    public int i;
    public int j;
    public int k;
    public int l;
    public int m0;
    public int n;
    public int o;
    public int p;
    public int q;
    public int r;
    public int s;
    public int t;
    public int u;
    public int v;
    public int w;
    public int x;
    public int y;
    public int z;

    public i(Context ctx) {
        super(ctx);
        this.m = new Runnable() {
            public void run() {
                // shader progress poll
                if (g) {
                    f.postDelayed(this, 200);
                }
            }
        };
    }

    /**
     * Set shader compile progress (0..current, total).
     * Called by native side via nShaderProgress.
     */
    public void setProgress(int current, int total) {
        this.D = current;
        this.E = total;
        invalidate();
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        // Draw shader compile progress bar
        canvas.drawColor(0xCC000000);
    }
}
