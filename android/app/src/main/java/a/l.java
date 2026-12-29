package a;

import android.view.SurfaceHolder;
import com.bestrim.skyrim.SkyrimActivity;

public final class l implements SurfaceHolder.Callback {

        public final /* synthetic */ SkyrimActivity f9a;

    public l(SkyrimActivity skyrimActivity) {
        this.f9a = skyrimActivity;
    }

    @Override // android.view.SurfaceHolder.Callback
    public final void surfaceChanged(SurfaceHolder surfaceHolder, int i, int i2, int i3) {
        this.f9a.refit(surfaceHolder, i2, i3);
    }

    @Override // android.view.SurfaceHolder.Callback
    public final void surfaceCreated(SurfaceHolder surfaceHolder) {
        this.f9a.refit(surfaceHolder, 0, 0);
    }

    @Override // android.view.SurfaceHolder.Callback
    public final void surfaceDestroyed(SurfaceHolder surfaceHolder) {
    }
}
