package a;

import android.widget.LinearLayout;

public final class e implements z {

        public final /* synthetic */ int f3a;
    public final /* synthetic */ h b;
    public final /* synthetic */ Object c;

    public /* synthetic */ e(h hVar, Object obj, int i) {
        this.f3a = i;
        this.b = hVar;
        this.c = obj;
    }

    @Override // a.z
    public final void a(int i) {
        int i2 = this.f3a;
        Object obj = this.c;
        h hVar = this.b;
        switch (i2) {
            case 0:
                hVar.f5a.g = i;
                ((LinearLayout) obj).setVisibility(i != 0 ? 8 : 0);
                hVar.b.onSettingsChanged();
                break;
            default:
                int[] iArr = (int[]) obj;
                hVar.f5a.H = iArr[Math.max(0, Math.min(i, iArr.length - 1))];
                hVar.b.onSettingsChanged();
                break;
        }
    }
}
