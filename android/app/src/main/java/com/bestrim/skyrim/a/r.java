package com.bestrim.skyrim.a;

import android.view.View;

/**
 * Click listener r - delegates to z.a(int).
 * Reference smali: a/r.smali (La/r)
 */
public final class r implements View.OnClickListener {
    public final z a;
    public final int b;

    public r(z zVar, int i) {
        this.a = zVar;
        this.b = i;
    }

    @Override
    public void onClick(View view) {
        this.a.a(this.b);
    }
}
