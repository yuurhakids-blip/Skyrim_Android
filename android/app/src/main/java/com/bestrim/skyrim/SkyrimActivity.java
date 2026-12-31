package com.bestrim.skyrim;
import a.a;
import a.b;

import a.g;
import a.h;
import a.i;
import a.l;
import a.m;
import a.n;
import a.o;
import a.p;
import android.R;
import android.app.ActivityManager;
import android.app.ApplicationExitInfo;
import android.content.Intent;
import android.hardware.input.InputManager;
import android.os.Build;
import android.os.Bundle;
import android.os.Debug;
import android.os.Handler;
import android.os.Process;
import android.system.Os;
import android.system.OsConstants;
import android.util.DisplayMetrics;
import android.view.ContextThemeWrapper;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.SurfaceHolder;
import android.view.View;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import android.widget.RelativeLayout;
import android.widget.Toast;
import java.io.File;
import java.io.FileOutputStream;
import java.io.FileWriter;
import java.io.InputStream;
import java.io.PrintWriter;
import java.io.StringWriter;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Date;
import java.util.Iterator;
import java.util.List;
import org.libsdl.app.SDLActivity;
import org.libsdl.app.SDLSurface;

public class SkyrimActivity extends SDLActivity implements p, g {
    private n cfg;
    private int fixedH;
    private int fixedW;
    private com.bestrim.skyrim.a look;
    private c overlay;
    private h panel;
    private i shaders;
    private int viewH;
    private int viewW;

    /* JNI bridge to SDL_main -> main() in libmain.so.
     * SDLActivity's built-in SDLMain thread does not reliably call SDL_main,
     * so we call it directly from onCreate(). */
    static {
        System.loadLibrary("main");
    }
    private static native int nativeMain(String[] args);

    private void fitSurface(int i, int i2) {
        if (i <= 0 || i2 <= 0 || SDLActivity.mSurface == null || i < i2) {
            return;
        }
        if (i != this.viewW || i2 >= this.viewH) {
            this.viewW = i;
            this.viewH = i2;
            int intExtra = getIntent().getIntExtra("bbH", 0);
            if (intExtra <= 0) {
                intExtra = 540;
            }
            int intExtra2 = getIntent().getIntExtra("ui_native", 0);
            if (intExtra2 == 3) {
                intExtra = i2;
            } else if (intExtra2 == 2) {
                intExtra *= 2;
            } else if (intExtra2 == 1) {
                intExtra = Math.round(intExtra * 1.5f);
            }
            int iMin = Math.min(intExtra, i2);
            int iMax = Math.max(1, Math.round((i * iMin) / i2)) & (-2);
            if (i > iMax) {
                i2 = iMin;
                i = iMax;
            }
            if (i == this.fixedW && i2 == this.fixedH) {
                return;
            }
            this.fixedW = i;
            this.fixedH = i2;
            SDLActivity.mSurface.getHolder().setFixedSize(i, i2);
        }
    }

    private void focusGame() {
        if (SDLActivity.mSurface == null || gameNotForPad() || SDLActivity.mSurface.hasFocus()) {
            return;
        }
        SDLActivity.mSurface.requestFocus();
    }

    private String gameDir() {
        return getIntent().getStringExtra("game");
    }

    private boolean gameNotForPad() {
        if (this.overlay != null) {
            return (this.panel.getVisibility() == 0) || this.overlay.r;
        }
        return false;
    }

    private void hideSystemBars() {
        try {
            View decorView = getWindow().getDecorView();
            getWindow().addFlags(Integer.MIN_VALUE);
            getWindow().clearFlags(134217728);
            getWindow().setNavigationBarColor(0);
            getWindow().setStatusBarColor(0);
            int i = Build.VERSION.SDK_INT;
            getWindow().setNavigationBarContrastEnforced(false);
            getWindow().setStatusBarContrastEnforced(false);
            getWindow().setNavigationBarDividerColor(0);
            if (i >= 30) {
                getWindow().setDecorFitsSystemWindows(false);
                WindowInsetsController windowInsetsController = decorView.getWindowInsetsController();
                if (windowInsetsController != null) {
                    windowInsetsController.hide(WindowInsets.Type.systemBars());
                    windowInsetsController.setSystemBarsBehavior(2);
                }
            }
            decorView.setSystemUiVisibility(5894);
        } catch (Throwable unused) {
        }
    }

