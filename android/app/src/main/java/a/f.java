package a;

import android.view.View;
import java.util.ArrayList;

public final class f implements View.OnClickListener {

        public final /* synthetic */ int f4a;
    public final /* synthetic */ h b;

    public /* synthetic */ f(h hVar, int i) {
        this.f4a = i;
        this.b = hVar;
    }

    @Override // android.view.View.OnClickListener
    public final void onClick(View view) throws Throwable {
        int i = this.f4a;
        h hVar = this.b;
        switch (i) {
            case 0:
                if (hVar.getVisibility() == 0) {
                    hVar.setVisibility(8);
                    hVar.f5a.c();
                    hVar.b.onClosed();
                    break;
                }
                break;
            case 1:
                hVar.b.onKeyboard();
                break;
            case 2:
                n nVar = hVar.f5a;
                nVar.getClass();
                new ArrayList();
                nVar.f11a = 1.0f;
                nVar.b = 0.9f;
                nVar.c = 8.0f;
                nVar.d = 8.0f;
                nVar.e = 0.0f;
                nVar.f = false;
                nVar.g = 0;
                nVar.h = 0;
                nVar.i = 1.0f;
                nVar.j = false;
                nVar.k = false;
                nVar.n = 0.55f;
                nVar.o = 1.0f;
                nVar.p = false;
                nVar.q = 0.06f;
                nVar.r = 0.2f;
                nVar.s = 0.42f;
                nVar.t = false;
                nVar.u = false;
                nVar.v = true;
                nVar.w = 0.0f;
                nVar.x = true;
                nVar.y = false;
                nVar.z = false;
                nVar.A = false;
                nVar.B = true;
                nVar.C = true;
                nVar.H = 0;
                nVar.D = false;
                nVar.E = true;
                nVar.F = false;
                nVar.G = true;
                ArrayList arrayList = nVar.N;
                arrayList.clear();
                arrayList.addAll(a.b());
                nVar.c();
                g gVar = hVar.b;
                gVar.onResetLayout();
                gVar.onSettingsChanged();
                hVar.a();
                break;
            case 3:
                hVar.setVisibility(8);
                hVar.f5a.c();
                hVar.b.onEditLayout();
                break;
            default:
                hVar.b.onResetLayout();
                hVar.a();
                break;
        }
    }
}
