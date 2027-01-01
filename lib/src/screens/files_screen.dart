// Files tab screen — Skyrim folder browser, Data files, Mods, CPU cores, Language.
import 'dart:io';
import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import '../theme.dart';
import '../launcher_state.dart';
import '../config/launcher_config.dart';
import '../fs/fs_service.dart';

class FilesScreen extends StatelessWidget {
  const FilesScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return SingleChildScrollView(
          child: Column(
            children: <Widget>[
              // Skyrim folder row
              NordicSubmenuRow(
                label: 'Skyrim folder',
                value: state.isSkyrimFolder ? 'Ready' : '',
                onTap: () {
                  state.pushSubmenu('folder_browser');
                  state.notifyListeners();
                },
              ),
              if (state.isSkyrimFolder)
                Padding(
                  padding: const EdgeInsets.fromLTRB(4, 0, 4, 8),
                  child: Row(
                    children: <Widget>[
                      Expanded(
                        child: Text(
                          state.currentPath,
                          style: jost(size: 13, color: Tokens.ready),
                          textAlign: TextAlign.center,
                        ),
                      ),
                    ],
                  ),
                ),
              if (state.isSkyrimFolder)
                const Padding(
                  padding: EdgeInsets.fromLTRB(4, 0, 4, 8),
                  child: Text('◆ Ready', style: TextStyle(fontSize: 13, color: Tokens.ready)),
                ),

              // F74: always-visible storage-access row — the banner alone is
              // easy to miss, and on Android 11+ "All files access" is a
              // permission dialog, so the entry point must be easy to find.
              // Shows the live probe result; tapping shows the classic storage
              // permission dialog and re-probes (resume observer re-checks).
              NordicSubmenuRow(
                label: 'Storage access',
                value: state.hasFileAccess ? 'Granted' : 'Not granted — tap to allow',
                onTap: () async {
                  if (!state.hasFileAccess) {
                    await FsService.requestFileAccess();
                    state.hasFileAccess = await FsService.probeStorage();
                    state.notifyListeners();
                  }
                },
              ),

              // Data files
              NordicSubmenuRow(
                label: 'Data files',
                value: 'Load order',
                onTap: () {
                  state.pushSubmenu('data_files');
                  state.loadPlugins();
                  state.notifyListeners();
                },
              ),

              // Mods
              NordicSubmenuRow(
                label: 'Mods',
                value: _modsStatus(state),
                onTap: () {
                  state.pushSubmenu('mods');
                  state.loadMods();
                  state.notifyListeners();
                },
              ),

              // CPU cores
              NordicSelectorRow(
                label: 'CPU cores',
                value: LauncherConfig.cpuCoreLabels[state.config.cpumode.clamp(0, 3)],
                onPrev: () => state.decSelector('cpumode'),
                onNext: () => state.incSelector('cpumode'),
              ),

              // Language
              NordicSelectorRow(
                label: 'Language',
                value: state.languages.isNotEmpty
                    ? state.languages[state.config.lang.clamp(0, state.languages.length - 1)].name
                    : 'English',
                onPrev: () => state.decSelector('lang'),
                onNext: () => state.incSelector('lang'),
              ),

              const NordicNote('Must have language\'s files in game directory'),
            ],
          ),
        );
      },
    );
  }

  // Reference main-screen Mods row (~line 4222): the value is exactly
  //   installed ? (skse_toggle ? "SKSE on" : "SKSE off") : "SKSE not installed"
  // — the dll/scripts detail only appears on the SKSE screen, never here.
  String _modsStatus(LauncherState state) {
    if (state.skseStatus == 'installed') {
      return state.config.skse == 1 ? 'SKSE on' : 'SKSE off';
    }
    return 'SKSE not installed';
  }
}

