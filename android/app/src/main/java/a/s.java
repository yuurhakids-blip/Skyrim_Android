package a;

import android.view.View;

public final class s implements View.OnClickListener {

        public final /* synthetic */ x f15a;
    public final /* synthetic */ w b;

    public s(x xVar, d dVar) {
        this.f15a = xVar;
        this.b = dVar;
    }

    @Override // android.view.View.OnClickListener
    public final void onClick(View view) throws Throwable {
        x xVar = this.f15a;
        xVar.f19a = !xVar.f19a;
        xVar.invalidate();
        boolean z = xVar.f19a;
        d dVar = (d) this.b;
        int i = dVar.f2a;
        h hVar = dVar.b;
        switch (i) {
            case 0:
                hVar.f5a.E = z;
                hVar.b.onSettingsChanged();
                break;
            case 1:
                hVar.f5a.F = z;
                hVar.b.onSettingsChanged();
                break;
            case 2:
                hVar.f5a.G = z;
                hVar.b.onSettingsChanged();
                break;
            case 8:
                hVar.f5a.j = z;
                hVar.b.onSettingsChanged();
                break;
            case 9:
                hVar.f5a.k = z;
                hVar.b.onSettingsChanged();
                break;
            case 10:
                hVar.f5a.v = z;
                hVar.b.onSettingsChanged();
                break;
            case 11:
                hVar.f5a.x = z;
                hVar.b.onSettingsChanged();
                break;
            case 16:
                hVar.f5a.C = z;
                hVar.b.onSettingsChanged();
                break;
            case 18:
                n nVar = hVar.f5a;
                nVar.directTouch = z;
                nVar.c();
                hVar.b.onSettingsChanged();
                break;
            default:
                hVar.f5a.D = z;
                hVar.b.onSettingsChanged();
                break;
        }
    }
}
