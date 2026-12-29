package a;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Typeface;
import android.os.Handler;
import android.os.Looper;
import android.view.MotionEvent;
import android.view.View;

public final class i extends View {

        public final float f6a;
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
    public final com.bestrim.skyrim.b m;

    public i(Context context) {
        super(context);
        Paint paint = new Paint(1);
        this.b = paint;
        Paint paint2 = new Paint(1);
        this.c = paint2;
        Paint paint3 = new Paint(1);
        this.d = paint3;
        Paint paint4 = new Paint(1);
        this.e = paint4;
        this.f = new Handler(Looper.getMainLooper());
        this.m = new com.bestrim.skyrim.b(this, 4);
        float f = context.getResources().getDisplayMetrics().density;
        this.f6a = f;
        setFocusable(false);
        setFocusableInTouchMode(false);
        setClickable(false);
        setWillNotDraw(false);
        paint.setTextAlign(Paint.Align.CENTER);
        paint.setTypeface(Typeface.create(Typeface.MONOSPACE, 1));
        paint.setColor(Color.parseColor("#F2EEE4"));
        paint.setTextSize(f * 12.759999f);
        paint2.setColor(2114652941);
        paint3.setColor(-14013910);
        paint4.setColor(Color.parseColor("#F2EEE4"));
    }

    @Override // android.view.View
    public final void onDraw(Canvas canvas) {
        if (!this.h || this.l <= 0) {
            return;
        }
        float width = getWidth() * 0.4f;
        float f = this.f6a;
        float f2 = 6.0f * f;
        float width2 = (getWidth() - width) / 2.0f;
        float height = getHeight() - (18.0f * f);
        float f3 = height + f2;
        float f4 = f2 / 2.0f;
        canvas.drawRoundRect(width2, height, width2 + width, f3, f4, f4, this.d);
        float fMin = Math.min(1.0f, this.k / this.l);
        if (fMin > 0.0f) {
            canvas.drawRoundRect(width2, height, Math.max(f2, width * fMin) + width2, f3, f4, f4, this.e);
        }
        StringBuilder sb = new StringBuilder();
        sb.append(this.i ? "Loading shader cache  " : "Compiling shaders  ");
        sb.append(this.k);
        sb.append(" / ");
        sb.append(this.l);
        String string = sb.toString();
        Paint paint = this.b;
        float textSize = paint.getTextSize();
        float f5 = 0.45f * textSize;
        float f6 = textSize * 1.3f;
        float f7 = f6 + f5;
        float f8 = (height - (f * 8.0f)) - f7;
        float fMeasureText = ((f5 * 2.0f) + paint.measureText(string)) / 2.0f;
        float f9 = f5 * 1.3f;
        canvas.drawRoundRect((getWidth() / 2.0f) - fMeasureText, f8, (getWidth() / 2.0f) + fMeasureText, f8 + f7, f9, f9, this.c);
        canvas.drawText(string, getWidth() / 2.0f, (f6 * 0.75f) + (f5 / 2.0f) + f8, paint);
    }

    @Override // android.view.View
    public final boolean onTouchEvent(MotionEvent motionEvent) {
        return false;
    }
}