class FolderBrowserScreen extends StatelessWidget {
  const FolderBrowserScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        final isRoot = state.currentPath == '/storage/emulated/0';
        return NordicSubPage(
          title: 'Skyrim folder',
          child: Column(
            children: <Widget>[
              if (!isRoot)
                NordicRow(
                  child: GestureDetector(
                    behavior: HitTestBehavior.opaque,
                    onTap: state.browserUp,
                    child: Row(
                      children: <Widget>[
                        const Icon(Icons.arrow_upward, color: Tokens.gold, size: 20),
                        const SizedBox(width: 12),
                        Text('Up a level', style: jost(size: 15)),
                      ],
                    ),
                  ),
                ),
              if (state.browserError != null)
                Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    children: <Widget>[
                      Text(state.browserError!, textAlign: TextAlign.center, style: jost(color: Tokens.note)),
                      const SizedBox(height: 16),
                      if (!state.hasFileAccess)
                        SizedBox(
                          width: double.infinity,
                          child: ElevatedButton(
                            onPressed: () async {
                              await FsService.requestFileAccess();
                              state.hasFileAccess = await FsService.probeStorage();
                              state.loadBrowser(state.currentPath);
                            },
                            style: ElevatedButton.styleFrom(backgroundColor: Tokens.gold),
                            child: Text('Allow storage access', style: cinzel(color: Tokens.playText)),
                          ),
                        ),
                      const SizedBox(height: 8),
                      TextButton(
                        onPressed: () => state.loadBrowser(state.currentPath),
                        child: Text('Retry', style: jost(color: Tokens.gold)),
                      ),
                    ],
                  ),
                )
              else if (state.folders.isEmpty)
                const Center(child: Padding(padding: EdgeInsets.all(24), child: Text('No sub-folders here', style: TextStyle(color: Tokens.note, fontSize: 15))))
              else
                ListView.builder(
                  shrinkWrap: true,
                  physics: const NeverScrollableScrollPhysics(),
                  itemCount: state.folders.length,
                  itemBuilder: (_, i) => NordicRow(
                    child: GestureDetector(
                      behavior: HitTestBehavior.opaque,
                      onTap: () => state.browserEnter(state.folders[i]),
                      child: Row(
                        children: <Widget>[
                          const Icon(Icons.folder, color: Tokens.gold, size: 22),
                          const SizedBox(width: 12),
                          Expanded(child: Text(state.folders[i], style: jost(size: 15))),
                          const Icon(Icons.chevron_right, color: Tokens.frame),
                        ],
                      ),
                    ),
                  ),
                ),
              const SizedBox(height: 8),
              if (state.isSkyrimFolder)
                const NordicNote('Skyrim found here'),
              if (!state.isSkyrimFolder)
                const NordicNote('Pick a valid Skyrim folder to enable Play.'),
              Padding(
                padding: const EdgeInsets.only(top: 8),
                child: SizedBox(
                  width: double.infinity,
                  child: ElevatedButton(
                    onPressed: state.isSkyrimFolder ? state.browserChoose : null,
                    style: ElevatedButton.styleFrom(
                      backgroundColor: Tokens.gold,
                      padding: const EdgeInsets.symmetric(vertical: 14),
                    ),
                    child: Text(
                      state.busy ? 'Starting...' : 'Choose the Skyrim folder',
                      style: cinzel(size: 16, color: Tokens.playText),
                    ),
                  ),
                ),
              ),
            ],
          ),
        );
      },
    );
  }
}

class DataFilesScreen extends StatefulWidget {
  const DataFilesScreen({super.key});

  @override
  State<DataFilesScreen> createState() => _DataFilesScreenState();
}

