// Touch controls screen — dynamic button mapping per 0.60.4 reference.
// Each touch button shows its current assigned key; tapping enters capture mode
// to bind a new Android keycode. Saved to padmap.cfg via LauncherState.
import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import '../theme.dart';
import '../launcher_state.dart';

/// Number of touch buttons the game supports (12 D3D9-style buttons).
const int kTouchButtonCount = 12;

/// Label for each touch button slot (matches reference 0.60.4 layout order).
const List<String> kTouchButtonLabels = <String>[
  'Action 1', 'Action 2', 'Action 3', 'Action 4',
  'Action 5', 'Action 6', 'Action 7', 'Action 8',
  'Action 9', 'Action 10', 'Action 11', 'Action 12',
];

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
              // Direct touch toggle
              NordicCheckRow(
                label: 'Direct touch',
                value: state.config.direct_touch == 1,
                onChanged: (v) => state.toggleBool('direct_touch'),
              ),
              const NordicNote(
                'Direct touch sends touch input directly to the game instead of '
                'the launcher UI. Requires restart to take effect.'),
              const SizedBox(height: 8),
              const NordicSectionHeader('Touch button mapping'),
              const NordicNote(
                'Tap a button, then press the gamepad/keyboard key to bind.'),
              const SizedBox(height: 8),
              // Grid of touch buttons (2 columns)
              ...List.generate(
                (kTouchButtonCount / 2).ceil(),
                (rowIndex) {
                  return Padding(
                    padding: const EdgeInsets.symmetric(vertical: 4),
                    child: Row(
                      children: <Widget>[
                        for (int col = 0; col < 2; col++)
                          if (rowIndex * 2 + col < kTouchButtonCount)
                            Expanded(
                              child: Padding(
                                padding: const EdgeInsets.symmetric(horizontal: 4),
                                child: _TouchButtonRow(
                                  index: rowIndex * 2 + col,
                                  state: state,
                                ),
                              ),
                            ),
                      ],
                    ),
                  );
                },
              ),
              const SizedBox(height: 8),
              const NordicNote(
                'Mappings are saved to <game>/port/save/padmap.cfg and persist '
                'across launches.'),
            ],
          ),
        );
      },
    );
  }
}

/// Single touch button row showing label, current key, and capture state.
class _TouchButtonRow extends StatelessWidget {
  const _TouchButtonRow({
    required this.index,
    required this.state,
  });

  final int index;
  final LauncherState state;

  @override
  Widget build(BuildContext context) {
    final capturing = state.padMapCapture == index;
    final keyCode = state.padMap[index];
    final keyLabel = LauncherState.padKeyLabel(keyCode);

    return GestureDetector(
      behavior: HitTestBehavior.opaque,
      onTap: () => state.setPadCapture(index),
      child: Container(
        height: 44,
        decoration: BoxDecoration(
          color: capturing ? Tokens.gold.withOpacity(0.2) : Tokens.divider,
          border: Border.all(
            color: capturing ? Tokens.gold : Tokens.frame,
            width: capturing ? 2 : 1,
          ),
          borderRadius: BorderRadius.circular(4),
        ),
        child: Row(
          children: <Widget>[
            // Button number badge
            Container(
              width: 24,
              height: 24,
              alignment: Alignment.center,
              decoration: BoxDecoration(
                color: Tokens.gold.withOpacity(0.15),
                borderRadius: BorderRadius.circular(12),
              ),
              child: Text(
                '${index + 1}',
                style: cinzel(size: 12, color: Tokens.gold),
              ),
            ),
            const SizedBox(width: 8),
            // Label
            Expanded(
              child: Text(
                kTouchButtonLabels[index],
                style: jost(size: 15, color: Tokens.text),
                overflow: TextOverflow.ellipsis,
              ),
            ),
            // Key display / capture indicator
            Row(
              mainAxisSize: MainAxisSize.min,
              children: <Widget>[
                if (capturing)
                  Text(
                    'press a button...',
                    style: jost(size: 13, color: Tokens.gold),
                  ),
                if (!capturing)
                  Text(
                    keyLabel.isEmpty ? 'Unbound' : keyLabel,
                    style: jost(size: 15, color: Tokens.value),
                  ),
              ],
            ),
          ],
        ),
      ),
    );
  }
}
