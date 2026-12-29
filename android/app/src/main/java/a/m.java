package a;

import android.system.Os;
import android.system.OsConstants;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.HashMap;

public final class m {
    public static String sGfxApi;

        public long f10a;
    public final long[] b = new long[5];
    public final int[] c = new int[5];
    public int d;
    public int e;
    public final long f;
    public final long g;
    public final HashMap h;

    public m() {
        long j = 0;
        long jSysconf;
        try {
            BufferedReader bufferedReader = new BufferedReader(new FileReader("/proc/meminfo"));
            while (true) {
                try {
                    String line = bufferedReader.readLine();
                    if (line == null) {
                        bufferedReader.close();
                        j = 0;
                        break;
                    }
                    if (line.startsWith("MemTotal:")) {
                        j = Long.parseLong(line.replaceAll("[^0-9]", "")) * 1024;
                        bufferedReader.close();
                        break;
                    }
                    j = 0;
                    break;
                } catch (Throwable th) {
                    try {
                        bufferedReader.close();
                    } catch (Throwable th2) {
                        th.addSuppressed(th2);
                    }
                    throw th;
                }
            }
        } catch (Throwable unused) {
        }
        this.f = j;
        try {
            jSysconf = Os.sysconf(OsConstants._SC_CLK_TCK);
        } catch (Throwable unused2) {
            jSysconf = 100;
        }
        this.g = jSysconf;
        this.h = new HashMap();
    }

    public static String a(int i) {
        if (i < 0) {
            return "--";
        }
        return i + "%";
    }

    public static String gfxApi(File file) {
        File parentFile;
        if (file != null && (parentFile = file.getParentFile()) != null) {
            try {
                BufferedReader bufferedReader = new BufferedReader(new FileReader(new File(parentFile, "gfx_active.txt")));
                String line = bufferedReader.readLine();
                bufferedReader.close();
                if (line != null) {
                    return line;
                }
            } catch (Exception e) {
            }
        }
        return "API  OpenGL ES 3.0";
    }
}
