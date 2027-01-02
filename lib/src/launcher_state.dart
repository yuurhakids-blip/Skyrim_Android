// Main launcher state holder — coordinates all configs, folder browser, UI state.
import 'dart:io';
import 'package:flutter/foundation.dart';
import 'config/launcher_config.dart';
import 'config/adv_config.dart';
import 'config/launcher_ini.dart';
import 'config/plugin_file.dart';
import 'fs/fs_service.dart';

class LauncherState extends ChangeNotifier {
  // Configs
  LauncherConfig config = LauncherConfig();
  AdvConfig advConfig = AdvConfig();
  LauncherIni launcherIni = LauncherIni();

  // Folder browser state
  String currentPath = '/storage/emulated/0';
  List<String> folders = <String>[];
  String? browserError;
  bool isSkyrimFolder = false;
  String statusText = 'Choose the Skyrim folder\n(the folder that contains Data/Skyrim.esm)';

  // UI state
  int currentTab = 0; // 0=Files, 1=Graphics, 2=Input/Output, 3=Advanced
  bool hasFileAccess = true;
  bool busy = false;
  String? lastError;
  bool showAdvancedTab = false;

  // Submenu navigation stack
  final List<String> _submenuStack = <String>[];
  String get currentSubmenu => _submenuStack.isEmpty ? '' : _submenuStack.last;

  // F76: Continue-button enable condition (reference FUN_078b3d90):
  // .ess save files must exist in <folder>/port/save/Documents/My Games/
  // Skyrim/Saves. The reference caches the result per folder and rescans
  // only when the folder changes (its launcher closes after launch, so the
  // cache is effectively per-session); the port rescans on init, folder
  // change, and app resume (returning from the game may have created
  // saves).
  bool hasSaves = false;
  String? _savesScannedFolder;

  Future<void> checkSaves() async {
    if (config.folder.isEmpty) {
      hasSaves = false;
      _savesScannedFolder = null;
      return;
    }
    if (_savesScannedFolder == config.folder) return; // cached (ref behavior)
    _savesScannedFolder = config.folder;
    hasSaves = false;
    try {
      final dir = Directory(
          '${config.folder}/port/save/Documents/My Games/Skyrim/Saves');
      if (!await dir.exists()) return;
      await for (final e in dir.list()) {
        if (e is File && e.path.toLowerCase().endsWith('.ess')) {
          hasSaves = true;
          return;
        }
      }
    } catch (_) {}
  }

  // Mod list cache
  List<ModInfo> mods = <ModInfo>[];
  bool modsLoaded = false;
  // F87: folder the current mod cache was scanned from. The Mods row calls
  // loadMods() on every tap; re-entry must not re-walk the whole Data dir.
  String? modsScannedFolder;
  // SKSE plugin DLL names (Data/SKSE/Plugins/*.dll + loose Data/*.dll).
  // Reference renders these under a separate "SKSE plugins" section header
  // on the Mods screen (ref ~line 4916), not as regular mod rows.
  List<String> sksePlugins = <String>[];
  // Tick state for the SKSE plugin rows (reference DAT_0892c950 per-DLL
  // state). Names absent from this set are ticked (on) by default.
  final Set<String> sksePluginOff = <String>{};

  void toggleSksePlugin(String name, bool on) {
    if (on) {
      sksePluginOff.remove(name);
    } else {
      sksePluginOff.add(name);
    }
    notifyListeners();
    _saveSksePluginState(name, on);
  }

  // Persist SKSE plugin tick state to launcher_ini.txt (port\tkey\tvalue)
  // Key format: skse_plugin_<dll_name> = 0|1
  Future<void> _saveSksePluginState(String name, bool on) async {
    if (config.folder.isEmpty) return;
    final saveDir = Directory('${config.folder}/port/save');
    await saveDir.create(recursive: true);
    final launcherIniFile = File('${saveDir.path}/launcher_ini.txt');
    final key = 'skse_plugin_$name';
    final value = on ? '1' : '0';
    // Read existing lines
    List<String> lines = <String>[];
    if (await launcherIniFile.exists()) {
      lines = await launcherIniFile.readAsLines();
    }
    // Update or add the key
    bool found = false;
    for (int i = 0; i < lines.length; i++) {
      final parts = lines[i].split('\t');
      if (parts.length >= 2 && parts[0] == 'port' && parts[1] == key) {
        lines[i] = 'port\t$key\t$value';
        found = true;
        break;
      }
    }
    if (!found) {
      lines.add('port\t$key\t$value');
    }
    await launcherIniFile.writeAsString(lines.join('\n') + '\n');
    // Reload launcherIni to keep in-memory state in sync
    launcherIni = await LauncherIni.load(launcherIniFile);
  }

  // Load SKSE plugin tick states from launcher_ini.txt
  Future<void> _loadSksePluginStates() async {
    if (config.folder.isEmpty) return;
    final launcherIniFile = File('${config.folder}/port/save/launcher_ini.txt');
    if (!await launcherIniFile.exists()) return;
    final lines = await launcherIniFile.readAsLines();
    for (final line in lines) {
      final parts = line.split('\t');
      if (parts.length >= 3 && parts[0] == 'port' && parts[1].startsWith('skse_plugin_')) {
        final name = parts[1].substring('skse_plugin_'.length);
        final value = parts[2];
        if (value == '0') {
          sksePluginOff.add(name);
        } else {
          sksePluginOff.remove(name);
        }
      }
    }
  }

  // Plugin list cache (Data files)
  List<PluginInfo> plugins = <PluginInfo>[];
  bool pluginsLoaded = false;
  // F87: folder the current plugin cache was scanned from. The Data files
  // row calls loadPlugins() on every tap; re-entry must not re-scan.
  String? pluginsScannedFolder;
  // Dependency-validation messages (reference: "X needs Y (not in Data):
  // unticked" / "X needs Y, which is unticked"), shown in the Data files tab.
  List<String> loadOrderMessages = <String>[];

  // Temporary map to hold enabled state from Plugins.txt while loading
  final Map<String, bool> _pluginsTxtEnabledState = <String, bool>{};

  // Language list
  List<LanguageInfo> languages = <LanguageInfo>[];
  bool languagesLoaded = false;

  // SKSE status
  String skseStatus = 'unknown'; // 'not_installed', 'missing_dll', 'missing_scripts', 'installed'
  String skseStatusDetail = '';
  // Reference behavior: detect SKSE once per game folder and keep the result
  // until the folder changes or the user re-installs (force). Avoids re-running
  // the check (and the slow Data scan) on every screen open.
  String? _skseCacheFolder;

  // ---- F54: controller mapping (padmap.cfg) ----
  // Ref FUN_077b8aa8: <game>/port/save/padmap.cfg, lines "<action> <keycode>"
  // (raw Android key events; 24 virtual actions in XInput order, names from
  // the ref row-label table @R2 0x2d2788). Key display labels from the ref
  // switch on the mapped keycode (unbound = empty string).
  static const List<String> padActions = <String>[
    'B', 'A', 'Y', 'X', 'Right bumper', 'Left bumper', 'Right trigger',
    'Left trigger', 'Back', 'Start', 'Right stick press', 'Left stick press',
    'D-Pad down', 'D-Pad up', 'D-Pad right', 'D-Pad left',
    'Left stick down', 'Left stick up', 'Left stick right', 'Left stick left',
    'Right stick down', 'Right stick up', 'Right stick right',
    'Right stick left',
  ];

  List<int> padMap = List<int>.filled(24, 0);
  int padMapCapture = -1; // action index awaiting a key press, -1 = none
  bool padMapLoaded = false;

  // F57: real screen size (reference resolution list is computed from the
  // window metrics; ref FUN_077b8e18/e24 read cached globals).
  int screenW = 0;
  int screenH = 0;

  static String padKeyLabel(int key) {
    switch (key) {
      case 0: return '';
      case 19: return 'D-Up';
      case 20: return 'D-Down';
      case 21: return 'D-Left';
      case 22: return 'D-Right';
      case 23: return 'D-Center';
      case 96: return 'A';
      case 97: return 'B';
      case 99: return 'X';
      case 100: return 'Y';
      case 102: return 'L1';
      case 103: return 'R1';
      case 104: return 'L2';
      case 105: return 'R2';
      case 106: return 'L3';
      case 107: return 'R3';
      case 108: return 'Start';
      case 109: return 'Select';
      case 110: return 'Mode';
      default: return 'Key $key';
    }
  }

