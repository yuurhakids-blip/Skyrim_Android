package com.bestrim.skyrim;

import android.view.SurfaceHolder;

/**
 * SurfaceCallback.
 * Reference smali: com.tj.skyrim.l
 */
public final class l implements SurfaceHolder.Callback {
    private final SkyrimActivity act;
    public l(SkyrimActivity act) { this.act = act; }
    public void surfaceCreated(SurfaceHolder h) {}
    public void surfaceChanged(SurfaceHolder h, int fmt, int w, int h2) {
        act.refit(h, w, h2);
    }
    public void surfaceDestroyed(SurfaceHolder h) {}
}
