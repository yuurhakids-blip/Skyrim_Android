package com.bestrim.skyrim;

import android.view.View;

/**
 * B: Runnable used for deferred UI work.
 * Reference smali: com.tj.skyrim.b (fields: a:I b:View)
 */
public final class b implements Runnable {
    public final int a;
    public final View b;
    public b(View v, int code) { this.a = code; this.b = v; }
    public void run() {}
}