  Future<void> loadPadMap() async {
    padMap = List<int>.filled(24, 0);
    padMapCapture = -1;
    padMapLoaded = false;
    if (config.folder.isNotEmpty) {
      final f = File('${config.folder}/port/save/padmap.cfg');
      if (await f.exists()) {
        try {
          final lines = await f.readAsLines();
          for (final line in lines) {
            final parts = line.trim().split(' ');
            if (parts.length >= 2) {
              final i = int.tryParse(parts[0]);
              final k = int.tryParse(parts[1]);
              if (i != null && k != null && i >= 0 && i < 24) {
                padMap[i] = k;
              }
            }
          }
        } catch (_) {}
      }
    }
    padMapLoaded = true;
    notifyListeners();
  }

  Future<void> savePadMap() async {
    if (config.folder.isEmpty) return;
    final dir = Directory('${config.folder}/port/save');
    if (!await dir.exists()) await dir.create(recursive: true);
    final buf = StringBuffer();
    for (int i = 0; i < 24; i++) {
      buf.writeln('$i ${padMap[i]}');
    }
    await File('${dir.path}/padmap.cfg').writeAsString(buf.toString());
  }

  void setPadCapture(int action) {
    padMapCapture = (padMapCapture == action) ? -1 : action;
    notifyListeners();
  }

  void onPadKey(int keyCode) {
    if (padMapCapture < 0 || padMapCapture >= 24) return;
    padMap[padMapCapture] = keyCode;
    padMapCapture = -1;
    savePadMap();
    notifyListeners();
  }

  Future<void> clearPadMap() async {
    padMap = List<int>.filled(24, 0);
    padMapCapture = -1;
    await savePadMap();
    notifyListeners();
  }

  // Initialization
  Future<void> initialize() async {
    FsService.registerPadKeyHandler();
    FsService.onPadKeyDown = onPadKey;
    // Ground truth: permission_handler reports the real permission state
    // (READ_EXTERNAL_STORAGE = LEGACY_STORAGE view for targetSdk 29). This is
    // more reliable than probeStorage() — on MIUI/Android 13 listFiles() can
    // succeed even when permission hasn't been granted, which suppressed the
    // dialog before.
    hasFileAccess = await FsService.hasFileAccess();
    // F79b: if access is missing, show the classic storage-permission dialog
    // automatically (no once-per-install marker — the user expects it to
    // appear). Once granted, hasFileAccess becomes true and it never shows
    // again.
    if (!hasFileAccess) {
      await _promptStorageAccess();
      hasFileAccess = await FsService.hasFileAccess();
    }
    await _loadPrimaryStorageRoot();
    final ss = await FsService.getScreenSize();
    screenW = ss[0];
    screenH = ss[1];
    // Reference 0.60.4 remembers the last chosen game folder across restarts
    // (FUN_078a5730 loads a persistent folder then <folder>/launcher.cfg).
    // Restore it here so the launcher opens on the saved folder's configs.
    await _restoreFolder();
    await loadConfigs();
    // F80: loadConfigs() replaces config with LauncherConfig.load() which
    // starts from defaults — if no launcher.cfg exists yet, folder becomes ''
    // even though _restoreFolder() set it. Restore it here so Play/Continue
    // and saveLoadOrder see the real chosen folder.
    if (config.folder.isEmpty && currentPath.isNotEmpty && isSkyrimFolder) {
      config.folder = currentPath;
    }
    // Reference init (~line 1740): detect SKSE, then if it is missing but the
    // SKSE toggle is on, force the toggle off and save. Detect first so the
    // toggle sync has a real status to act on.
    await detectSKSE();
    await syncSkseToggle();
    await loadLanguages(); // needed before the launch-time language check
    await checkSaves(); // F76: Continue-button state (ref FUN_078b3d90)
    await loadPadMap();
    await loadBrowser(currentPath);
    notifyListeners();
  }

  // Re-check storage access when the app resumes (e.g. the user just granted
  // "All files access" in Settings and came back). Android does not restart
  // the process for this, so without a resume re-check the banner would stay
  // and the browser would look broken until a full restart.
  Future<void> recheckFileAccess() async {
    final had = hasFileAccess;
    hasFileAccess = await FsService.hasFileAccess();
    if (hasFileAccess && !had) {
      // Access just appeared: reload the browser so the user can navigate.
      await loadBrowser(currentPath);
    }
    // F76: rescan saves on resume — returning from the game may have created
    // .ess files (the reference launcher closes after launch, so its save
    // cache is per-session; a resume is the port's equivalent of a restart).
    _savesScannedFolder = null;
    await checkSaves();
    notifyListeners();
  }

  Future<void> _loadPrimaryStorageRoot() async {
    currentPath = await FsService.getPrimaryStorageRoot();
  }

  // ---- Storage access prompt ----
  // F79: show the classic storage-permission dialog whenever access is
  // missing — NO "once per install" marker. The old marker suppressed the
  // dialog on existing installs (the user had to grant via Settings manually);
  // the user expects the dialog to appear automatically. Once access is
  // granted the probe succeeds and the dialog never shows again.
  Future<void> _promptStorageAccess() async {
    await FsService.requestFileAccess();
  }

  // ---- Folder persistence (reference: launcher remembers the folder) ----
  // Stored in the app-private files dir (last_folder.txt), outside the game
  // folder, so it survives even if the game folder moves until re-chosen.
  static const String _kLastFolderFile = 'last_folder.txt';

  Future<String?> _lastFolderFilePath() async {
    final dir = await FsService.getAppFilesDir();
    if (dir == null || dir.isEmpty) return null;
    return '$dir/$_kLastFolderFile';
  }

  Future<void> _persistFolder(String folder) async {
    final p = await _lastFolderFilePath();
    if (p == null) return;
    try {
      await FsService.writeFile(p, folder);
    } catch (_) {}
  }

  Future<void> _restoreFolder() async {
    final p = await _lastFolderFilePath();
    if (p == null) return;
    try {
      if (!await FsService.fileExists(p)) return;
      final saved = (await FsService.readFile(p))?.trim();
      if (saved == null || saved.isEmpty) return;
      // Only auto-select if it is still a valid Skyrim folder.
      if (await FsService.fileExists('$saved/Data/Skyrim.esm')) {
        config.folder = saved;
        currentPath = saved;
        isSkyrimFolder = true;
      }
    } catch (_) {}
  }

  // Load all config files from the selected game folder
  Future<void> loadConfigs() async {
    if (config.folder.isEmpty) return;
    final saveDir = Directory('${config.folder}/port/save');
    final gameDir = Directory(config.folder);

    // launcher_ini.txt (contains folder and all port settings, matching 0.60.4)
    final launcherIniFile = File('${saveDir.path}/launcher_ini.txt');
    launcherIni = await LauncherIni.load(launcherIniFile);
    // Sync config folder from launcherIni if present
    if (launcherIni.folder.isNotEmpty) {
      config.folder = launcherIni.folder;
    }

    // adv.txt
    final advFile = File('${saveDir.path}/adv.txt');
    advConfig = await AdvConfig.load(advFile);
    showAdvancedTab = advConfig.hasContent;

    // Sync launcherIni from config
    launcherIni.syncFromConfig(config);

    // Load SKSE plugin tick states from launcher_ini.txt
    await _loadSksePluginStates();

    notifyListeners();
  }

  // Save all configs
  Future<void> saveConfigs() async {
    if (config.folder.isEmpty) return;
    final saveDir = Directory('${config.folder}/port/save');

    await saveDir.create(recursive: true);
    launcherIni.folder = config.folder;
    // Compute window/swap chain size: max(1200x540, selected_resolution)
    // 0.60.4 behavior: window is at least 1200x540, but larger if user selects higher res
    final resolutions = LauncherConfig.computeResolutions(config.aspect, screenW, screenH);
    if (resolutions.isNotEmpty) {
      final entry = resolutions[config.res.clamp(0, resolutions.length - 1)];
      final int selectedW = entry[0];
      final int selectedH = entry[1];
      // Window = max(1200, selectedW) x max(540, selectedH)
      final int windowW = selectedW > 1200 ? selectedW : 1200;
      final int windowH = selectedH > 540 ? selectedH : 540;
      launcherIni.resolution = '${windowW}x${windowH}';
    }
    await launcherIni.save(File('${saveDir.path}/launcher_ini.txt'));
    await advConfig.save(File('${saveDir.path}/adv.txt'));
    await _writeDxvkConfig(saveDir);
  }

