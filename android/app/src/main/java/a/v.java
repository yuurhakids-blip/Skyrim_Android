package a;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.view.View;

public final class v extends View {

        public final int f18a;
    public final Paint b;
    public final Path c;

    public v(Context context, int i) {
        super(context);
        Paint paint = new Paint(1);
        this.b = paint;
        this.c = new Path();
        this.f18a = i;
        paint.setColor(-9529656);
        setClickable(true);
    }

    @Override // android.view.View
    public final void onDraw(Canvas canvas) {
        float width = getWidth() * 0.5f;
        float height = getHeight() * 0.5f;
        float fM = a0.m(getContext()) * 0.14f;
        Path path = this.c;
        path.reset();
        int i = this.f18a;
        path.moveTo(width - ((i * fM) * 0.45f), height - fM);
        path.lineTo(width - ((i * fM) * 0.45f), height + fM);
        path.lineTo((i * fM * 0.55f) + width, height);
        path.close();
        canvas.drawPath(path, this.b);
    }
}
