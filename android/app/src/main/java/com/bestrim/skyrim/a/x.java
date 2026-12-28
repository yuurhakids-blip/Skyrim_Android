package com.bestrim.skyrim.a;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.view.View;

/**
 * Toggle switch custom view x.
 * Reference smali: a/x.smali (La/x)
 */
public final class x extends View {
    public boolean a;
    public final Paint b;
    public final Path c;

    public x(Context context, boolean z) {
        super(context);
        Paint paint = new Paint();
        paint.setAntiAlias(true);
        this.b = paint;
        Path path = new Path();
        this.c = path;
        this.a = z;
        setClickable(true);
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        int width = getWidth();
        int height = getHeight();
        int min = Math.min(width, height);
        float f = min;
        Paint paint = this.b;
        paint.setStyle(Paint.Style.FILL);
        if (this.a) {
            paint.setColor(-0x916938);
        } else {
            paint.setColor(-0xdbd6ce);
        }
        float f2 = 0.0f;
        float f3 = 0.0f;
        canvas.drawCircle(f2, f3, f * 0.5f, paint);
    }
}