class _DataFilesScreenState extends State<DataFilesScreen> {
  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return NordicSubPage(
          title: 'Data files',
          child: Column(
            children: <Widget>[
              NordicRow(
                child: Row(
                  children: <Widget>[
                    Expanded(child: Text('Auto-order', style: jost(size: 15))),
                    TextButton(
                      onPressed: () => state.autoOrder(),
                      child: Text('Auto-order', style: jost(size: 13, color: Tokens.gold)),
                    ),
                  ],
                ),
              ),
              // F77: reference status line — the auto-order result (green)
              // replaces the help text when present (ref DAT_0890e5c0).
              if (state.autoOrderMessage.isNotEmpty)
                Padding(
                  padding: const EdgeInsets.fromLTRB(4, 4, 4, 4),
                  child: Text(state.autoOrderMessage,
                      style: jost(size: 12, color: Tokens.ready)),
                )
              else
                const NordicNote('Tick the plugins to load. The arrows change the load order; Skyrim.esm always loads first.'),
              if (state.plugins.isEmpty)
                const NordicNote('No .esm or .esp files found in Data.')
              else
                ListView.builder(
                  shrinkWrap: true,
                  physics: const NeverScrollableScrollPhysics(),
                  itemCount: state.plugins.length,
                  itemBuilder: (_, i) {
                    final p = state.plugins[i];
                    // F74: tapping the plugin NAME toggles it too (user
                    // request: no need to hit the small diamond). The arrows
                    // keep their own tap targets.
                    void toggle() {
                      p.enabled = !p.enabled;
                      state.notifyListeners();
                    }
                    return NordicRow(
                      child: Row(
                        children: <Widget>[
                          GestureDetector(
                            behavior: HitTestBehavior.opaque,
                            onTap: toggle,
                            child: DiamondCheck(value: p.enabled),
                          ),
                          const SizedBox(width: 8),
                          Expanded(
                            child: GestureDetector(
                              behavior: HitTestBehavior.opaque,
                              onTap: toggle,
                              child: Text(p.name, style: jost(size: 15)),
                            ),
                          ),
                          IconButton(
                            icon: const Icon(Icons.arrow_upward, color: Tokens.gold, size: 18),
                            onPressed: p.loadOrder > 0 ? () => _movePlugin(state, i, -1) : null,
                          ),
                          IconButton(
                            icon: const Icon(Icons.arrow_downward, color: Tokens.gold, size: 18),
                            onPressed: p.loadOrder < state.plugins.length - 1 ? () => _movePlugin(state, i, 1) : null,
                          ),
                        ],
                      ),
                    );
                  },
                ),
              // Dependency-validation messages (reference: "X needs Y (not in
              // Data): unticked" / "X needs Y, which is unticked").
              if (state.loadOrderMessages.isNotEmpty)
                Padding(
                  padding: const EdgeInsets.fromLTRB(4, 8, 4, 0),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: <Widget>[
                      for (final m in state.loadOrderMessages)
                        Padding(
                          padding: const EdgeInsets.only(bottom: 2),
                          child: Text(m, style: jost(size: 12, color: Tokens.note)),
                        ),
                    ],
                  ),
                ),
              const SizedBox(height: 8),
              SizedBox(
                width: double.infinity,
                child: ElevatedButton(
                  onPressed: () async {
                    await state.saveLoadOrder();
                    state.notifyListeners();
                  },
                  style: ElevatedButton.styleFrom(backgroundColor: Tokens.gold),
                  child: Text('Save load order', style: cinzel(color: Tokens.playText)),
                ),
              ),
            ],
          ),
        );
      },
    );
  }

  // F77: _autoOrder moved to LauncherState.autoOrder() (reference algorithm
  // + moved count + dependency pass + status message).

  void _movePlugin(LauncherState state, int index, int delta) {
    final newIndex = index + delta;
    if (newIndex < 0 || newIndex >= state.plugins.length) return;
    final temp = state.plugins[index];
    state.plugins[index] = state.plugins[newIndex];
    state.plugins[newIndex] = temp;
    state.plugins[index].loadOrder = index;
    state.plugins[newIndex].loadOrder = newIndex;
    state.notifyListeners();
  }
}

