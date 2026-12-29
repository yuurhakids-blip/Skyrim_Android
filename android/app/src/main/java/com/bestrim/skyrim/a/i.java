package com.bestrim.skyrim.a;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Typeface;
import android.os.Handler;
import android.os.Looper;
import android.util.DisplayMetrics;
import android.view.MotionEvent;
import android.view.View;

import com.bestrim.skyrim.b;

public final class i extends View {
    public final float a;
    public final Paint b;
    public final Paint c;
    public final Paint d;
    public final Paint e;
    public final Handler f;
    public boolean g;
    public boolean h;
    public boolean i;
    public boolean j;
    public int k;
    public int l;
    public final b m;

    public i(Context context) {
        super(context);
        
        this.b = new Paint(Paint.ANTI_ALIAS_FLAG);
        this.c = new Paint(Paint.ANTI_ALIAS_FLAG);
        this.d = new Paint(Paint.ANTI_ALIAS_FLAG);
        this.e = new Paint(Paint.ANTI_ALIAS_FLAG);
        this.f = new Handler(Looper.getMainLooper());
        this.m = new b(this, 4);
        
        DisplayMetrics dm = context.getResources().getDisplayMetrics();
        this.a = dm.density;
        
        setFocusable(false);
        setFocusableInTouchMode(false);
        setClickable(false);
        setWillNotDraw(false);
        
        this.b.setTextAlign(Paint.Align.CENTER);
        this.b.setTypeface(Typeface.create(Typeface.MONOSPACE, Typeface.BOLD));
        this.b.setColor(Color.parseColor("#F2EEE4"));
        this.b.setTextSize(dm.density * 12.76f);
        
        this.c.setColor(0x7e0b0b0d);
        this.d.setColor(-0xd5d5d6);
        this.e.setColor(Color.parseColor("#F2EEE4"));
    }

    @Override
    protected void onDraw(Canvas canvas) {
        if (h && l > 0) {
            float w = getWidth();
            float barWidth = w * 0.4f;
            float density = a;
            float barHeight = 6.0f * density;
            float left = (w - barWidth) / 2.0f;
            float height = getHeight();
            float top = height - 18.0f * density;
            
            float right = left + barWidth;
            float bottom = top + barHeight;
            float radius = barHeight / 2.0f;
            
            canvas.drawRoundRect(left, top, right, bottom, radius, radius, d);
            
            float progress = Math.min(1.0f, (float) k / l);
            if (progress > 0) {
                float fillWidth = Math.max(barHeight, barWidth * progress);
                float fillRight = left + fillWidth;
                canvas.drawRoundRect(left, top, fillRight, bottom, radius, radius, e);
            }
            
            String text = (i ? "Loading shader cache  " : "Compiling shaders  ") + k + " / " + l;
            
            float textSize = this.b.getTextSize();
            float textHeight = textSize * 0.45f;
            float textWidth = this.b.measureText(text);
            float textX = (w / 2.0f) - (textWidth / 2.0f);
            float textY = top + textHeight + textSize * 1.3f;
            
            float bgTop = top - 8.0f * density - textHeight - textSize * 1.3f;
            float bgBottom = bgTop + textHeight + textSize * 1.3f;
            float bgLeft = w / 2.0f - textWidth / 2.0f;
            float bgRight = w / 2.0f + textWidth / 2.0f;
            float bgRadius = textSize * 0.45f * 1.3f;
            
            canvas.drawRoundRect(bgLeft, bgTop, bgRight, bgBottom, bgRadius, bgRadius, c);
            
            float textBaseline = bgTop + textHeight + textSize * 0.75f;
            canvas.drawText(text, w / 2.0f, textBaseline, this.b);
        }
    }

    @Override
    public boolean onTouchEvent(MotionEvent event) {
        return false;
    }
}