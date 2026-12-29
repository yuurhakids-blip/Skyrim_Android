package a;

import android.content.Context;
import android.graphics.Bitmap;
import java.io.File;
import java.io.FileInputStream;

public final class o implements Runnable {

        public final /* synthetic */ File f12a;
    public final /* synthetic */ Context b;
    public final /* synthetic */ com.bestrim.skyrim.c c;

    public o(com.bestrim.skyrim.c cVar, File file, Context context) {
        this.c = cVar;
        this.f12a = file;
        this.b = context;
    }

    @Override // java.lang.Runnable
    public final void run() {
        String[] strArr = com.bestrim.skyrim.c.E0;
        Bitmap[] bitmapArr = new Bitmap[42];
        int i = 1;
        try {
            this.f12a.mkdirs();
            int i2 = 1;
            while (true) {
                String[] strArr2 = com.bestrim.skyrim.c.E0;
                if (i2 >= 42) {
                    break;
                }
                if (i2 != 8 && i2 != 25) {
                    File file = new File(this.f12a, strArr2[i2] + ".png");
                    if (!file.isFile()) {
                        com.bestrim.skyrim.c.a(this.b, "icons/" + strArr2[i2] + ".png", file);
                    }
                }
                i2++;
            }
            new File(this.f12a, "README.txt").delete();
            while (true) {
                String[] strArr3 = com.bestrim.skyrim.c.E0;
                if (i >= 42) {
                    this.c.m0 = bitmapArr;
                    this.c.postInvalidate();
                    return;
                }
                if (i == 8 || i == 25) {
                    bitmapArr[i] = bitmapArr[i - 1];
                } else {
                    File file2 = new File(this.f12a, strArr3[i] + ".png");
                    try {
                        bitmapArr[i] = com.bestrim.skyrim.c.b(new FileInputStream(file2), file2.length());
                    } catch (Throwable unused) {
                        bitmapArr[i] = null;
                    }
                    if (bitmapArr[i] == null) {
                        try {
                            bitmapArr[i] = com.bestrim.skyrim.c.b(this.b.getAssets().open("icons/" + com.bestrim.skyrim.c.E0[i] + ".png"), 0L);
                        } catch (Throwable unused2) {
                            bitmapArr[i] = null;
                        }
                    }
                }
                i++;
            }
        } catch (Throwable unused3) {
        }
    }
}
