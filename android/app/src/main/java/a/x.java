package a;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.view.View;

public final class x extends View {

        public boolean f19a;
    public final Paint b;
    public final Path c;

    public x(Context context, boolean z) {
        super(context);
        this.b = new Paint(1);
        this.c = new Path();
        this.f19a = z;
    }

    @Override // android.view.View
    public final void onDraw(Canvas canvas) {
        float fMin = Math.min(getWidth(), getHeight());
        Paint paint = this.b;
        paint.setStyle(Paint.Style.FILL);
        paint.setColor(this.f19a ? -9529656 : -14407374);
        canvas.drawRect(0.0f, 0.0f, fMin, fMin, paint);
        if (this.f19a) {
            paint.setStyle(Paint.Style.STROKE);
            paint.setStrokeWidth(0.16f * fMin);
            paint.setStrokeCap(Paint.Cap.ROUND);
            paint.setStrokeJoin(Paint.Join.ROUND);
            paint.setColor(-15921130);
            Path path = this.c;
            path.reset();
            path.moveTo(0.22f * fMin, 0.52f * fMin);
            path.lineTo(0.42f * fMin, 0.72f * fMin);
            path.lineTo(0.79f * fMin, fMin * 0.29f);
            canvas.drawPath(path, paint);
        }
    }
}
