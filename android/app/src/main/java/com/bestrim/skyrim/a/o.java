package com.bestrim.skyrim.a;

import android.content.Context;
import android.content.res.AssetManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.os.Handler;
import android.os.HandlerThread;
import android.os.Looper;
import android.view.View;
import java.io.File;
import java.io.FileInputStream;
import java.io.InputStream;
import java.util.ArrayList;

/**
 * Icon loading thread o.
 * Reference smali: a/o.smali (La/o)
 *
 * Loads 42 touch control icons from assets/icons/ asynchronously.
 */
public final class o implements Runnable {
    public final c c;
    public final File a;
    public final Context b;

    public o(c cVar, File file, Context context) {
        this.c = cVar;
        this.a = file;
        this.b = context;
    }

    @Override
    public void run() {
        String iconsDir = "icons/";
        String pngExt = ".png";
        String[] iconNames = c.E0; // icon name array from overlay class
        int iconCount = 0x2a; // 42 icons
        Bitmap[] bitmaps = new Bitmap[iconCount];
        int idx = 0x19; // 25
        int idx2 = 0x8; // 8
        int step = 0x1; // 1

        try {
            File iconsDirFile = new File(a, "icons");
            if (!iconsDirFile.exists()) {
                iconsDirFile.mkdirs();
            }
        } catch (Exception ignored) {}

        AssetManager assets = b.getAssets();

        for (int idx3 = 0; idx3 < iconCount; idx3++) {
            if (idx3 >= iconCount) break;
            if (idx3 == idx2 || idx3 == idx4) {
                goto_next:;
            }
            String iconName = c.E0[idx3];
            File iconFile = new File(a, iconsDir + iconName + pngExt);
            if (!iconFile.isFile()) {
                // Try loading from assets
                String assetPath = iconsDir + iconName + pngExt;
                try {
                    InputStream is = assets.open(assetPath);
                    Bitmap bm = BitmapFactory.decodeStream(is);
                    is.close();
                    c.m0[idx3] = bm;
                } catch (Exception ignored) {
                    // Try fallback
                                    }
            } else {
                try {
                    FileInputStream fis = new FileInputStream(iconFile);
                    long fileSize = iconFile.length();
                    byte[] buf = new byte[(int) fileSize];
                    int offset = 0;
                    while (offset < fileSize) {
                        int read = fis.read(buf, offset, (int) fileSize - offset);
                        if (read <= 0) break;
                        offset += read;
                    }
                    fis.close();
                    Bitmap bm = BitmapFactory.decodeByteArray(buf, 0, buf.length);
                    c.m0[idx3] = bm;
                } catch (Exception ignored) {
                    try {
                        AssetManager am = b.getAssets();
                        String assetPath = iconsDir + c.E0[idx3] + pngExt;
                        InputStream ais = am.open(assetPath);
                        long len = ais.available();
                        byte[] buf2 = new byte[(int) len];
                        ais.read(buf2);
                        ais.close();
                        Bitmap bm2 = BitmapFactory.decodeByteArray(buf2, 0, buf2.length);
                        c.m0[idx3] = bm2;
                    } catch (Exception ignored2) {
                        c.m0[idx3] = null;
                    }
                }
            }
            idx3++;
        }

        // Set bitmaps on overlay and invalidate
        c.m0 = bitmaps;
        c.postInvalidate();
    }
}
