package com.bestrim.skyrim;

import android.app.ActivityManager;
import android.app.ApplicationExitInfo;
import android.content.Context;
import android.content.Intent;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Rect;
import android.graphics.RectF;
import android.hardware.input.InputManager;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.HandlerThread;
import android.os.SystemClock;
import android.util.DisplayMetrics;
import android.view.KeyEvent;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.widget.RelativeLayout;

import java.io.File;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.util.ArrayList;
import java.util.Date;
import java.util.List;

import org.libsdl.app.SDLActivity;

/**
 * SkyrimActivity: main game activity, mirrors skyrim_gfx-1.9.2b.apk
 * com.tj.skyrim.SkyrimActivity exactly (fields: cfg:n, look:a, overlay:c,
 * panel:h, shaders:i, viewW:I, viewH:I, fixedW:I, fixedH:I).
 */
public class SkyrimActivity extends SDLActivity implements SensorEventListener, com.bestrim.skyrim.a.g, p {

    /* ---- instance fields (mirror reference smali exactly) ---- */
    public n cfg;
    public int fixedH;
    public int fixedW;
    public a look;
    public c overlay;
    public h panel;
    public i shaders;
    public int viewH;
    public int viewW;

    /* ---- lifecycle ---- */
    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL2", "dxvk_d3d9", "main" };
    }

    @Override
    protected String[] getArguments() {
        String game = getIntent().getStringExtra("game");
        return game == null ? new String[0] : new String[] { game };
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        step("onCreate");

        logIntent();
        logMemory("at onCreate");
        step("reading why the previous run ended (port/last_exit.txt)");
        saveLastExit();

        step("window set-up (cutout, system bars)");
        windowTweaks();

        step("super.onCreate: SDL loads the libraries " + java.util.Arrays.toString(getLibraries()));
        super.onCreate(savedInstanceState);

        step("super.onCreate done: broken libraries " + SDLActivity.mBrokenLibraries
                + ", layout " + (SDLActivity.mLayout != null)
                + ", surface " + (SDLActivity.mSurface != null));

        if (SDLActivity.mBrokenLibraries) {
            step("STOP: the libraries did not load (SDL error dialog shown)");
            return;
        }

        if (SDLActivity.mLayout == null) {
            step("STOP: started without the launcher");
            finish();
            return;
        }

        String gameDir = gameDir();
        if (gameDir == null) {
            step("STOP: started without the launcher");
            finish();
            return;
        }

        step("native init (Native.init: hooks, signature check)");
        Native.c(gameDir);
        step("native init done");

        cfg = new n();
        look = new a(this, cfg);
        overlay = new c(this, cfg, look, this);
        panel = new h(this);
        shaders = new i(this);

        setupTouch(false);

        step("touch controls set up");

        ViewGroup layout = SDLActivity.mLayout;
        layout.addView(shaders, new RelativeLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        layout.addView(panel, new RelativeLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        panel.setVisibility(View.GONE);

        if (SDLActivity.mSurface != null) {
            SDLActivity.mSurface.setLayoutParams(
                    new RelativeLayout.LayoutParams(
                            ViewGroup.LayoutParams.MATCH_PARENT,
                            ViewGroup.LayoutParams.MATCH_PARENT));
            SDLActivity.mSurface.addOnLayoutChangeListener(new j(this));
            SurfaceHolder holder = SDLActivity.mSurface.getHolder();
            holder.addCallback(new l(this));
        }

        step("onCreate done; the game starts once the surface is ready, the window has focus and the activity is resumed");
    }

    @Override
    protected void onDestroy() {
        step("onDestroy (finishing " + isFinishing() + ")");
        super.onDestroy();
    }

    @Override
    protected void onPause() {
        step("onPause");

        if (shaders != null) {
            shaders.g = false;
            shaders.f.removeCallbacks(shaders.m);
        }
        Pad.g();

        if (overlay != null) {
            StringBuilder sb = new StringBuilder("touch: ");
            sb.append(overlay.a0);
            sb.append(" presses (taps held ");
            sb.append(overlay.a0 / 1000000L);
            sb.append(" ms), ");
            sb.append(overlay.s0);
            sb.append(" near-misses, ");
            sb.append(overlay.t0);
            sb.append(" palms ignored, ");
            sb.append(overlay.u0);
            sb.append(" cancelled gestures, menu joystick ");
            sb.append(overlay.v0);
            sb.append(", sprint-jumps ");
            sb.append(overlay.w0);
            Native.h(sb.toString());
            overlay.a0 = overlay.s0 = overlay.t0 = overlay.u0 = overlay.v0 = overlay.w0 = 0;
            overlay.b0 = true;
            overlay.D();
        }
        if (overlay != null && overlay.L != null) {
            overlay.L.unregisterInputDeviceListener(overlay);
        }
        if (overlay != null) {
            overlay.O.removeCallbacks(overlay.l0);
            overlay.O.removeCallbacks(overlay.q0);
        }

        if (look != null) {
            synchronized (look.d) {
                look.i = true;
                look.d.notify();
            }
            look.c(false);
        }
        synchronized (Pad.class) {
            Pad.h = Pad.g = Pad.f = Pad.e = Pad.d = Pad.c = Pad.b = 0;
            Pad.i = -1;
        }
        Pad.b();
        Pad.g();

        if (cfg != null) cfg.c();

        super.onPause();
    }

    @Override
    protected void onResume() {
        super.onResume();

        if (overlay != null) {
            overlay.b0 = false;
            overlay.D();
            if (overlay.L != null) {
                overlay.L.registerInputDeviceListener(overlay, null);
            }
            overlay.d();
            overlay.O.removeCallbacks(overlay.l0);
            m md = overlay.g0;
            md.a = 0L;
            md.d = md.e = 0;
            overlay.e.clear();
            if (overlay.d0) {
                overlay.O.post(overlay.q0);
            }
            overlay.O.removeCallbacks(overlay.q0);
            overlay.O.post(overlay.q0);
        }

        if (look != null) {
            look.a();
            synchronized (look.d) {
                if (look.i) {
                    // already running
                } else {
                    look.i = true;
                    look.j += 1;
                    look.h = look.g = look.f = look.e = 0.0f;
                }
            }
            Thread t = new Thread(look, "SkyLook");
            t.start();
            int sens = look.a.h;
            if (sens != 0 && look.i) {
                look.c(true);
            }
        }
        focusGame();

        if (shaders != null && !shaders.g) {
            shaders.g = true;
            shaders.f.post(shaders.m);
        }

        step("onResume");
    }

    @Override
    protected void onStart() {
        step("onStart");
        super.onStart();
    }

    @Override
    protected void onStop() {
        step("onStop");
        super.onStop();
    }

    @Override
    public void onTrimMemory(int level) {
        if (level == 0x14 /* TRIM_MEMORY_RUNNING_LOW */) {
            logMemory("onTrimMemory level " + level);
        }
        super.onTrimMemory(level);
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        step("window focus " + (hasFocus ? "gained" : "lost"));
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) {
            hideSystemBars();
            focusGame();
        }
    }

    @Override
    public void onLowMemory() {
        logMemory("onLowMemory");
        super.onLowMemory();
    }

    /* ---- SensorEventListener (unused stubs) ---- */
    @Override
    public void onSensorChanged(SensorEvent event) {}
    @Override
    public void onAccuracyChanged(Sensor sensor, int accuracy) {}

    /* ---- public UI callbacks (matched to reference) ---- */
    public void onEditLayout() {
        if (overlay != null) overlay.E(true);
    }

    public void onFpsToggled(boolean on) {
        if (cfg != null) { /* cfg.I = on; cfg.c(); */ }
    }

    public void onKeyboard() {
        toggleKeyboard();
    }

    public void onResetLayout() {
        if (cfg == null || overlay == null) return;
        // cfg.N.clear(); cfg.N.addAll(A.b()); cfg.n = 0.55f; cfg.o = 1.0f; cfg.c();
        a bind = overlay.f;
        overlay.f = bind;
        overlay.invalidate();
        overlay.e();
        overlay.invalidate();
        // cfg.c();
    }

    public void openSettings() {
        if (panel != null) {
            panel.buildSettingsUI();
            panel.a();
            panel.setVisibility(View.VISIBLE);
        }
    }

    public void setGamePaused(boolean paused) {
        Native.j(paused);
    }

    public void setOrientationBis(int a, int b, boolean c, String d) {
        setRequestedOrientation(6); // SCREEN_ORIENTATION_SENSOR_LANDSCAPE
    }

    public void toggleKeyboard() {
        Native.l();
    }

    /* ---- package-private helpers (accessed by j and l) ---- */
    void step(String msg) {
        LaunchLog.line(msg);
    }

    void refit(SurfaceHolder holder, int w, int h) {
        fitSurface(w, h);
    }

    private void fitSurface(int w, int h) {
        if (w <= 0 || h <= 0) return;
        SurfaceView sv = SDLActivity.mSurface;
        if (sv == null) return;
        if (w >= h) return;
        if (w != viewW || h != viewH) {
            viewW = w;
            viewH = h;
            int nativeW;
            Intent intent = getIntent();
            int bbH = intent.getIntExtra("bbH", 0);
            if (bbH <= 0) nativeW = 0x21c; // 540
            else nativeW = bbH;
            int uiNative = intent.getIntExtra("ui_native", 0);
            if (uiNative == 3) {
                nativeW = h;
            } else if (uiNative == 2) {
                nativeW *= 2;
            } else if (uiNative == 1) {
                nativeW = Math.round(nativeW * 1.5f);
            }
            nativeW = Math.min(nativeW, h);
            float scale = (float) w * nativeW / (float) h;
            int scaled = Math.round(scale);
            scaled = Math.max(3, scaled);
            scaled &= ~1;
            if (w > scaled) {
                h = nativeW;
                w = scaled;
            }
            if (w == fixedW && h == fixedH) return;
            fixedW = w;
            fixedH = h;
            sv.getHolder().setFixedSize(w, h);
        }
    }

    private void focusGame() {
        SurfaceView sv = SDLActivity.mSurface;
        if (sv == null) return;
        if (!gameNotForPad()) return;
        if (sv.hasFocus()) return;
        sv.requestFocus();
    }

    private String gameDir() {
        Intent intent = getIntent();
        return intent == null ? null : intent.getStringExtra("game");
    }

    private boolean gameNotForPad() {
        if (overlay == null || panel == null) return false;
        int panelVis = panel.getVisibility();
        boolean panelVisible = (panelVis != View.GONE);
        if (!panelVisible) return false;
        return overlay.h != 0;
    }

    private static boolean padEvent(int deviceId) {
        int mask = deviceId & 0x401;
        if (mask == 0x401) return true;
        if ((deviceId & 0x1000010) == 0x1000010) return true;
        return (deviceId & 0x201) == 0x201;
    }

    private boolean padKey(KeyEvent ev) {
        int deviceId = ev.getDeviceId();
        if (deviceId < 0) return false;
        int action = ev.getAction();
        if (action != KeyEvent.ACTION_UP) return false;
        int keyCode = ev.getKeyCode();
        if (keyCode != 4) return false; // KEYCODE_BACK
        int source = ev.getSource();
        if (!padEvent(source)) return false;
        return true;
    }

    private void setupTouch(boolean edit) {
        // Touch control setup; overlay created in onCreate
    }

    /* ---- private helpers ---- */
    private void logIntent() {
        Intent intent = getIntent();
        android.os.Bundle extras = intent == null ? null : intent.getExtras();
        if (extras == null) {
            step("intent: no extras");
            return;
        }
        StringBuilder sb = new StringBuilder("intent extras:");
        for (String key : extras.keySet()) {
            sb.append(' ').append(key).append('=').append(extras.get(key));
        }
        step(sb.toString());

        try {
            DisplayMetrics dm = new DisplayMetrics();
            getWindowManager().getDefaultDisplay().getRealMetrics(dm);
            StringBuilder sb2 = new StringBuilder("display ");
            sb2.append(dm.widthPixels).append('x').append(dm.heightPixels)
                    .append(" @").append(dm.densityDpi)
                    .append("dpi, rotation ");
            sb2.append(getWindowManager().getDefaultDisplay().getRotation());
            sb2.append(", multi-window ").append(isInMultiWindowMode());
            step(sb2.toString());
        } catch (Exception e) {
            step("display info failed: " + e);
        }
    }

    private void logMemory(String tag) {
        try {
            ActivityManager am = (ActivityManager) getSystemService(ACTIVITY_SERVICE);
            ActivityManager.MemoryInfo mi = new ActivityManager.MemoryInfo();
            am.getMemoryInfo(mi);
            Runtime rt = Runtime.getRuntime();
            long mb = 1L << 20;
            StringBuilder sb = new StringBuilder("memory ");
            sb.append(tag).append(": device ");
            sb.append(mi.totalMem / mb).append("MB, available ");
            sb.append(mi.availMem / mb).append("MB, low ");
            sb.append(mi.lowMemory).append(", app heap limit ");
            sb.append(am.getLargeMemoryClass()).append("MB, java heap used ");
            sb.append((rt.totalMemory() - rt.freeMemory()) / mb).append("MB, native heap ");
            sb.append(android.os.Debug.getNativeHeapAllocatedSize() / mb).append("MB");
            step(sb.toString());
        } catch (Exception e) {
            step("memory info failed: " + e);
        }
    }

    private void saveLastExit() {
        if (Build.VERSION.SDK_INT < 30) return;
        try {
            ActivityManager am = (ActivityManager) getSystemService(ACTIVITY_SERVICE);
            List<ApplicationExitInfo> list = am.getHistoricalProcessExitReasons(null, 0, 3);
            String game = getIntent().getStringExtra("game");
            File dir = game != null ? new File(game, "port") : null;
            if (dir != null) dir.mkdirs();
            if (list.isEmpty() || dir == null) return;
            File out = new File(dir, "last_exit.txt");
            try (FileWriter w = new FileWriter(out)) {
                for (ApplicationExitInfo ei : list) {
                    w.write(new Date(ei.getTimestamp()) + ": reason " + ei.getReason()
                            + " status " + ei.getStatus() + " importance " + ei.getImportance()
                            + " pss " + ei.getPss() / 1024 + "MB rss " + ei.getRss() / 1024 + "MB"
                            + " desc " + ei.getDescription() + "\n");
                }
                ActivityManager.MemoryInfo mi = new ActivityManager.MemoryInfo();
                am.getMemoryInfo(mi);
                w.write("device RAM " + mi.totalMem / (1 << 20) + "MB, available now "
                        + mi.availMem / (1 << 20) + "MB, low-memory threshold "
                        + mi.threshold / (1 << 20) + "MB\n");
            }
        } catch (Exception ignored) {}
    }

    private void installCrashLog() {
        Thread.UncaughtExceptionHandler def = Thread.getDefaultUncaughtExceptionHandler();
        final CrashHandler ch = new CrashHandler(this, def);
        Thread.setDefaultUncaughtExceptionHandler(ch);
    }

    private static final class CrashHandler implements Thread.UncaughtExceptionHandler {
        private final SkyrimActivity act;
        private final Thread.UncaughtExceptionHandler def;
        CrashHandler(SkyrimActivity act, Thread.UncaughtExceptionHandler def) {
            this.act = act; this.def = def;
        }
        public void uncaughtException(Thread t, Throwable e) {
            try {
                String gameDir = act.gameDir();
                if (gameDir != null) {
                    File dir = new File(gameDir, "port");
                    dir.mkdirs();
                    File f = new File(dir, "java_crash.txt");
                    try (FileWriter fw = new FileWriter(f);
                         PrintWriter pw = new PrintWriter(fw);
                         StringWriter sw = new StringWriter()) {
                        e.printStackTrace(pw);
                        fw.write(sw.toString());
                    }
                }
            } catch (Exception ignored) {}
            try {
                StringBuilder sb = new StringBuilder("UNCAUGHT JAVA EXCEPTION on thread ");
                sb.append(t.getName()).append(": ").append(e);
                sb.append(" (full stack in port/java_crash.txt)");
                LaunchLog.line(sb.toString());
            } catch (Exception ignored) {}
            if (def != null) def.uncaughtException(t, e);
        }
    }

    private void hideSystemBars() {
        try {
            Window w = getWindow();
            View decor = w.getDecorView();
            w.addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
            w.clearFlags(WindowManager.LayoutParams.FLAG_FORCE_NOT_FULLSCREEN);
            w.setNavigationBarColor(0);
            w.setStatusBarColor(0);
            int sdk = Build.VERSION.SDK_INT;
            if (sdk >= 30) {
                try {
                    w.setNavigationBarContrastEnforced(false);
                    w.setStatusBarContrastEnforced(false);
                    w.setNavigationBarDividerColor(0);
                    android.view.WindowInsetsController ic = w.getInsetsController();
                    if (ic != null) {
                        ic.hide(android.view.WindowInsets.Type.systemBars());
                    }
                } catch (NoSuchMethodError ignored) {}
            }
            decor.setSystemUiVisibility(0x1706);
        } catch (Exception ignored) {}
    }

    private void windowTweaks() {
        installCrashLog();
    }

    @Override
    public void onClosed() {
        /* gfx callback: view closed */
    }

    @Override
    public void onSettingsChanged() {
        /* gfx callback: settings changed */
    }
}
