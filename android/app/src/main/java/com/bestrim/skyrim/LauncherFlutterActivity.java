package com.bestrim.skyrim;

import android.Manifest;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.content.pm.Signature;
import android.net.Uri;
import android.os.Build;
import android.os.Environment;
import android.view.KeyEvent;
import androidx.annotation.NonNull;
import io.flutter.embedding.android.FlutterActivity;
import io.flutter.embedding.engine.FlutterEngine;
import io.flutter.plugin.common.MethodCall;
import io.flutter.plugin.common.MethodChannel;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.channels.FileChannel;
import java.security.MessageDigest;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import java.util.List;
import java.util.Map;

/* Flutter launcher host activity (F47, standalone Flutter app).
 *
 * Standard FlutterActivity in android/app/ fed by the root project's
 * pubspec.yaml + lib/main.dart (NOT add-to-app). Reproduces reference 0.60.4
 * native launcher behavior through the Dart UI via the "skyrim/launcher"
 * MethodChannel:
 *   hasFileAccess()        -> bool (READ_EXTERNAL_STORAGE granted; F79 legacy model)
 *   requestFileAccess()    -> classic READ/WRITE_EXTERNAL_STORAGE dialog (F79)
 *   probeStorage()         -> bool (ground-truth: can we list the storage root)
 *   launchGame(path, extras) -> starts SkyrimActivity with all extras
 *   listDir(path)          -> List<String> of subdirectories
 *   isDirectory(path)      -> bool
 *   fileExists(path)       -> bool
 *   readFile(path)         -> String content
 *   readFileBytes(path)    -> byte[] content
 *   writeFile(path, content) -> bool
 *   writeFileBytes(path, bytes) -> bool
 *   delete(path, recursive) -> bool
 *   mkdir(path, recursive) -> bool
 *   stat(path)             -> Map{size, mtime, isDir}
 *   setMtime(path, mtimeMs) -> bool
 *   download(url, path)    -> bool
 *   openUrl(url)           -> void
 *   checkSignature()       -> bool (author's key vs modified)
 *   getAppFilesDir()       -> String (app-specific external files dir)
 *   getPrimaryStorageRoot() -> String (/storage/emulated/0)
 *
 * The Dart UI handles folder browsing (/storage/emulated/0 root),
 * Data/Skyrim.esm validation, and reference strings. The host only bridges
 * Android APIs that Dart cannot access directly.
 */
public class LauncherFlutterActivity extends FlutterActivity {

    // Author's signing certificate SHA-256 (populated at build time via gradle)
    // This should match the certificate used to sign the official release.
    // For now, accept any signature in debug; in release, this would be a fixed hash.
    private static final String AUTHOR_CERT_SHA256 = ""; // TODO: inject at build

    // F54: controller-mapping capture. The reference launcher (native UI)
    // reads raw Android GameEvent keycodes for padmap.cfg (<action> <keycode>
    // lines, FUN_077b8aa8 save). Flutter's key channel does not expose raw
    // Android keycodes, so key downs are forwarded here verbatim and Dart
    // decides whether one completes a pending capture.
    private MethodChannel padChannel;

    // F79: classic storage-permission request (legacy-storage model, targetSdk
    // 29). The MethodChannel.Result is resolved from onRequestPermissionsResult
    // once the user answers the runtime dialog.
    private static final int REQ_STORAGE_PERMISSIONS = 0x51;
    private MethodChannel.Result pendingStoragePermResult;

    @Override
    public boolean dispatchKeyEvent(KeyEvent event) {
        if (event.getAction() == KeyEvent.ACTION_DOWN && padChannel != null) {
            padChannel.invokeMethod("padKeyDown", event.getKeyCode());
        }
        return super.dispatchKeyEvent(event);
    }

