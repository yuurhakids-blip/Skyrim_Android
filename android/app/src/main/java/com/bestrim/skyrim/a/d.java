package com.bestrim.skyrim.a;

/**
 * Settings callback handler d.
 * Reference smali: a/d.smali (La/d)
 * Implements w, y, z interfaces.
 */
public final class d implements w, y, z {
    public final int a;
    public final h b;

    public d(h hVar, int i) {
        this.a = i;
        this.b = hVar;
    }

    public void a(int i) {
        int i2 = this.a;
        h hVar = this.b;
        switch (i2) {
            case 0:
                n nVar = hVar.a;
                nVar.getClass();
                if (i != 0) {
                    nVar.I = true;
                } else {
                    nVar.I = false;
                }
                if (i != 2) {
                    n nVar2 = hVar.a;
                    nVar2.J = false;
                } else {
                    n nVar3 = hVar.a;
                    nVar3.J = true;
                }
                g gVar = hVar.b;
                // notification
                break;
        }
    }
}
