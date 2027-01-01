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

class LauncherRoot extends StatelessWidget {
  const LauncherRoot({super.key});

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
                version: '0.12.12',
                langCode: state.languages.isNotEmpty
                    ? state.languages[state.config.uilang.clamp(0, state.languages.length - 1)].code.toUpperCase()
                    : 'EN',
                onLangTap: () => _showLanguageDialog(context, state),
              ),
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
              // Footer
              NordicFooter(
                onContinue: state.config.folder.isNotEmpty && state.isSkyrimFolder
                    ? () => _launchGame(context, state, continue_: true)
                    : null,
                onPlay: state.isSkyrimFolder
                    ? () => _launchGame(context, state, continue_: false)
                    : null,
                continueEnabled: state.config.folder.isNotEmpty && state.isSkyrimFolder,
                playEnabled: state.isSkyrimFolder,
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

  Future<void> _launchGame(BuildContext context, LauncherState state, {required bool continue_}) async {
    // Signing cert check
    final official = await FsService.checkSignature();
    if (!official && context.mounted) {
      final proceed = await _showModifiedCopyDialog(context);
      if (!proceed) return;
    }
    // Storage access: re-check, but do NOT interrupt the launch with the
    // settings page (reference 0.60.4 launches regardless). Granting access is
    // handled by the first-launch prompt and the folder browser's button.
    state.hasFileAccess = await FsService.hasFileAccess();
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
    if (!await state.checkLanguageFiles(state.config.lang)) {
      if (context.mounted) {
        final useEnglish = await _showLanguageMissingDialog(context, state);
        if (useEnglish) {
          state.config.lang = 0; // English
          state.config.uilang = 0;
        }
        // Either way, continue to launch.
      }
    }
    // Launch
    final extras = state.config.computeLaunchExtras(
      screenW: state.screenW,
      screenH: state.screenH,
    );
    extras['ui_fps'] = continue_ ? 0 : state.config.fps; // Continue doesn't show FPS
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
            Text('This APK was changed or re-signed by someone other than the author.', style: jost()),
            const SizedBox(height: 8),
            Text('Download the official version from', style: jost()),
            const SizedBox(height: 4),
            GestureDetector(
              onTap: () => FsService.openUrl('https://github.com/ttom795/Skyrim_Android'),
              child: Text('https://github.com/ttom795/Skyrim_Android', style: jost(color: Tokens.link)),
            ),
            const SizedBox(height: 12),
            Text('Your saves and game files are not touched.', style: jost()),
            const SizedBox(height: 4),
            Text('Previously this was only checked when the game started, which caused black screens on boot.', style: jost(size: 13, color: Tokens.note)),
          ],
        ),
        actions: [
          TextButton(
            onPressed: () => FsService.openUrl('https://github.com/ttom795/Skyrim_Android'),
            child: Text('Download', style: jost(color: Tokens.gold)),
          ),
          TextButton(
            onPressed: () => Navigator.pop(ctx, true),
            child: Text('OK', style: jost(color: Tokens.gold)),
          ),
        ],
      ),
    ) ?? false;
  }

  Future<bool> _showLanguageMissingDialog(BuildContext context, LauncherState state) async {
    final langName = state.languages[state.config.lang].name;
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