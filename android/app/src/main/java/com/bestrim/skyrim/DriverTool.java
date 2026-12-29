package com.bestrim.skyrim;

import java.io.BufferedInputStream;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.HashSet;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import org.json.JSONArray;
import org.json.JSONObject;

public class DriverTool {
    static final String BASE = "/data/user/0/com.bestrim.skyrim/files";
    static final String CATALOG = "/data/user/0/com.bestrim.skyrim/files/skyrim_catalog.txt";
    static final String DRV = "/data/user/0/com.bestrim.skyrim/files/skyrim_drivers";
    static final String IMPORT = "/data/user/0/com.bestrim.skyrim/files/skyrim_import.txt";
    static final String LOG = "/data/user/0/com.bestrim.skyrim/files/skyrim_drivers.log";
    static final String STATUS = "/data/user/0/com.bestrim.skyrim/files/skyrim_status.txt";

    static void ensureBase() {
        try {
            new File(BASE).mkdirs();
            new File(DRV).mkdirs();
        } catch (Throwable th) {
        }
    }

    static void log(String str) {
        try {
            ensureBase();
            FileOutputStream fileOutputStream = new FileOutputStream(LOG, true);
            fileOutputStream.write((str + "\n").getBytes("UTF-8"));
            fileOutputStream.close();
        } catch (Throwable th) {
        }
    }

    static void setStatus(String str) {
        try {
            ensureBase();
            FileOutputStream fileOutputStream = new FileOutputStream(STATUS, false);
            fileOutputStream.write(str.getBytes("UTF-8"));
            fileOutputStream.close();
        } catch (Throwable th) {
        }
    }

