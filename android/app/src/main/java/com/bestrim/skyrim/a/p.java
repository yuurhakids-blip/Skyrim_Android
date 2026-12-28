package com.bestrim.skyrim.a;

/**
 * Interface p - settings callbacks.
 * Reference smali: a/p.smali (La/p)
 */
public interface p {
    void onFpsToggled(boolean on);
    void openSettings();
    void setGamePaused(boolean paused);
    void toggleKeyboard();
}
