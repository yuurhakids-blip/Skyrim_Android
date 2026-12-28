package com.bestrim.skyrim;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

/**
 * DriverTool: download/install driver packages.
 * Reference smali: com.tj.skyrim.DriverTool
 */
public final class DriverTool {
    public static final String BASE = "/data/user/0/com.bestrim.skyrim/files";
    public static final String CATALOG = "/data/user/0/com.bestrim.skyrim/files/skyrim_catalog.txt";
    public static final String DRV = "/data/user/0/com.bestrim.skyrim/files/skyrim_drivers";
    public static final String IMPORT = "/data/user/0/com.bestrim.skyrim/files/skyrim_import.txt";
    public static final String LOG = "/data/user/0/com.bestrim.skyrim/files/skyrim_drivers.log";
    public static final String STATUS = "/data/user/0/com.bestrim.skyrim/files/skyrim_status.txt";

    public DriverTool() {}

    public static String baseName(String path) {
        int idx = path.lastIndexOf('/');
        if (idx < 0) return path;
        return path.substring(idx + 1);
    }

    public static void copyFile(File src, File dst) throws IOException {
        FileInputStream in = new FileInputStream(src);
        FileOutputStream out = new FileOutputStream(dst);
        try {
            byte[] buf = new byte[0x4000];
            int n;
            while ((n = in.read(buf)) > 0) {
                out.write(buf, 0, n);
            }
        } finally {
            in.close();
            out.close();
        }
    }

    public static void deleteDir(String path) {
        File f = new File(path);
        if (!f.exists()) return;
        File[] files = f.listFiles();
        if (files != null) {
            for (int i = 0; i < files.length; i++) {
                if (files[i].isDirectory()) {
                    deleteDir(files[i].getAbsolutePath());
                } else {
                    files[i].delete();
                }
            }
        }
        f.delete();
    }

    public static boolean downloadAndInstall(String urlStr, String name) {
        try {
            setStatus("downloading " + name + "...");
            URL url = new URL(urlStr);
            HttpURLConnection conn = (HttpURLConnection) url.openConnection();
            conn.setConnectTimeout(0x4e20);
            conn.setReadTimeout(0xea60);
            conn.setRequestProperty("User-Agent", "SkyrimPort-DriverTool");
            conn.setInstanceFollowRedirects(true);
            int code = conn.getResponseCode();
            if (code != 200) {
                conn.disconnect();
                log("download " + urlStr + " HTTP " + code);
                setStatus("download failed HTTP " + code);
                return false;
            }
            boolean ok = extract(conn.getInputStream(), name);
            conn.getInputStream().close();
            conn.disconnect();
            if (ok) {
                setStatus("installed " + name);
            } else {
                setStatus("install failed: " + name);
            }
            return ok;
        } catch (Throwable t) {
            log("downloadAndInstall " + urlStr + " error: " + t);
            setStatus("download failed");
            return false;
        }
    }

    public static void ensureBase() {
        try {
            new File(BASE).mkdirs();
            new File(DRV).mkdirs();
        } catch (Throwable t) {}
    }

    public static boolean extract(InputStream in, String name) {
        String tmp = "/data/user/0/com.bestrim.skyrim/files/skyrim_drivers/." + name + ".tmp";
        try {
            ensureBase();
            deleteDir(tmp);
            File dir = new File(tmp);
            if (!dir.mkdirs()) {
                log("mkdir tmp failed " + tmp);
                return false;
            }
            ZipInputStream zin = new ZipInputStream(new java.io.BufferedInputStream(in));
            byte[] buf = new byte[0x4000];
            int nso = 0;
            boolean meta = false;
            ZipEntry entry;
            while ((entry = zin.getNextEntry()) != null) {
                if (entry.isDirectory()) continue;
                String entryName = baseName(entry.getName());
                if (entryName.length() == 0) continue;
                String lower = entryName.toLowerCase();
                boolean isSo = lower.endsWith(".so");
                boolean isMeta = lower.equals("meta.json");
                if (!isSo && !isMeta) continue;
                File outFile = new File(dir, entryName);
                FileOutputStream out = new FileOutputStream(outFile);
                int n;
                while ((n = zin.read(buf)) > 0) {
                    out.write(buf, 0, n);
                }
                out.close();
                if (isSo) nso++;
                if (isMeta) meta = true;
            }
            zin.close();
            if (!nso && !meta) {
                log("extract " + name + ": missing files nso=" + nso + " meta=" + meta);
                deleteDir(tmp);
                return false;
            }
            File targetDir = new File(DRV + "/" + name);
            deleteDir(targetDir.toString());
            File targetFile = new File(targetDir.toString());
            if (!dir.renameTo(targetFile)) {
                targetFile.mkdirs();
                File[] files = targetFile.listFiles();
                if (files != null) {
                    for (int i = 0; i < files.length; i++) {
                        copyFile(files[i], new File(targetFile, files[i].getName()));
                    }
                }
                deleteDir(tmp);
            }
            log("extract " + name + " ok nso=" + nso);
            return true;
        } catch (Throwable t) {
            log("extract " + name + " error: " + t);
            deleteDir(tmp);
            return false;
        }
    }

    public static void fetchCatalog() {
        setStatus("fetching driver list...");
    }

    public static void log(String msg) {
        android.util.Log.d("DriverTool", msg);
    }

    public static void setStatus(String status) {
        try {
            java.io.FileWriter w = new java.io.FileWriter(STATUS);
            w.write(status);
            w.close();
        } catch (Throwable t) {}
    }
}
