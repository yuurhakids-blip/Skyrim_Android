package com.bestrim.skyrim;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.os.Handler;
import android.view.View;

/**
 * Shaders: shader compile progress view.
 * Reference smali: com.tj.skyrim.i (extends View)
 *   fields: a:F, b:Paint, c:Paint, d:Paint, e:Paint, f:Handler,
 *           g:boolean, h:boolean, i:boolean, j:boolean, k:int, l:int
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

        int w = getWidth();
        int h = getHeight();
        if (w <= 0 || h <= 0) return;

        Paint title = new Paint();
        title.setAntiAlias(true);
        title.setTextSize(40f);
        title.setColor(Color.WHITE);
        canvas.drawText("Shader Compile Progress", w / 2f - 200f, h / 3f, title);

        // Progress bar background
        Paint barBg = new Paint();
        barBg.setColor(Color.GRAY);
        float barX = w / 4f;
        float barW = w / 2f;
        float barY = h / 2f;
        float barH = 40f;
        canvas.drawRect(barX, barY, barX + barW, barY + barH, barBg);

        // Progress fill
        if (E > 0) {
            float progress = (float) D / (float) E;
            if (progress > 1.0f) progress = 1.0f;
            Paint barFill = new Paint();
            barFill.setColor(Color.GREEN);
            canvas.drawRect(barX, barY, barX + barW * progress, barY + barH, barFill);
        }

        Paint pct = new Paint();
        pct.setAntiAlias(true);
        pct.setTextSize(24f);
        pct.setColor(Color.WHITE);
        String pctText = (E > 0) ? (D * 100 / E) + "%" : "0%";
        canvas.drawText(pctText, w / 2f - 30f, barY + barH + 40f, pct);
    }
}
