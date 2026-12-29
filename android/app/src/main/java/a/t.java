package a;

import android.view.View;
import android.widget.TextView;

public final class t implements View.OnClickListener {

        public final /* synthetic */ int f16a;
    public final /* synthetic */ int[] b;
    public final /* synthetic */ String[] c;
    public final /* synthetic */ TextView d;
    public final /* synthetic */ z e;

    public /* synthetic */ t(int[] iArr, String[] strArr, TextView textView, z zVar, int i) {
        this.f16a = i;
        this.b = iArr;
        this.c = strArr;
        this.d = textView;
        this.e = zVar;
    }

    @Override // android.view.View.OnClickListener
    public final void onClick(View view) {
        int i = this.f16a;
        z zVar = this.e;
        TextView textView = this.d;
        String[] strArr = this.c;
        int[] iArr = this.b;
        switch (i) {
            case 0:
                int length = (iArr[0] + 1) % strArr.length;
                iArr[0] = length;
                textView.setText(strArr[length]);
                zVar.a(iArr[0]);
                break;
            default:
                int length2 = ((iArr[0] + strArr.length) - 1) % strArr.length;
                iArr[0] = length2;
                textView.setText(strArr[length2]);
                zVar.a(iArr[0]);
                break;
        }
    }
}
