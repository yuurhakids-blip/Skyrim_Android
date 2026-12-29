package com.bestrim.skyrim.a;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.HashMap;

public final class m {
    public static String sGfxApi;
    
    public long a;
    public final long[] b;
    public final int[] c;
    public int d;
    public int e;
    public final long f;
    public final long g;
    public final HashMap h;

    public m() {
        this.b = new long[5];
        this.c = new int[5];
        
        long memTotal = 0;
        BufferedReader reader = null;
        try {
            reader = new BufferedReader(new FileReader("/proc/meminfo"));
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("MemTotal:")) {
                    memTotal = Long.parseLong(line.replaceAll("[^0-9]", ""));
                    break;
                }
            }
        } catch (Exception e) {
            // ignore
        } finally {
            if (reader != null) {
                try {
                    reader.close();
                } catch (Exception e) {
                    // ignore
                }
            }
        }
        this.f = memTotal * 1024L;
        
        long clkTck = 100;
        try {
            clkTck = android.system.Os.sysconf(android.system.OsConstants._SC_CLK_TCK);
        } catch (Exception e) {
            // ignore
        }
        this.g = clkTck;
        
        this.h = new HashMap();
    }

    public static String a(int i) {
        if (i >= 0) {
            return i + "%";
        }
        return "--";
    }

    public static String gfxApi(File file) {
        String defaultApi = "API  OpenGL ES 3.0";
        if (file != null) {
            File parent = file.getParentFile();
            if (parent != null) {
                File gfxFile = new File(parent, "gfx_active.txt");
                BufferedReader reader = null;
                try {
                    reader = new BufferedReader(new FileReader(gfxFile));
                    String line = reader.readLine();
                    reader.close();
                    if (line != null) {
                        return line;
                    }
                } catch (Exception e) {
                    // ignore
                }
            }
        }
        return defaultApi;
    }
}