class ModsScreen extends StatelessWidget {
  const ModsScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return NordicSubPage(
          title: 'Mods in Data',
          child: Column(
            children: <Widget>[
              // SKSE entry point: status + download/install screen. The
              // reference shows SKSE status alongside the mod list; this row
              // opens the SKSE screen (status, Download SKSE, install check).
              NordicSubmenuRow(
                label: 'SKSE',
                value: _skseLabel(state),
                onTap: () {
                  state.pushSubmenu('skse');
                  state.notifyListeners();
                },
              ),
              if (state.skseStatus != 'installed' && state.config.skseoff == 1)
                const NordicNote('SKSE is off: every mod is switched off (Advanced tab).'),
              if (state.skseStatus != 'installed' && state.config.modoff == 1)
                const NordicNote('SKSE is off: only the mods that need SKSE are switched off. Tick one to load it anyway.'),
              if (state.mods.isEmpty)
                const NordicNote('No mods in Data (only the game\'s own plugins).')
              else
                ListView.builder(
                  shrinkWrap: true,
                  physics: const NeverScrollableScrollPhysics(),
                  itemCount: state.mods.length,
                  itemBuilder: (_, i) {
                    final m = state.mods[i];
                    // Reference: skseoff switches EVERY mod off; modoff switches
                    // off only the mods that need SKSE. A switched-off mod is
                    // shown unticked and cannot be re-ticked.
                    final offBySkse = state.config.skseoff == 1 ||
                        (state.config.modoff == 1 && m.needsSKSE);
                    return Column(
                      children: <Widget>[
                        NordicCheckRow(
                          label: m.name,
                          value: offBySkse ? false : m.enabled,
                          onChanged: offBySkse ? null : (v) {
                            m.enabled = v;
                            state.notifyListeners();
                          },
                          subtitle: m.needsSKSE ? 'Needs SKSE' : null,
                        ),
                        if (m.archives.isNotEmpty)
                          Padding(
                            padding: const EdgeInsets.fromLTRB(40, 0, 4, 8),
                            child: Text(
                              '${m.archives.length} archive(s)${m.isSEArchive ? ' (Special Edition)' : ''}',
                              style: jost(size: 12, color: Tokens.note),
                            ),
                          ),
                        if (m.plugins.isNotEmpty)
                          Padding(
                            padding: const EdgeInsets.fromLTRB(40, 0, 4, 8),
                            child: Text(
                              '${m.plugins.length} plugin(s): ${m.plugins.join(', ')}',
                              style: jost(size: 12, color: Tokens.note),
                            ),
                          ),
                      ],
                    );
                  },
                ),
              // Reference (~line 4916): when SKSE plugin DLLs exist they are
              // listed under their own "SKSE plugins" section header, after
              // the mod rows — this is the separator between mods and
              // plugins on this screen.
              if (state.sksePlugins.isNotEmpty) ...[
                Padding(
                  padding: const EdgeInsets.fromLTRB(4, 14, 4, 6),
                  child: Text(
                    'SKSE plugins',
                    style: cinzel(size: 15, color: Tokens.gold),
                  ),
                ),
                for (final name in state.sksePlugins)
                  NordicCheckRow(
                    label: name,
                    value: !state.sksePluginOff.contains(name),
                    // Reference: the DLL rows are tickable only while the SKSE
                    // toggle is on (ref ~line 4923: tick ptr = skse_on ? .. : 0).
                    onChanged: state.config.skse == 1
                        ? (v) => state.toggleSksePlugin(name, v)
                        : null,
                  ),
              ],
              const NordicNote('Loose files in Data stay active. Switching a mod off unticks its plugins in Data files.'),
              if (state.skseStatus != 'installed') ...[
                const NordicNote('Requires SKSE'),
                const NordicNote('Advanced: SKSE off switches off every mod'),
                const NordicNote('Don\'t load Special Edition archives of mods ticked to load anyway'),
              ],
            ],
          ),
        );
      },
    );
  }

  String _skseLabel(LauncherState state) {
    switch (state.skseStatus) {
      case 'installed': return state.config.skse == 1 ? 'SKSE on' : 'SKSE off';
      case 'missing_dll': return 'skse_1_9_32.dll missing';
      case 'missing_scripts': return 'SKSE scripts missing';
      default: return 'SKSE not installed';
    }
  }
}

