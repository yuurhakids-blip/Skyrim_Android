package a;

import android.content.Context;
import android.graphics.drawable.Drawable;
import android.graphics.drawable.LayerDrawable;
import android.util.DisplayMetrics;
import android.view.ContextThemeWrapper;
import android.view.MotionEvent;
import android.view.View;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import java.util.Locale;

public final class h extends FrameLayout {
    public static final String[] e = {"Layout", "Look", "Gyro", "Controls"};
    public static int f = 0;

        public final n f5a;
    public final g b;
    public final LinearLayout c;
    public ScrollView d;

    public h(ContextThemeWrapper contextThemeWrapper, n nVar, g gVar) {
        super(contextThemeWrapper);
        this.f5a = nVar;
        this.b = gVar;
        setVisibility(8);
        setClickable(false);
        LinearLayout linearLayout = new LinearLayout(contextThemeWrapper);
        this.c = linearLayout;
        linearLayout.setOrientation(1);
        linearLayout.setClickable(true);
        addView(linearLayout, new FrameLayout.LayoutParams(a0.e(contextThemeWrapper, 380.0f), -1));
    }

    /* JADX WARN: Multi-variable type inference failed */
    /* JADX WARN: Type inference failed for: r10v0, types: [android.view.View, android.view.ViewGroup, android.widget.LinearLayout] */
    /* JADX WARN: Type inference failed for: r10v7, types: [android.widget.LinearLayout] */
    /* JADX WARN: Type inference failed for: r15v1, types: [android.view.View, android.view.ViewGroup, android.widget.LinearLayout] */
    /* JADX WARN: Type inference failed for: r1v17, types: [android.widget.ScrollView] */
    /* JADX WARN: Type inference failed for: r2v46, types: [android.view.ViewGroup] */
    /* JADX WARN: Type inference failed for: r31v0 */
    /* JADX WARN: Type inference failed for: r31v1 */
    /* JADX WARN: Type inference failed for: r4v12, types: [android.view.View, android.view.ViewGroup, android.widget.LinearLayout] */
    /* JADX WARN: Type inference failed for: r5v5, types: [android.view.View, android.view.ViewGroup, android.widget.LinearLayout] */
    public final void a() {
        LinearLayout r31;
        int i;
        Context context = getContext();
        float fM = a0.m(context);
        int iRound = Math.round(0.088f * fM);
        int iRound2 = Math.round(0.118f * fM);
        DisplayMetrics displayMetrics = context.getResources().getDisplayMetrics();
        FrameLayout.LayoutParams layoutParams = new FrameLayout.LayoutParams(Math.min(Math.max(a0.e(context, 340.0f), Math.round(displayMetrics.widthPixels * 0.46f)), displayMetrics.widthPixels - Math.round(fM)), -1);
        layoutParams.gravity = 8388659;
        int iRound3 = Math.round(fM * 0.4f);
        layoutParams.setMargins(Math.round(0.5f * fM), iRound3, 0, iRound3);
        LinearLayout r10 = this.c;
        r10.setLayoutParams(layoutParams);
        r10.setBackground(a0.k(context, -15461865, a0.m(context) * 0.176f * 1.6f));
        int iRound4 = Math.round(fM * 0.55f);
        float f2 = fM * 0.2f;
        r10.setPadding(iRound4, Math.round(0.35f * fM), iRound4 + iRound, Math.round(f2) + iRound2);
        r10.removeAllViews();
        LinearLayout linearLayoutI = a0.i(context);
        linearLayoutI.addView(a0.g(context, "Touch & look", 0.95f, -1), new LinearLayout.LayoutParams(0, -2, 1.0f));
        linearLayoutI.addView(a0.b(context, "Done", -13929660, -1, 1.05f, new f(this, 0)), new LinearLayout.LayoutParams(Math.round(2.4f * fM) + iRound, -2));
        r10.addView(linearLayoutI);
        r10.addView(new View(context), new LinearLayout.LayoutParams(1, Math.round(f2)));
        String[] strArr = e;
        int i2 = f;
        d dVar = new d(this, 13);
        LinearLayout linearLayout = new LinearLayout(context);
        linearLayout.setOrientation(1);
        LinearLayout I = a0.i(context);
        float fM2 = a0.m(context);
        float fM3 = a0.m(context) * 0.176f;
        int i3 = 0;
        while (i3 < 4) {
            TextView textViewG = a0.g(context, strArr[i3], 0.52f, i3 == i2 ? -920844 : -9735040);
            textViewG.setGravity(17);
            if (i3 == i2) {
                float f3 = 0.03f * fM2;
                LayerDrawable layerDrawable = new LayerDrawable(new Drawable[]{a0.j(-15459290, fM3), a0.j(-9529656, f3)});
                layerDrawable.setLayerGravity(1, 87);
                layerDrawable.setLayerHeight(1, Math.max(2, Math.round(0.07f * fM2)));
                layerDrawable.setLayerInset(1, Math.round(fM3), 0, Math.round(fM3), Math.round(f3));
                textViewG.setBackground(layerDrawable);
            }
            textViewG.setOnClickListener(new r(dVar, i3));
            I.addView(textViewG, new LinearLayout.LayoutParams(0, Math.round(fM2 * 1.0f), 1.0f));
            i3++;
            strArr = strArr;
            i2 = i2;
        }
        linearLayout.addView(I);
        View view = new View(context);
        view.setBackgroundColor(822083583);
        linearLayout.addView(view, new LinearLayout.LayoutParams(-1, Math.max(1, a0.e(context, 0.6f))));
        r10.addView(linearLayout);
        ScrollView scrollView = new ScrollView(context);
        this.d = scrollView;
        scrollView.setVerticalScrollBarEnabled(true);
        this.d.setPadding(0, Math.round(f2), 0, 0);
        this.d.setClipToPadding(false);
        LinearLayout linearLayout2 = new LinearLayout(context);
        linearLayout2.setOrientation(1);
        this.d.addView(linearLayout2, new FrameLayout.LayoutParams(-1, -2));
        r10.addView(this.d, new LinearLayout.LayoutParams(-1, 0, 1.0f));
        int i4 = f;
        n nVar = this.f5a;
        if (i4 != 0) {
            if (i4 == 1) {
                LinearLayout linearLayout3 = new LinearLayout(context);
                linearLayout3.setOrientation(1);
                a0.d(context, linearLayout2, "Right-hand look", new String[]{"Swipe", "Right stick"}, nVar.g == 1 ? 1 : 0, new e(this, linearLayout3, 0));
                a0.c(context, linearLayout2, "Allow camera movement on touch-button", nVar.G, new d(this, 2));
                a0.l(context, linearLayout2, "Look sensitivity", 0.1f, 5.0f, nVar.f11a, true, "%.2fx", 1.0f, new d(this, 3));
                linearLayout2.addView(linearLayout3);
                TextView textViewG2 = a0.g(context, "Swipe only".toUpperCase(Locale.US), 0.36f, -7038559);
                textViewG2.setLetterSpacing(0.04f);
                float fM4 = a0.m(context);
                textViewG2.setPadding(Math.round(fM4 * 0.12f), Math.round(0.22f * fM4), 0, Math.round(fM4 * 0.08f));
                linearLayout3.addView(textViewG2);
                a0.l(context, linearLayout3, "Vertical sensitivity", 0.2f, 2.0f, nVar.b, false, "%.0f%%", 100.0f, new d(this, 4));
                a0.l(context, linearLayout3, "Smoothing", 0.0f, 30.0f, nVar.c, false, "%.0f ms", 1.0f, new d(this, 5));
                linearLayout3.setVisibility(nVar.g == 1 ? 8 : 0);
            } else if (i4 != 2) {
                float fM5 = a0.m(context);
                a0.c(context, linearLayout2, "Vibrate on press", nVar.v, new d(this, 10));
                a0.c(context, linearLayout2, "Hide controls while a controller is connected", nVar.x, new d(this, 11));
                a0.c(context, linearLayout2, "Direct touch (mouse mode)", nVar.directTouch, new d(this, 18));
                a0.h(context, linearLayout2, "Tap = click, hold+move = drag. Press BACK to reopen this panel.");
                a0.d(context, linearLayout2, "FPS counter", new String[]{"Off", "Enabled", "Full"}, nVar.I ? nVar.J ? 2 : 1 : 0, new d(this, 12));
                f fVar = new f(this, 1);
                LinearLayout linearLayoutA = a0.a(context, linearLayout2, "On-screen keyboard");
                v vVar = new v(context, 1);
                vVar.setClickable(false);
                linearLayoutA.addView(vVar, new LinearLayout.LayoutParams(Math.round(a0.m(context) * 0.6f), -1));
                linearLayoutA.setOnClickListener(fVar);
                a0.h(context, linearLayout2, "Move or resize the FPS counter in Edit layout.");
                LinearLayout linearLayoutI2 = a0.i(context);
                linearLayoutI2.setPadding(0, Math.round(fM5 * 0.1f), 0, 0);
                linearLayoutI2.addView(a0.b(context, "Reset everything", -14933718, -1665426, 1.05f, new f(this, 2)), new LinearLayout.LayoutParams(0, -2, 0.55f));
                linearLayoutI2.addView(new View(context), new LinearLayout.LayoutParams(0, 1, 0.45f));
                linearLayout2.addView(linearLayoutI2);
            } else {
                a0.d(context, linearLayout2, "Gyro aim", new String[]{"Off", "Always", "While touching"}, Math.max(0, Math.min(2, nVar.h)), new d(this, 6));
                a0.l(context, linearLayout2, "Gyro sensitivity", 0.2f, 4.0f, nVar.i, true, "%.2fx", 1.0f, new d(this, 7));
                a0.c(context, linearLayout2, "Invert gyro left/right", nVar.j, new d(this, 8));
                a0.c(context, linearLayout2, "Invert gyro up/down", nVar.k, new d(this, 9));
            }
            i = 1;
            r31 = r10;
        } else {
            r31 = r10;
            float fM6 = a0.m(context);
            LinearLayout linearLayoutI3 = a0.i(context);
            linearLayoutI3.setPadding(0, Math.round(fM6 * 0.1f), 0, 0);
            linearLayoutI3.addView(a0.b(context, "Edit layout", -13739404, -1, 1.15f, new f(this, 3)), new LinearLayout.LayoutParams(0, -2, 1.0f));
            linearLayoutI3.addView(new View(context), new LinearLayout.LayoutParams(Math.round(fM6 * 0.2f), 1));
            linearLayoutI3.addView(a0.b(context, "Reset layout", -14933718, -920844, 1.15f, new f(this, 4)), new LinearLayout.LayoutParams(0, -2, 1.0f));
            linearLayout2.addView(linearLayoutI3);
            a0.h(context, linearLayout2, "Drag a control to move it, pinch to resize, tap its box to turn it on or off. + adds any keyboard key.");
            a0.l(context, linearLayout2, "Opacity", 0.05f, 1.0f, nVar.n, false, "%.0f%%", 100.0f, new d(this, 14));
            a0.l(context, linearLayout2, "Size (all controls)", 0.5f, 2.0f, nVar.o, false, "%.0f%%", 100.0f, new d(this, 15));
            int[] iArr = {0, 8, 12, 16, 24, 32};
            int i5 = 0;
            for (int i6 = 0; i6 < 6; i6++) {
                if (iArr[i6] == nVar.H) {
                    i5 = i6;
                }
            }
            a0.d(context, linearLayout2, "Snap to grid", new String[]{"Off", "Fine", "Small", "Medium", "Large", "Extra large"}, i5, new e(this, iArr, 1));
            a0.c(context, linearLayout2, "Button icons", nVar.C, new d(this, 16));
            a0.c(context, linearLayout2, "Contextual visibility", nVar.D, new d(this, 17));
            a0.c(context, linearLayout2, "Button names under icon", nVar.E, new d(this, 0));
            i = 1;
            a0.c(context, linearLayout2, "Colour tint", nVar.F, new d(this, 1));
        }
        View view2 = new View(context);
        view2.setBackgroundColor(536870911);
        LinearLayout r2 = r31;
        r2.addView(view2, new LinearLayout.LayoutParams(-1, Math.max(i, a0.e(context, 0.6f))));
        TextView textViewG3 = a0.g(context, "The right side of the screen stays live: swipe there to feel a change.", 0.4f, -7038559);
        textViewG3.setPadding(Math.round(0.12f * fM), Math.round(0.3f * fM), 0, Math.round(fM * 0.1f));
        r2.addView(textViewG3);
    }

    @Override // android.view.View
    public final boolean onTouchEvent(MotionEvent motionEvent) {
        return false;
    }
}