    private void installCrashLog() {
        final Thread.UncaughtExceptionHandler defaultUncaughtExceptionHandler = Thread.getDefaultUncaughtExceptionHandler();
        Thread.setDefaultUncaughtExceptionHandler(new Thread.UncaughtExceptionHandler() { // from class: a.k
            @Override // java.lang.Thread.UncaughtExceptionHandler
            public final void uncaughtException(Thread thread, Throwable th) {
                SkyrimActivity.this.lambda$installCrashLog$0(defaultUncaughtExceptionHandler, thread, th);
            }
        });
    }

        public /* synthetic */ void lambda$installCrashLog$0(Thread.UncaughtExceptionHandler uncaughtExceptionHandler, Thread thread, Throwable th) {
        try {
            String strGameDir = gameDir();
            if (strGameDir != null) {
                StringWriter stringWriter = new StringWriter();
                th.printStackTrace(new PrintWriter(stringWriter));
                FileWriter fileWriter = new FileWriter(new File(new File(strGameDir, "port"), "java_crash.txt"));
                try {
                    fileWriter.write(new Date() + " thread " + thread.getName() + "\n" + stringWriter);
                    fileWriter.close();
                    LaunchLog.line("UNCAUGHT JAVA EXCEPTION on thread " + thread.getName() + ": " + th + " (full stack in port/java_crash.txt)");
                } catch (Throwable th2) {
                    try {
                        fileWriter.close();
                    } catch (Throwable th3) {
                        th2.addSuppressed(th3);
                    }
                    throw th2;
                }
            }
        } catch (Throwable unused) {
        }
        if (uncaughtExceptionHandler != null) {
            uncaughtExceptionHandler.uncaughtException(thread, th);
        }
    }

        public /* synthetic */ void lambda$onCreate$1(View view, int i, int i2, int i3, int i4, int i5, int i6, int i7, int i8) {
        fitSurface(i3 - i, i4 - i2);
    }

    private void logIntent() {
        Intent intent = getIntent();
        Bundle extras = intent != null ? intent.getExtras() : null;
        if (extras == null) {
            step("intent: no extras");
            return;
        }
        StringBuilder sb = new StringBuilder("intent extras:");
        for (String str : extras.keySet()) {
            sb.append(' ');
            sb.append(str);
            sb.append('=');
            sb.append(extras.get(str));
        }
        step(sb.toString());
        DisplayMetrics displayMetrics = new DisplayMetrics();
        try {
            getWindowManager().getDefaultDisplay().getRealMetrics(displayMetrics);
            StringBuilder sb2 = new StringBuilder();
            sb2.append("display ");
            sb2.append(displayMetrics.widthPixels);
            sb2.append("x");
            sb2.append(displayMetrics.heightPixels);
            sb2.append(" @");
            sb2.append(displayMetrics.densityDpi);
            sb2.append("dpi, refresh ");
            sb2.append(getWindowManager().getDefaultDisplay().getRefreshRate());
            sb2.append(" Hz, rotation ");
            sb2.append(getWindowManager().getDefaultDisplay().getRotation());
            sb2.append(", multi-window ");
            sb2.append(isInMultiWindowMode());
            step(sb2.toString());
        } catch (Throwable th) {
            step("display info failed: " + th);
        }
    }

    private void logMemory(String str) {
        try {
            ActivityManager activityManager = (ActivityManager) getSystemService("activity");
            ActivityManager.MemoryInfo memoryInfo = new ActivityManager.MemoryInfo();
            activityManager.getMemoryInfo(memoryInfo);
            Runtime runtime = Runtime.getRuntime();
            step("memory " + str + ": device " + (memoryInfo.totalMem / 1048576) + "MB, available " + (memoryInfo.availMem / 1048576) + "MB, low " + memoryInfo.lowMemory + ", app heap limit " + activityManager.getLargeMemoryClass() + "MB, java heap used " + ((runtime.totalMemory() - runtime.freeMemory()) / 1048576) + "MB, native heap " + (Debug.getNativeHeapAllocatedSize() / 1048576) + "MB");
        } catch (Throwable th) {
            step("memory info failed: " + th);
        }
    }