class BaseGameSettingsScreen extends StatelessWidget {
  const BaseGameSettingsScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return NordicSubPage(
          title: 'Base game settings',
          child: Column(
            children: <Widget>[
              NordicRow(
                child: Row(
                  children: <Widget>[
                    Expanded(child: Text('Reapply preset', style: jost(size: 15))),
                    TextButton(
                      onPressed: () => state.applyPreset(state.config.preset),
                      child: Text('Reapply', style: jost(color: Tokens.gold)),
                    ),
                  ],
                ),
              ),
              NordicSelectorRow(
                label: 'Detail preset',
                value: LauncherConfig.presetLabels[state.config.preset.clamp(0, 5)],
                onPrev: () => state.decSelector('preset'),
                onNext: () => state.incSelector('preset'),
              ),
              NordicSelectorRow(
                label: 'Resolution',
                value: state.getSelectorLabel('res'),
                onPrev: () => state.decSelector('res'),
                onNext: () => state.incSelector('res'),
              ),
              NordicSelectorRow(
                label: 'Aspect ratio',
                value: LauncherConfig.aspectLabels[state.config.aspect.clamp(0, 4)],
                onPrev: () => state.decSelector('aspect'),
                onNext: () => state.incSelector('aspect'),
              ),
              NordicSelectorRow(
                label: 'Texture quality',
                value: LauncherConfig.texqLabels[state.config.texq.clamp(0, 2)],
                onPrev: () => state.decSelector('texq'),
                onNext: () => state.incSelector('texq'),
              ),
              NordicSelectorRow(
                label: 'Shadow detail',
                value: LauncherConfig.shadowLabels[state.config.shadow.clamp(0, 3)],
                onPrev: () => state.decSelector('shadow'),
                onNext: () => state.incSelector('shadow'),
              ),
              NordicSelectorRow(
                label: 'Anisotropic filtering',
                value: LauncherConfig.anisoLabels[state.config.aniso.clamp(0, 4)],
                onPrev: () => state.decSelector('aniso'),
                onNext: () => state.incSelector('aniso'),
              ),
              NordicSelectorRow(
                label: 'Decal quantity',
                value: LauncherConfig.decalsLabels[state.config.decals.clamp(0, 3)],
                onPrev: () => state.decSelector('decals'),
                onNext: () => state.incSelector('decals'),
              ),
              NordicSelectorRow(
                label: 'Radial blur quality',
                value: LauncherConfig.blurLabels[state.config.blur.clamp(0, 2)],
                onPrev: () => state.decSelector('blur'),
                onNext: () => state.incSelector('blur'),
              ),
              NordicSelectorRow(
                label: 'Object fade distance',
                value: LauncherConfig.fadeLabels[state.config.fade.clamp(0, 4)],
                onPrev: () => state.decSelector('fade'),
                onNext: () => state.incSelector('fade'),
              ),
              NordicSelectorRow(
                label: 'Depth of field',
                value: state.config.dof == 1 ? 'On' : 'Off',
                onPrev: () => state.toggleBool('dof'),
                onNext: () => state.toggleBool('dof'),
              ),
            ],
          ),
        );
      },
    );
  }
}

