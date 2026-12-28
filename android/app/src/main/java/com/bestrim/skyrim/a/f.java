package com.bestrim.skyrim.a;

import android.view.View;

/**
 * Edit layout button click handler f.
 * Reference smali: a/f.smali (La/f)
 * Implements View.OnClickListener.
 */
public final class f implements View.OnClickListener {
    public final int a;
    public final h b;

    public f(h hVar, int i) {
        this.a = i;
        this.b = hVar;
    }

    @Override
    public void onClick(View view) {
        int i = this.a;
        h hVar = this.b;
        switch (i) {
            case 0:
                view.setVisibility(8);
                n nVar = hVar.a;
                nVar.c();
                g gVar = hVar.b;
                gVar.onEditLayout();
                break;
            case 1:
                n nVar2 = hVar.a;
                nVar2.getClass();
                int i2 = 1;
                float f = 1.0f;
                nVar2.a = f;
                float f2 = 0.9f;
                nVar2.b = f2;
                float f3 = 8.0f;
                nVar2.c = f3;
                break;
        }
    }
}