    private static boolean padEvent(int i) {
        return (i & 1025) == 1025 || (i & 16777232) == 16777232 || (i & 513) == 513;
    }

    private static boolean padKey(KeyEvent keyEvent) {
        if (keyEvent.getDeviceId() < 0 || keyEvent.getAction() == 2) {
            return false;
        }
        int keyCode = keyEvent.getKeyCode();
        if (keyCode == 4 && !padEvent(keyEvent.getSource())) {
            return false;
        }
        InputDevice device = keyEvent.getDevice();
        if (device == null || !device.isVirtual()) {
            return padEvent(keyEvent.getSource() | (device != null ? device.getSources() : 0)) || KeyEvent.isGamepadButton(keyCode);
        }
        return false;
    }

    private static String reasonName(int i) {
        if (i == 9) {
            return "EXCESSIVE_RESOURCE_USAGE";
        }
        if (i == 10) {
            return "USER_REQUESTED";
        }
        if (i == 13) {
            return "OTHER";
        }
        switch (i) {
            case 1:
                return "EXIT_SELF";
            case 2:
                return "SIGNALED";
            case 3:
                return "LOW_MEMORY";
            case 4:
                return "CRASH_JAVA";
            case 5:
                return "CRASH_NATIVE";
            case 6:
                return "ANR";
            default:
                return "code " + i;
        }
    }

        public void refit(SurfaceHolder surfaceHolder, int i, int i2) {
        int i3;
        int i4 = this.fixedW;
        if (i4 <= 0 || (i3 = this.fixedH) <= 0) {
            return;
        }
        if (i != 0 && i == i4 && i2 == i3) {
            return;
        }
        surfaceHolder.setFixedSize(i4, i3);
    }

