// Input/Output tab screen — controller mapping, touch controls, gyro, audio.
import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import '../theme.dart';
import '../launcher_state.dart';
import '../config/launcher_config.dart';

class InputOutputScreen extends StatelessWidget {
  const InputOutputScreen({super.key});

  @override
  Widget build(BuildContext context) {
    return Consumer<LauncherState>(
      builder: (context, state, _) {
        return SingleChildScrollView(
          child: Column(
            children: <Widget>[
              // Controller mapping
              NordicSubmenuRow(
                label: 'Controller mapping',
                value: '',
                onTap: () {
                  state.pushSubmenu('controller_mapping');
                  state.notifyListeners();
                },
              ),

              // Touch controls
              NordicSubmenuRow(
                label: 'Touch controls',
                value: '',
                onTap: () {
                  state.pushSubmenu('touch_controls');
                  state.notifyListeners();
                },
              ),

              // Gyro aiming
              NordicCheckRow(
                label: 'Gyro aiming',
                value: state.config.gyro == 1,
                onChanged: (v) => state.toggleBool('gyro'),
              ),

              // Nintendo A/B layout
              NordicCheckRow(
                label: 'Nintendo A/B layout',
                value: state.config.nintendo == 1,
                onChanged: (v) => state.toggleBool('nintendo'),
              ),

              // No-analog controls
              NordicSelectorRow(
                label: 'No-analog controls',
                value: LauncherConfig.noanalogLabels[state.config.nostick.clamp(0, 2)],
                onPrev: () => state.decSelector('nostick'),
                onNext: () => state.incSelector('nostick'),
              ),

              // Audio section
              const NordicSectionHeader('Audio'),

              // Use SDL's default audio backend
              NordicCheckRow(
                label: 'Use SDL\'s default audio backend',
                value: state.config.stockaudio == 1,
                onChanged: (v) => state.toggleBool('stockaudio'),
              ),
            ],
          ),
        );
      },
    );
  }
}