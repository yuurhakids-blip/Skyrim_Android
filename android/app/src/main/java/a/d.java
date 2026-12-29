package a;

public final class d implements w, y, z {

        public final /* synthetic */ int f2a;
    public final /* synthetic */ h b;

    public /* synthetic */ d(h hVar, int i) {
        this.f2a = i;
        this.b = hVar;
    }

    @Override // a.z
    public final void a(int i) {
        int i2 = this.f2a;
        h hVar = this.b;
        switch (i2) {
            case 6:
                hVar.f5a.h = i;
                hVar.b.onSettingsChanged();
                break;
            case 12:
                n nVar = hVar.f5a;
                nVar.getClass();
                nVar.I = i > 0;
                if (i > 0) {
                    nVar.J = i == 2;
                }
                hVar.b.onSettingsChanged();
                break;
            default:
                if (i != h.f) {
                    h.f = i;
                    hVar.a();
                }
                break;
        }
    }
}
