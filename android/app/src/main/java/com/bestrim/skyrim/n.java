package com.bestrim.skyrim;

import java.io.File;
import java.util.ArrayList;

/**
 * Cfg: persistent UI/touch settings.
 * Reference smali: La/n (many fields A through z plus directTouch)
 */
public final class n {
    public boolean A, B, C, D, E, F, G;
    public int H, L, M;
    public boolean I, J, K;
    public final ArrayList<a> N = new ArrayList<>();
    public final File O;
    public org.json.JSONObject P;

    public float a, b, c, d, e, i, n, o, q, r, s, w;
    public int f, g, l, m;
    public boolean directTouch, f2, j, k, p, t, u, v, x, y, z;

    // Graphics settings
    public boolean disableShadows, disableTreeAnimations, disableGrass, disableWeatherEffects;
    public String particles;
    public boolean asyncRendering, disableEndOfFrameImageSpace;
    public String frameRateCap, fpsCounter, graphicsAPI, modifiedUIResolution, frameGeneration;
    public boolean checkerboardRendering, potatoTextures, flatShading;
    public String meshSimplification;
    public boolean skipTinyObjects, shorterTerrainTreeDistance, shorterLightShineDistance, bilinearTextureFiltering;

    public n() {
        this.O = new File("");
    }

    public String[] a() { return new String[0]; }
    public int[] b() { return new int[0]; }
    public void c() {
        /* persist config to storage */
    }
}
