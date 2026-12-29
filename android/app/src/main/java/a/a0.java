package a;

import android.R;
import android.content.Context;
import android.graphics.Typeface;
import android.graphics.drawable.ClipDrawable;
import android.graphics.drawable.ColorDrawable;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.LayerDrawable;
import android.graphics.drawable.StateListDrawable;
import android.util.DisplayMetrics;
import android.widget.LinearLayout;
import android.widget.SeekBar;
import android.widget.TextView;
import java.util.Locale;

public abstract class a0 {

        public static Typeface f1a;

    public static LinearLayout a(Context context, LinearLayout linearLayout, String str) {
        LinearLayout linearLayoutI = i(context);
        float fM = m(context);
        LayerDrawable layerDrawable = new LayerDrawable(new Drawable[]{new ColorDrawable(-15065305), new ColorDrawable(-9529656)});
        layerDrawable.setLayerGravity(1, 115);
        layerDrawable.setLayerWidth(1, Math.round(m(context) * 0.09f));
        StateListDrawable stateListDrawable = new StateListDrawable();
        stateListDrawable.addState(new int[]{R.attr.state_pressed}, layerDrawable);
        stateListDrawable.addState(new int[0], new ColorDrawable(0));
        linearLayoutI.setBackground(stateListDrawable);
        linearLayoutI.setPadding(Math.round(0.12f * fM), 0, Math.round(0.22f * fM), 0);
        linearLayoutI.addView(g(context, str, 0.55f, -1184796), new LinearLayout.LayoutParams(0, -2, 1.0f));
        linearLayout.addView(linearLayoutI, new LinearLayout.LayoutParams(-1, Math.round(fM * 1.0f)));
        return linearLayoutI;
    }

    public static TextView b(Context context, String str, int i, int i2, float f, f fVar) {
        int i3;
        TextView textViewG = g(context, str, 0.46f * f, i2);
        textViewG.setGravity(17);
        float fM = m(context) * 0.176f;
        float fM2 = m(context);
        if (i == -13739404) {
            i3 = -12947828;
        } else {
            i3 = i == -13929660 ? -13268397 : -14275529;
        }
        StateListDrawable stateListDrawable = new StateListDrawable();
        stateListDrawable.addState(new int[]{R.attr.state_pressed}, k(context, i3, fM));
        stateListDrawable.addState(new int[0], k(context, i, fM));
        textViewG.setBackground(stateListDrawable);
        int iRound = Math.round(0.088f * fM2);
        int iRound2 = Math.round(0.118f * fM2);
        float f2 = 0.5f * fM2;
        textViewG.setPadding(Math.round(f2), 0, Math.round(f2) + iRound, iRound2);
        float f3 = fM2 * f;
        textViewG.setMinHeight(Math.round(f3) + iRound2);
        textViewG.setMinimumHeight(Math.round(f3) + iRound2);
        textViewG.setClickable(true);
        textViewG.setOnClickListener(fVar);
        return textViewG;
    }

    public static void c(Context context, LinearLayout linearLayout, String str, boolean z, d dVar) {
        LinearLayout linearLayoutA = a(context, linearLayout, str);
        x xVar = new x(context, z);
        int iRound = Math.round(m(context) * 0.58f);
        linearLayoutA.addView(xVar, new LinearLayout.LayoutParams(iRound, iRound));
        linearLayoutA.setOnClickListener(new s(xVar, dVar));
    }

    public static void d(Context context, LinearLayout linearLayout, String str, String[] strArr, int i, z zVar) {
        LinearLayout linearLayoutA = a(context, linearLayout, str);
        int[] iArr = {Math.max(0, Math.min(strArr.length - 1, i))};
        TextView textViewG = g(context, strArr[iArr[0]], 0.55f, -7038559);
        float fM = m(context);
        int iRound = Math.round(0.6f * fM);
        v vVar = new v(context, -1);
        v vVar2 = new v(context, 1);
        float f = fM * 0.12f;
        textViewG.setPadding(Math.round(f), 0, Math.round(f), 0);
        linearLayoutA.addView(vVar, new LinearLayout.LayoutParams(iRound, -1));
        linearLayoutA.addView(textViewG);
        linearLayoutA.addView(vVar2, new LinearLayout.LayoutParams(iRound, -1));
        t tVar = new t(iArr, strArr, textViewG, zVar, 0);
        vVar.setOnClickListener(new t(iArr, strArr, textViewG, zVar, 1));
        vVar2.setOnClickListener(tVar);
        linearLayoutA.setOnClickListener(tVar);
    }

    public static int e(Context context, float f) {
        return Math.round(f * context.getResources().getDisplayMetrics().density);
    }

    public static Typeface f(Context context) {
        if (f1a == null) {
            try {
                f1a = Typeface.createFromAsset(context.getAssets(), "fonts/FuturaCondensed-Medium.otf");
            } catch (Throwable unused) {
                f1a = Typeface.create("sans-serif-condensed", 0);
            }
        }
        return f1a;
    }

