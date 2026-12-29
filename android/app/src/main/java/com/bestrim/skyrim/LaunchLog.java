package com.bestrim.skyrim;
import a.b;

import android.app.Activity;
import android.app.ActivityManager;
import android.app.ApplicationExitInfo;
import android.content.Context;
import android.os.Build;
import android.os.SystemClock;
import android.system.Os;
import android.system.OsConstants;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.FileReader;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Date;
import java.util.Iterator;
import java.util.List;

public final class LaunchLog {
    private static final long T0 = SystemClock.elapsedRealtime();
    private static File sFallback;
    private static File sFile;

    private LaunchLog() {
    }

    public static synchronized void boot(Activity activity) {
        String str;
        sFallback = extFallback(activity);
        String strCfgFolder = cfgFolder(activity);
        ArrayList<File> arrayList = new ArrayList();
        if (strCfgFolder != null) {
            arrayList.add(new File(new File(strCfgFolder, "port"), "log.txt"));
        }
        arrayList.add(sFallback);
        arrayList.add(new File(activity.getFilesDir(), "log.txt"));
        String str2 = stamp("boot") + "==== Skyrim Recompiled 0.60.4 (build 191) log: app process started ====\n";
        sFile = null;
        for (File file : arrayList) {
            new File(file.getParentFile(), "log_prev.txt").delete();
            if (write(file, str2, false)) {
                sFile = file;
                break;
            }
        }
        if (sFile == null) {
            return;
        }
        write(new File(activity.getFilesDir(), "log_path.txt"), sFile.getAbsolutePath() + "\n", false);
        StringBuilder sb = new StringBuilder();
        sb.append("log file: ");
        sb.append(sFile.getAbsolutePath());
        if (strCfgFolder == null) {
            str = " (no game folder chosen yet)";
        } else if (sFile.getAbsolutePath().startsWith(strCfgFolder)) {
            str = "";
        } else {
            str = " (game folder " + strCfgFolder + " could not be written)";
        }
        sb.append(str);
        line("boot", sb.toString());
        StringBuilder sb2 = new StringBuilder();
        sb2.append("device: ");
        sb2.append(Build.MANUFACTURER);
        sb2.append(" ");
        sb2.append(Build.MODEL);
        sb2.append(" (");
        sb2.append(Build.DEVICE);
        sb2.append("), SoC ");
        int i = Build.VERSION.SDK_INT;
        sb2.append(i >= 31 ? Build.SOC_MANUFACTURER + " " + Build.SOC_MODEL : Build.HARDWARE);
        sb2.append(", Android ");
        sb2.append(Build.VERSION.RELEASE);
        sb2.append(" (API ");
        sb2.append(i);
        sb2.append("), ABIs ");
        sb2.append(String.join(",", Build.SUPPORTED_ABIS));
        line("boot", sb2.toString());
        try {
            line("boot", "page size " + Os.sysconf(OsConstants._SC_PAGESIZE) + ", build " + Build.FINGERPRINT);
        } catch (Throwable unused) {
        }
        try {
            File file2 = new File(activity.getApplicationInfo().nativeLibraryDir, "libmain.so");
            StringBuilder sb3 = new StringBuilder();
            sb3.append("native libraries: ");
            sb3.append(activity.getApplicationInfo().nativeLibraryDir);
            sb3.append(" (libmain.so ");
            sb3.append(file2.exists() ? file2.length() + " bytes" : "MISSING");
            sb3.append(")");
            line("boot", sb3.toString());
            line("boot", "Java heap max " + (Runtime.getRuntime().maxMemory() >> 20) + " MB");
        } catch (Throwable unused2) {
        }
        lastExits(activity);
    }

    public static String cfgFolder(Context context) {
        String line;
        try {
            BufferedReader bufferedReader = new BufferedReader(new FileReader(new File(context.getFilesDir(), "launcher.cfg")));
            do {
                try {
                    line = bufferedReader.readLine();
                    if (line == null) {
                        bufferedReader.close();
                        return null;
                    }
                    return null;
                } catch (Throwable th) {
                    try {
                        bufferedReader.close();
                    } catch (Throwable th2) {
                        th.addSuppressed(th2);
                    }
                    throw th;
                }
            } while (!line.startsWith("folder "));
            String strTrim = line.substring(7).trim();
            if (strTrim.isEmpty()) {
                strTrim = null;
            }
            bufferedReader.close();
            return strTrim;
        } catch (Throwable unused) {
        }
    }

    private static File extFallback(Context context) {
        try {
            File externalFilesDir = context.getExternalFilesDir(null);
            if (externalFilesDir != null) {
                return new File(externalFilesDir, "log.txt");
            }
        } catch (Throwable unused) {
        }
        return new File(context.getFilesDir(), "log.txt");
    }

    public static synchronized void fallback(Context context) {
        if (sFallback == null) {
            sFallback = extFallback(context);
        }
    }

