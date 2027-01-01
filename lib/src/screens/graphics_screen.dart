// Graphics tab screen — all 0.60.4 graphics options with exact selector tables.
import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import '../theme.dart';
import '../launcher_state.dart';
import '../config/launcher_config.dart';

class GraphicsScreen extends StatelessWidget {
  const GraphicsScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return SingleChildScrollView(
          child: Column(
            children: <Widget>[
              // Base game settings submenu
              NordicSubmenuRow(
                label: 'Base game settings',
                value: '',
                onTap: () {
                  state.pushSubmenu('base_game_settings');
                  state.notifyListeners();
                },
              ),

              // Particles
              NordicSelectorRow(
                label: 'Particles',
                value: LauncherConfig.particlesLabels[state.config.particles.clamp(0, 3)],
                onPrev: () => state.decSelector('particles'),
                onNext: () => state.incSelector('particles'),
              ),

              // Asynchronous rendering
              NordicCheckRow(
                label: 'Asynchronous rendering',
                value: state.config.async == 1,
                onChanged: (v) => state.toggleBool('async'),
              ),

              // Disable end-of-frame image space (post-processing)
              NordicCheckRow(
                label: 'Disable end-of-frame image space (post-processing)',
                value: state.config.eofis == 1,
                onChanged: (v) => state.toggleBool('eofis'),
              ),

              // Frame rate cap
              NordicSelectorRow(
                label: 'Frame rate cap',
                value: LauncherConfig.fpscapLabels[state.config.fpscap.clamp(0, 5)],
                onPrev: () => state.decSelector('fpscap'),
                onNext: () => state.incSelector('fpscap'),
              ),

              // FPS counter
              NordicSelectorRow(
                label: 'FPS counter',
                value: LauncherConfig.fpsLabels[state.config.fps.clamp(0, 2)],
                onPrev: () => state.decSelector('fps'),
                onNext: () => state.incSelector('fps'),
              ),

              // Graphics API (only OpenGL now)
              NordicSelectorRow(
                label: 'Graphics API',
                value: 'OpenGL',
                onPrev: null,
                onNext: null,
              ),

              // Modified UI resolution
              NordicSelectorRow(
                label: 'Modified UI resolution',
                value: LauncherConfig.uiNativeLabels[state.config.nativeui.clamp(0, 3)],
                onPrev: () => state.decSelector('nativeui'),
                onNext: () => state.incSelector('nativeui'),
              ),

              // Frame generation
              NordicSelectorRow(
                label: 'Frame generation',
                value: state.config.framegen == 2 ? '2x' : 'Off',
                onPrev: () => state.decSelector('framegen'),
                onNext: () => state.incSelector('framegen'),
              ),

              // Checkerboard rendering
              NordicCheckRow(
                label: 'Checkerboard rendering',
                value: state.config.checkerboard == 1,
                onChanged: (v) => state.toggleBool('checkerboard'),
              ),

              // Experimental speed-ups section
              const NordicSectionHeader('Experimental speed-ups'),

              // Potato textures
              NordicCheckRow(
                label: 'Potato textures',
                value: state.config.potato == 1,
                onChanged: (v) => state.toggleBool('potato'),
              ),

              // Flat shading
              NordicCheckRow(
                label: 'Flat shading',
                value: state.config.flat == 1,
                onChanged: (v) => state.toggleBool('flat'),
              ),

              // Mesh simplification
              NordicSelectorRow(
                label: 'Mesh simplification',
                value: state.config.simp == 1 ? 'On' : 'Off',
                onPrev: () => state.toggleBool('simp'),
                onNext: () => state.toggleBool('simp'),
              ),

              // Skip tiny objects
              NordicCheckRow(
                label: 'Skip tiny objects',
                value: state.config.cullpx == 1,
                onChanged: (v) => state.toggleBool('cullpx'),
              ),

              // Shorter terrain and tree distance
              NordicCheckRow(
                label: 'Shorter terrain and tree distance',
                value: state.config.lod == 1,
                onChanged: (v) => state.toggleBool('lod'),
              ),

              // Shorter light and shine distance
              NordicCheckRow(
                label: 'Shorter light and shine distance',
                value: state.config.lightlod == 1,
                onChanged: (v) => state.toggleBool('lightlod'),
              ),

              // Bilinear texture filtering
              NordicCheckRow(
                label: 'Bilinear texture filtering',
                value: state.config.bilinear == 1,
                onChanged: (v) => state.toggleBool('bilinear'),
              ),

              // 16-bit shader maths
              NordicCheckRow(
                label: '16-bit shader maths',
                value: state.config.fp16 == 1,
                onChanged: (v) => state.toggleBool('fp16'),
              ),
            ],
          ),
        );
      },
    );
  }
}