  Future<void> _writeDxvkConfig(Directory saveDir) async {
    final dxvkConf = File('${saveDir.path}/dxvk.conf');
    final buffer = StringBuffer();
    buffer.writeln('# Generated by Bestrim launcher - Hybrid Vulkan/DXVK config');
    buffer.writeln('# DO NOT EDIT MANUALLY - changes will be overwritten');
    buffer.writeln('');

    // Performance
    buffer.writeln('dxvk.enableStateCache = True');
    buffer.writeln('dxvk.numCompilerThreads = ${config.async == 1 ? 2 : 0}');

    // HUD
    String hud = '';
    if (config.fps == 1) hud = 'fps';
    if (config.fps == 2 || advConfig.compat['gpu_timing'] == 1) {
      hud = hud.isEmpty ? 'gpu' : '$hud,gpu';
    }
    if (hud.isNotEmpty) {
      buffer.writeln('dxvk.hud = $hud');
    }

    // Anisotropic filtering
    final anisoValues = [0, 2, 4, 8, 16];
    final aniso = anisoValues[config.aniso.clamp(0, 4)];
    buffer.writeln('d3d9.samplerAnisotropy = $aniso');

    // Frame rate cap
    final fpsCapValues = [0, 30, 40, 45, 50, 60];
    final maxFps = fpsCapValues[config.fpscap.clamp(0, 5)];
    if (maxFps > 0) {
      buffer.writeln('d3d9.maxFrameRate = $maxFps');
    }

    // VSync
    final vsync = advConfig.compat['vsync'] == 1;
    buffer.writeln('d3d9.presentInterval = ${vsync ? 1 : 0}');

    // Frame generation / frame pacing
    if (config.framegen == 2) {
      buffer.writeln('d3d9.frameGeneration = True');
    }

    // Checkerboard rendering
    if (config.checkerboard == 1) {
      buffer.writeln('d3d9.checkerboard = True');
    }

    // Compat flags (from AdvConfig)
    _writeCompatFlag(buffer, advConfig, 'bilinear', 'd3d9.bilinear');
    _writeCompatFlag(buffer, advConfig, 'potato', 'd3d9.potato');
    _writeCompatFlag(buffer, advConfig, 'flat', 'd3d9.flat');
    _writeCompatFlag(buffer, advConfig, 'mesh simplify', 'd3d9.mesh simplify');
    _writeCompatFlag(buffer, advConfig, 'cullpx', 'd3d9.cullpx');
    _writeCompatFlag(buffer, advConfig, 'lod', 'd3d9.lod');
    _writeCompatFlag(buffer, advConfig, 'light_lod', 'd3d9.light_lod');
    _writeCompatFlag(buffer, advConfig, 'fp16', 'd3d9.fp16');
    _writeCompatFlag(buffer, advConfig, 'no_post', 'd3d9.no_post');
    _writeCompatFlag(buffer, advConfig, 'hdr_r11', 'd3d9.hdr_r11');
    _writeCompatFlag(buffer, advConfig, 'hdr_rgba16f', 'd3d9.hdr_rgba16f');
    _writeCompatFlag(buffer, advConfig, 'no_target_clear', 'd3d9.lenientClear');
    _writeCompatFlag(buffer, advConfig, 'no_invariant', 'd3d9.no_invariant');
    _writeCompatFlag(buffer, advConfig, 'no_pass_hints', 'd3d9.no_pass_hints');
    _writeCompatFlag(buffer, advConfig, 'show_depth', 'd3d9.show_depth');

    // Custom present features (HDR tonemapping, frame pacing, etc.)
    buffer.writeln('');
    buffer.writeln('# Custom present features (handled by hybrid Vulkan present callback)');
    buffer.writeln('d3d9.customPresent.hdrTonemap = ${advConfig.compat['hdr_r11'] == 1 || advConfig.compat['hdr_rgba16f'] == 1 ? "True" : "False"}');
    buffer.writeln('d3d9.customPresent.framePacing = ${config.framegen == 2 ? "True" : "False"}');
    buffer.writeln('d3d9.customPresent.checkerboard = ${config.checkerboard == 1 ? "True" : "False"}');

    await dxvkConf.writeAsString(buffer.toString());
  }

  void _writeCompatFlag(StringBuffer buffer, AdvConfig adv, String compatKey, String dxvkKey) {
    if (adv.compat[compatKey] == 1) {
      buffer.writeln('$dxvkKey = True');
    }
  }


  // Folder browser
  Future<void> loadBrowser(String path) async {
    try {
      final dirs = await FsService.listDir(path);
      final isSkyrim = await FsService.fileExists('$path/Data/Skyrim.esm');
      folders = dirs;
      isSkyrimFolder = isSkyrim;
      currentPath = path;
      browserError = null;
      statusText = isSkyrim
          ? 'Skyrim folder detected (Data/Skyrim.esm) —\npress "Choose the Skyrim folder" to start'
          : 'Choose the Skyrim folder\n(the folder that contains Data/Skyrim.esm)';
    } catch (e) {
      folders = <String>[];
      isSkyrimFolder = false;
      browserError = 'Cannot read this folder (grant full file access).\n($e)';
      statusText = browserError!;
    }
    notifyListeners();
  }

  void browserUp() {
    if (currentPath == '/storage/emulated/0') return;
    final cut = currentPath.lastIndexOf('/');
    final parent = cut > 0 ? currentPath.substring(0, cut) : '/storage/emulated/0';
    loadBrowser(parent);
  }

  void browserEnter(String folderName) {
    loadBrowser('$currentPath/$folderName');
  }

  // F54: "Choose the Skyrim folder" SAVES the location (reference behavior:
  // the folder is stored in launcher.cfg; launching happens via PLAY/
  // CONTINUE in the footer, not from the browser).
  void browserChoose() {
    if (!isSkyrimFolder) {
      statusText = 'Not a Skyrim folder (Data/Skyrim.esm missing):\n$currentPath';
      notifyListeners();
      return;
    }
    final folderChanged = config.folder != currentPath;
    config.folder = currentPath;
    config.lastpreset = config.preset;
    // Remember the folder across restarts (reference behavior).
    _persistFolder(currentPath);
    if (folderChanged) {
      // Invalidate per-folder caches so the new folder is rescanned.
      pluginsLoaded = false;
      modsLoaded = false;
      pluginsScannedFolder = null; // F87: force rescan in the new folder
      modsScannedFolder = null; // F87: force rescan in the new folder
      _skseCacheFolder = null;
      _savesScannedFolder = null; // F76: ref rescans saves on folder change
      checkSaves().then((_) => notifyListeners());
    }
    saveConfigs().then((_) => loadConfigs());
    statusText = 'Skyrim folder saved:\n$currentPath';
    // Reference: after choosing, return to the main menu (not stay in the
    // browser). Pop the folder-browser submenu.
    popSubmenu();
    notifyListeners();
    loadPadMap(); // controller mappings live under the chosen folder
  }

  // Submenu navigation
  void pushSubmenu(String name) {
    _submenuStack.add(name);
    notifyListeners();
  }

  void popSubmenu() {
    if (_submenuStack.isNotEmpty) {
      _submenuStack.removeLast();
      notifyListeners();
    }
  }

  void clearSubmenus() {
    _submenuStack.clear();
    notifyListeners();
  }

