package a;

import android.widget.SeekBar;
import android.widget.TextView;
import java.util.Locale;

public final class u implements SeekBar.OnSeekBarChangeListener {

        public final /* synthetic */ float f17a;
    public final /* synthetic */ float b;
    public final /* synthetic */ boolean c;
    public final /* synthetic */ TextView d;
    public final /* synthetic */ String e;
    public final /* synthetic */ float f;
    public final /* synthetic */ y g;

    public u(float f, float f2, boolean z, TextView textView, String str, float f3, d dVar) {
        this.f17a = f;
        this.b = f2;
        this.c = z;
        this.d = textView;
        this.e = str;
        this.f = f3;
        this.g = dVar;
    }

    @Override // android.widget.SeekBar.OnSeekBarChangeListener
    public final void onProgressChanged(SeekBar seekBar, int i, boolean z) {
        float fPow;
        float f = i / 1000.0f;
        boolean z2 = this.c;
        float f2 = this.f17a;
        float f3 = this.b;
        if (z2) {
            fPow = (float) (Math.pow(f3 / f2, f) * ((double) f2));
        } else {
            fPow = ((f3 - f2) * f) + f2;
        }
        this.d.setText(String.format(Locale.US, this.e, Float.valueOf(this.f * fPow)));
        if (z) {
            d dVar = (d) this.g;
            int i2 = dVar.f2a;
            h hVar = dVar.b;
            switch (i2) {
                case 3:
                    hVar.f5a.f11a = fPow;
                    hVar.b.onSettingsChanged();
                    break;
                case 4:
                    hVar.f5a.b = fPow;
                    hVar.b.onSettingsChanged();
                    break;
                case 5:
                    hVar.f5a.c = fPow;
                    hVar.b.onSettingsChanged();
                    break;
                case 7:
                    hVar.f5a.i = fPow;
                    hVar.b.onSettingsChanged();
                    break;
                case 14:
                    hVar.f5a.n = fPow;
                    hVar.b.onSettingsChanged();
                    break;
                default:
                    hVar.f5a.o = fPow;
                    hVar.b.onSettingsChanged();
                    break;
            }
        }
    }

    @Override // android.widget.SeekBar.OnSeekBarChangeListener
    public final void onStartTrackingTouch(SeekBar seekBar) {
    }

    @Override // android.widget.SeekBar.OnSeekBarChangeListener
    public final void onStopTrackingTouch(SeekBar seekBar) {
    }
}