    private static void lastExits(Activity activity) {
        String str;
        if (Build.VERSION.SDK_INT < 30 || sFile == null) {
            return;
        }
        try {
            List historicalProcessExitReasons = ((ActivityManager) activity.getSystemService("activity")).getHistoricalProcessExitReasons(null, 0, 3);
            if (historicalProcessExitReasons != null && !historicalProcessExitReasons.isEmpty()) {
                Iterator it = historicalProcessExitReasons.iterator();
                int i = 0;
                while (it.hasNext()) {
                    ApplicationExitInfo applicationExitInfoD = b.d(it.next());
                    int reason = applicationExitInfoD.getReason();
                    StringBuilder sb = new StringBuilder();
                    sb.append("previous run ended ");
                    sb.append(new Date(applicationExitInfoD.getTimestamp()));
                    sb.append(": ");
                    sb.append(reason(reason));
                    sb.append(" (status/signal ");
                    sb.append(applicationExitInfoD.getStatus());
                    sb.append(", process ");
                    sb.append(applicationExitInfoD.getProcessName());
                    sb.append(", pid ");
                    sb.append(applicationExitInfoD.getPid());
                    sb.append(", rss ");
                    sb.append(applicationExitInfoD.getRss() >> 10);
                    sb.append(" MB");
                    if (applicationExitInfoD.getDescription() != null) {
                        str = ", " + applicationExitInfoD.getDescription();
                    } else {
                        str = "";
                    }
                    sb.append(str);
                    sb.append(")");
                    line("boot", sb.toString());
                    if (reason == 5 || reason == 4 || reason == 6) {
                        File parentFile = sFile.getParentFile();
                        StringBuilder sb2 = new StringBuilder();
                        sb2.append("last_crash_");
                        sb2.append(i);
                        sb2.append(reason == 5 ? ".pb" : ".txt");
                        File file = new File(parentFile, sb2.toString());
                        try {
                            InputStream traceInputStream = applicationExitInfoD.getTraceInputStream();
                            if (traceInputStream != null) {
                                try {
                                    FileOutputStream fileOutputStream = new FileOutputStream(file);
                                    try {
                                        byte[] bArr = new byte[65536];
                                        while (true) {
                                            int i2 = traceInputStream.read(bArr);
                                            if (i2 <= 0) {
                                                break;
                                            } else {
                                                fileOutputStream.write(bArr, 0, i2);
                                            }
                                            try {
                                                traceInputStream.close();
                                            } catch (Throwable th) {
                                                th.addSuppressed(th);
                                            }
                                            throw th;
                                        }
                                        fileOutputStream.close();
                                        line("boot", "  crash report saved as " + file.getAbsolutePath());
                                        i++;
                                    } catch (Throwable th2) {
                                        try {
                                            fileOutputStream.close();
                                        } catch (Throwable th3) {
                                            th2.addSuppressed(th3);
                                        }
                                        throw th2;
                                    }
                                } catch (Throwable th4) {
                                    traceInputStream.close();
                                    throw th4;
                                }
                            } else if (traceInputStream != null) {
                            }
                            traceInputStream.close();
                        } catch (Throwable th5) {
                            line("boot", "  crash report could not be saved: " + th5);
                        }
                    }
                }
                return;
            }
            line("boot", "previous runs: none recorded by Android");
        } catch (Throwable th6) {
            line("boot", "previous runs: could not be read (" + th6 + ")");
        }
    }

    public static synchronized void line(String str) {
        line("java", str);
    }

    public static synchronized void open(String str) {
        if (str == null) {
            return;
        }
        File file = new File(new File(str, "port"), "log.txt");
        file.getParentFile().mkdirs();
        sFile = file;
    }

    private static String reason(int i) {
        switch (i) {
            case 1:
                return "the app exited itself";
            case 2:
                return "killed by a signal";
            case 3:
                return "killed for low memory";
            case 4:
                return "JAVA CRASH";
            case 5:
                return "NATIVE CRASH";
            case 6:
                return "NOT RESPONDING (ANR)";
            case 7:
                return "start-up failure";
            case 8:
                return "killed after a permission change";
            case 9:
                return "killed for resource use";
            case 10:
                return "stopped by the user";
            case 11:
                return "force-stopped by the user";
            case 12:
                return "a dependency died";
            case 13:
                return "other (system)";
            default:
                return "reason code " + i;
        }
    }

    private static String stamp(String str) {
        return "[" + str + " +" + (SystemClock.elapsedRealtime() - T0) + "ms " + Thread.currentThread().getName() + "] ";
    }

    private static boolean write(File file, String str, boolean z) {
        try {
            File parentFile = file.getParentFile();
            if (parentFile != null) {
                parentFile.mkdirs();
            }
            FileOutputStream fileOutputStream = new FileOutputStream(file, z);
            try {
                fileOutputStream.write(str.getBytes(StandardCharsets.UTF_8));
                fileOutputStream.flush();
                try {
                    fileOutputStream.getFD().sync();
                } catch (Throwable unused) {
                }
                fileOutputStream.close();
                return true;
            } catch (Throwable th) {
                try {
                    fileOutputStream.close();
                } catch (Throwable th2) {
                    th.addSuppressed(th2);
                }
                throw th;
            }
        } catch (Throwable unused2) {
            return false;
        }
    }

    private static void line(String str, String str2) {
        File file;
        String str3;
        String str4 = stamp(str) + str2 + "\n";
        File file2 = sFile;
        if ((file2 != null && write(file2, str4, true)) || (file = sFallback) == null || file.equals(sFile)) {
            return;
        }
        if (sFile != null) {
            str3 = stamp(str) + "(could not write " + sFile + "; logging here instead)\n";
        } else {
            str3 = "";
        }
        if (write(sFallback, str3 + str4, true)) {
            sFile = sFallback;
        }
    }
}