  // Data files / Plugins
  Future<void> loadPlugins() async {
    if (config.folder.isEmpty) return;
    // F87: cached per folder — the Data files row calls loadPlugins() on
    // every tap, so re-entering the screen must not re-scan the Data dir.
    if (pluginsLoaded && pluginsScannedFolder == config.folder) return;
    final dataDir = Directory('${config.folder}/Data');
    if (!await dataDir.exists()) {
      plugins = <PluginInfo>[];
      pluginsScannedFolder = config.folder; // F87: empty-Data state is cacheable for the folder too.
      pluginsLoaded = true;
      notifyListeners();
      return;
    }
    // F87: async listing keeps the UI responsive while the directory is read.
    final files = await dataDir.list()
        .where((e) => e is File)
        .where((f) => f.path.toLowerCase().endsWith('.esp') ||
                       f.path.toLowerCase().endsWith('.esm') ||
                       f.path.toLowerCase().endsWith('.esl'))
        .cast<File>()
        .toList();
    // Reference: plugins are enabled by default. If a Plugins.txt already
    // exists (saved load order), respect it — a plugin is enabled iff it is
    // listed there. Skyrim.esm is always enabled.
    final pluginsTxt = File(
        '${config.folder}/port/save/AppData/Local/Skyrim/Plugins.txt');
    Set<String>? enabledSet;
    // F87: Plugins.txt line order IS the saved load order (saveLoadOrder
    // writes ALL plugins in load order, disabled prefixed with '*') — capture
    // it so the sort below restores the saved order including disabled plugins'
    // positions. Matching is case-insensitive.
    final savedOrder = <String>[];
    if (await pluginsTxt.exists()) {
      final set = <String>{};
      for (final line in await pluginsTxt.readAsLines()) {
        final t = line.trim();
        if (t.isNotEmpty && !t.startsWith('#')) {
          // Handle '*' prefix for disabled plugins (ref 0.60.4 format)
          final filename = t.startsWith('*') ? t.substring(1) : t;
          final isEnabled = !t.startsWith('*');
          set.add(filename);
          savedOrder.add(filename);
          // Pre-set enabled state for plugins listed in Plugins.txt
          // (will be applied after PluginInfo objects are created)
          _pluginsTxtEnabledState[filename.toLowerCase()] = isEnabled;
        }
      }
      // F74: an empty/whitespace-only Plugins.txt carries no user choice
      // (older builds wrote one when Play was pressed before Data files had
      // ever been opened) — treat it like a missing file so everything is
      // enabled by default.
      if (set.isNotEmpty) enabledSet = set;
    }
    // F87: read plugin headers in chunks of 8 with parallel awaits — the
    // sequential per-file await multiplied by large mod lists froze the UI;
    // 8-wide stays under Android's per-process file-handle limits.
    final list = <PluginInfo>[];
    for (int i = 0; i < files.length; i += 8) {
      final chunk =
          files.sublist(i, i + 8 > files.length ? files.length : i + 8);
      final built = await Future.wait(chunk.map<Future<PluginInfo>>((f) async {
        final p = PluginInfo.fromFile(f);
        if (enabledSet == null) {
          p.enabled = true; // first run: everything on
        } else {
          // Use enabled state from Plugins.txt (handles '*' prefix for disabled)
          final fromTxt = _pluginsTxtEnabledState[p.filename.toLowerCase()];
          p.enabled = fromTxt ?? (enabledSet.contains(p.filename) ||
              p.filename.toLowerCase() == 'skyrim.esm');
        }
        // Parse this plugin's masters from its TES4 header (reference
        // FUN_078b1c38). Only the file head is read, so this stays fast.
        p.masters = await PluginFile.readMasters(f.path);
        return p;
      }));
      list.addAll(built); // Future.wait preserves the chunk order
    }
    // Keep _pluginsTxtEnabledState for _deriveModEnabledFromPlugins() to use
    // for nested mods whose plugins are not in Data-root plugin list.
    if (savedOrder.isNotEmpty) {
      // F87: restore the saved load order. rank(p) = index of p.filename in
      // Plugins.txt (case-insensitive); Skyrim.esm always first; plugins not
      // listed (new or disabled) rank after every listed one, alphabetically
      // among themselves. Ranks compare as ints first, then names — the
      // comparator is a total order.
      final savedRank = <String, int>{};
      for (int i = 0; i < savedOrder.length; i++) {
        savedRank.putIfAbsent(savedOrder[i].toLowerCase(), () => i);
      }
      final unlisted = <PluginInfo>[];
      for (final p in list) {
        final lower = p.filename.toLowerCase();
        if (lower != 'skyrim.esm' && !savedRank.containsKey(lower)) {
          unlisted.add(p);
        }
      }
      unlisted.sort((a, b) => a.name.compareTo(b.name));
      final unlistedRank = <String, int>{};
      for (int i = 0; i < unlisted.length; i++) {
        unlistedRank[unlisted[i].filename.toLowerCase()] =
            savedOrder.length + i;
      }
      int rankOf(PluginInfo p) {
        final lower = p.filename.toLowerCase();
        if (lower == 'skyrim.esm') return -1; // always sorts first
        return savedRank[lower] ?? unlistedRank[lower]!;
      }
      list.sort((a, b) {
        final c = rankOf(a).compareTo(rankOf(b));
        if (c != 0) return c;
        return a.name.compareTo(b.name);
      });
    } else {
      list.sort((a, b) {
        // ESM/ESL first, then by load order
        if (a.isMaster != b.isMaster) return a.isMaster ? -1 : 1;
        return a.name.compareTo(b.name);
      });
    }
    for (int i = 0; i < list.length; i++) {
      list[i].loadOrder = i;
    }
    plugins = list;
    // Dependency validation (reference monolith ~line 3180). The reference
    // UNTICKS a plugin whose master is missing from Data or unticked; per
    // explicit user request (F74) the port only WARNS — plugins keep their
    // loaded state and the messages are informational (reference strings
    // kept). Skyrim.esm is never reported.
    loadOrderMessages = <String>[];
    final byName = <String, PluginInfo>{};
    for (final p in plugins) {
      byName[p.filename.toLowerCase()] = p;
    }
    for (final p in plugins) {
      if (!p.enabled) continue;
      if (p.filename.toLowerCase() == 'skyrim.esm') continue;
      for (final m in p.masters) {
        final mp = byName[m.toLowerCase()];
        if (mp == null) {
          loadOrderMessages
              .add('${p.filename} needs $m (not in Data): unticked');
          break;
        } else if (!mp.enabled) {
          loadOrderMessages
              .add('${p.filename} needs $m, which is unticked');
          break;
        }
      }
    }
    pluginsScannedFolder = config.folder; // F87: cache this scan
    pluginsLoaded = true;
    notifyListeners();
  }

  // F77: reference auto-order (monolith ~line 2990, decoded). Greedy
  // topological placement in two passes — pass 0 places masters (.esm/.esl;
  // Skyrim.esm forced first), pass 1 places the rest. A plugin is placeable
  // when every master that EXISTS in the list is already placed (masters
  // missing from the list are ignored here; the dependency pass reports
  // them). Each placement rescans from the start; the loop repeats until no
  // progress. Unplaced remainder (circular deps) is appended in scan order.
  //
  // Then, exactly like the reference:
  //  - moved count = plugins whose position changed;
  //  - dependency pass: a plugin whose master is MISSING from Data is
  //    UNTICKED and reported ("... (not in Data): unticked"); a plugin whose
  //    master is present but UNTICKED is only reported ("... which is
  //    unticked") — reference asymmetry. Every violation counts; only the
  //    first message is shown; Skyrim.esm is exempt. (Note: this is the
  //    explicit Auto-order action — the load-time check stays warning-only
  //    per the F74 request.)
  //  - status message: "Auto-order: %d file(s) moved" [+ "; <first msg>" +
  //    " (and more)" when more than one dependency message]. Auto-order does
  //    NOT persist — the user saves with the Save button (ref parity).
  String autoOrderMessage = '';

  void autoOrder() {
    if (plugins.isEmpty) {
      autoOrderMessage = '';
      notifyListeners();
      return;
    }
    final n = plugins.length;
    final placed = List<bool>.filled(n, false);
    final order = <int>[];
    final oldPos = <String, int>{};
    for (int i = 0; i < n; i++) {
      oldPos[plugins[i].filename.toLowerCase()] = i;
    }

    bool isMaster(PluginInfo p) {
      final f = p.filename.toLowerCase();
      return f.endsWith('.esm') || f.endsWith('.esl');
    }

    for (int pass = 0; pass < 2; pass++) {
      final wantMaster = pass == 0;
      bool progress = true;
      while (progress) {
        progress = false;
        for (int i = 0; i < n; i++) {
          if (placed[i]) continue;
          final p = plugins[i];
          if (isMaster(p) != wantMaster) continue;
          if (p.filename.toLowerCase() == 'skyrim.esm') {
            placed[i] = true;
            order.add(i);
            progress = true;
            break; // rescan from the start (ref behavior)
          }
          // Ready when every master that exists in the list is placed.
          bool ready = true;
          for (final m in p.masters) {
            final ml = m.toLowerCase();
            for (int j = 0; j < n; j++) {
              if (j == i || placed[j]) continue;
              if (plugins[j].filename.toLowerCase() == ml) {
                ready = false;
                break;
              }
            }
            if (!ready) break;
          }
          if (ready) {
            placed[i] = true;
            order.add(i);
            progress = true;
            break;
          }
        }
      }
    }
    // Unplaced remainder (circular deps / edge cases): append in scan order.
    for (int i = 0; i < n; i++) {
      if (!placed[i]) order.add(i);
    }

    final newPlugins = <PluginInfo>[for (final i in order) plugins[i]];
    for (int i = 0; i < n; i++) {
      newPlugins[i].loadOrder = i;
    }
    plugins = newPlugins;

    int moved = 0;
    for (int i = 0; i < n; i++) {
      if (oldPos[plugins[i].filename.toLowerCase()] != i) moved++;
    }

    // Dependency pass (reference: violations counted, first message shown).
    loadOrderMessages = <String>[];
    int missingCount = 0, untickedCount = 0;
    String? firstMsg;
    final byName = <String, PluginInfo>{};
    for (final p in plugins) {
      byName[p.filename.toLowerCase()] = p;
    }
    for (final p in plugins) {
      if (!p.enabled) continue;
      if (p.filename.toLowerCase() == 'skyrim.esm') continue;
      for (final m in p.masters) {
        final mp = byName[m.toLowerCase()];
        if (mp == null) {
          p.enabled = false; // ref unticks on missing master (auto-order)
          missingCount++;
          firstMsg ??= '${p.filename} needs $m (not in Data): unticked';
        } else if (!mp.enabled) {
          untickedCount++;
          firstMsg ??= '${p.filename} needs $m, which is unticked';
        }
      }
    }

    final total = missingCount + untickedCount;
    final sb = StringBuffer('Auto-order: $moved file(s) moved');
    if (firstMsg != null) {
      sb.write('; $firstMsg');
      if (total > 1) sb.write(' (and more)');
    }
    autoOrderMessage = sb.toString();
    notifyListeners();
  }

