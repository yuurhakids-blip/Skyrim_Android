package com.bestrim.skyrim.a;

import android.view.View;
import android.widget.TextView;

/**
 * Dropdown value cycler t.
 * Reference smali: a/t.smali (La/t)
 */
public final class t implements View.OnClickListener {
    public final int a;
    public final int[] b;
    public final String[] c;
    public final TextView d;
    public final z e;

    public t(int i, int[] iArr, String[] strArr, TextView textView, z zVar) {
        this.a = i;
        this.b = iArr;
        this.c = strArr;
        this.d = textView;
        this.e = zVar;
    }

    @Override
    public void onClick(View view) {
        int i = this.a;
        z zVar = this.e;
        TextView textView = this.d;
        String[] strArr = this.c;
        int[] iArr = this.b;
        int i2 = iArr[i];
        i2++;
        i2 %= strArr.length;
        iArr[i] = i2;
        String str = strArr[i2];
        textView.setText(str);
        this.e.a(i2);
    }
}