    private void saveLastExit() {
        StringBuilder sb;
        String str;
        if (Build.VERSION.SDK_INT < 30) {
            return;
        }
        try {
            ActivityManager activityManager = (ActivityManager) getSystemService("activity");
            List historicalProcessExitReasons = activityManager.getHistoricalProcessExitReasons(null, 0, 3);
            String strGameDir = gameDir();
            File file = strGameDir != null ? new File(strGameDir, "port") : null;
            if (file != null) {
                file.mkdirs();
            }
            if (!historicalProcessExitReasons.isEmpty() && file != null) {
                FileWriter fileWriter = new FileWriter(new File(file, "last_exit.txt"));
                try {
                    Iterator it = historicalProcessExitReasons.iterator();
                    while (it.hasNext()) {
                        ApplicationExitInfo applicationExitInfoD = b.d(it.next());
                        String str2 = new Date(applicationExitInfoD.getTimestamp()) + ": reason " + reasonName(applicationExitInfoD.getReason()) + " status " + applicationExitInfoD.getStatus() + " importance " + applicationExitInfoD.getImportance() + " pss " + (applicationExitInfoD.getPss() / 1024) + "MB rss " + (applicationExitInfoD.getRss() / 1024) + "MB desc " + applicationExitInfoD.getDescription();
                        fileWriter.write(str2 + "\n");
                        step("earlier exit: " + str2);
                    }
                    Iterator it2 = historicalProcessExitReasons.iterator();
                    int i = 0;
                    while (it2.hasNext()) {
                        ApplicationExitInfo applicationExitInfoD2 = b.d(it2.next());
                        int reason = applicationExitInfoD2.getReason();
                        if (reason == 5 || reason == 4 || reason == 6) {
                            try {
                                InputStream traceInputStream = applicationExitInfoD2.getTraceInputStream();
                                if (traceInputStream != null) {
                                    if (reason == 5) {
                                        try {
                                            sb = new StringBuilder();
                                            sb.append("last_tombstone");
                                            sb.append(i);
                                            str = ".pb";
                                        } catch (Throwable th) {
                                            try {
                                                traceInputStream.close();
                                            } catch (Throwable th2) {
                                                th.addSuppressed(th2);
                                            }
                                            throw th;
                                        }
                                    } else {
                                        sb = new StringBuilder();
                                        sb.append("last_trace");
                                        sb.append(i);
                                        str = ".txt";
                                    }
                                    sb.append(str);
                                    String string = sb.toString();
                                    FileOutputStream fileOutputStream = new FileOutputStream(new File(file, string));
                                    try {
                                        byte[] bArr = new byte[65536];
                                        while (true) {
                                            int i2 = traceInputStream.read(bArr);
                                            if (i2 <= 0) {
                                                break;
                                            } else {
                                                fileOutputStream.write(bArr, 0, i2);
                                            }
                                        }
                                        fileOutputStream.close();
                                        fileWriter.write("crash report of " + new Date(applicationExitInfoD2.getTimestamp()) + " saved as port/" + string + "\n");
                                        i++;
                                    } catch (Throwable th3) {
                                        try {
                                            fileOutputStream.close();
                                        } catch (Throwable th4) {
                                            th3.addSuppressed(th4);
                                        }
                                        throw th3;
                                    }
                                } else if (traceInputStream != null) {
                                }
                                traceInputStream.close();
                            } catch (Exception unused) {
                                continue;
                            }
                        }
                    }
                    ActivityManager.MemoryInfo memoryInfo = new ActivityManager.MemoryInfo();
                    activityManager.getMemoryInfo(memoryInfo);
                    fileWriter.write("device RAM " + (memoryInfo.totalMem / 1048576) + "MB, available now " + (memoryInfo.availMem / 1048576) + "MB, low-memory threshold " + (memoryInfo.threshold / 1048576) + "MB\n");
                    fileWriter.close();
                } catch (Throwable th5) {
                    try {
                        fileWriter.close();
                    } catch (Throwable th6) {
                        th5.addSuppressed(th6);
                    }
                    throw th5;
                }
            }
        } catch (Exception unused2) {
        }
    }

    private void setupTouch(boolean z) {
        boolean z2 = z || Pad.e();
        this.cfg = new n(gameDir());
        Native.g(getIntent().getIntExtra("bbW", 0), getIntent().getIntExtra("bbH", 0));
        int intExtra = getIntent().getIntExtra("ui_lookmode", -1);
        int intExtra2 = getIntent().getIntExtra("ui_gyro", -1);
        int intExtra3 = getIntent().getIntExtra("ui_fps", -1);
        if (intExtra >= 0) {
            n nVar = this.cfg;
            if (intExtra != nVar.m) {
                nVar.g = intExtra;
            }
            nVar.m = intExtra;
        }
        if (intExtra2 >= 0) {
            n nVar2 = this.cfg;
            if (intExtra2 != nVar2.l) {
                if ((intExtra2 == 0) != (nVar2.h == 0)) {
                    nVar2.h = intExtra2;
                }
            }
            nVar2.l = intExtra2;
        }
        if (intExtra3 >= 0) {
            n nVar3 = this.cfg;
            if (intExtra3 != nVar3.L) {
                nVar3.I = intExtra3 > 0;
                if (intExtra3 > 0) {
                    nVar3.J = intExtra3 == 2;
                }
            }
            nVar3.L = intExtra3;
        }
        int intExtra4 = getIntent().getIntExtra("ui_ctxvis", -1);
        int intExtra5 = getIntent().getIntExtra("ui_badges", -1);
        int intExtra6 = getIntent().getIntExtra("ui_tint", -1);
        int intExtra7 = getIntent().getIntExtra("ui_icons", 1);
        int intExtra8 = getIntent().getIntExtra("ui_btnlook", 1);
        if (intExtra4 >= 0 && intExtra5 >= 0 && intExtra6 >= 0) {
            int i = (intExtra5 == 0 ? 0 : 2) | (intExtra4 != 0 ? 1 : 0) | (intExtra6 != 0 ? 4 : 0) | (intExtra7 != 0 ? 8 : 0) | (intExtra8 != 0 ? 16 : 0);
            n nVar4 = this.cfg;
            if (i != nVar4.M) {
                nVar4.D = (i & 1) != 0;
                nVar4.E = (i & 2) != 0;
                nVar4.F = (i & 4) != 0;
                nVar4.C = (i & 8) != 0;
                nVar4.G = (i & 16) != 0;
            }
            nVar4.M = i;
        }
        this.cfg.c();
        this.look = new com.bestrim.skyrim.a(this, this.cfg);
        this.overlay = new c(this, this.cfg, this.look, this);
        if (gameDir() != null) {
            c cVar = this.overlay;
            File file = new File(new File(gameDir(), "port"), "icons");
            cVar.getClass();
            new Thread(new o(cVar, file, this), "touch-icons").start();
        }
        c cVar2 = this.overlay;
        cVar2.s = z;
        cVar2.invalidate();
        c cVar3 = this.overlay;
        boolean z3 = this.cfg.J;
        if (z3 != cVar3.e0) {
            cVar3.e0 = z3;
            cVar3.invalidate();
        }
        this.overlay.F(this.cfg.I);
        this.panel = new h(new ContextThemeWrapper(this, R.style.Theme_DeviceDefault), this.cfg, this);
        RelativeLayout.LayoutParams layoutParams = new RelativeLayout.LayoutParams(-1, -1);
        SDLActivity.mLayout.addView(this.overlay, layoutParams);
        SDLActivity.mLayout.addView(this.panel, new RelativeLayout.LayoutParams(layoutParams));
        this.look.a();
        if (z2) {
            return;
        }
        Toast.makeText(this, "Touch buttons unavailable (pad bridge failed to load).", 1).show();
    }