    @Override
    public void configureFlutterEngine(@NonNull FlutterEngine flutterEngine) {
        super.configureFlutterEngine(flutterEngine);
        MethodChannel channel = new MethodChannel(
                flutterEngine.getDartExecutor().getBinaryMessenger(), "skyrim/launcher");
        padChannel = channel;
        channel.setMethodCallHandler(new MethodChannel.MethodCallHandler() {
            @Override
            public void onMethodCall(@NonNull MethodCall call, @NonNull MethodChannel.Result result) {
                String method = call.method;
                try {
                    switch (method) {
                        case "hasFileAccess":
                            result.success(hasFileAccess());
                            break;
                        case "probeStorage":
                            result.success(probeStorage());
                            break;
                        case "requestFileAccess":
                            // F79: resolved async from onRequestPermissionsResult
                            // (or immediately when already granted).
                            requestFileAccess(result);
                            break;
                        case "launchGame":
                            launchGame(call.argument("path"), (Map<String, Object>) call.arguments);
                            result.success(null);
                            break;
                        case "listDir":
                            result.success(listDir(call.argument("path")));
                            break;
                        case "isDirectory":
                            result.success(isDirectory(call.argument("path")));
                            break;
                        case "fileExists":
                            result.success(fileExists(call.argument("path")));
                            break;
                        case "readFile":
                            result.success(readFile(call.argument("path")));
                            break;
                        case "readFileBytes":
                            result.success(readFileBytes(call.argument("path")));
                            break;
                        case "writeFile":
                            result.success(writeFile(call.argument("path"), call.argument("content")));
                            break;
                        case "writeFileBytes":
                            result.success(writeFileBytes(call.argument("path"), call.argument("bytes")));
                            break;
                        case "delete":
                            result.success(delete(call.argument("path"), call.argument("recursive")));
                            break;
                        case "mkdir":
                            result.success(mkdir(call.argument("path"), call.argument("recursive")));
                            break;
                        case "stat":
                            result.success(stat(call.argument("path")));
                            break;
                        case "setMtime":
                            result.success(setMtime(call.argument("path"), call.argument("mtime")));
                            break;
                        case "download":
                            result.success(download(call.argument("url"), call.argument("path")));
                            break;
                        case "unzip":
                            result.success(unzip(call.argument("zip"), call.argument("dest")));
                            break;
                        case "un7z":
                            result.success(un7z(call.argument("zip"), call.argument("dest")));
                            break;
                        case "getScreenSize":
                            result.success(getScreenSize());
                            break;
                        case "openUrl":
                            openUrl(call.argument("url"));
                            result.success(null);
                            break;
                        case "checkSignature":
                            result.success(checkSignature());
                            break;
                        case "getAppFilesDir":
                            result.success(getAppFilesDir());
                            break;
                        case "getPrimaryStorageRoot":
                            result.success(getPrimaryStorageRoot());
                            break;
                        case "setDirectTouch":
                            setDirectTouch(call.argument("enabled"));
                            result.success(null);
                            break;
                        case "log":
                            log(call.argument("tag"), call.argument("message"));
                            result.success(null);
                            break;
                        default:
                            result.notImplemented();
                    }
                } catch (Exception e) {
                    result.error("ERROR", e.getMessage(), null);
                }
            }
        });
    }

    private boolean hasFileAccess() {
        // F79: legacy-storage model (targetSdk 29, matches reference 0.60.4).
        // Access = the classic READ_EXTERNAL_STORAGE permission granted (it
        // yields the LEGACY_STORAGE view). probeStorage() below is the ground
        // truth Dart actually uses; this is kept for channel parity.
        if (Build.VERSION.SDK_INT >= 23) {
            return checkSelfPermission(Manifest.permission.READ_EXTERNAL_STORAGE)
                    == PackageManager.PERMISSION_GRANTED;
        }
        return true;
    }