    public static TextView g(Context context, String str, float f, int i) {
        TextView textView = new TextView(context);
        textView.setText(str);
        textView.setTypeface(f(context));
        textView.setTextColor(i);
        textView.setTextSize(0, m(context) * f * 1.08f);
        textView.setIncludeFontPadding(false);
        return textView;
    }

    public static void h(Context context, LinearLayout linearLayout, String str) {
        TextView textViewG = g(context, str, 0.4f, -4606548);
        float fM = m(context);
        textViewG.setLineSpacing(0.0f, 1.15f);
        float f = 0.12f * fM;
        textViewG.setPadding(Math.round(f), Math.round(f), Math.round(f), Math.round(fM * 0.2f));
        linearLayout.addView(textViewG);
    }

    public static LinearLayout i(Context context) {
        LinearLayout linearLayout = new LinearLayout(context);
        linearLayout.setOrientation(0);
        linearLayout.setGravity(16);
        return linearLayout;
    }

    public static GradientDrawable j(int i, float f) {
        GradientDrawable gradientDrawable = new GradientDrawable();
        gradientDrawable.setColor(i);
        gradientDrawable.setCornerRadius(f);
        return gradientDrawable;
    }

    public static LayerDrawable k(Context context, int i, float f) {
        float fM = m(context);
        int iRound = Math.round(0.088f * fM);
        int iRound2 = Math.round(fM * 0.118f);
        LayerDrawable layerDrawable = new LayerDrawable(new Drawable[]{j(-16250869, f), j(i, f)});
        layerDrawable.setLayerInset(0, iRound, iRound2, 0, 0);
        layerDrawable.setLayerInset(1, 0, 0, iRound, iRound2);
        return layerDrawable;
    }

    public static void l(Context context, LinearLayout linearLayout, String str, float f, float f2, float f3, boolean z, String str2, float f4, d dVar) {
        float fM = m(context);
        LinearLayout linearLayout2 = new LinearLayout(context);
        linearLayout2.setOrientation(1);
        float f5 = 0.12f * fM;
        linearLayout2.setPadding(Math.round(f5), Math.round(0.18f * fM), Math.round(0.22f * fM), Math.round(0.1f * fM));
        LinearLayout linearLayoutI = i(context);
        linearLayoutI.addView(g(context, str, 0.55f, -1184796), new LinearLayout.LayoutParams(0, -2, 1.0f));
        TextView textViewG = g(context, "", 0.55f, -7038559);
        linearLayoutI.addView(textViewG);
        linearLayout2.addView(linearLayoutI);
        SeekBar seekBar = new SeekBar(context);
        seekBar.setMax(1000);
        int iMax = Math.max(3, Math.round(f5));
        float f6 = iMax * 0.5f;
        LayerDrawable layerDrawable = new LayerDrawable(new Drawable[]{j(-14011584, f6), new ClipDrawable(j(-9529656, f6), 3, 1)});
        layerDrawable.setId(0, R.id.background);
        layerDrawable.setId(1, R.id.progress);
        seekBar.setProgressDrawable(layerDrawable);
        seekBar.setMinHeight(iMax);
        seekBar.setMaxHeight(iMax);
        int iRound = Math.round(0.24f * fM);
        GradientDrawable gradientDrawable = new GradientDrawable();
        gradientDrawable.setShape(1);
        gradientDrawable.setColor(-2300173);
        int i = iRound * 2;
        gradientDrawable.setSize(i, i);
        GradientDrawable gradientDrawable2 = new GradientDrawable();
        gradientDrawable2.setShape(1);
        gradientDrawable2.setColor(-9529656);
        LayerDrawable layerDrawable2 = new LayerDrawable(new Drawable[]{gradientDrawable, gradientDrawable2});
        int iRound2 = Math.round(iRound * 0.55f);
        layerDrawable2.setLayerInset(1, iRound2, iRound2, iRound2, iRound2);
        seekBar.setThumb(layerDrawable2);
        seekBar.setSplitTrack(false);
        seekBar.setBackground(null);
        seekBar.setPadding(iRound, 0, iRound, 0);
        seekBar.setThumbOffset(iRound);
        seekBar.setProgress(Math.round(Math.max(0.0f, Math.min(1.0f, z ? (float) (Math.log(f3 / f) / Math.log(f2 / f)) : (f3 - f) / (f2 - f))) * 1000.0f));
        textViewG.setText(String.format(Locale.US, str2, Float.valueOf(f3 * f4)));
        seekBar.setOnSeekBarChangeListener(new u(f, f2, z, textViewG, str2, f4, dVar));
        linearLayout2.addView(seekBar, new LinearLayout.LayoutParams(-1, Math.round(fM * 0.8f)));
        linearLayout.addView(linearLayout2, new LinearLayout.LayoutParams(-1, -2));
    }

    public static float m(Context context) {
        DisplayMetrics displayMetrics = context.getResources().getDisplayMetrics();
        return Math.min(displayMetrics.widthPixels, displayMetrics.heightPixels) / 16.0f;
    }
}
