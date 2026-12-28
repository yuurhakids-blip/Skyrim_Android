package com.bestrim.skyrim;

import android.content.Context;
import android.os.Handler;
import android.view.View;

/**
 * Shaders: shader compile progress view.
 * Reference smali: com.tj.skyrim.i (extends View)
 */
public final class i extends View {
    public final Handler f = new Handler();
    public boolean g;
    public Runnable m;
    public i(Context ctx) { super(ctx); this.m = new Runnable() { public void run() {} }; }
}