  Future<void> saveLoadOrder() async {
    if (config.folder.isEmpty) return;
    // F74: never write Plugins.txt from an uninitialized plugin list — an
    // empty file would later be read as "everything unticked". (Old builds
    // poisoned the file this way when Play was pressed before the Data
    // files screen had ever been opened.)
    if (!pluginsLoaded) await loadPlugins();
    final saveDir = Directory('${config.folder}/port/save/AppData/Local/Skyrim');
    await saveDir.create(recursive: true);

    final pluginsTxt = File('${saveDir.path}/Plugins.txt');
    final loadorderTxt = File('${saveDir.path}/loadorder.txt');

    // Reference 0.60.4: Plugins.txt contains ALL plugins in load order,
    // disabled plugins prefixed with '*'. This preserves the full order
    // including disabled plugins' positions.
    final allPlugins = List<PluginInfo>.from(plugins)
      ..sort((a, b) => a.loadOrder.compareTo(b.loadOrder));

    final buffer = StringBuffer();
    for (final p in allPlugins) {
      buffer.writeln('${p.enabled ? '' : '*'}${p.filename}');
    }
    await pluginsTxt.writeAsString(buffer.toString());

    final loBuffer = StringBuffer();
    loBuffer.writeln('# written by the Skyrim launcher');
    for (final p in allPlugins) {
      loBuffer.writeln('${p.enabled ? '' : '*'}${p.filename}');
    }
    await loadorderTxt.writeAsString(loBuffer.toString());

    // Keep _pluginsTxtEnabledState in sync for nested mod derivation.
    _pluginsTxtEnabledState.clear();
    for (final p in allPlugins) {
      _pluginsTxtEnabledState[p.filename.toLowerCase()] = p.enabled;
    }

    // Touch mtimes in 60s increments (all plugins, matching ref behavior)
    int mtime = DateTime.now().millisecondsSinceEpoch;
    for (final p in allPlugins) {
      await FsService.setMtime('${config.folder}/Data/${p.filename}', mtime);
      mtime += 60000;
    }
  }

  // Mods
  // Reference FUN_078af818 scans <game>/Data for .esp/.esm/.esl/.bsa and
  // builds the mod list (Needs SKSE from .pex scripts / SKSE plugin DLLs,
  // SE-archive detection). The previous version only looked at subdirectories,
  // so loose-file mods (.esp directly in Data) and SKSE plugin .dll files were
  // never shown. Now it surfaces: mod folders, loose Data-root files, and
  // Data/SKSE/Plugins DLLs.
  Future<void> loadMods() async {
    if (config.folder.isEmpty) return;
    // F87: cached per folder — the Mods row calls loadMods() on every tap.
    // Re-deriving tick state is cheap and in-memory; SKSE detection stays
    // forced (two exists() stats) so deletions still reflect immediately.
    if (modsLoaded && modsScannedFolder == config.folder) {
      _deriveModEnabledFromPlugins();
      await detectSKSE(force: true);
      await syncSkseToggle();
      notifyListeners();
      return;
    }
    final dataDir = Directory('${config.folder}/Data');
    mods = <ModInfo>[];
    sksePlugins = <String>[];
    if (!await dataDir.exists()) {
      // F87: empty-Data state is cacheable for the folder too.
      modsScannedFolder = config.folder;
      modsLoaded = true;
      // Force: re-entering the Mods screen must reflect deletions (the user
      // asked for "file SKSE terhapus -> status berubah"). Detection is two
      // exists() checks, so forcing is cheap.
      await detectSKSE(force: true);
      await syncSkseToggle();
      notifyListeners();
      return;
    }
    // F87: async listing keeps the UI responsive while the directory is read.
    final entries = await dataDir.list().toList();

    // 1) Mod folders (subdirectories containing plugins/archives/scripts).
    // Process in chunks of 8 to avoid blocking UI (like loadPlugins).
    final dirEntries = entries.whereType<Directory>().toList();
    for (int i = 0; i < dirEntries.length; i += 8) {
      final chunk = dirEntries.sublist(i, i + 8 > dirEntries.length ? dirEntries.length : i + 8);
      final built = await Future.wait(chunk.map((d) async => await ModInfo.fromDirectory(d)));
      for (final mod in built) {
        if (mod != null) mods.add(mod);
      }
    }

    // 2) Loose plugin files directly in Data: each .esp/.esm/.esl is its own
    // mod entry (reference 0.60.4 lists them individually, not grouped).
    // BSA archives are NOT shown as separate mods — they're asset containers
    // without plugins, and the reference doesn't list them as toggleable mods.
    for (final e in entries) {
      if (e is! File) continue;
      final lower = e.path.toLowerCase();
      final name = e.path.split('/').last;
      if (lower.endsWith('.esp') || lower.endsWith('.esm') ||
          lower.endsWith('.esl')) {
        mods.add(ModInfo(
          name: name,
          path: dataDir.path,
          plugins: [name],
          archives: const <String>[],
          needsSKSE: false,
          hasSKSEPlugin: false,
          isSEArchive: false,
        ));
      } else if (lower.endsWith('.dll')) {
        sksePlugins.add(name);
      }
    }

    // 3) SKSE plugin DLLs in Data/SKSE/Plugins. Reference lists these under
    // their own "SKSE plugins" section header (ref ~line 4916), separate
    // from the mod rows — kept in sksePlugins, not in mods.
    final sksePluginsDir = Directory('${config.folder}/Data/SKSE/Plugins');
    if (await sksePluginsDir.exists()) {
      final names = (await sksePluginsDir.list()
          .where((e) => e is File)
          .cast<File>()
          .where((f) => f.path.toLowerCase().endsWith('.dll'))
          .map((f) => f.path.split('/').last)
          .toList())
        ..sort((a, b) => a.toLowerCase().compareTo(b.toLowerCase()));
      sksePlugins.addAll(names);
    }

    // Reference 0.60.4: mod tick state is DERIVED from plugin states
    // (Plugins.txt), not persisted separately. Ensure plugins are loaded
    // so we can derive mod enabled state from their plugin states.
    if (!pluginsLoaded) await loadPlugins();
    _deriveModEnabledFromPlugins();

    // F87: full scan complete — cache it for this folder.
    modsScannedFolder = config.folder;
    modsLoaded = true;
    await detectSKSE(force: true);
    await syncSkseToggle();
    notifyListeners();
  }

  // Reference 0.60.4: toggling a mod toggles all its plugins in the Data
  // Files screen. Find plugins belonging to this mod and toggle them.
  void toggleModPlugins(ModInfo mod, bool enabled) {
    // F87: match case-insensitively — device-storage names can differ in
    // case from the names recorded on the mod.
    bool anyMatched = false;
    for (final p in plugins) {
      // A plugin belongs to this mod if its filename is in the mod's
      // plugin list. (PluginInfo only has filename, not full path.)
      if (mod.plugins
          .any((pf) => pf.toLowerCase() == p.filename.toLowerCase())) {
        p.enabled = enabled;
        anyMatched = true;
      }
    }
    if (!anyMatched) {
      // F87: the mod's plugins are absent from the Data-root plugin list
      // (archive-only or nested-folder mods) — set the flag directly so the
      // toggle has a visible effect.
      mod.enabled = enabled;
      // For nested/archive-only mods, persist to Plugins.txt immediately
      saveLoadOrder();
      return;
    }
    // Re-derive mod enabled state from the updated plugin states.
    _deriveModEnabledFromPlugins();
    // Persist plugin states to Plugins.txt immediately (0.60.4 only saves on
    // explicit "Save load order", but users expect instant save when toggling).
    saveLoadOrder();
  }

