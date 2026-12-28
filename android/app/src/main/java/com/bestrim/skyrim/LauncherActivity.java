package com.bestrim.skyrim;

import android.app.NativeActivity;
import android.os.Bundle;

/* Minimal launcher activity matching skyrim_gfx-1.9.2b.apk:
 * extends android.app.NativeActivity so the system loads libmain.so
 * and the native side drives the launcher (folder picker, settings, play).
 */
public class LauncherActivity extends NativeActivity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        LaunchLog.boot(this);
        super.onCreate(savedInstanceState);
        LaunchLog.line("libmain.so loaded; native launcher starting");
    }

    @Override
    protected void onDestroy() {
        LaunchLog.line("launcher activity onDestroy (finishing " + isFinishing() + ")");
        super.onDestroy();
    }
}
