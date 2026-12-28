package com.bestrim.skyrim;

import android.view.View;

/**
 * LayoutChangeListener.
 * Reference smali: com.tj.skyrim.j (synthetic accessor for SkyrimActivity.refit)
 */
public final class j implements View.OnLayoutChangeListener {
    private final SkyrimActivity act;
    public j(SkyrimActivity act) { this.act = act; }
    public void onLayoutChange(View v, int l, int t, int r, int b) {
        act.refit(null, r - l, b - t);
    }
}