  // Reference 0.60.4: mod tick state is DERIVED from plugin states.
  // A mod is "enabled" if any of its plugins are enabled in the plugins list.
  // This matches the reference behavior where toggling a mod toggles its
  // plugins in the Data Files screen.
  // For mods whose plugins are in Data-root list, derive from plugin states.
  // For nested mods (plugins not in Data-root), derive from Plugins.txt
  // (_pluginsTxtEnabledState) which contains enabled state for all plugins
  // listed in Plugins.txt (including those not in Data-root).
  void _deriveModEnabledFromPlugins() {
    final pluginEnabled = <String, bool>{};
    for (final p in plugins) {
      pluginEnabled[p.filename.toLowerCase()] = p.enabled;
    }
    for (final m in mods) {
      final present = m.plugins
          .where((pf) => pluginEnabled.containsKey(pf.toLowerCase()))
          .toList();
      if (present.isNotEmpty) {
        // Mod has plugins in Data-root list: derive from their states.
        m.enabled = present.any((pf) => pluginEnabled[pf.toLowerCase()]!);
      } else {
        // Nested mod: check Plugins.txt for its plugins' enabled state.
        final fromTxt = m.plugins
            .where((pf) => _pluginsTxtEnabledState.containsKey(pf.toLowerCase()))
            .toList();
        if (fromTxt.isNotEmpty) {
          m.enabled = fromTxt.any((pf) => _pluginsTxtEnabledState[pf.toLowerCase()]!);
        }
        // If none in Plugins.txt either, keep mod's own flag (default true).
      }
    }
  }

  // SKSE detection cache file (app-private files dir): "<folder>\n<status>\n
  // <detail>". The reference caches its (expensive) detection per folder too
  // ("skse-detect: %s %s (cached)", FUN_078af818 ~line 41267); this persists
  // that cache across restarts. [force] bypasses both caches — used after a
  // SKSE download/install and when re-entering the Mods screen so a deleted
  // SKSE file flips the status immediately.
  static const String _kSkseCacheFile = 'skse_cache.txt';

  Future<void> _writeSkseCache(String status, String detail) async {
    try {
      final dir = await FsService.getAppFilesDir();
      if (dir == null || dir.isEmpty) return;
      await File('$dir/$_kSkseCacheFile')
          .writeAsString('${config.folder}\n$status\n$detail');
    } catch (_) {}
  }

  Future<bool> _readSkseCache() async {
    try {
      final dir = await FsService.getAppFilesDir();
      if (dir == null || dir.isEmpty) return false;
      final f = File('$dir/$_kSkseCacheFile');
      if (!await f.exists()) return false;
      final lines = await f.readAsLines();
      if (lines.length < 2) return false;
      if (lines[0] != config.folder) return false;
      final status = lines[1];
      if (status.isEmpty || status == 'unknown') return false;
      skseStatus = status;
      skseStatusDetail = lines.length > 2 ? lines[2] : '';
      _skseCacheFolder = config.folder;
      return true;
    } catch (_) {
      return false;
    }
  }

  // [force] re-checks even when the folder is unchanged (used after a SKSE
  // download/install and when entering the Mods screen). Without force the
  // result is cached per folder (in memory and on disk).
  //
  // The two files checked are exactly the ones the reference names in its
  // "Not installed" messages (ref ~line 3764/3767): skse_1_9_32.dll in the
  // game folder and Data/Scripts/skse.pex.
  Future<void> detectSKSE({bool force = false}) async {
    if (config.folder.isEmpty) {
      skseStatus = 'not_installed';
      skseStatusDetail = '';
      _skseCacheFolder = null;
      return;
    }
    if (!force) {
      if (_skseCacheFolder == config.folder && skseStatus != 'unknown') {
        return; // cached in memory for this folder
      }
      if (await _readSkseCache()) return; // cached on disk for this folder
    }
    final dll = File('${config.folder}/skse_1_9_32.dll');
    final scripts = File('${config.folder}/Data/Scripts/skse.pex');
    final hasDll = await dll.exists();
    final hasScripts = await scripts.exists();
    if (!hasDll) {
      skseStatus = 'missing_dll';
      skseStatusDetail = 'skse_1_9_32.dll is missing from the game folder.';
    } else if (!hasScripts) {
      skseStatus = 'missing_scripts';
      skseStatusDetail = 'SKSE\'s scripts (Data/Scripts/skse.pex) are missing.';
    } else {
      skseStatus = 'installed';
      skseStatusDetail = 'SKSE 1.7.3 from skse.silverlock.org, unpacked into the game folder.';
    }
    _skseCacheFolder = config.folder;
    await _writeSkseCache(skseStatus, skseStatusDetail);
  }

  // Reference init (~line 1740): if a folder is chosen, SKSE is not
  // installed, and the SKSE toggle is on, force the toggle off and save.
  // This is what makes the status flip to "SKSE off"/"not installed" when
  // the user deletes the SKSE files.
  Future<void> syncSkseToggle() async {
    if (config.folder.isEmpty) return;
    if (skseStatus != 'installed' && config.skse == 1) {
      config.skse = 0;
      try {
        await saveConfigs();
      } catch (_) {}
    }
  }

  // Manual SKSE on/off toggle from the SKSE screen. Reference: the
  // "Installed" row carries the toggle bound to DAT_07afc638 (ref ~line
  // 3792); flipping it saves the config (FUN_078ad5f8).
  Future<void> setSkse(bool on) async {
    config.skse = on ? 1 : 0;
    try {
      await saveConfigs();
    } catch (_) {}
    notifyListeners();
  }

  // After a SKSE download/extract: re-detect for real, and if SKSE is now
  // installed force the toggle on and save (reference SKSE-screen handler
  // ~line 3744: installed -> skse=1; save).
  Future<void> afterSkseInstall() async {
    await detectSKSE(force: true);
    if (skseStatus == 'installed' && config.skse != 1) {
      config.skse = 1;
      try {
        await saveConfigs();
      } catch (_) {}
    }
    notifyListeners();
  }

  // Languages
  Future<void> loadLanguages() async {
    // From pointer table 0x7af35a8 / 0x7af2d18 in libmain.so
    languages = [
      LanguageInfo('en', 'English'),
      LanguageInfo('de', 'Deutsch'),
      LanguageInfo('fr', 'Français'),
      LanguageInfo('es', 'Español'),
      LanguageInfo('it', 'Italiano'),
      LanguageInfo('pl', 'Polski'),
      LanguageInfo('ru', 'Русский'),
      LanguageInfo('ja', '日本語'),
      LanguageInfo('zh', '简体中文'),
      LanguageInfo('pt', 'Português'),
      LanguageInfo('tr', 'Türkçe'),
      LanguageInfo('nl', 'Nederlands'),
      LanguageInfo('sv', 'Svenska'),
      LanguageInfo('no', 'Norsk'),
      LanguageInfo('fi', 'Suomi'),
      LanguageInfo('da', 'Dansk'),
      LanguageInfo('cs', 'Čeština'),
      LanguageInfo('hu', 'Magyar'),
      LanguageInfo('ro', 'Română'),
      LanguageInfo('uk', 'Українська'),
    ];
    languagesLoaded = true;
    notifyListeners();
  }

  // Language files missing for the selected language. Reference 0.60.4
  // FUN_078b6340: for every loaded plugin, the three files
  // <plugin>_<Language>.STRINGS/.DLSTRINGS/.ILSTRINGS must exist in
  // Data/Strings (or inside a BSA). A missing file for an official plugin
  // (Skyrim, Update, Dawnguard, HearthFires, Dragonborn, HighResTexturePack)
  // blocks launch. Returns the missing official filenames (empty = all there).
  Future<List<String>> missingLanguageFiles(int langIndex) async {
    final missing = <String>[];
    if (config.folder.isEmpty || langIndex < 0 || langIndex >= languages.length) {
      return missing;
    }
    final langName = languages[langIndex].name;
    final dataDir = Directory('${config.folder}/Data');
    if (!await dataDir.exists()) return missing;
    // Loaded plugins: the two base masters plus whatever Plugins.txt lists
    // (reference seeds Skyrim.esm + Update.esm, then appends the file).
    final plugins = <String>['Skyrim.esm', 'Update.esm'];
    final pluginsTxt = File('${config.folder}/port/save/AppData/Local/Skyrim/Plugins.txt');
    if (await pluginsTxt.exists()) {
      for (final raw in await pluginsTxt.readAsLines()) {
        var line = raw.trim();
        if (line.startsWith('*')) line = line.substring(1);
        if (line.isEmpty || line.startsWith('#')) continue;
        final lower = line.toLowerCase();
        if (lower == 'skyrim.esm' || lower == 'update.esm') continue;
        plugins.add(line);
      }
    }
    // Official plugins whose missing strings block launch (FUN_078b6340 bVar6).
    const official = <String>{
      'skyrim.esm', 'update.esm', 'dawnguard.esm', 'hearthfires.esm',
      'dragonborn.esm', 'highrestexturepack01.esp', 'highrestexturepack02.esp',
      'highrestexturepack03.esp',
    };
    // ponytail: only loose files in Data/Strings are checked. Reference also
    // scans inside .bsa archives; add that when a mod ships strings only in a BSA.
    final present = <String>{};
    final stringsDir = Directory('${dataDir.path}/Strings');
    if (await stringsDir.exists()) {
      await for (final e in stringsDir.list()) {
        if (e is File) present.add(e.uri.pathSegments.last.toLowerCase());
      }
    }
    for (final plugin in plugins) {
      if (!official.contains(plugin.toLowerCase())) continue;
      final dot = plugin.lastIndexOf('.');
      final base = dot > 0 ? plugin.substring(0, dot) : plugin;
      for (final ext in const ['STRINGS', 'DLSTRINGS', 'ILSTRINGS']) {
        final name = '${base}_$langName.$ext';
        if (!present.contains(name.toLowerCase())) missing.add(name);
      }
    }
    return missing;
  }

