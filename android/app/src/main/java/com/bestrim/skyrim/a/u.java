package com.bestrim.skyrim.a;

import android.widget.SeekBar;
import android.widget.TextView;

/**
 * SeekBar change listener u.
 * Reference smali: a/u.smali (La/u)
 */
public final class u implements SeekBar.OnSeekBarChangeListener {
    public final float a;
    public final float b;
    public final boolean c;
    public final TextView d;
    public final String e;
    public final float f;
    public final y g;

    public u(float f, float f2, boolean z, TextView textView, String str, float f3, y yVar) {
        this.a = f;
        this.b = f2;
        this.c = z;
        this.d = textView;
        this.e = str;
        this.f = f3;
        this.g = yVar;
    }

    @Override
    public void onProgressChanged(SeekBar seekBar, int progress, boolean fromUser) {
        float v = progress / 1000.0f;
        if (this.c) {
            float v2 = this.a;
            float v3 = this.b / v2;
            double d = Math.pow(v3, v);
            v = (float) (v2 * d);
        }
        float v4 = this.a;
        float v5 = this.b - v4;
        float v6 = v - v4;
        float v7 = v6 / v5;
        float f = this.f;
        float v8 = Math.min(f, v);
        float v9 = Math.max(0.0f, v8);
        float v10 = v9 * 1000.0f;
        int progress2 = Math.round(v10);
        seekBar.setProgress(progress2);
        String str = String.format(java.util.Locale.US, this.e, Float.valueOf(v * f3));
        this.d.setText(str);
    }

    @Override
    public void onStartTrackingTouch(SeekBar seekBar) {
    }

    @Override
    public void onStopTrackingTouch(SeekBar seekBar) {
    }
}
