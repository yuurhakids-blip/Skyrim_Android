package com.bestrim.skyrim.a;

import android.content.Context;
import android.util.DisplayMetrics;
import android.view.ContextThemeWrapper;
import android.view.MotionEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ScrollView;

public final class h extends FrameLayout {
    public static final String[] e = {"Layout", "Look", "Gyro", "Controls"};
    public static int f = 0;
    
    public final n a;
    public final g b;
    public final LinearLayout c;
    public ScrollView d;

    public h(ContextThemeWrapper context, n n, g g) {
        super(context);
        this.a = n;
        this.b = g;
        
        setVisibility(View.GONE);
        setClickable(false);
        
        this.c = new LinearLayout(context);
        this.c.setOrientation(LinearLayout.VERTICAL);
        this.c.setClickable(true);
        
        FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(
            a0.e(context, 380.0f), ViewGroup.LayoutParams.WRAP_CONTENT);
        addView(this.c, params);
    }

    public void a() {
        Context context = getContext();
        DisplayMetrics dm = context.getResources().getDisplayMetrics();
        float density = a0.m(context);
        
        int padding = Math.round(0.088f * density);
        int padding2 = Math.round(0.118f * density);
        
        int width = Math.max(
            a0.e(context, 340.0f),
            Math.round(dm.widthPixels * 0.46f)
        );
        width = Math.min(width, dm.widthPixels - Math.round(density));
        
        FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(width, ViewGroup.LayoutParams.MATCH_PARENT);
        params.gravity = 0x800033;
        
        int margin = Math.round(0.5f * density);
        int margin2 = Math.round(0.4f * density);
        params.setMargins(margin, margin2, margin, margin2);
        
        this.c.setLayoutParams(params);
        
        a0.k(context, -0xebede9, 0.176f * density * 1.6f);
        
        int padLeft = Math.round(0.55f * density);
        int padTop = Math.round(0.35f * density);
        int padRight = padLeft + padding;
        int padBottom = padTop + Math.round(0.2f * density) + padding2;
        this.c.setPadding(padLeft, padTop, padRight, padBottom);
        
        this.c.removeAllViews();
        
        LinearLayout titleLayout = a0.i(context);
        titleLayout.addView(a0.g(context, "Touch & look", 0.95f, -1));
        titleLayout.addView(a0.b(context, "Done", -0xd48cbc, -1, 1.05f, 
            new f(this, 0)), new LinearLayout.LayoutParams(
            Math.round(2.4f * density) + padding, -2, 1.0f));
        
        this.c.addView(titleLayout);
        
        View divider = new View(context);
        this.c.addView(divider, new LinearLayout.LayoutParams(1, 
            Math.round(0.2f * density)));
        
        String[] tabs = e;
        int currentTab = f;
        
        LinearLayout tabLayout = new LinearLayout(context);
        tabLayout.setOrientation(LinearLayout.HORIZONTAL);
        
        LinearLayout buttonLayout = a0.i(context);
        
        for (int i = 0; i < tabs.length; i++) {
            String tabName = tabs[i];
            int textColor = (i == currentTab) ? -0xe0d0c : -0x948b80;
            
            View tabButton = a0.g(context, tabName, 0.52f, textColor);
            tabButton.setGravity(0x11);
            
            if (i == currentTab) {
                android.graphics.drawable.LayerDrawable layer = new android.graphics.drawable.LayerDrawable(
                    new android.graphics.drawable.Drawable[] {
                        a0.j(-0xebe3da, 0.176f * density),
                        a0.j(-0x916938, 0.03f * density)
                    });
                layer.setLayerGravity(1, 0x57);
                layer.setLayerHeight(1, Math.max(2, Math.round(0.07f * density)));
                layer.setLayerInset(1, 0, Math.round(0.176f * density), 0, Math.round(0.176f * density));
                tabButton.setBackground(layer);
            }
            
            tabButton.setOnClickListener(new r(new d(this, i), i));
            
            buttonLayout.addView(tabButton, new LinearLayout.LayoutParams(
                0, Math.round(density), 1.0f));
        }
        
        tabLayout.addView(buttonLayout);
        
        View tabDivider = new View(context);
        tabDivider.setBackgroundColor(0x30ffffff);
        tabLayout.addView(tabDivider, new LinearLayout.LayoutParams(-1, 
            Math.max(1, a0.e(context, 0.6f))));
        
        this.c.addView(tabLayout);
        
        this.d = new ScrollView(context);
        this.d.setVerticalScrollBarEnabled(true);
        this.d.setPadding(0, Math.round(0.2f * density), 0, 0);
        this.d.setClipToPadding(false);
        
        LinearLayout contentLayout = new LinearLayout(context);
        contentLayout.setOrientation(LinearLayout.VERTICAL);
        
        this.d.addView(contentLayout, new FrameLayout.LayoutParams(-1, -2));
        
        this.c.addView(this.d, new LinearLayout.LayoutParams(-1, 0, 1.0f));
        
        int tab = f;
        
        if (tab == 0) {
            // Layout tab
            LinearLayout layout = a0.i(context);
            layout.setPadding(0, Math.round(0.1f * density), 0, 0);
            
            layout.addView(a0.b(context, "Edit layout", -0xd1a58c, -1, 1.15f, 
                new f(this, 0)), new LinearLayout.LayoutParams(0, -2, 1.0f));
            
            View spacer = new View(context);
            layout.addView(spacer, new LinearLayout.LayoutParams(
                Math.round(0.2f * density), 1));
            
            layout.addView(a0.b(context, "Reset layout", -0xe3ded6, -0xe0d0c, 1.15f, 
                new f(this, 4)), new LinearLayout.LayoutParams(0, -2, 1.0f));
            
            contentLayout.addView(layout);
            
            a0.h(context, contentLayout, "Drag a control to move it, pinch to resize, tap its box to turn it on or off. + adds any keyboard key.");
            
            a0.l(context, contentLayout, "Opacity", 0.05f, 1.0f, this.a.n, false, "%.0f%%", 100.0f, 
                new d(this, 0xe));
            
            a0.l(context, contentLayout, "Size (all controls)", 0.5f, 2.0f, this.a.o, false, "%.0f%%", 100.0f, 
                new d(this, 0xf));
            
            int[] gridSizes = {0x0, 0x8, 0xc, 0x10, 0x18, 0x20};
            int gridIndex = 0;
            for (int i = 0; i < gridSizes.length; i++) {
                if (gridSizes[i] == this.a.H) {
                    gridIndex = i;
                    break;
                }
            }
            
            a0.d(context, contentLayout, "Snap to grid", 
                new String[] {"Off", "Fine", "Small", "Medium", "Large", "Extra large"}, 
                gridIndex, new e(this, gridSizes, 1));
            
            a0.c(context, contentLayout, "Button icons", this.a.C, new d(this, 0x10));
            a0.c(context, contentLayout, "Contextual visibility", this.a.D, new d(this, 0x11));
            a0.c(context, contentLayout, "Button names under icon", this.a.E, new d(this, 0));
            a0.c(context, contentLayout, "Colour tint", this.a.F, new d(this, 1));
            
        } else if (tab == 1) {
            // Look tab
            LinearLayout lookLayout = new LinearLayout(context);
            lookLayout.setOrientation(LinearLayout.VERTICAL);
            
            a0.d(context, contentLayout, "Right-hand look", 
                new String[] {"Swipe", "Right stick"}, 
                (this.a.g == 1) ? 1 : 0, new e(this, lookLayout, 0));
            
            a0.c(context, contentLayout, "Allow camera movement on touch-button", this.a.G, new d(this, 2));
            
            a0.l(context, contentLayout, "Look sensitivity", 0.1f, 5.0f, this.a.a, false, "%.2fx", 1.0f, 
                new d(this, 0x8));
            
            contentLayout.addView(lookLayout);
            
            View swipeOnly = a0.g(context, "SWIPE ONLY".toUpperCase(java.util.Locale.US), 0.36f, -0x6b665f);
            swipeOnly.setLetterSpacing(0.04f);
            swipeOnly.setPadding(
                Math.round(0.12f * density),
                Math.round(0.22f * density),
                0,
                Math.round(0.08f * density)
            );
            lookLayout.addView(swipeOnly);
            
            a0.l(context, contentLayout, "Vertical sensitivity", 0.2f, 2.0f, this.a.b, false, "%.0f%%", 100.0f, 
                new d(this, 4));
            
            a0.l(context, contentLayout, "Smoothing", 0.0f, 30.0f, this.a.c, false, "%.0f ms", 1.0f, 
                new d(this, 5));
            
            lookLayout.setVisibility((this.a.g == 1) ? View.GONE : View.VISIBLE);
            
        } else if (tab == 2) {
            // Gyro tab
            a0.d(context, contentLayout, "Gyro aim", 
                new String[] {"Off", "Always", "While touching"}, 
                Math.min(2, Math.max(0, this.a.h)), new d(this, 8));
            
            a0.l(context, contentLayout, "Gyro sensitivity", 0.2f, 4.0f, this.a.i, false, "%.2fx", 1.0f, 
                new d(this, 7));
            
            a0.c(context, contentLayout, "Invert gyro left/right", this.a.j, new d(this, 8));
            a0.c(context, contentLayout, "Invert gyro up/down", this.a.k, new d(this, 9));
            
        } else if (tab == 3) {
            // Controls tab
            a0.c(context, contentLayout, "Vibrate on press", this.a.v, new d(this, 0xa));
            a0.c(context, contentLayout, "Hide controls while a controller is connected", this.a.x, new d(this, 0xb));
            a0.c(context, contentLayout, "Direct touch (mouse mode)", this.a.directTouch, new d(this, 0x12));
            
            a0.h(context, contentLayout, "Tap = click, hold+move = drag. Press BACK to reopen this panel.");
            
            int fpsIndex = 0;
            if (this.a.I) {
                fpsIndex = this.a.J ? 2 : 1;
            }
            
            a0.d(context, contentLayout, "FPS counter", 
                new String[] {"Off", "Enabled", "Full"}, 
                fpsIndex, new d(this, 0xc));
            
            LinearLayout keyboardRow = a0.a(context, contentLayout, "On-screen keyboard");
            v keyboardSwitch = new v(context, 1);
            keyboardSwitch.setClickable(false);
            keyboardRow.addView(keyboardSwitch, new LinearLayout.LayoutParams(
                Math.round(density), -1));
            keyboardRow.setOnClickListener(new f(this, 1));
            
            a0.h(context, contentLayout, "Move or resize the FPS counter in Edit layout.");
            
            LinearLayout resetLayout = a0.i(context);
            resetLayout.setPadding(0, Math.round(0.1f * density), 0, 0);
            
            resetLayout.addView(a0.b(context, "Reset everything", -0xe3ded6, -0x196992, 1.05f, 
                new f(this, 2)), new LinearLayout.LayoutParams(0, -2, 0.55f));
            
            View spacer = new View(context);
            resetLayout.addView(spacer, new LinearLayout.LayoutParams(0, 1, 0.45f));
            
            contentLayout.addView(resetLayout);
        }
        
        // Bottom section
        View bottomDivider = new View(context);
        bottomDivider.setBackgroundColor(0x1fffffff);
        this.c.addView(bottomDivider, new LinearLayout.LayoutParams(-1, 
            Math.max(1, a0.e(context, 0.6f))));
        
        View bottomText = a0.g(context, "The right side of the screen stays live: swipe there to feel a change.", 
            0.4f, -0x6b665f);
        bottomText.setPadding(
            Math.round(0.176f * density),
            Math.round(0.3f * density),
            0,
            Math.round(0.1f * density)
        );
        this.c.addView(bottomText);
    }

    @Override
    public boolean onTouchEvent(MotionEvent event) {
        return false;
    }
}