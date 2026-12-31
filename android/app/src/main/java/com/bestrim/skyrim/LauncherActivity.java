package com.bestrim.skyrim;

import android.app.NativeActivity;
import android.os.Bundle;

/* JADX INFO: loaded from: /data/data/com.termux/files/usr/tmp/opencode/apk_contents/classes.dex */
public class LauncherActivity extends NativeActivity {
    @Override // android.app.NativeActivity, android.app.Activity
    public void onCreate(Bundle bundle) {
        if (bundle == null) {
            LaunchLog.boot(this);
        } else {
            LaunchLog.fallback(this);
        }
        StringBuilder sb = new StringBuilder("launcher activity onCreate (");
        sb.append(bundle != null ? "re-created by Android" : "new");
        sb.append("): loading libmain.so");
        LaunchLog.line(sb.toString());
        try {
            super.onCreate(bundle);
            LaunchLog.line("libmain.so loaded; native launcher starting");
        } catch (Throwable th) {
            LaunchLog.line("LOADING THE NATIVE LAUNCHER FAILED: " + th);
            throw th;
        }
    }

    @Override // android.app.NativeActivity, android.app.Activity
    public void onDestroy() {
        LaunchLog.line("launcher activity onDestroy (finishing " + isFinishing() + ")");
        super.onDestroy();
    }
}
}
