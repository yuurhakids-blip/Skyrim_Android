package com.bestrim.skyrim;

import java.util.ArrayList;

/**
 * Cfg: persistent UI/touch settings.
 * Reference smali: com.tj.skyrim.n (fields: c:F d:F E0:[Ljava/lang/String; F0:[I g:I h:I)
 */
public final class n {
    public float c = 0.0f;
    public float d = 0.0f;
    public float g = 0.0f;
    public int h = 0;
    public String[] E0 = new String[0];
    public int[] F0 = new int[0];

    public String[] a() { return E0; }
    public int[] b() { return F0; }
    public void c() {
        /* persist config to storage */
    }
}
