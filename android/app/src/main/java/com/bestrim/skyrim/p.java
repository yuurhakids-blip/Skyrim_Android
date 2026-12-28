package com.bestrim.skyrim;

/**
 * Interface: settings callbacks.
 * Reference smali: La/p (interface)
 */
public interface p {
    void onFpsToggled(boolean on);
    void openSettings();
    void setGamePaused(boolean paused);
    void toggleKeyboard();
}