    // Storage capability probe: actually try to list the primary external
    // storage root. This is the ground truth across Android versions —
    // isExternalStorageManager() alone is not reliable (a targetSdk-29 app
    // with requestLegacyExternalStorage may have the legacy view without the
    // manager flag, and vice versa). Dart uses this to decide whether to show
    // the "grant storage access" banner/prompt. Reference 0.60.4 behaves the
    // same way in effect: it simply tries to read the folder and reports
    // "Cannot read this folder" when access is missing.
    private boolean probeStorage() {
        try {
            File root = Environment.getExternalStorageDirectory();
            File[] entries = root.listFiles();
            if (entries == null) return false;
            // An empty listing on a non-empty device volume means we were
            // denied; a successful list (even empty) means access works.
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    // F79: request file access the way reference 0.60.4 effectively does on
    // this device — the classic READ/WRITE_EXTERNAL_STORAGE runtime dialog
    // (STORAGE group, one popup). For a targetSdk-29 app that grant yields the
    // LEGACY_STORAGE view = full file access. The old MANAGE_EXTERNAL_STORAGE
    // settings page is NOT used: MIUI (Android 13) offers no toggle for this
    // app there, and the reference itself runs on LEGACY_STORAGE with
    // MANAGE_EXTERNAL_STORAGE never granted. Resolves `result` with true/false
    // once the user answers (see onRequestPermissionsResult).
    private void requestFileAccess(MethodChannel.Result result) {
        String[] perms = {
            Manifest.permission.READ_EXTERNAL_STORAGE,
            Manifest.permission.WRITE_EXTERNAL_STORAGE,
        };
        boolean allGranted = true;
        for (String p : perms) {
            if (checkSelfPermission(p) != PackageManager.PERMISSION_GRANTED) {
                allGranted = false;
                break;
            }
        }
        if (allGranted) {
            result.success(true);
            return;
        }
        pendingStoragePermResult = result;
        requestPermissions(perms, REQ_STORAGE_PERMISSIONS);
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, @NonNull String[] permissions,
                                            @NonNull int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (requestCode == REQ_STORAGE_PERMISSIONS && pendingStoragePermResult != null) {
            boolean allGranted = grantResults.length > 0;
            for (int g : grantResults) {
                if (g != PackageManager.PERMISSION_GRANTED) {
                    allGranted = false;
                    break;
                }
            }
            pendingStoragePermResult.success(allGranted);
            pendingStoragePermResult = null;
        }
    }

    private void launchGame(String path, Map<String, Object> extras) {
        if (path == null) return;
        Intent it = new Intent(this, SkyrimActivity.class);
        it.putExtra("game", path);
        if (extras != null) {
            for (Map.Entry<String, Object> e : extras.entrySet()) {
                Object v = e.getValue();
                if (v instanceof Integer) it.putExtra(e.getKey(), (Integer) v);
                else if (v instanceof Boolean) it.putExtra(e.getKey(), (Boolean) v);
                else if (v instanceof String) it.putExtra(e.getKey(), (String) v);
                else if (v instanceof Long) it.putExtra(e.getKey(), (Long) v);
                else if (v instanceof Double) it.putExtra(e.getKey(), (Double) v);
            }
        }
        startActivity(it);
    }

    @SuppressWarnings("unchecked")
    private List<String> listDir(String path) {
        if (path == null) return new ArrayList<>();
        File dir = new File(path);
        if (!dir.exists() || !dir.isDirectory()) return new ArrayList<>();
        File[] files = dir.listFiles();
        if (files == null) return new ArrayList<>();
        List<String> result = new ArrayList<>();
        for (File f : files) {
            if (f.isDirectory() && !f.getName().startsWith(".")) {
                result.add(f.getName());
            }
        }
        result.sort(String.CASE_INSENSITIVE_ORDER);
        return result;
    }

    private boolean isDirectory(String path) {
        if (path == null) return false;
        File f = new File(path);
        return f.exists() && f.isDirectory();
    }

    private boolean fileExists(String path) {
        if (path == null) return false;
        File f = new File(path);
        return f.exists() && f.isFile();
    }

    private String readFile(String path) {
        if (path == null) return null;
        File f = new File(path);
        if (!f.exists() || !f.isFile()) return null;
        try {
            return new String(java.nio.file.Files.readAllBytes(f.toPath()));
        } catch (IOException e) {
            return null;
        }
    }

    private byte[] readFileBytes(String path) {
        if (path == null) return null;
        File f = new File(path);
        if (!f.exists() || !f.isFile()) return null;
        try {
            return java.nio.file.Files.readAllBytes(f.toPath());
        } catch (IOException e) {
            return null;
        }
    }

    private boolean writeFile(String path, String content) {
        if (path == null || content == null) return false;
        try {
            File f = new File(path);
            f.getParentFile().mkdirs();
            java.nio.file.Files.write(f.toPath(), content.getBytes());
            return true;
        } catch (IOException e) {
            return false;
        }
    }

    private boolean writeFileBytes(String path, Object bytesObj) {
        if (path == null || bytesObj == null) return false;
        try {
            byte[] bytes;
            if (bytesObj instanceof byte[]) {
                bytes = (byte[]) bytesObj;
            } else if (bytesObj instanceof List) {
                @SuppressWarnings("unchecked")
                List<Integer> list = (List<Integer>) bytesObj;
                bytes = new byte[list.size()];
                for (int i = 0; i < list.size(); i++) bytes[i] = list.get(i).byteValue();
            } else {
                return false;
            }
            File f = new File(path);
            f.getParentFile().mkdirs();
            java.nio.file.Files.write(f.toPath(), bytes);
            return true;
        } catch (IOException e) {
            return false;
        }
    }

    private boolean delete(String path, Object recursiveObj) {
        if (path == null) return false;
        boolean recursive = recursiveObj instanceof Boolean && (Boolean) recursiveObj;
        File f = new File(path);
        if (!f.exists()) return true;
        if (f.isDirectory()) {
            if (!recursive) return false;
            File[] children = f.listFiles();
            if (children != null) {
                for (File child : children) {
                    delete(child.getAbsolutePath(), true);
                }
            }
        }
        return f.delete();
    }

    private boolean mkdir(String path, Object recursiveObj) {
        if (path == null) return false;
        boolean recursive = !(recursiveObj instanceof Boolean) || (Boolean) recursiveObj;
        File f = new File(path);
        return f.mkdirs() || f.exists();
    }

    private Map<String, Object> stat(String path) {
        if (path == null) return null;
        File f = new File(path);
        if (!f.exists()) return null;
        Map<String, Object> map = new java.util.HashMap<>();
        map.put("size", f.length());
        map.put("mtime", f.lastModified());
        map.put("isDir", f.isDirectory());
        return map;
    }

    private boolean setMtime(String path, Object mtimeObj) {
        if (path == null || mtimeObj == null) return false;
        long mtime = mtimeObj instanceof Long ? (Long) mtimeObj : ((Number) mtimeObj).longValue();
        File f = new File(path);
        if (!f.exists()) return false;
        return f.setLastModified(mtime);
    }

    private boolean download(String urlStr, String destPath) {
        if (urlStr == null || destPath == null) return false;
        try {
            URL url = new URL(urlStr);
            HttpURLConnection conn = (HttpURLConnection) url.openConnection();
            conn.setConnectTimeout(30000);
            conn.setReadTimeout(300000);
            int response = conn.getResponseCode();
            if (response != HttpURLConnection.HTTP_OK) return false;
            File dest = new File(destPath);
            dest.getParentFile().mkdirs();
            try (InputStream in = conn.getInputStream();
                 FileOutputStream out = new FileOutputStream(dest)) {
                byte[] buf = new byte[8192];
                int len;
                while ((len = in.read(buf)) > 0) {
                    out.write(buf, 0, len);
                }
            }
            return true;
        } catch (IOException e) {
            return false;
        }
    }

    // F57: real screen size for the reference resolution-list computation
    // (ref launcher caches window metrics; FUN_077b8e18/e24 read them).
    private java.util.Map<String, Object> getScreenSize() {
        java.util.Map<String, Object> m = new java.util.HashMap<>();
        try {
            android.graphics.Point p = new android.graphics.Point();
            getWindowManager().getDefaultDisplay().getRealSize(p);
            m.put("w", p.x);
            m.put("h", p.y);
        } catch (Exception e) {
            m.put("w", 0);
            m.put("h", 0);
        }
        return m;
    }

    // F54: extract a zip archive into destDir (SKSE download flow).
    // Path-traversal safe: every entry's canonical path must stay under
    // destDir; entries escaping it are skipped.
    private boolean unzip(String zipPath, String destDir) {
        if (zipPath == null || destDir == null) return false;
        File dest = new File(destDir);
        if (!dest.exists() && !dest.mkdirs()) return false;
        try (ZipInputStream zin = new ZipInputStream(new FileInputStream(zipPath))) {
            String destCanonical = dest.getCanonicalPath() + File.separator;
            ZipEntry entry;
            byte[] buf = new byte[8192];
            while ((entry = zin.getNextEntry()) != null) {
                File out = new File(dest, entry.getName());
                if (!out.getCanonicalPath().startsWith(destCanonical)) {
                    zin.closeEntry();
                    continue; // skip path traversal
                }
                if (entry.isDirectory()) {
                    out.mkdirs();
                } else {
                    out.getParentFile().mkdirs();
                    try (FileOutputStream fout = new FileOutputStream(out)) {
                        int len;
                        while ((len = zin.read(buf)) > 0) {
                            fout.write(buf, 0, len);
                        }
                    }
                }
                zin.closeEntry();
            }
            return true;
        } catch (IOException e) {
            return false;
        }
    }

    // Extract a 7z archive into destDir (reference 0.60.4 downloads SKSE as
    // skse_1_07_03.7z from skse.silverlock.org/beta and unpacks it into the
    // game folder). Same path-traversal guard as unzip(): every entry's
    // canonical path must stay under destDir.
    private boolean un7z(String zipPath, String destDir) {
        if (zipPath == null || destDir == null) return false;
        File dest = new File(destDir);
        if (!dest.exists() && !dest.mkdirs()) return false;
        try (org.apache.commons.compress.archivers.sevenz.SevenZFile zf =
                new org.apache.commons.compress.archivers.sevenz.SevenZFile(new File(zipPath))) {
            String destCanonical = dest.getCanonicalPath() + File.separator;
            for (org.apache.commons.compress.archivers.sevenz.SevenZArchiveEntry entry : zf.getEntries()) {
                File out = new File(dest, entry.getName());
                if (!out.getCanonicalPath().startsWith(destCanonical)) {
                    continue; // skip path traversal
                }
                if (entry.isDirectory()) {
                    out.mkdirs();
                    continue;
                }
                out.getParentFile().mkdirs();
                try (java.io.InputStream in = zf.getInputStream(entry);
                     FileOutputStream fout = new FileOutputStream(out)) {
                    byte[] buf = new byte[8192];
                    int len;
                    while ((len = in.read(buf)) > 0) {
                        fout.write(buf, 0, len);
                    }
                }
            }
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    private void openUrl(String url) {
        if (url == null) return;
        try {
            Intent i = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
            i.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            startActivity(i);
        } catch (Exception ignored) {}
    }

    private boolean checkSignature() {
        // If no author cert configured (debug builds), allow
        if (AUTHOR_CERT_SHA256.isEmpty()) return true;
        try {
            PackageInfo info = getPackageManager().getPackageInfo(getPackageName(), PackageManager.GET_SIGNATURES);
            for (Signature sig : info.signatures) {
                MessageDigest md = MessageDigest.getInstance("SHA-256");
                md.update(sig.toByteArray());
                byte[] digest = md.digest();
                StringBuilder sb = new StringBuilder();
                for (byte b : digest) sb.append(String.format("%02x", b));
                if (sb.toString().equalsIgnoreCase(AUTHOR_CERT_SHA256)) {
                    return true;
                }
            }
            return false;
        } catch (Exception e) {
            return true; // Fail open on error
        }
    }

    private String getAppFilesDir() {
        return getExternalFilesDir(null) != null ? getExternalFilesDir(null).getAbsolutePath() : getFilesDir().getAbsolutePath();
    }

    private String getPrimaryStorageRoot() {
        if (Build.VERSION.SDK_INT >= 29) {
            return Environment.getExternalStorageDirectory().getAbsolutePath();
        }
        return "/storage/emulated/0";
    }

    // F65: direct touch - forward to native input.
    // NOTE: libmain.so is only loaded once SkyrimActivity runs the native
    // runtime, so this JNI call is a no-op in the launcher process. The
    // runtime reads "direct_touch" from <game>/launcher.cfg at startup
    // (input_load_direct_touch), which is the authoritative path. This call
    // is kept for a future in-game toggle and guarded against the missing
    // library so it can never crash the MethodChannel handler.
    private static native void nativeSetDirectTouch(boolean enabled);

    private void setDirectTouch(Boolean enabled) {
        if (enabled == null) return;
        try {
            nativeSetDirectTouch(enabled);
        } catch (Throwable ignored) {
            // UnsatisfiedLinkError: libmain.so not loaded in this process.
        }
    }

    // F81: write a log line to <game>/port/log.txt (same file native C++ LOG
    // writes to). Flutter calls this via MethodChannel "skyrim/log". The
    // `path` argument carries the game folder; the line is appended with a
    // [tag + ms thread] stamp matching the reference LaunchLog format.
    private void log(String tag, String message) {
        if (tag == null) tag = "flutter";
        if (message == null) message = "";
        // Find the game folder from shared preferences saved by the launcher
        // (launcher.cfg "folder" key) — fall back to primary storage root.
        String folder = null;
        try {
            android.content.SharedPreferences sp =
                    getSharedPreferences("launcher_prefs", MODE_PRIVATE);
            folder = sp.getString("game_folder", null);
        } catch (Exception ignored) {}
        if (folder == null || folder.isEmpty()) {
            folder = Environment.getExternalStorageDirectory() != null
                    ? Environment.getExternalStorageDirectory().getAbsolutePath()
                    : getFilesDir().getAbsolutePath();
        }
        File logFile = new File(new File(folder, "port"), "log.txt");
        logFile.getParentFile().mkdirs();
        try (java.io.FileOutputStream fos = new java.io.FileOutputStream(logFile, true)) {
            String line = "[" + tag + "] " + message + "\n";
            fos.write(line.getBytes(java.nio.charset.StandardCharsets.UTF_8));
            fos.flush();
        } catch (java.io.IOException ignored) {}
    }
}