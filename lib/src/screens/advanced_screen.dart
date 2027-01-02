// Advanced tab screen — only shown when adv.txt exists.
// Performance profiler, CPU core placement, compat flags, GPU vendor.
import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import '../theme.dart';
import '../launcher_state.dart';
import '../config/launcher_config.dart';
import '../config/adv_config.dart';

class AdvancedScreen extends StatelessWidget {
  const AdvancedScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        if (!state.showAdvancedTab) {
          return const Center(
            child: Padding(
              padding: EdgeInsets.all(24),
              child: Text(
                'Advanced tab is hidden.\nCreate adv.txt in <save>/port/save/ to enable.',
                textAlign: TextAlign.center,
                style: TextStyle(color: Tokens.note, fontSize: 15),
              ),
            ),
          );
        }

        return SingleChildScrollView(
          child: Column(
            children: <Widget>[
              // Performance profiler
              NordicCheckRow(
                label: 'Performance profiler (writes timings to log.txt)',
                value: state.advConfig.prof == 1,
                onChanged: (v) {
                  state.advConfig.prof = v ? 1 : 0;
                  state.saveConfigs();
                },
              ),

              // CPU core placement section
              const NordicSectionHeader('CPU core placement (pick at most one)'),

              NordicCheckRow(
                label: 'All game threads on the fast cores',
                value: state.advConfig.fastcores == 1,
                onChanged: (v) {
                  if (v) {
                    state.advConfig.fastcores = 1;
                    state.advConfig.allcores = 0;
                    state.advConfig.singlecore = 0;
                  } else {
                    state.advConfig.fastcores = 0;
                  }
                  state.setCompatFlag('fastcores', state.advConfig.fastcores);
                },
              ),

              NordicCheckRow(
                label: 'All threads on all cores',
                value: state.advConfig.allcores == 1,
                onChanged: (v) {
                  if (v) {
                    state.advConfig.allcores = 1;
                    state.advConfig.fastcores = 0;
                    state.advConfig.singlecore = 0;
                  } else {
                    state.advConfig.allcores = 0;
                  }
                  state.setCompatFlag('allcores', state.advConfig.allcores);
                },
              ),

              NordicCheckRow(
                label: 'Pin everything to one fastest core',
                value: state.advConfig.singlecore == 1,
                onChanged: (v) {
                  if (v) {
                    state.advConfig.singlecore = 1;
                    state.advConfig.fastcores = 0;
                    state.advConfig.allcores = 0;
                  } else {
                    state.advConfig.singlecore = 0;
                  }
                  state.setCompatFlag('singlecore', state.advConfig.singlecore);
                },
              ),

              // Renderer and logging section
              const NordicSectionHeader('Renderer and logging (diagnostics; off unless asked for)'),

              // GPU vendor
              NordicSelectorRow(
                label: 'GPU vendor reported to the game',
                value: LauncherConfig.gpuVendorLabels[
                    ['keep', 'intel', 'nvidia', 'amd'].indexOf(state.advConfig.gpuVendor).clamp(0, 3)],
                onPrev: () {
                  final idx = ['keep', 'intel', 'nvidia', 'amd'].indexOf(state.advConfig.gpuVendor);
                  state.advConfig.gpuVendor = ['keep', 'intel', 'nvidia', 'amd'][(idx - 1 + 4) % 4];
                  state.saveConfigs();
                },
                onNext: () {
                  final idx = ['keep', 'intel', 'nvidia', 'amd'].indexOf(state.advConfig.gpuVendor);
                  state.advConfig.gpuVendor = ['keep', 'intel', 'nvidia', 'amd'][(idx + 1) % 4];
                  state.saveConfigs();
                },
              ),

              // Compat flags
              const NordicSectionHeader('Compatibility flags'),
              ...AdvConfig.compatKeys.map((key) {
                final desc = AdvConfig.compatDescriptions[key] ?? '';
                return NordicCheckRow(
                  label: key,
                  value: state.advConfig.compat[key] == 1,
                  onChanged: (v) {
                    state.setCompatFlag(key, v ? 1 : 0);
                  },
                  subtitle: desc.isNotEmpty ? desc : null,
                );
              }),

              const NordicNote('These options are saved in adv.txt. Delete that file to hide this tab and reset them all to off.'),
            ],
          ),
        );
      },
    );
  }
}