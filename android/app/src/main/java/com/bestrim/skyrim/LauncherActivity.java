package com.bestrim.skyrim;

import android.content.Intent;
import android.os.Bundle;
import java.io.File;

public class LauncherActivity extends SkyrimActivity {
    private static final String DEFAULT_GAME_DIR = "/storage/emulated/0/games/Skyrim";

    @Override
    public void onCreate(Bundle savedInstanceState) {
        String gameDir = LaunchLog.cfgFolder(this);
        if (gameDir == null || gameDir.isEmpty()) {
            File defaultGameDir = new File(DEFAULT_GAME_DIR);
            if (new File(defaultGameDir, "TESV_unpacked.exe").isFile() ||
                    new File(defaultGameDir, "TESV.exe").isFile()) {
                gameDir = defaultGameDir.getAbsolutePath();
            }
        }

        Intent launch = getIntent() == null ? new Intent() : new Intent(getIntent());
        if (gameDir != null && !gameDir.isEmpty()) launch.putExtra("game", gameDir);
        setIntent(launch);

        LaunchLog.boot(this);
        LaunchLog.line("launcher selected game folder: " + (gameDir == null ? "none" : gameDir));
        super.onCreate(savedInstanceState);
    }
}