    static String makeSlug(String str) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < str.length(); i++) {
            char cCharAt = str.charAt(i);
            if ((cCharAt >= 'a' && cCharAt <= 'z') || ((cCharAt >= 'A' && cCharAt <= 'Z') || ((cCharAt >= '0' && cCharAt <= '9') || cCharAt == '_' || cCharAt == '-'))) {
                sb.append(cCharAt);
            } else if (cCharAt == ' ' || cCharAt == '.') {
                sb.append('_');
            }
        }
        String string = sb.toString();
        if (string.length() > 48) {
            string = string.substring(0, 48);
        }
        return string.length() == 0 ? "driver" : string;
    }

    static String stripExt(String str) {
        int iLastIndexOf = str.lastIndexOf(46);
        return iLastIndexOf > 0 ? str.substring(0, iLastIndexOf) : str;
    }

    static String baseName(String str) {
        int iLastIndexOf = str.lastIndexOf(47);
        return iLastIndexOf >= 0 ? str.substring(iLastIndexOf + 1) : str;
    }

    static String httpGet(String str) throws Exception {
        HttpURLConnection httpURLConnection = (HttpURLConnection) new URL(str).openConnection();
        httpURLConnection.setConnectTimeout(15000);
        httpURLConnection.setReadTimeout(30000);
        httpURLConnection.setRequestProperty("User-Agent", "SkyrimPort-DriverTool");
        httpURLConnection.setRequestProperty("Accept", "application/vnd.github+json");
        httpURLConnection.setInstanceFollowRedirects(true);
        int responseCode = httpURLConnection.getResponseCode();
        if (responseCode != 200) {
            httpURLConnection.disconnect();
            throw new Exception("HTTP " + responseCode);
        }
        InputStream inputStream = httpURLConnection.getInputStream();
        ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
        byte[] bArr = new byte[8192];
        while (true) {
            int i = inputStream.read(bArr);
            if (i <= 0) {
                inputStream.close();
                httpURLConnection.disconnect();
                return new String(byteArrayOutputStream.toByteArray(), "UTF-8");
            }
            byteArrayOutputStream.write(bArr, 0, i);
        }
    }

    public static void fetchCatalog() {
        int i;
        setStatus("fetching driver list...");
        try {
            ensureBase();
            String[] strArr = {"K11MCH1/AdrenoToolsDrivers", "StevenMXZ/Adreno-Tools-Drivers", "AlexSanz0902/turnip-sd865-z"};
            String[] strArr2 = {"K11", "Steven", "AlexSanz"};
            StringBuilder sb = new StringBuilder();
            int i2 = 0;
            for (int i3 = 0; i3 < strArr.length; i3++) {
                try {
                    JSONArray jSONArray = new JSONArray(httpGet("https://api.github.com/repos/" + strArr[i3] + "/releases?per_page=30"));
                    int i4 = 0;
                    int i5 = 0;
                    int i6 = 0;
                    while (i6 < jSONArray.length() && i4 < 2 && i5 < 8) {
                        JSONArray jSONArrayOptJSONArray = jSONArray.getJSONObject(i6).optJSONArray("assets");
                        if (jSONArrayOptJSONArray == null) {
                            i = i4;
                        } else {
                            int i7 = 0;
                            for (int i8 = 0; i8 < jSONArrayOptJSONArray.length() && i5 < 8; i8++) {
                                JSONObject jSONObject = jSONArrayOptJSONArray.getJSONObject(i8);
                                String strOptString = jSONObject.optString("name", "");
                                String strOptString2 = jSONObject.optString("browser_download_url", "");
                                if (strOptString.length() != 0 && strOptString2.length() != 0) {
                                    String lowerCase = strOptString.toLowerCase();
                                    if ((lowerCase.endsWith(".zip") || lowerCase.endsWith(".adpkg")) && (lowerCase.indexOf("turnip") >= 0 || strArr2[i3].equals("AlexSanz"))) {
                                        sb.append(makeSlug(strArr2[i3] + "_" + stripExt(strOptString))).append('\t').append("[" + strArr2[i3] + "] " + strOptString).append('\t').append(strOptString2).append('\n');
                                        i5++;
                                        i7++;
                                        i2++;
                                    }
                                }
                            }
                            i = i7 > 0 ? i4 + 1 : i4;
                        }
                        i6++;
                        i4 = i;
                    }
                } catch (Throwable th) {
                    log("fetchCatalog " + strArr[i3] + " failed: " + th.toString());
                }
            }
            FileOutputStream fileOutputStream = new FileOutputStream(CATALOG, false);
            fileOutputStream.write(sb.toString().getBytes("UTF-8"));
            fileOutputStream.close();
            setStatus(i2 > 0 ? "driver list ready (" + i2 + ")" : "driver list empty");
        } catch (Throwable th2) {
            log("fetchCatalog error: " + th2.toString());
            setStatus("driver list failed");
        }
    }

    public static void scanImport() {
        try {
            ensureBase();
            String[] strArr = {"/storage/emulated/0/Download", "/storage/emulated/0", "/storage/emulated/0/Documents", "/storage/emulated/0/games/Skyrim", "/storage/emulated/0/games/Skyrim/port", "/storage/emulated/0/Android/data/com.bestrim.skyrim/files"};
            StringBuilder sb = new StringBuilder();
            HashSet hashSet = new HashSet();
            int i = 0;
            for (int i2 = 0; i2 < strArr.length && i < 40; i2++) {
                File[] fileArrListFiles = new File(strArr[i2]).listFiles();
                if (fileArrListFiles != null) {
                    for (int i3 = 0; i3 < fileArrListFiles.length && i < 40; i3++) {
                        File file = fileArrListFiles[i3];
                        if (file.isFile()) {
                            String name = file.getName();
                            String lowerCase = name.toLowerCase();
                            if ((lowerCase.endsWith(".zip") || lowerCase.endsWith(".adpkg")) && file.length() >= 200000) {
                                String absolutePath = file.getAbsolutePath();
                                if (!hashSet.contains(absolutePath)) {
                                    hashSet.add(absolutePath);
                                    String strMakeSlug = makeSlug("imp_" + stripExt(name));
                                    if (hashSet.contains("slug:" + strMakeSlug)) {
                                        strMakeSlug = strMakeSlug + "_" + String.valueOf(i);
                                    }
                                    hashSet.add("slug:" + strMakeSlug);
                                    sb.append(strMakeSlug).append('\t').append(name).append('\t').append(absolutePath).append('\n');
                                    i++;
                                }
                            }
                        }
                    }
                }
            }
            log("scanImport found " + i);
            FileOutputStream fileOutputStream = new FileOutputStream(IMPORT, false);
            fileOutputStream.write(sb.toString().getBytes("UTF-8"));
            fileOutputStream.close();
        } catch (Throwable th) {
            log("scanImport error: " + th.toString());
        }
    }

    static void deleteDir(String str) {
        File file = new File(str);
        if (file.exists()) {
            File[] fileArrListFiles = file.listFiles();
            if (fileArrListFiles != null) {
                for (int i = 0; i < fileArrListFiles.length; i++) {
                    if (fileArrListFiles[i].isDirectory()) {
                        deleteDir(fileArrListFiles[i].getAbsolutePath());
                    } else {
                        fileArrListFiles[i].delete();
                    }
                }
            }
            file.delete();
        }
    }

    static void copyFile(File file, File file2) throws Exception {
        FileInputStream fileInputStream = new FileInputStream(file);
        FileOutputStream fileOutputStream = new FileOutputStream(file2);
        byte[] bArr = new byte[16384];
        while (true) {
            int i = fileInputStream.read(bArr);
            if (i <= 0) {
                fileInputStream.close();
                fileOutputStream.close();
                return;
            }
            fileOutputStream.write(bArr, 0, i);
        }
    }

    static boolean extract(InputStream inputStream, String str) {
        String str2 = "/data/user/0/com.bestrim.skyrim/files/skyrim_drivers/." + str + ".tmp";
        try {
            ensureBase();
            deleteDir(str2);
            File file = new File(str2);
            if (!file.mkdirs()) {
                log("mkdir tmp failed " + str2);
                return false;
            }
            ZipInputStream zipInputStream = new ZipInputStream(new BufferedInputStream(inputStream));
            byte[] bArr = new byte[16384];
            boolean z = false;
            int i = 0;
            while (true) {
                ZipEntry nextEntry = zipInputStream.getNextEntry();
                if (nextEntry == null) {
                    break;
                }
                if (!nextEntry.isDirectory()) {
                    String strBaseName = baseName(nextEntry.getName());
                    if (strBaseName.length() != 0 && strBaseName.indexOf("__MACOSX") < 0 && !strBaseName.equals(".DS_Store")) {
                        String lowerCase = strBaseName.toLowerCase();
                        if (lowerCase.endsWith(".so") || lowerCase.equals("meta.json")) {
                            FileOutputStream fileOutputStream = new FileOutputStream(new File(file, strBaseName));
                            while (true) {
                                int i2 = zipInputStream.read(bArr);
                                if (i2 <= 0) {
                                    break;
                                }
                                fileOutputStream.write(bArr, 0, i2);
                            }
                            fileOutputStream.close();
                            if (lowerCase.endsWith(".so")) {
                                i++;
                            }
                            if (lowerCase.equals("meta.json")) {
                                z = true;
                            }
                        }
                    }
                }
            }
            zipInputStream.close();
            if (i == 0 || !z) {
                log("extract " + str + ": missing files nso=" + i + " meta=" + z);
                deleteDir(str2);
                return false;
            }
            deleteDir("/data/user/0/com.bestrim.skyrim/files/skyrim_drivers/" + str);
            File file2 = new File("/data/user/0/com.bestrim.skyrim/files/skyrim_drivers/" + str);
            if (!file.renameTo(file2)) {
                if (!file2.mkdirs()) {
                    deleteDir(str2);
                    return false;
                }
                File[] fileArrListFiles = file.listFiles();
                if (fileArrListFiles != null) {
                    for (int i3 = 0; i3 < fileArrListFiles.length; i3++) {
                        copyFile(fileArrListFiles[i3], new File(file2, fileArrListFiles[i3].getName()));
                    }
                }
                deleteDir(str2);
            }
            log("extract " + str + " ok nso=" + i);
            return true;
        } catch (Throwable th) {
            log("extract " + str + " error: " + th.toString());
            deleteDir(str2);
            return false;
        }
    }

    public static boolean importArchive(String str, String str2) {
        setStatus("importing " + str2 + "...");
        try {
            FileInputStream fileInputStream = new FileInputStream(str);
            boolean zExtract = extract(fileInputStream, str2);
            try {
                fileInputStream.close();
            } catch (Throwable th) {
            }
            setStatus(zExtract ? "imported " + str2 : "import failed: " + str2);
            return zExtract;
        } catch (Throwable th2) {
            log("importArchive " + str + " error: " + th2.toString());
            setStatus("import failed");
            return false;
        }
    }

    public static boolean downloadAndInstall(String str, String str2) {
        setStatus("downloading " + str2 + "...");
        try {
            HttpURLConnection httpURLConnection = (HttpURLConnection) new URL(str).openConnection();
            httpURLConnection.setConnectTimeout(20000);
            httpURLConnection.setReadTimeout(60000);
            httpURLConnection.setRequestProperty("User-Agent", "SkyrimPort-DriverTool");
            httpURLConnection.setInstanceFollowRedirects(true);
            int responseCode = httpURLConnection.getResponseCode();
            if (responseCode != 200) {
                httpURLConnection.disconnect();
                log("download " + str + " HTTP " + responseCode);
                setStatus("download failed HTTP " + responseCode);
                return false;
            }
            InputStream inputStream = httpURLConnection.getInputStream();
            boolean zExtract = extract(inputStream, str2);
            try {
                inputStream.close();
            } catch (Throwable th) {
            }
            httpURLConnection.disconnect();
            setStatus(zExtract ? "installed " + str2 : "install failed: " + str2);
            return zExtract;
        } catch (Throwable th2) {
            log("downloadAndInstall " + str + " error: " + th2.toString());
            setStatus("download failed");
            return false;
        }
    }
}
