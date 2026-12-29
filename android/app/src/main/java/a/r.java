package a;

import android.view.View;

public final class r implements View.OnClickListener {

        public final /* synthetic */ z f14a;
    public final /* synthetic */ int b;

    public r(d dVar, int i) {
        this.f14a = dVar;
        this.b = i;
    }

    @Override // android.view.View.OnClickListener
    public final void onClick(View view) {
        this.f14a.a(this.b);
    }
}
