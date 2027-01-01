// Skyrim 0.60.4 Android Launcher — standalone Flutter frontend (F47).
// Full 0.60.4 launcher menus/functions with Nordic theme (design/mockup).
import 'dart:io';
import 'package:flutter/material.dart';
import 'package:flutter/services.dart';
import 'package:provider/provider.dart';
import 'src/theme.dart';
import 'src/launcher_state.dart';
import 'src/fs/fs_service.dart';
import 'src/screens/files_screen.dart';
import 'src/screens/graphics_screen.dart';
import 'src/screens/input_output_screen.dart';
import 'src/screens/advanced_screen.dart';

void main() => runApp(const LauncherApp());

class LauncherApp extends StatelessWidget {
  const LauncherApp({super.key});

  @override
  Widget build(BuildContext context) {
    return ChangeNotifierProvider(
      create: (_) => LauncherState()..initialize(),
      child: MaterialApp(
        title: 'Bestrim',
        debugShowCheckedModeBanner: false,
        theme: ThemeData(
          brightness: Brightness.dark,
          scaffoldBackgroundColor: Tokens.bg,
          colorScheme: ColorScheme.fromSeed(
            seedColor: Tokens.gold,
            brightness: Brightness.dark,
          ),
          useMaterial3: false,
          fontFamily: 'Jost',
        ),
        home: const LauncherRoot(),
      ),
    );
  }
}

class LauncherRoot extends StatefulWidget {
  const LauncherRoot({super.key});

  @override
  State<LauncherRoot> createState() => _LauncherRootState();
}

