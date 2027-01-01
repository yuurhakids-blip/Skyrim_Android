package com.bestrim.skyrim;

import android.content.Intent;
import android.net.Uri;
import android.os.Build;
import android.os.Environment;
import android.provider.Settings;
import androidx.annotation.NonNull;
import io.flutter.embedding.android.FlutterActivity;
import io.flutter.embedding.engine.FlutterEngine;
import io.flutter.plugin.common.MethodCall;
import io.flutter.plugin.common.MethodChannel;

/* Flutter launcher host activity (F47, standalone Flutter app).
 *
 * Standard FlutterActivity in android/app/ fed by the root project's
 * pubspec.yaml + lib/main.dart (NOT add-to-app). Reproduces reference 0.60.4
 * native launcher behavior through the Dart UI via the "skyrim/launcher"
 * MethodChannel:
 *   hasFileAccess()      -> bool (Environment.isExternalStorageManager)
 *   requestFileAccess()  -> all-files-access settings page (API 30+)
 *   launchGame(path)     -> starts SkyrimActivity with the "game" extra
 *
 * The Dart UI handles folder browsing (/storage/emulated/0 root),
 * Data/Skyrim.esm validation, and reference strings. The host only bridges
 * Android APIs that Dart cannot access directly.
 */
public class LauncherFlutterActivity extends FlutterActivity {

    @Override
    public void configureFlutterEngine(@NonNull FlutterEngine flutterEngine) {
        super.configureFlutterEngine(flutterEngine);
        MethodChannel channel = new MethodChannel(
                flutterEngine.getDartExecutor().getBinaryMessenger(), "skyrim/launcher");
        channel.setMethodCallHandler(new MethodChannel.MethodCallHandler() {
            @Override
            public void onMethodCall(@NonNull MethodCall call, @NonNull MethodChannel.Result result) {
                String method = call.method;
                if ("hasFileAccess".equals(method)) {
                    result.success(hasFileAccess());
                } else if ("requestFileAccess".equals(method)) {
                    requestFileAccess();
                    result.success(null);
                } else if ("launchGame".equals(method)) {
                    launchGame(call.argument("path"));
                    result.success(null);
                } else {
                    result.notImplemented();
                }
            }
        });
    }

    private boolean hasFileAccess() {
        if (Build.VERSION.SDK_INT >= 30) {
            return Environment.isExternalStorageManager();
        }
        return true; /* legacy storage: system-granted */
    }

    private void requestFileAccess() {
        if (Build.VERSION.SDK_INT < 30) return;
        try {
            Intent i = new Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION);
            i.setData(Uri.parse("package:" + getPackageName()));
            startActivity(i);
        } catch (Exception first) {
            try {
                startActivity(new Intent(Settings.ACTION_MANAGE_ALL_FILES_ACCESS_PERMISSION));
            } catch (Exception ignored) {
            }
        }
    }

    private void launchGame(String path) {
        if (path == null) return;
        Intent it = new Intent(this, SkyrimActivity.class);
        it.putExtra("game", path);
        startActivity(it);
    }
}
