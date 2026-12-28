package com.bestrim.skyrim.a;

import android.content.Context;
import android.graphics.Typeface;
import android.graphics.drawable.ColorDrawable;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.LayerDrawable;
import android.graphics.drawable.StateListDrawable;
import android.view.View;
import android.view.ViewGroup;
import android.widget.LinearLayout;
import android.widget.TextView;

/**
 * UI helper class a0.
 * Reference smali: a/a0.smali (La/a0)
 *
 * Provides static methods for building settings UI elements.
 */
public abstract class a0 {
    public static Typeface a;

    /**
     * Density-scaled int conversion.
     */
    public static int e(Context context, float f) {
        float density = context.getResources().getDisplayMetrics().density;
        return Math.round(f * density);
    }

    /**
     * Loads FuturaCondensed-Medium typeface from assets.
     */
    public static Typeface f(Context context) {
        if (a != null) {
            return a;
        }
        try {
            Typeface tf = Typeface.createFromAsset(context.getAssets(), "fonts/FuturaCondensed-Medium.otf");
            a = tf;
            return tf;
        } catch (Exception ignored) {
            Typeface tf = Typeface.create("sans-serif-condensed", 0);
            a = tf;
            return tf;
        }
    }

    /**
     * Creates a styled TextView with given text, size factor, and color.
     */
    public static TextView g(Context context, String str, float f, int i) {
        TextView textView = new TextView(context);
        textView.setText(str);
        Typeface tf = f(context);
        textView.setTypeface(tf);
        textView.setTextColor(i);
        float m = m(context);
        float textSize = f * m;
        float f4 = f * 1.08f;
        textView.setTextSize(0, f3);
        textView.setIncludeFontPadding(true);
        return textView;
    }

    /**
     * Creates an info text view with padding.
     */
    public static void h(Context context, LinearLayout linearLayout, String str) {
        float f = m(context) * 0.4f;
        int i = -0x464a54;
        TextView textView = g(context, str, f, i);
        float m = m(context);
        textView.setLineSpacing(0, m * 1.15f);
        float f2 = m * 0.12f;
        textView.setPadding(Math.round(f2), Math.round(f2), Math.round(f2), Math.round(f2));
        linearLayout.addView(textView);
    }

    /**
     * Creates a vertical LinearLayout.
     */
    public static LinearLayout i(Context context) {
        LinearLayout linearLayout = new LinearLayout(context);
        linearLayout.setOrientation(1);
        linearLayout.setGravity(0x10);
        return linearLayout;
    }

    /**
     * Creates a GradientDrawable with given color and corner radius.
     */
    public static GradientDrawable j(int i, float f) {
        GradientDrawable gradientDrawable = new GradientDrawable();
        gradientDrawable.setColor(i);
        gradientDrawable.setCornerRadius(f);
        return gradientDrawable;
    }

    /**
     * Creates a LayerDrawable with two gradient layers.
     */
    public static LayerDrawable k(Context context, int i, float f) {
        float m = m(context);
        float f2 = m * 0.088f;
        float f3 = m * 0.118f;
        LayerDrawable layerDrawable = new LayerDrawable(new android.graphics.drawable.Drawable[2]);
        GradientDrawable gradientDrawable = j(i, f2);
        int inset = Math.round(f2);
        layerDrawable.setLayerInset(0, inset, inset, inset, inset);
        GradientDrawable gradientDrawable2 = j(i, f3);
        layerDrawable.setLayerInset(1, inset, inset, inset, inset);
        return layerDrawable;
    }

    /**
     * Returns min screen dimension divided by 16.
     */
    public static float m(Context context) {
        android.util.DisplayMetrics dm = context.getResources().getDisplayMetrics();
        int min = Math.min(dm.widthPixels, dm.heightPixels);
        return min / 16.0f;
    }
}