class _LauncherRootState extends State<LauncherRoot>
    with WidgetsBindingObserver {
  @override
  void initState() {
    super.initState();
    WidgetsBinding.instance.addObserver(this);
  }

  @override
  void dispose() {
    WidgetsBinding.instance.removeObserver(this);
    super.dispose();
  }

  @override
  void didChangeAppLifecycleState(AppLifecycleState state) {
    if (state == AppLifecycleState.resumed) {
      // Re-check storage access: on Android 11+ the user grants
      // "All files access" in Settings and returns — the process is not
      // restarted, so without this re-check the banner would stay and the
      // folder browser would look broken until a full restart.
      context.read<LauncherState>().recheckFileAccess();
    }
  }

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        final tabs = <NordicTab>[
          const NordicTab('Files'),
          const NordicTab('Graphics'),
          const NordicTab('Input/Output'),
          if (state.showAdvancedTab) const NordicTab('Advanced', showDiamond: true),
        ];

        return NordicScreen(
          child: Column(
            children: <Widget>[
              // Header
              NordicHeader(
                version: '0.12.13',
                langCode: state.languages.isNotEmpty
                    ? state.languages[state.config.uilang.clamp(0, state.languages.length - 1)].code.toUpperCase()
                    : 'EN',
                onLangTap: () => _showLanguageDialog(context, state),
              ),
              // Storage access warning: Android 11+ (incl. 13) ignore
              // requestLegacyExternalStorage and require "All files access"
              // (MANAGE_EXTERNAL_STORAGE) to reach the game folder. Reference
              // 0.60.4 carries that permission. Without it the folder browser
              // cannot read Data/Skyrim.esm, so Play/Continue stay disabled.
              if (!state.hasFileAccess) _buildStorageBanner(context, state),
              // Tabs
              NordicTabs(
                tabs: tabs,
                index: state.currentTab,
                onTap: (i) {
                  state.currentTab = i;
                  state.clearSubmenus();
                  state.notifyListeners();
                },
              ),
              // Content
              Expanded(
                child: _buildTabContent(context, state),
              ),
              // Footer. F74: taps always route through _footerTap — when the
              // button is dimmed it explains what is missing instead of being
              // unresponsive (an unresponsive Play was the top user complaint).
              // F76 enable conditions match the reference exactly:
              //  - Continue: enabled only when .ess save files exist in the
              //    game's save dir (ref FUN_078b3d90, cached per folder).
              //  - Play: always enabled (ref draws no disabled variant; an
              //    invalid folder just hits the NOT-STARTED path, which the
              //    port surfaces as the explanatory dialog).
              NordicFooter(
                onContinue: () => _footerTap(context, state, continue_: true),
                onPlay: () => _footerTap(context, state, continue_: false),
                continueEnabled: state.hasSaves,
                playEnabled: true,
              ),
            ],
          ),
        );
      },
    );
  }

  void _showLanguageDialog(BuildContext context, LauncherState state) {
    showDialog(
      context: context,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('Language', style: cinzel(size: 18, color: Tokens.gold)),
        content: SizedBox(
          width: 300,
          child: ListView.builder(
            shrinkWrap: true,
            itemCount: state.languages.length,
            itemBuilder: (_, i) => ListTile(
              title: Text(state.languages[i].name, style: jost()),
              trailing: i == state.config.uilang
                  ? Icon(Icons.check, color: Tokens.gold)
                  : null,
              onTap: () {
                state.config.uilang = i;
                state.config.lang = i; // sync game language too
                state.notifyListeners();
                Navigator.pop(ctx);
              },
            ),
          ),
        ),
      ),
    );
  }

  // Tappable banner shown while storage access is missing. Shows the classic
  // READ/WRITE_EXTERNAL_STORAGE permission dialog (F79 legacy-storage model);
  // the resume observer re-checks on return.
  Widget _buildStorageBanner(BuildContext context, LauncherState state) {
    return Padding(
      padding: const EdgeInsets.fromLTRB(4, 0, 4, 8),
      child: GestureDetector(
        behavior: HitTestBehavior.opaque,
        onTap: () async {
          await FsService.requestFileAccess();
          state.hasFileAccess = await FsService.hasFileAccess();
          state.notifyListeners();
        },
        child: Container(
          padding: const EdgeInsets.symmetric(horizontal: 10, vertical: 8),
          decoration: BoxDecoration(border: Border.all(color: Tokens.gold, width: 1)),
          child: Row(
            children: <Widget>[
              const Icon(Icons.folder_open, color: Tokens.gold, size: 18),
              const SizedBox(width: 8),
              Expanded(
                child: Text(
                  'Storage access needed — tap to allow "All files access" '
                  'so the game folder can be read.',
                  style: jost(size: 12, color: Tokens.text),
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }

  Widget _buildTabContent(BuildContext context, LauncherState state) {
    if (state.currentSubmenu.isNotEmpty) {
      return _buildSubmenu(context, state);
    }
    switch (state.currentTab) {
      case 0: return FilesScreen();
      case 1: return GraphicsScreen();
      case 2: return InputOutputScreen();
      case 3: return AdvancedScreen();
      default: return FilesScreen();
    }
  }

  Widget _buildSubmenu(BuildContext context, LauncherState state) {
    switch (state.currentSubmenu) {
      case 'folder_browser':
        return FolderBrowserScreen();
      case 'data_files':
        return DataFilesScreen();
      case 'mods':
        return ModsScreen();
      case 'base_game_settings':
        return BaseGameSettingsScreen();
      case 'controller_mapping':
        return ControllerMappingScreen();
      case 'touch_controls':
        return TouchControlsScreen();
      case 'language':
        return LanguageScreen();
      case 'skse':
        return SKSEScreen();
      case 'advanced':
        return AdvancedScreen();
      default:
        return const Center(child: Text('Unknown submenu'));
    }
  }

  // F74: footer tap handler. When the button is dimmed (disabled), explain
  // what is missing instead of doing nothing; when enabled, launch.
  Future<void> _footerTap(BuildContext context, LauncherState state, {required bool continue_}) async {
    final folderOk = state.config.folder.isNotEmpty && state.isSkyrimFolder;
    if (continue_) {
      // Reference: Continue needs .ess saves (FUN_078b3d90). The ref button
      // is simply unresponsive without them; the port explains instead.
      if (!state.hasSaves) {
        await _showNoSavesDialog(context);
        return;
      }
      if (!folderOk) {
        await _showNoFolderDialog(context);
        return;
      }
    } else if (!state.isSkyrimFolder) {
      // Reference: Play is always clickable; an invalid folder hits the
      // NOT-STARTED path. The port explains what is missing.
      if (!state.hasFileAccess) {
        await _showStorageNeededDialog(context, state);
      } else {
        await _showNoFolderDialog(context);
      }
      return;
    }
    await _launchGame(context, state, continue_: continue_);
  }

  Future<void> _showNoSavesDialog(BuildContext context) async {
    if (!context.mounted) return;
    await showDialog<void>(
      context: context,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('No save files', style: cinzel(size: 18, color: Tokens.gold)),
        content: Text(
          'Continue needs save files (.ess) in the game\'s save folder. '
          'Use PLAY to start a new game first.',
          style: jost(),
        ),
        actions: [
          TextButton(
            onPressed: () => Navigator.pop(ctx),
            child: Text('OK', style: jost(color: Tokens.gold)),
          ),
        ],
      ),
    );
  }

  Future<void> _showNoFolderDialog(BuildContext context) async {
    if (!context.mounted) return;
    await showDialog<void>(
      context: context,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('No game folder', style: cinzel(size: 18, color: Tokens.gold)),
        content: Text(
          'Choose the Skyrim folder first (the folder that contains '
          'Data/Skyrim.esm).',
          style: jost(),
        ),
        actions: [
          TextButton(
            onPressed: () => Navigator.pop(ctx),
            child: Text('OK', style: jost(color: Tokens.gold)),
          ),
        ],
      ),
    );
  }

  Future<void> _showStorageNeededDialog(BuildContext context, LauncherState state) async {
    if (!context.mounted) return;
    final grant = await showDialog<bool>(
      context: context,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('Storage access needed', style: cinzel(size: 18, color: Tokens.gold)),
        content: Text(
          'The game folder cannot be read. Allow "All files access" for '
          'Bestrim in the next screen, then return and try again.',
          style: jost(),
        ),
        actions: [
          TextButton(
            onPressed: () => Navigator.pop(ctx, false),
            child: Text('Cancel', style: jost(color: Tokens.note)),
          ),
          TextButton(
            onPressed: () => Navigator.pop(ctx, true),
            child: Text('Grant access', style: jost(color: Tokens.gold)),
          ),
        ],
      ),
    );
    if (grant == true) {
      await FsService.requestFileAccess();
      state.hasFileAccess = await FsService.hasFileAccess();
      state.notifyListeners();
    }
  }

  Future<void> _launchGame(BuildContext context, LauncherState state, {required bool continue_}) async {
    // Safety net: _footerTap already gates on folder/access, but guard
    // against races (folder removed while the launcher was open) so a tap
    // never silently does nothing.
    if (state.config.folder.isEmpty || !state.isSkyrimFolder) {
      await _showNoFolderDialog(context);
      return;
    }
    // Signing cert check
    final official = await FsService.checkSignature();
    if (!official && context.mounted) {
      final proceed = await _showModifiedCopyDialog(context);
      if (!proceed) return;
    }
    // Storage access: probe for real. If access is missing, offer to open
    // the system "All files access" page instead of failing silently — on
    // Android 11+ this is the only reliable way to reach the game folder.
    state.hasFileAccess = await FsService.hasFileAccess();
    if (!state.hasFileAccess) {
      await _showStorageNeededDialog(context, state);
      return;
    }
    state.notifyListeners();
    debugPrint('launch: folder=${state.config.folder} isSkyrimFolder=${state.isSkyrimFolder} hasFileAccess=${state.hasFileAccess} continue_=$continue_');
    // Save configs. Reference saves before launching; if the write fails
    // (e.g. storage access revoked) surface it but still attempt the launch,
    // matching the reference's "launch regardless" behavior.
    try {
      await state.saveConfigs();
      // Write touch.cfg, display.cfg, Plugins.txt, loadorder.txt
      await _writeRuntimeConfigs(state);
    } catch (e) {
      if (context.mounted) {
        await showDialog<void>(
          context: context,
          builder: (ctx) => AlertDialog(
            backgroundColor: Tokens.bg,
            title: Text('Could not save settings', style: cinzel(size: 18, color: Tokens.gold)),
            content: Text('$e\n\nGrant full file access and try again, or continue anyway.', style: jost()),
            actions: [
              TextButton(
                onPressed: () => Navigator.pop(ctx),
                child: Text('OK', style: jost(color: Tokens.gold)),
              ),
            ],
          ),
        );
      }
    }
    // Language check (reference FUN_078b6340). Both dialog choices proceed:
    // "Use English" falls back to the English files, "OK" continues anyway.
    final missing = await state.missingLanguageFiles(state.config.lang);
    if (missing.isNotEmpty) {
      if (context.mounted) {
        final useEnglish = await _showLanguageMissingDialog(context, state, missing);
        if (useEnglish) {
          state.config.lang = 0; // English
          state.config.uilang = 0;
        }
        // Either way, continue to launch.
      }
    }
    // F76: record the Play/Continue choice exactly like the reference —
    // FUN_078b5fa4 sets DAT_08af64cc = (button != Play) and FUN_078b4714
    // writes it as "port\tcontinue\t%d" in launcher_ini.txt. ui_fps is the
    // SAME for both buttons in the reference (the old port deviation that
    // zeroed it for Continue is removed).
    state.launcherIni.continue_ = continue_ ? 1 : 0;
    // Launch
    final extras = state.config.computeLaunchExtras(
      screenW: state.screenW,
      screenH: state.screenH,
    );
    try {
      await FsService.launchGame(path: state.config.folder, extras: extras);
    } catch (e) {
      if (context.mounted) {
        await showDialog<bool>(
          context: context,
          builder: (ctx) => AlertDialog(
            backgroundColor: Tokens.bg,
            title: Text('Launch failed', style: cinzel(size: 18, color: Tokens.gold)),
            content: Text('$e', style: jost()),
            actions: [
              TextButton(
                onPressed: () => Navigator.pop(ctx),
                child: Text('OK', style: jost(color: Tokens.gold)),
              ),
            ],
          ),
        );
      }
    }
  }

  Future<void> _writeRuntimeConfigs(LauncherState state) async {
    final saveDir = Directory('${state.config.folder}/port/save');
    await saveDir.create(recursive: true);

    // touch.cfg: "<touch> <nintendo> <noanalog>"
    await File('${saveDir.path}/touch.cfg')
        .writeAsString('${state.config.touch} ${state.config.nintendo} ${state.config.nostick}');

    // display.cfg: "<aspect_n> <aspect_d>"
    int an = 0, ad = 0;
    switch (state.config.aspect) {
      case 0: an = 16; ad = 9; break;
      case 1: an = 16; ad = 10; break;
      case 2: an = 4; ad = 3; break;
      case 3: an = 21; ad = 9; break;
    }
    await File('${saveDir.path}/display.cfg').writeAsString('$an $ad');

    // Plugins.txt / loadorder.txt
    await state.saveLoadOrder();
  }

  Future<bool> _showModifiedCopyDialog(BuildContext context) async {
    return await showDialog<bool>(
      context: context,
      barrierDismissible: false,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('This copy has been modified', style: cinzel(size: 18, color: Tokens.gold)),
        content: Column(
          mainAxisSize: MainAxisSize.min,
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            // F78: the reference's author attribution / "download the official
            // version" link was removed per user request (Bestrim rebrand).
            Text('This APK was changed or re-signed by someone other than the author.', style: jost()),
            const SizedBox(height: 12),
            Text('Your saves and game files are not touched.', style: jost()),
            const SizedBox(height: 4),
            Text('Previously this was only checked when the game started, which caused black screens on boot.', style: jost(size: 13, color: Tokens.note)),
          ],
        ),
        actions: [
          TextButton(
            onPressed: () => Navigator.pop(ctx, true),
            child: Text('OK', style: jost(color: Tokens.gold)),
          ),
        ],
      ),
    ) ?? false;
  }

  Future<bool> _showLanguageMissingDialog(BuildContext context, LauncherState state, List<String> missing) async {
    final idx = state.config.lang;
    final langName = (idx >= 0 && idx < state.languages.length)
        ? state.languages[idx].name
        : 'the selected language';
    return await showDialog<bool>(
      context: context,
      barrierDismissible: false,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('Language files missing', style: cinzel(size: 18, color: Tokens.gold)),
        content: Column(
          mainAxisSize: MainAxisSize.min,
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text('Without them the game crashes while loading. Copy the $langName files into Data/Strings, or choose the language your files are for.', style: jost()),
            const SizedBox(height: 8),
            Text('The game language is $langName, but these files are not in Data/Strings or in any archive:', style: jost()),
            const SizedBox(height: 8),
            for (final f in missing) Text(f, style: jost(size: 12)),
          ],
        ),
        actions: [
          TextButton(
            onPressed: () => Navigator.pop(ctx, true), // Use English
            child: Text('Use English', style: jost(color: Tokens.gold)),
          ),
          TextButton(
            onPressed: () => Navigator.pop(ctx, false), // Proceed anyway
            child: Text('OK', style: jost(color: Tokens.gold)),
          ),
        ],
      ),
    ) ?? false;
  }
}