// F54: full controller-mapping screen (ref FUN_077b8aa8 handler +
// padmap.cfg persistence). 24 virtual actions in XInput order; tap an
// action -> "press a button..." -> the next gamepad key event (raw Android
// keycode forwarded by the host activity) binds to it. Clear all zeroes
// every mapping and rewrites padmap.cfg.
class ControllerMappingScreen extends StatelessWidget {
  const ControllerMappingScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return NordicSubPage(
          title: 'Controller mapping',
          child: Column(
            children: <Widget>[
              NordicRow(
                child: Row(
                  children: <Widget>[
                    Expanded(child: Text('Clear all', style: jost(size: 15))),
                    TextButton(
                      onPressed: state.clearPadMap,
                      child: Text('Clear all', style: jost(color: Tokens.gold)),
                    ),
                  ],
                ),
              ),
              const NordicNote(
                  'Select an action, then press that button on your controller.'),
              ListView.builder(
                shrinkWrap: true,
                physics: const NeverScrollableScrollPhysics(),
                itemCount: LauncherState.padActions.length,
                itemBuilder: (_, i) {
                  final capturing = state.padMapCapture == i;
                  return NordicRow(
                    child: GestureDetector(
                      behavior: HitTestBehavior.opaque,
                      onTap: () => state.setPadCapture(i),
                      child: Row(
                        children: <Widget>[
                          Expanded(
                            child: Text(LauncherState.padActions[i],
                                style: jost(size: 15)),
                          ),
                          Text(
                            capturing
                                ? 'press a button...'
                                : LauncherState.padKeyLabel(state.padMap[i]),
                            style: jost(size: 15, color: Tokens.value),
                          ),
                        ],
                      ),
                    ),
                  );
                },
              ),
            ],
          ),
        );
      },
    );
  }
}

class TouchControlsScreen extends StatelessWidget {
  const TouchControlsScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return NordicSubPage(
          title: 'Touch controls',
          child: Column(
            children: <Widget>[
              NordicCheckRow(
                label: 'Button icons',
                value: state.config.noicons == 0,
                onChanged: (v) => state.toggleBool('noicons'),
              ),
              NordicCheckRow(
                label: 'Contextual visibility',
                value: state.config.ctxvis2 == 1,
                onChanged: (v) => state.toggleBool('ctxvis2'),
              ),
              NordicCheckRow(
                label: 'Button names under icon',
                value: state.config.nobadge == 0,
                onChanged: (v) => state.toggleBool('nobadge'),
              ),
              NordicCheckRow(
                label: 'Colour tint',
                value: state.config.tint == 1,
                onChanged: (v) => state.toggleBool('tint'),
              ),
              NordicCheckRow(
                label: 'Allow camera movement on touch-button',
                value: state.config.nobtnlook == 0,
                onChanged: (v) => state.toggleBool('nobtnlook'),
              ),
              NordicCheckRow(
                label: 'Direct touch',
                value: state.config.direct_touch == 1,
                onChanged: (v) => state.toggleBool('direct_touch'),
              ),
              NordicRow(
                child: Row(
                  children: <Widget>[
                    Expanded(child: Text('Touch icon credits', style: jost(size: 15))),
                    TextButton(
                      onPressed: () => _showCredits(context),
                      child: Text('Credits', style: jost(color: Tokens.gold)),
                    ),
                  ],
                ),
              ),
            ],
          ),
        );
      },
    );
  }

  void _showCredits(BuildContext context) {
    showDialog(
      context: context,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('Touch icon credits', style: cinzel(size: 18, color: Tokens.gold)),
        content: Text(
          'The touch button icons are from game-icons.net, licensed under Creative Commons BY 3.0 (creativecommons.org/licenses/by/3.0).',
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
}

class LanguageScreen extends StatelessWidget {
  const LanguageScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return NordicSubPage(
          title: 'Language',
          child: Column(
            children: <Widget>[
              NordicSelectorRow(
                label: 'Language',
                value: state.languages.isNotEmpty
                    ? state.languages[state.config.lang.clamp(0, state.languages.length - 1)].name
                    : 'English',
                onPrev: () => state.decSelector('lang'),
                onNext: () => state.incSelector('lang'),
              ),
              const NordicNote('Must have language\'s files in game directory'),
              ListView.builder(
                shrinkWrap: true,
                physics: const NeverScrollableScrollPhysics(),
                itemCount: state.languages.length,
                itemBuilder: (_, i) {
                  final lang = state.languages[i];
                  final selected = i == state.config.lang;
                  return NordicRow(
                    child: GestureDetector(
                      behavior: HitTestBehavior.opaque,
                      onTap: () {
                        state.config.lang = i;
                        state.config.uilang = i;
                        state.notifyListeners();
                      },
                      child: Row(
                        children: <Widget>[
                          if (selected)
                            const DiamondCheck(value: true)
                          else
                            const DiamondCheck(value: false),
                          const SizedBox(width: 8),
                          Expanded(child: Text(lang.name, style: jost(size: 15))),
                        ],
                      ),
                    ),
                  );
                },
              ),
            ],
          ),
        );
      },
    );
  }
}

