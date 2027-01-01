// Touch controls submenu — 1:1 with the 0.60.4 reference (roadmap F47,
// "Touch controls submenu"): Button icons, Contextual visibility, Button
// names under icon, Colour tint, Allow camera movement on touch-button,
// Touch icon credits. Config fields: noicons/ctxvis2/nobadge/tint/nobtnlook
// (launcher.cfg), propagated to the game via ui_icons/ui_ctxvis/ui_badges/
// ui_tint/ui_btnlook launch extras.
//
// The "Direct touch" row is a port addition (F66/F67): it forwards raw touch
// to the game instead of the overlay UI. It is persisted as `direct_touch`
// in launcher.cfg and read by the runtime at startup.
import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import '../theme.dart';
import '../launcher_state.dart';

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
              // Port addition: direct touch passthrough (not in 0.60.4 ref).
              NordicCheckRow(
                label: 'Direct touch (mouse mode)',
                value: state.config.direct_touch == 1,
                onChanged: (v) => state.toggleBool('direct_touch'),
              ),
              const NordicNote(
                  'Sends touch input straight to the game instead of the '
                  'overlay. Requires a restart.'),
              const SizedBox(height: 8),

              // Reference 0.60.4 rows, in order.
              // Button icons = !noicons
              NordicCheckRow(
                label: 'Button icons',
                value: state.config.noicons == 0,
                onChanged: (v) => state.toggleBool('noicons'),
              ),
              // Contextual visibility = ctxvis2
              NordicCheckRow(
                label: 'Contextual visibility',
                value: state.config.ctxvis2 == 1,
                onChanged: (v) => state.toggleBool('ctxvis2'),
              ),
              // Button names under icon = !nobadge
              NordicCheckRow(
                label: 'Button names under icon',
                value: state.config.nobadge == 0,
                onChanged: (v) => state.toggleBool('nobadge'),
              ),
              // Colour tint = tint
              NordicCheckRow(
                label: 'Colour tint',
                value: state.config.tint == 1,
                onChanged: (v) => state.toggleBool('tint'),
              ),
              // Allow camera movement on touch-button = !nobtnlook
              NordicCheckRow(
                label: 'Allow camera movement on touch-button',
                value: state.config.nobtnlook == 0,
                onChanged: (v) => state.toggleBool('nobtnlook'),
              ),

              // Touch icon credits button -> dialog
              NordicRow(
                child: Row(
                  children: <Widget>[
                    Expanded(
                        child: Text('Touch icon credits', style: jost(size: 15))),
                    TextButton(
                      onPressed: () => _showCreditsDialog(context),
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

  void _showCreditsDialog(BuildContext context) {
    showDialog<void>(
      context: context,
      builder: (ctx) => AlertDialog(
        backgroundColor: Tokens.bg,
        title: Text('Touch icon credits',
            style: cinzel(size: 18, color: Tokens.gold)),
        content: Text(
          'The touch button icons are from game-icons.net, licensed under '
          'Creative Commons BY 3.0 '
          '(creativecommons.org/licenses/by/3.0).',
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
