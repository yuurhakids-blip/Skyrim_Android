package com.bestrim.skyrim.a;

import android.view.View;

/**
 * Toggle switch click handler s.
 * Reference smali: a/s.smali (La/s)
 */
public final class s implements View.OnClickListener {
    public final x a;
    public final w b;

    public s(x xVar, w wVar) {
        this.a = xVar;
        this.b = wVar;
    }

    @Override
    public void onClick(View view) {
        x xVar = this.a;
        xVar.a = !xVar.a;
        this.a.invalidate();
        boolean z = this.a.a;
        d dVar = (d) this.b;
        int i = dVar.a;
        h hVar = dVar.b;
        switch (i) {
            case 0:
                n nVar = hVar.a;
                nVar.C = z;
                g gVar = hVar.b;
                gVar.onSettingsChanged();
                break;
            case 1:
                n nVar2 = hVar.a;
                nVar2.x = z;
                g gVar2 = hVar.b;
                gVar2.onSettingsChanged();
                break;
            case 2:
                // More cases...
                break;
        }
    }
}