  // Apply preset and notify
  void applyPreset(int p) {
    config.applyPreset(p);
    notifyListeners();
    saveConfigs();
  }

  // Set compat flag (from Advanced screen)
  void setCompatFlag(String key, int value) {
    if (AdvConfig.compatKeys.contains(key)) {
      advConfig.compat[key] = value;
      notifyListeners();
      saveConfigs();
    }
  }

  // Toggle boolean config
  void toggleBool(String key) {
    bool? current;
    void set(bool v) {
      switch (key) {
        case 'skse': config.skse = v ? 1 : 0; break;
        case 'skseoff': config.skseoff = v ? 1 : 0; break;
        case 'modoff': config.modoff = v ? 1 : 0; break;
        case 'modsinit': config.modsinit = v ? 1 : 0; break;
        case 'skseforce': config.skseforce = v ? 1 : 0; break;
        case 'seforce': config.seforce = v ? 1 : 0; break;
        case 'aa': config.aa = v ? 1 : 0; break;
        case 'fxaa': config.fxaa = v ? 1 : 0; break;
        case 'dof': config.dof = v ? 1 : 0; break;
        case 'touch': config.touch = v ? 1 : 0; break;
        case 'direct_touch': config.direct_touch = v ? 1 : 0; FsService.setDirectTouch(v); break;
        case 'nintendo': config.nintendo = v ? 1 : 0; break;
        case 'nativeui': config.nativeui = v ? 1 : 0; break;
        case 'noshadow': config.noshadow = v ? 1 : 0; break;
        case 'notrees': config.notrees = v ? 1 : 0; break;
        case 'nograss': config.nograss = v ? 1 : 0; break;
        case 'noweather': config.noweather = v ? 1 : 0; break;
        case 'async': config.async = v ? 1 : 0; break;
        case 'checkerboard': config.checkerboard = v ? 1 : 0; break;
        case 'eofis': config.eofis = v ? 1 : 0; break;
        case 'dualmap': config.dualmap = v ? 1 : 0; break;
        case 'stickshow': config.stickshow = v ? 1 : 0; break;
        case 'gyro': config.gyro = v ? 1 : 0; break;
        case 'ctxvis2': config.ctxvis2 = v ? 1 : 0; break;
        case 'nobadge': config.nobadge = v ? 1 : 0; break;
        case 'tint': config.tint = v ? 1 : 0; break;
        case 'noicons': config.noicons = v ? 1 : 0; break;
        case 'nobtnlook': config.nobtnlook = v ? 1 : 0; break;
        case 'vtxopt': config.vtxopt = v ? 1 : 0; break;
        case 'meshlod': config.meshlod = v ? 1 : 0; break;
        case 'devicelock': config.devicelock = v ? 1 : 0; break;
        case 'stockaudio': config.stockaudio = v ? 1 : 0; break;
        case 'initbarrier': config.initbarrier = v ? 1 : 0; break;
        case 'lxwater': config.lxwater = v ? 1 : 0; break;
        case 'potato': config.potato = v ? 1 : 0; break;
        case 'flat': config.flat = v ? 1 : 0; break;
        case 'simp': config.simp = v ? 1 : 0; break;
        case 'cullpx': config.cullpx = v ? 1 : 0; break;
        case 'wdepth': config.wdepth = v ? 1 : 0; break;
        case 'cube': config.cube = v ? 1 : 0; break;
        case 'lod': config.lod = v ? 1 : 0; break;
        case 'lightlod': config.lightlod = v ? 1 : 0; break;
        case 'bilinear': config.bilinear = v ? 1 : 0; break;
        case 'fp16': config.fp16 = v ? 1 : 0; break;
        default: return;
      }
    }
    // Get current value
    switch (key) {
      case 'skse': current = config.skse != 0; break;
      case 'skseoff': current = config.skseoff != 0; break;
      case 'modoff': current = config.modoff != 0; break;
      case 'modsinit': current = config.modsinit != 0; break;
      case 'skseforce': current = config.skseforce != 0; break;
      case 'seforce': current = config.seforce != 0; break;
      case 'aa': current = config.aa != 0; break;
      case 'fxaa': current = config.fxaa != 0; break;
      case 'dof': current = config.dof != 0; break;
      case 'touch': current = config.touch != 0; break;
      case 'nintendo': current = config.nintendo != 0; break;
      case 'nativeui': current = config.nativeui != 0; break;
      case 'noshadow': current = config.noshadow != 0; break;
      case 'notrees': current = config.notrees != 0; break;
      case 'nograss': current = config.nograss != 0; break;
      case 'noweather': current = config.noweather != 0; break;
      case 'async': current = config.async != 0; break;
      case 'checkerboard': current = config.checkerboard != 0; break;
      case 'eofis': current = config.eofis != 0; break;
      case 'dualmap': current = config.dualmap != 0; break;
      case 'stickshow': current = config.stickshow != 0; break;
      case 'gyro': current = config.gyro != 0; break;
      case 'ctxvis2': current = config.ctxvis2 != 0; break;
      case 'nobadge': current = config.nobadge != 0; break;
      case 'tint': current = config.tint != 0; break;
      case 'noicons': current = config.noicons != 0; break;
      case 'nobtnlook': current = config.nobtnlook != 0; break;
      case 'vtxopt': current = config.vtxopt != 0; break;
      case 'meshlod': current = config.meshlod != 0; break;
      case 'devicelock': current = config.devicelock != 0; break;
      case 'stockaudio': current = config.stockaudio != 0; break;
      case 'initbarrier': current = config.initbarrier != 0; break;
      case 'lxwater': current = config.lxwater != 0; break;
      case 'potato': current = config.potato != 0; break;
      case 'flat': current = config.flat != 0; break;
      case 'simp': current = config.simp != 0; break;
      case 'cullpx': current = config.cullpx != 0; break;
      case 'wdepth': current = config.wdepth != 0; break;
      case 'cube': current = config.cube != 0; break;
      case 'lod': current = config.lod != 0; break;
      case 'lightlod': current = config.lightlod != 0; break;
      case 'bilinear': current = config.bilinear != 0; break;
      case 'fp16': current = config.fp16 != 0; break;
      default: return;
    }
    set(!(current ?? false));
    notifyListeners();
    saveConfigs();
  }

  // Increment/decrement selector
  void incSelector(String key) {
    int maxVal = 0;
    int current = 0;
    void set(int v) {
      switch (key) {
        case 'preset': config.preset = v; break;
        case 'aspect': {
          config.aspect = v;
          // F57: ref clamps the resolution selection on aspect change
          final resList = LauncherConfig.computeResolutions(
              config.aspect, screenW, screenH);
          config.res = LauncherConfig.clampResSelection(config.res, resList);
          break;
        }
        case 'res': config.res = v; break;
        case 'aniso': config.aniso = v; break;
        case 'texq': config.texq = v; break;
        case 'shadow': config.shadow = v; break;
        case 'decals': config.decals = v; break;
        case 'blur': config.blur = v; break;
        case 'fade': config.fade = v; break;
        case 'fpscap': config.fpscap = v; break;
        case 'fps': config.fps = v; break;
        case 'particles': config.particles = v; break;
        case 'nostick': config.nostick = v.clamp(0, 2); break;
        case 'framegen': config.framegen = v == 1 ? 2 : (v == 2 ? 0 : 0); break;
        case 'nativeui': config.nativeui = v; break;
        case 'cpumode': config.cpumode = v; break;
        case 'uilang': config.uilang = v; break;
        case 'lang': config.lang = v; break;
      }
    }
    switch (key) {
      case 'preset': maxVal = 5; current = config.preset; break;
      case 'aspect': maxVal = 4; current = config.aspect; break;
      case 'res': {
        // F57: dynamic count from the reference resolution list
        final count = LauncherConfig.computeResolutions(
            config.aspect, screenW, screenH).length;
        maxVal = count > 0 ? count - 1 : 0;
        current = config.res.clamp(0, maxVal);
        break;
      }
      case 'aniso': maxVal = 4; current = config.aniso; break;
      case 'texq': maxVal = 2; current = config.texq; break;
      case 'shadow': maxVal = 3; current = config.shadow; break;
      case 'decals': maxVal = 3; current = config.decals; break;
      case 'blur': maxVal = 2; current = config.blur; break;
      case 'fade': maxVal = 4; current = config.fade; break;
      case 'fpscap': maxVal = 5; current = config.fpscap; break;
      case 'fps': maxVal = 2; current = config.fps; break;
      case 'particles': maxVal = 3; current = config.particles; break;
      case 'nostick': maxVal = 2; current = config.nostick; break;
      case 'framegen': maxVal = 1; current = config.framegen == 2 ? 1 : 0; break;
      case 'nativeui': maxVal = 3; current = config.nativeui; break;
      case 'cpumode': maxVal = 3; current = config.cpumode; break;
      case 'uilang': maxVal = languages.length - 1; current = config.uilang; break;
      case 'lang': maxVal = languages.length - 1; current = config.lang; break;
      default: return;
    }
    set((current + 1) % (maxVal + 1));
    notifyListeners();
    saveConfigs();
  }

