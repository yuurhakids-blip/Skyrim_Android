package com.bestrim.skyrim;

import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.provider.DocumentsContract;
import android.provider.Settings;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;
import java.io.File;

/* Launcher menu (game folder picker).
 *
 * Reference 0.60.4 renders this menu natively (ANativeActivity_onCreate
 * worker -> ALooper dispatcher -> EGL folder browser: "Choose the Skyrim
 * folder", rooted at /storage/emulated/0, validating Data/Skyrim.esm,
 * "Cannot read this folder (grant full file access)."). That native UI is
 * not ported yet, so this Java menu provides the same behavior and keeps
 * the screen off black: open the app -> menu -> choose the Skyrim folder
 * -> validate -> start SkyrimActivity with the "game" extra. The game's
 * SDL_main then runs on SkyrimActivity's SDLMain thread.
 *
 * Deviation documented in analysis/D3D9_GLES_ROADMAP.md (F45); when the
 * native launcher UI lands, this reverts to the reference-identical
 * NativeActivity (analysis/apk_java/0.60.4 LauncherActivity).
 */
public class LauncherActivity extends Activity {
    private static final int REQ_PICK_GAME = 1001;
    private TextView statusView;

    @Override
    public void onCreate(Bundle bundle) {
        super.onCreate(bundle);

        float density = getResources().getDisplayMetrics().density;
        int pad = (int) (24 * density);

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setGravity(Gravity.CENTER);
        root.setPadding(pad, pad, pad, pad);
        root.setBackgroundColor(0xFF0E0E12);

        TextView title = new TextView(this);
        title.setText("Skyrim 0.60.4");
        title.setTextColor(0xFFE8E6E0);
        title.setTextSize(26);
        root.addView(title, new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT));

        statusView = new TextView(this);
        statusView.setTextSize(15);
        statusView.setTextColor(0xFFA8A8A8);
        statusView.setGravity(Gravity.CENTER);
        LinearLayout.LayoutParams statusParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT);
        statusParams.topMargin = (int) (20 * density);
        root.addView(statusView, statusParams);

        Button pickButton = new Button(this);
        pickButton.setText("Choose the Skyrim folder");
        pickButton.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                openFolderPicker();
            }
        });
        LinearLayout.LayoutParams pickParams = new LinearLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT);
        pickParams.topMargin = (int) (20 * density);
        root.addView(pickButton, pickParams);

        if (!hasFileAccess()) {
            Button grantButton = new Button(this);
            grantButton.setText("Grant file access");
            grantButton.setOnClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View v) {
                    requestFileAccess();
                }
            });
            LinearLayout.LayoutParams grantParams = new LinearLayout.LayoutParams(
                    ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.WRAP_CONTENT);
            grantParams.topMargin = (int) (12 * density);
            root.addView(grantButton, grantParams);
            statusView.setText("1. Grant file access\n2. Then choose the Skyrim folder\n(the folder that contains Data/Skyrim.esm)");
        } else {
            statusView.setText("Choose the Skyrim folder\n(the folder that contains Data/Skyrim.esm)");
        }

        setContentView(root);
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (hasFileAccess()) {
            // access may have been granted in Settings and we are back
            statusView.setText("Choose the Skyrim folder\n(the folder that contains Data/Skyrim.esm)");
        }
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
                statusView.setText("Cannot open the file-access settings on this device.");
            }
        }
    }

    private void openFolderPicker() {
        Intent i = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
        if (Build.VERSION.SDK_INT >= 29) {
            try {
                /* Root the picker at internal storage, like the reference
                 * browser rooted at /storage/emulated/0. */
                Uri root = DocumentsContract.buildTreeDocumentUri(
                        "com.android.externalstorage.documents", "primary:");
                i.putExtra(DocumentsContract.EXTRA_INITIAL_URI, root);
            } catch (Exception ignored) {
                /* picker opens at its default location instead */
            }
        }
        i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
        startActivityForResult(i, REQ_PICK_GAME);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != REQ_PICK_GAME) return;
        if (resultCode != RESULT_OK || data == null || data.getData() == null) {
            statusView.setText("No folder chosen. The game needs the Skyrim folder\n(the folder that contains Data/Skyrim.esm).");
            return;
        }
        Uri tree = data.getData();
        try {
            getContentResolver().takePersistableUriPermission(tree,
                    Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
        } catch (Exception ignored) {
        }
        String path = treeToPath(tree);
        if (path == null) {
            statusView.setText("Cannot read this folder (grant full file access).");
            return;
        }
        File esm = new File(path, "Data/Skyrim.esm");
        if (!esm.isFile() || !esm.canRead()) {
            statusView.setText("Not a Skyrim folder (Data/Skyrim.esm missing or unreadable):\n" + path);
            return;
        }
        statusView.setText("Starting Skyrim...\n" + path);
        Intent it = new Intent(this, SkyrimActivity.class);
        it.putExtra("game", path);
        startActivity(it);
    }

    /* Map an ACTION_OPEN_DOCUMENT_TREE uri to a real filesystem path.
     * The external storage provider uses ids like "primary:Sub" (or
     * "primary:emulated/0/Sub"); the native game needs the real path. */
    private String treeToPath(Uri tree) {
        String id;
        try {
            id = DocumentsContract.getDocumentId(tree);
        } catch (Exception e) {
            return null;
        }
        if (id == null) return null;
        if (id.startsWith("primary:")) {
            String rel = id.substring("primary:".length());
            if (rel.startsWith("emulated/0/")) rel = rel.substring("emulated/0/".length());
            if (rel.isEmpty()) return "/storage/emulated/0";
            return "/storage/emulated/0/" + rel;
        }
        File f = new File(id);
        if (f.isAbsolute() && f.isDirectory()) return id;
        return null;
    }
}