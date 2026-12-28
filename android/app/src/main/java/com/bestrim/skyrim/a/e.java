package com.bestrim.skyrim.a;

import android.widget.LinearLayout;

/**
 * Dropdown callback handler e.
 * Reference smali: a/e.smali (La/e)
 * Implements z interface.
 */
public final class e implements z {
    public final int a;
    public final h b;
    public final Object c;

    public e(h hVar, Object obj, int i) {
        this.a = i;
        this.b = hVar;
        this.c = obj;
    }

    public void a(int i) {
        int i2 = this.a;
        h hVar = this.b;
        Object obj = this.c;
        switch (i2) {
            case 0:
                n nVar = hVar.a;
                nVar.g = i;
                LinearLayout linearLayout = (LinearLayout) obj;
                if (i != 0) {
                    linearLayout.setVisibility(8);
                } else {
                    linearLayout.setVisibility(0);
                }
                g gVar = hVar.b;
                // notification
                return;
            default:
                int[] iArr = (int[]) obj;
                int length = iArr.length;
                int index = i;
                if (index < 0) index = 0;
                if (index >= length) index = length - 1;
                n nVar2 = hVar.a;
                nVar2.h = i;
                break;
        }
    }
}
