package com.bestrim.skyrim;

import android.app.Activity;
import android.app.ActivityManager;
import android.content.Context;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.util.Date;

/**
 * LaunchLog: per-step log output.
 * Reference smali: com.tj.skyrim.LaunchLog
 */
public final class LaunchLog {
    private static File sFile;
    private static File sFallback;

    private LaunchLog() {}

    public static void line(String s) {
        line("java", s);
    }

    public static void line(String tag, String s) {
        String entry = "[" + stamp(tag) + "] " + s + "\n";
        File f = sFile;
        if (f != null && write(f, entry, true)) return;
        File fb = sFallback;
        if (fb != null && !fb.equals(f)) {
            if (write(fb, entry, true)) {
                sFile = fb;
            }
        }
    }

    public static void boot(Activity act) {
        line("==== Skyrim Recompiled 0.60.4 (build 191) log: app process started ====");
        String cfgFolder = cfgFolder(act);
        java.util.ArrayList<File> list = new java.util.ArrayList<File>();
        if (cfgFolder != null) {
            File portDir = new File(cfgFolder, "port");
            File logFile = new File(portDir, "log.txt");
            list.add(logFile);
        }
        list.add(sFallback);
        File filesDirLog = new File(act.getFilesDir(), "log.txt");
        list.add(filesDirLog);
        StringBuilder sb = new StringBuilder();
        sb.append(stamp("boot"));
        sb.append("==== Skyrim Recompiled 0.60.4 (build 191) log: app process started ====\n");
        sFile = null;
        java.util.Iterator<File> it = list.iterator();
        while (it.hasNext()) {
            File lf = it.next();
            line(lf.getAbsolutePath());
        }
    }

    public static void fallback(Context ctx) {
        synchronized (LaunchLog.class) {
            if (sFallback == null) {
                sFallback = extFallback(ctx);
            }
        }
    }

    public static void open(String gameDir) {
        synchronized (LaunchLog.class) {
            if (gameDir == null) return;
            try {
                File portDir = new File(gameDir, "port");
                File logFile = new File(portDir, "log.txt");
                portDir.mkdirs();
                sFile = logFile;
            } catch (Throwable t) {}
        }
    }

    private static String cfgFolder(Context ctx) {
        try {
            BufferedReader br = new BufferedReader(new FileReader(
                    new File(ctx.getFilesDir(), "launcher.cfg")));
            try {
                String line;
                while ((line = br.readLine()) != null) {
                    if (line.startsWith("folder ")) {
                        String folder = line.substring(7).trim();
                        if (!folder.isEmpty()) return folder;
                    }
                }
            } finally {
                br.close();
            }
        } catch (Throwable t) {}
        return null;
    }

    private static File extFallback(Context ctx) {
        File ext = ctx.getExternalFilesDir(null);
        if (ext != null) return new File(ext, "log.txt");
        return new File(ctx.getFilesDir(), "log.txt");
    }

    private static String reason(int code) {
        switch (code) {
            case 1: return "the app exited itself";
            case 2: return "killed by a signal";
            case 3: return "killed for low memory";
            case 4: return "JAVA CRASH";
            case 5: return "NATIVE CRASH";
            case 6: return "NOT RESPONDING (ANR)";
            case 7: return "start-up failure";
            case 8: return "killed for low memory";
            case 9: return "killed by a signal";
            case 10: return "the app exited itself";
            default: return "reason code " + code;
        }
    }

    private static String stamp(String tag) {
        StringBuilder sb = new StringBuilder();
        sb.append("[").append(tag).append(" +");
        long now = android.os.SystemClock.elapsedRealtime();
        sb.append(now - T0).append("ms ");
        sb.append(Thread.currentThread().getName()).append("] ");
        return sb.toString();
    }

    private static boolean write(File f, String s, boolean append) {
        try {
            File parent = f.getParentFile();
            if (parent != null) parent.mkdirs();
            java.io.FileOutputStream out = new java.io.FileOutputStream(f, append);
            try {
                out.write(s.getBytes(java.nio.charset.StandardCharsets.UTF_8));
                out.flush();
                out.getFD().sync();
            } finally {
                out.close();
            }
            return true;
        } catch (Throwable t) {
            return false;
        }
    }

    private static long T0 = android.os.SystemClock.elapsedRealtime();
}
