package com.bestrim.skyrim.a;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.view.View;

/**
 * Custom drawing view v.
 * Reference smali: a/v.smali (La/v)
 */
public final class v extends View {
    public final int a;
    public final Paint b;
    public final Path c;

    public v(Context context, int i) {
        super(context);
        Paint paint = new Paint();
        paint.setAntiAlias(true);
        this.b = paint;
        Path path = new Path();
        this.c = path;
        this.a = i;
        paint.setColor(-0x916938);
        setClickable(true);
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        int width = getWidth();
        float f = width;
        float f2 = f * 0.5f;
        int height = getHeight();
        float f3 = height;
        float f4 = f3 * 0.5f;
        Context context = getContext();
        float density = com.bestrim.skyrim.a.a0.m(context);
        float f5 = density * 0.14f;
        Path path = this.c;
    }
}