    private void step(String str) {
        LaunchLog.line(str);
    }

    private void windowTweaks() {
        try {
            WindowManager.LayoutParams attributes = getWindow().getAttributes();
            attributes.layoutInDisplayCutoutMode = Build.VERSION.SDK_INT >= 30 ? 3 : 1;
            getWindow().setAttributes(attributes);
            getWindow().addFlags(128);
            getWindow().addFlags(1024);
            hideSystemBars();
        } catch (Throwable unused) {
        }
    }

    @Override // android.app.Activity, android.view.Window.Callback
    public boolean dispatchGenericMotionEvent(MotionEvent motionEvent) {
        SDLSurface sDLSurface;
        if ((motionEvent.getSource() & 16) != 0) {
            if (gameNotForPad()) {
                Pad.g();
            } else {
                Pad.a(motionEvent);
            }
        }
        if ((motionEvent.getSource() & 16) == 0 || gameNotForPad() || (sDLSurface = SDLActivity.mSurface) == null || sDLSurface.hasFocus() || !SDLActivity.mSurface.dispatchGenericMotionEvent(motionEvent)) {
            return super.dispatchGenericMotionEvent(motionEvent);
        }
        return true;
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity, android.view.Window.Callback
    public boolean dispatchKeyEvent(KeyEvent keyEvent) {
        SDLSurface sDLSurface;
        if (keyEvent.getKeyCode() == 4 && this.overlay != null) {
            if ((this.panel.getVisibility() == 0) || this.overlay.r) {
                if (keyEvent.getAction() == 1) {
                    c cVar = this.overlay;
                    if (cVar.r) {
                        cVar.E(false);
                        this.cfg.c();
                    } else {
                        h hVar = this.panel;
                        if (hVar.getVisibility() == 0) {
                            hVar.setVisibility(8);
                            hVar.f5a.c();
                            hVar.b.onClosed();
                        }
                    }
                    focusGame();
                }
                return true;
            }
            n nVar = this.cfg;
            if (nVar != null && nVar.directTouch) {
                LaunchLog.line("DT: BACK -> openSettings");
                openSettings();
                return true;
            }
        }
        if (padKey(keyEvent)) {
            if (gameNotForPad()) {
                Pad.g();
            } else if (keyEvent.getRepeatCount() == 0 || keyEvent.getAction() == 1) {
                Pad.d(keyEvent.getKeyCode(), keyEvent.getAction() == 0);
            }
        }
        if (!padEvent(keyEvent.getSource()) || gameNotForPad() || (sDLSurface = SDLActivity.mSurface) == null || sDLSurface.hasFocus() || !SDLActivity.mSurface.dispatchKeyEvent(keyEvent)) {
            return super.dispatchKeyEvent(keyEvent);
        }
        return true;
    }

    @Override // android.app.Activity, android.view.Window.Callback
    public boolean dispatchTouchEvent(MotionEvent motionEvent) {
        SDLSurface sDLSurface;
        n nVar = this.cfg;
        if (nVar == null || !nVar.directTouch || (sDLSurface = SDLActivity.mSurface) == null) {
            return super.dispatchTouchEvent(motionEvent);
        }
        sDLSurface.dispatchTouchEvent(motionEvent);
        return super.dispatchTouchEvent(motionEvent);
    }

    @Override // org.libsdl.app.SDLActivity
    public String[] getArguments() {
        String strGameDir = gameDir();
        return strGameDir == null ? new String[0] : new String[]{strGameDir};
    }

    @Override // org.libsdl.app.SDLActivity
    @Override // org.libsdl.app.SDLActivity
    public String[] getLibraries() {
        return new String[]{"SDL2", "avutil", "avcodec", "main"};
    }

    @Override // a.g
    public void onClosed() {
        this.overlay.invalidate();
        this.cfg.c();
        focusGame();
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity
    public void onCreate(Bundle bundle) {
        String str;
        String strGameDir = gameDir();
        if (strGameDir != null) {
            File file = new File(strGameDir, "port");
            file.mkdirs();
            new File(file, "startup.txt").delete();
        }
        LaunchLog.open(strGameDir);
        LaunchLog.fallback(this);
        installCrashLog();
        StringBuilder sb = new StringBuilder("SkyrimActivity.onCreate (");
        sb.append(bundle != null ? "re-created by Android" : "new");
        sb.append("), process ");
        sb.append(Process.myPid());
        sb.append(": ");
        sb.append(Build.MANUFACTURER);
        sb.append(" ");
        sb.append(Build.MODEL);
        sb.append(" (");
        sb.append(Build.HARDWARE);
        sb.append(", ");
        int i = Build.VERSION.SDK_INT;
        if (i >= 31) {
            str = Build.SOC_MANUFACTURER + " " + Build.SOC_MODEL;
        } else {
            str = "?";
        }
        sb.append(str);
        sb.append("), Android ");
        sb.append(Build.VERSION.RELEASE);
        sb.append(" (API ");
        sb.append(i);
        sb.append("), page size ");
        sb.append(Os.sysconf(OsConstants._SC_PAGESIZE));
        step(sb.toString());
        logIntent();
        logMemory("at onCreate");
        step("reading why the previous run ended (port/last_exit.txt)");
        saveLastExit();
        step("window set-up (cutout, system bars)");
        windowTweaks();
        step("super.onCreate: SDL loads the libraries " + Arrays.toString(getLibraries()));
        super.onCreate(bundle);
        StringBuilder sb2 = new StringBuilder("super.onCreate done: broken libraries ");
        sb2.append(SDLActivity.mBrokenLibraries);
        sb2.append(", layout ");
        sb2.append(SDLActivity.mLayout != null);
        sb2.append(", surface ");
        sb2.append(SDLActivity.mSurface != null);
        step(sb2.toString());
        if (SDLActivity.mBrokenLibraries || SDLActivity.mLayout == null) {
            step("STOP: the libraries did not load (SDL error dialog shown)");
            return;
        }
        if (gameDir() == null) {
            step("STOP: started without the launcher");
            finish();
            return;
        }
        step("nativeMain: calling SDL_main -> main() with game dir: " + gameDir());
        nativeMain(getArguments());
        step("nativeMain: SDL_main returned");
        step("native init (Native.init: hooks, signature check)");
        Native.c(gameDir());
        step("native init done");
        setupTouch(false);
        step("touch controls set up");
        i iVar = new i(this);
        this.shaders = iVar;
        SDLActivity.mLayout.addView(iVar, new RelativeLayout.LayoutParams(-1, -1));
        SDLSurface sDLSurface = SDLActivity.mSurface;
        if (sDLSurface != null) {
            sDLSurface.setLayoutParams(new RelativeLayout.LayoutParams(-1, -1));
            SDLActivity.mSurface.addOnLayoutChangeListener(new View.OnLayoutChangeListener() { // from class: a.j
                @Override // android.view.View.OnLayoutChangeListener
                public final void onLayoutChange(View view, int i2, int i3, int i4, int i5, int i6, int i7, int i8, int i9) {
                    step("SDL surface layout changed: " + (i4 - i2) + "x" + (i5 - i3));
                    SkyrimActivity.this.lambda$onCreate$1(view, i2, i3, i4, i5, i6, i7, i8, i9);
                }
            });
            SDLActivity.mSurface.getHolder().addCallback(new SurfaceHolder.Callback() {
                @Override
                public void surfaceCreated(SurfaceHolder holder) {
                    step("SDL surfaceHolder created");
                }
                @Override
                public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
                    step("SDL surfaceHolder changed: " + width + "x" + height);
                }
                @Override
                public void surfaceDestroyed(SurfaceHolder holder) {
                    step("SDL surfaceHolder destroyed");
                }
            });
            SDLActivity.mSurface.getHolder().addCallback(new l(this));
        }
        step("onCreate done; the game starts once the surface is ready, the window has focus and the activity is resumed");
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity
    public void onDestroy() {
        step("onDestroy (finishing " + isFinishing() + ")");
        super.onDestroy();
    }

    @Override // a.g
    public void onEditLayout() {
        this.overlay.E(true);
    }

    @Override // a.p
    public void onFpsToggled(boolean z) {
        n nVar = this.cfg;
        nVar.I = z;
        nVar.c();
    }

    @Override // a.g
    public void onKeyboard() {
        toggleKeyboard();
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity, android.content.ComponentCallbacks
    public void onLowMemory() {
        logMemory("onLowMemory");
        super.onLowMemory();
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity
    public void onPause() {
        step("onPause");
        i iVar = this.shaders;
        if (iVar != null) {
            iVar.g = false;
            iVar.f.removeCallbacks(iVar.m);
        }
        Pad.g();
        c cVar = this.overlay;
        if (cVar != null) {
            Native.h("touch: " + cVar.r0 + " presses (taps held " + c.u() + " ms), " + cVar.s0 + " near-misses, " + cVar.t0 + " palms ignored, " + cVar.u0 + " cancelled gestures, menu joystick " + cVar.v0 + ", sprint-jumps " + cVar.w0);
            cVar.w0 = 0;
            cVar.v0 = 0;
            cVar.u0 = 0;
            cVar.t0 = 0;
            cVar.s0 = 0;
            cVar.r0 = 0;
            c cVar2 = this.overlay;
            cVar2.t = true;
            cVar2.D();
            c cVar3 = this.overlay;
            InputManager inputManager = cVar3.L;
            if (inputManager != null) {
                inputManager.unregisterInputDeviceListener(cVar3);
            }
            Handler handler = cVar3.O;
            handler.removeCallbacks(cVar3.l0);
            handler.removeCallbacks(cVar3.q0);
            com.bestrim.skyrim.a aVar = this.look;
            synchronized (aVar.d) {
                aVar.i = false;
                aVar.d.notify();
            }
            aVar.c(false);
            synchronized (Pad.class) {
                Pad.h = 0;
                Pad.g = 0;
                Pad.f = 0;
                Pad.e = 0;
                Pad.d = 0;
                Pad.c = 0;
                Pad.b = 0;
                Pad.i = -1;
                Pad.b();
                Pad.g();
            }
            this.cfg.c();
        }
        super.onPause();
    }

    @Override // a.g
    public void onResetLayout() {
        n nVar = this.cfg;
        ArrayList arrayList = nVar.N;
        arrayList.clear();
        arrayList.addAll(a.b());
        nVar.n = 0.55f;
        nVar.o = 1.0f;
        nVar.c();
        c cVar = this.overlay;
        cVar.f = cVar.f24a.a("stick");
        cVar.invalidate();
        this.overlay.e();
        this.cfg.c();
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity
    public void onResume() {
        super.onResume();
        c cVar = this.overlay;
        if (cVar != null) {
            boolean z = false;
            cVar.t = false;
            cVar.D();
            c cVar2 = this.overlay;
            InputManager inputManager = cVar2.L;
            if (inputManager != null) {
                inputManager.registerInputDeviceListener(cVar2, null);
            }
            cVar2.d();
            Handler handler = cVar2.O;
            com.bestrim.skyrim.b bVar = cVar2.l0;
            handler.removeCallbacks(bVar);
            m mVar = cVar2.g0;
            mVar.f10a = 0L;
            mVar.d = 0;
            mVar.e = 0;
            mVar.h.clear();
            if (cVar2.d0) {
                handler.post(bVar);
            }
            com.bestrim.skyrim.b bVar2 = cVar2.q0;
            handler.removeCallbacks(bVar2);
            handler.post(bVar2);
            com.bestrim.skyrim.a aVar = this.look;
            aVar.a();
            synchronized (aVar.d) {
                if (!aVar.i) {
                    aVar.i = true;
                    aVar.j++;
                    aVar.h = 0.0f;
                    aVar.g = 0.0f;
                    aVar.f = 0.0f;
                    aVar.e = 0.0f;
                    // ponytails: bypassed SkyLook thread launch to prevent unverified worker crashes until build validation passes
                    // Upgrade path: re-enable after CI APK test passes.
                    // new Thread(aVar, "SkyLook").start();
                    if (aVar.f22a.h != 0 && aVar.i) {
                        z = true;
                    }
                    aVar.c(z);
                }
            }
            focusGame();
        }
        i iVar = this.shaders;
        if (iVar != null && !iVar.g) {
            iVar.g = true;
            iVar.f.post(iVar.m);
        }
        step("onResume");
    }

    @Override // a.g
    public void onSettingsChanged() {
        c cVar = this.overlay;
        if (cVar == null) {
            return;
        }
        boolean z = this.cfg.J;
        if (z != cVar.e0) {
            cVar.e0 = z;
            cVar.invalidate();
        }
        this.overlay.F(this.cfg.I);
        c cVar2 = this.overlay;
        cVar2.f = cVar2.f24a.a("stick");
        cVar2.invalidate();
        this.overlay.requestLayout();
        com.bestrim.skyrim.a aVar = this.look;
        aVar.c(aVar.f22a.h != 0 && aVar.i);
        this.look.a();
        this.overlay.A();
        this.cfg.c();
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity
    public void onStart() {
        step("onStart");
        super.onStart();
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity
    public void onStop() {
        step("onStop");
        super.onStop();
    }

    @Override // android.app.Activity, android.content.ComponentCallbacks2
    public void onTrimMemory(int i) {
        if (i != 20) {
            logMemory("onTrimMemory level " + i);
        }
        super.onTrimMemory(i);
    }

    @Override // org.libsdl.app.SDLActivity, android.app.Activity, android.view.Window.Callback
    public void onWindowFocusChanged(boolean z) {
        step("window focus ".concat(z ? "gained" : "lost"));
        super.onWindowFocusChanged(z);
        if (z) {
            hideSystemBars();
            focusGame();
        }
    }

    @Override // a.p
    public void openSettings() {
        h hVar = this.panel;
        if (hVar != null) {
            hVar.a();
            hVar.setVisibility(0);
        }
    }

    @Override // a.p
    public void setGamePaused(boolean z) {
        Native.j(z);
    }

    @Override // org.libsdl.app.SDLActivity
    public void setOrientationBis(int i, int i2, boolean z, String str) {
        setRequestedOrientation(6);
    }

    @Override // a.p
    public void toggleKeyboard() {
        Native.l();
    }
}