class SKSEScreen extends StatelessWidget {
  const SKSEScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return NordicSubPage(
          title: 'SKSE (script extender)',
          child: Column(
            children: <Widget>[
              switch (state.skseStatus) {
                'installed' => Column(
                  children: [
                    // Reference (~line 3792): the "Installed" row carries the
                    // SKSE on/off toggle (bound to the skse config key).
                    NordicCheckRow(
                      label: 'Installed',
                      value: state.config.skse == 1,
                      onChanged: (v) => state.setSkse(v),
                    ),
                    const NordicNote('SKSE 1.7.3 from skse.silverlock.org, unpacked into the game folder.'),
                  ],
                ),
                'missing_dll' => Column(
                  children: [
                    const NordicNote('Not installed'),
                    const NordicNote('SKSE is not installed in the game folder.'),
                    const NordicNote('skse_1_9_32.dll is missing from the game folder.'),
                    const NordicNote('SKSE\'s scripts (Data/Scripts/skse.pex) are missing.'),
                  ],
                ),
                'missing_scripts' => Column(
                  children: [
                    const NordicNote('Not installed'),
                    const NordicNote('SKSE is not installed in the game folder.'),
                    const NordicNote('skse_1_9_32.dll is missing from the game folder.'),
                    const NordicNote('SKSE\'s scripts (Data/Scripts/skse.pex) are missing.'),
                  ],
                ),
                _ => Column(
                  children: [
                    const NordicNote('Not installed'),
                    const NordicNote('SKSE is not installed in the game folder.'),
                    const NordicNote('skse_1_9_32.dll is missing from the game folder.'),
                    const NordicNote('SKSE\'s scripts (Data/Scripts/skse.pex) are missing.'),
                  ],
                ),
              },
              if (state.skseStatus != 'installed') ...[
                if (state.config.folder.isEmpty)
                  const NordicNote('Choose the Skyrim folder first.'),
                SizedBox(
                  width: double.infinity,
                  child: ElevatedButton(
                    onPressed: state.config.folder.isEmpty
                        ? null
                        : () async {
                            // Reference (~line 3770): "Download SKSE" fetches
                            // skse_1_07_03.7z from skse.silverlock.org/beta and
                            // unpacks it into the game folder, then the SKSE
                            // toggle is forced on and saved (ref ~line 3744).
                            // The Java extractors are path-traversal safe
                            // (canonical-path check per entry).
                            final zipPath =
                                '${state.config.folder}/skse_1_07_03.7z';
                            final ok = await FsService.download(
                              'https://skse.silverlock.org/beta/skse_1_07_03.7z',
                              zipPath,
                            );
                            if (ok) {
                              await FsService.un7z(
                                  zipPath, state.config.folder);
                              final zip = File(zipPath);
                              if (await zip.exists()) await zip.delete();
                            }
                            await state.afterSkseInstall();
                          },
                    style: ElevatedButton.styleFrom(backgroundColor: Tokens.gold),
                    child: Text('Download SKSE', style: cinzel(color: Tokens.playText)),
                  ),
                ),
              ],
            ],
          ),
        );
      },
    );
  }
}