  void decSelector(String key) {
    int maxVal = 0;
    int current = 0;
    void set(int v) {
      switch (key) {
        case 'preset': config.preset = v; break;
        case 'aspect': {
          config.aspect = v;
          // F57: ref clamps the resolution selection on aspect change
          final resList = LauncherConfig.computeResolutions(
              config.aspect, screenW, screenH);
          config.res = LauncherConfig.clampResSelection(config.res, resList);
          break;
        }
        case 'res': config.res = v; break;
        case 'aniso': config.aniso = v; break;
        case 'texq': config.texq = v; break;
        case 'shadow': config.shadow = v; break;
        case 'decals': config.decals = v; break;
        case 'blur': config.blur = v; break;
        case 'fade': config.fade = v; break;
        case 'fpscap': config.fpscap = v; break;
        case 'fps': config.fps = v; break;
        case 'particles': config.particles = v; break;
        case 'nostick': config.nostick = v.clamp(0, 2); break;
        case 'framegen': config.framegen = v == 1 ? 2 : (v == 2 ? 0 : 0); break;
        case 'nativeui': config.nativeui = v; break;
        case 'cpumode': config.cpumode = v; break;
        case 'uilang': config.uilang = v; break;
        case 'lang': config.lang = v; break;
      }
    }
    switch (key) {
      case 'preset': maxVal = 5; current = config.preset; break;
      case 'aspect': maxVal = 4; current = config.aspect; break;
      case 'res': {
        // F57: dynamic count from the reference resolution list
        final count = LauncherConfig.computeResolutions(
            config.aspect, screenW, screenH).length;
        maxVal = count > 0 ? count - 1 : 0;
        current = config.res.clamp(0, maxVal);
        break;
      }
      case 'aniso': maxVal = 4; current = config.aniso; break;
      case 'texq': maxVal = 2; current = config.texq; break;
      case 'shadow': maxVal = 3; current = config.shadow; break;
      case 'decals': maxVal = 3; current = config.decals; break;
      case 'blur': maxVal = 2; current = config.blur; break;
      case 'fade': maxVal = 4; current = config.fade; break;
      case 'fpscap': maxVal = 5; current = config.fpscap; break;
      case 'fps': maxVal = 2; current = config.fps; break;
      case 'particles': maxVal = 3; current = config.particles; break;
      case 'nostick': maxVal = 2; current = config.nostick; break;
      case 'framegen': maxVal = 1; current = config.framegen == 2 ? 1 : 0; break;
      case 'nativeui': maxVal = 3; current = config.nativeui; break;
      case 'cpumode': maxVal = 3; current = config.cpumode; break;
      case 'uilang': maxVal = languages.length - 1; current = config.uilang; break;
      case 'lang': maxVal = languages.length - 1; current = config.lang; break;
      default: return;
    }
    set((current - 1 + maxVal + 1) % (maxVal + 1));
    notifyListeners();
    saveConfigs();
  }

  String getSelectorLabel(String key) {
    switch (key) {
      case 'preset': return LauncherConfig.presetLabels[config.preset.clamp(0, 5)];
      case 'aspect': return LauncherConfig.aspectLabels[config.aspect.clamp(0, 4)];
      case 'res': {
        // F57: reference "W x H" label from the computed resolution list
        final resList = LauncherConfig.computeResolutions(
            config.aspect, screenW, screenH);
        if (resList.isEmpty) return '—';
        final entry = resList[config.res.clamp(0, resList.length - 1)];
        return '${entry[0]} x ${entry[1]}';
      }
      case 'aniso': return LauncherConfig.anisoLabels[config.aniso.clamp(0, 4)];
      case 'texq': return LauncherConfig.texqLabels[config.texq.clamp(0, 2)];
      case 'shadow': return LauncherConfig.shadowLabels[config.shadow.clamp(0, 3)];
      case 'decals': return LauncherConfig.decalsLabels[config.decals.clamp(0, 3)];
      case 'blur': return LauncherConfig.blurLabels[config.blur.clamp(0, 2)];
      case 'fade': return LauncherConfig.fadeLabels[config.fade.clamp(0, 4)];
      case 'fpscap': return LauncherConfig.fpscapLabels[config.fpscap.clamp(0, 5)];
      case 'fps': return LauncherConfig.fpsLabels[config.fps.clamp(0, 2)];
      case 'particles': return LauncherConfig.particlesLabels[config.particles.clamp(0, 3)];
      case 'nostick': return LauncherConfig.noanalogLabels[config.nostick.clamp(0, 2)];
      case 'framegen': return LauncherConfig.framegenLabels[config.framegen == 2 ? 1 : 0];
      case 'cpumode': return LauncherConfig.cpuCoreLabels[config.cpumode.clamp(0, 3)];
      case 'uilang': return config.uilang < languages.length ? languages[config.uilang].name : 'English';
      case 'lang': return config.lang < languages.length ? languages[config.lang].name : 'English';
      default: return '';
    }
  }
}

// Data structures
class PluginInfo {
  final String filename;
  final String name;
  final bool isMaster; // .esm/.esl
  bool enabled;
  int loadOrder;
  // Master filenames parsed from the plugin's TES4 header (MAST subrecords).
  // Mutable so loadPlugins can fill it after construction.
  List<String> masters;

  PluginInfo({
    required this.filename,
    required this.name,
    required this.isMaster,
    this.enabled = true,
    this.loadOrder = 0,
    List<String>? masters,
  }) : masters = masters ?? <String>[];

  static PluginInfo fromFile(File file) {
    final name = file.path.split('/').last;
    final lower = name.toLowerCase();
    final isMaster = lower.endsWith('.esm') || lower.endsWith('.esl');
    return PluginInfo(filename: name, name: name, isMaster: isMaster);
  }
}

class ModInfo {
  final String name;
  final String path;
  final List<String> plugins;
  final List<String> archives;
  final bool needsSKSE;
  final bool hasSKSEPlugin;
  final bool isSEArchive;
  bool enabled;

  ModInfo({
    required this.name,
    required this.path,
    required this.plugins,
    required this.archives,
    required this.needsSKSE,
    required this.hasSKSEPlugin,
    required this.isSEArchive,
    this.enabled = true,
  });

  static Future<ModInfo?> fromDirectory(Directory dir) async {
    // Async shallow listing to avoid blocking UI thread on large mod folders.
    // Unreadable folders are skipped, not fatal.
    List<File> files;
    try {
      files = await dir.list().where((e) => e is File).cast<File>().toList();
    } catch (_) {
      files = <File>[];
    }
    final plugins = files.where((f) => f.path.toLowerCase().endsWith('.esp') ||
                                        f.path.toLowerCase().endsWith('.esm') ||
                                        f.path.toLowerCase().endsWith('.esl'))
        .map((f) => f.path.split('/').last).toList();
    final archives = files.where((f) => f.path.toLowerCase().endsWith('.bsa'))
        .map((f) => f.path.split('/').last).toList();
    final scripts = files.where((f) => f.path.toLowerCase().endsWith('.pex')).toList();
    final sksePlugins = files.where((f) => f.path.toLowerCase().contains('skse') &&
                                            f.path.toLowerCase().endsWith('.dll')).toList();

    if (plugins.isEmpty && archives.isEmpty) return null;

    final needsSKSE = scripts.isNotEmpty || sksePlugins.isNotEmpty;
    final hasSKSEPlugin = sksePlugins.isNotEmpty;
    final isSEArchive = archives.any((a) => a.toLowerCase().contains('se') ||
                                             a.toLowerCase().contains('special'));

    return ModInfo(
      name: dir.path.split('/').last,
      path: dir.path,
      plugins: plugins,
      archives: archives,
      needsSKSE: needsSKSE,
      hasSKSEPlugin: hasSKSEPlugin,
      isSEArchive: isSEArchive,
    );
  }
}

class LanguageInfo {
  final String code;
  final String name;
  LanguageInfo(this.code, this.name);
}