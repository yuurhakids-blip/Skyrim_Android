// Nordic theme tokens and shared widgets (design/DESIGN.md + design/mockup).
import 'package:flutter/material.dart';
import 'package:provider/provider.dart';
import 'launcher_state.dart';

class Tokens {
  static const Color bg = Color(0xFF101216);
  static const Color text = Color(0xFFE6E1D3);
  static const Color muted = Color(0xFFA8A293);
  static const Color value = Color(0xFFD9C489);
  static const Color gold = Color(0xFFC9A961);
  static const Color frost = Color(0xFF6F8FA3);
  static const Color frame = Color(0xFF6F6A5C);
  static const Color divider = Color(0xFF2B2E33);
  static const Color ready = Color(0xFFA9CF8E);
  static const Color note = Color(0xFFB9B3A3);
  static const Color subText = Color(0xFFA8A293);
  static const Color link = Color(0xFF9CC3D9);
  static const Color activeTab = Color(0xFFF0E9D6);
  static const Color inactiveTab = Color(0xFF938E82);
  static const Color inactiveTabLine = Color(0xFF45474C);
  static const Color continueText = Color(0xFFCFE3EF);
  static const Color playText = Color(0xFF14120D);
}

// NOTE: TextStyle has no textAlign in Flutter 3.22 — alignment belongs on the
// Text widget itself, so these helpers deliberately omit it.
TextStyle cinzel({
  double size = 13,
  Color color = Tokens.text,
  double letterSpacing = 0,
  double height = 1.15,
}) {
  return TextStyle(
    fontFamily: 'Cinzel',
    fontSize: size,
    height: height,
    letterSpacing: letterSpacing,
    color: color,
    fontWeight: FontWeight.w600,
    fontVariations: const <FontVariation>[FontVariation('wght', 600)],
  );
}

TextStyle jost({
  double size = 15,
  int weight = 400,
  Color color = Tokens.text,
  double height = 1.25,
  TextDecoration? decoration,
}) {
  return TextStyle(
    fontFamily: 'Jost',
    fontSize: size,
    height: height,
    color: color,
    fontWeight: weight >= 500 ? FontWeight.w500 : FontWeight.w400,
    fontVariations: <FontVariation>[FontVariation('wght', weight.toDouble())],
    decoration: decoration,
  );
}

const double kScreenPad = 12;
const double kRowMinHeight = 56;
const double kButtonHeight = 60;

/// Screen background with the 3px double frame and 14px inner padding.
class NordicScreen extends StatelessWidget {
  const NordicScreen({super.key, required this.child});

  final Widget child;

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: Tokens.bg,
      body: SafeArea(
        child: Padding(
          padding: const EdgeInsets.all(kScreenPad),
          child: Container(
            decoration: BoxDecoration(
              border: Border.all(color: Tokens.frame, width: 1),
            ),
            padding: const EdgeInsets.all(1),
            child: Container(
              decoration: BoxDecoration(
                border: Border.all(color: Tokens.frame, width: 1),
              ),
              padding: const EdgeInsets.fromLTRB(14, 18, 14, 14),
              child: child,
            ),
          ),
        ),
      ),
    );
  }
}

class NordicHeader extends StatelessWidget {
  const NordicHeader({
    super.key,
    required this.version,
    required this.langCode,
    this.onLangTap,
  });

  final String version;
  final String langCode;
  final VoidCallback? onLangTap;

  @override
  Widget build(BuildContext context) {
    return Column(
      children: <Widget>[
        Column(
          children: <Widget>[
            Text(
              // F78: Bestrim branding (was 'SKYRIM' — the reference title).
              'BESTRIM',
              style: cinzel(
                size: 30,
                letterSpacing: 4,
                height: 1.15,
                color: Tokens.text,
              ),
              textAlign: TextAlign.center,
            ),
            Text(
              'RECOMPILED',
              style: cinzel(
                size: 19,
                letterSpacing: 4 * 19 / 30,
                height: 1.15,
                color: Tokens.gold,
              ),
              textAlign: TextAlign.center,
            ),
          ],
        ),
        const SizedBox(height: 6),
        SizedBox(
          height: 44,
          child: Row(
            children: <Widget>[
              Expanded(child: Container(height: 1, color: Tokens.frame)),
              Padding(
                padding: const EdgeInsets.symmetric(horizontal: 8),
                child: Text(
                  '\u25C6 $version \u25C6',
                  style: jost(size: 12, color: Tokens.subText),
                ),
              ),
              Expanded(child: Container(height: 1, color: Tokens.frame)),
              const SizedBox(width: 8),
              GestureDetector(
                behavior: HitTestBehavior.opaque,
                onTap: onLangTap,
                child: Container(
                  constraints: const BoxConstraints(minWidth: 44),
                  height: 44,
                  alignment: Alignment.center,
                  decoration: BoxDecoration(
                    border: Border.all(color: Tokens.frame, width: 1),
                  ),
                  padding: const EdgeInsets.symmetric(horizontal: 8),
                  child: Text(
                    langCode,
                    style: jost(size: 12, color: Tokens.text),
                  ),
                ),
              ),
            ],
          ),
        ),
        const SizedBox(height: 8),
      ],
    );
  }
}

class NordicTab {
  const NordicTab(this.label, {this.showDiamond = false});
  final String label;
  final bool showDiamond;
}

class NordicTabs extends StatelessWidget {
  const NordicTabs({
    super.key,
    required this.tabs,
    required this.index,
    required this.onTap,
  });

  final List<NordicTab> tabs;
  final int index;
  final ValueChanged<int> onTap;

  @override
  Widget build(BuildContext context) {
    return Padding(
      padding: const EdgeInsets.only(bottom: 8),
      child: Row(
        children: <Widget>[
          for (int i = 0; i < tabs.length; i++)
            Expanded(
              child: GestureDetector(
                behavior: HitTestBehavior.opaque,
                onTap: () => onTap(i),
                child: Container(
                  height: 44,
                  alignment: Alignment.center,
                  decoration: BoxDecoration(
                    border: Border(
                      bottom: BorderSide(
                        color: i == index
                            ? Tokens.gold
                            : Tokens.inactiveTabLine,
                        width: i == index ? 2 : 1,
                      ),
                    ),
                  ),
                  child: Text(
                    (i == index ? '\u25C6 ' : '') + tabs[i].label.toUpperCase(),
                    maxLines: 1,
                    overflow: TextOverflow.ellipsis,
                    style: cinzel(
                      size: 13,
                      letterSpacing: 1,
                      color: i == index
                          ? Tokens.activeTab
                          : Tokens.inactiveTab,
                    ),
                  ),
                ),
              ),
            ),
        ],
      ),
    );
  }
}

/// One full-width row with a bottom divider.
class NordicRow extends StatelessWidget {
  const NordicRow({
    super.key,
    required this.child,
    this.minHeight = kRowMinHeight,
    this.padding = const EdgeInsets.symmetric(horizontal: 4),
  });

  final Widget child;
  final double minHeight;
  final EdgeInsets padding;

  @override
  Widget build(BuildContext context) {
    return Container(
      constraints: BoxConstraints(minHeight: minHeight),
      padding: padding,
      decoration: const BoxDecoration(
        border: Border(bottom: BorderSide(color: Tokens.divider, width: 1)),
      ),
      alignment: Alignment.center,
      child: child,
    );
  }
}

class NordicSubmenuRow extends StatelessWidget {
  const NordicSubmenuRow({
    super.key,
    required this.label,
    this.value = '',
    this.onTap,
    this.enabled = true,
  });

  final String label;
  final String value;
  final VoidCallback? onTap;
  final bool enabled;

  @override
  Widget build(BuildContext context) {
    return GestureDetector(
      behavior: HitTestBehavior.opaque,
      onTap: enabled ? onTap : null,
      child: NordicRow(
        child: Row(
          children: <Widget>[
            Expanded(child: Text(label, style: jost(size: 15))),
            Row(
              mainAxisSize: MainAxisSize.min,
              children: <Widget>[
                if (value.isNotEmpty)
                  Padding(
                    padding: const EdgeInsets.only(right: 10),
                    child: Text(
                      value,
                      style: jost(size: 15, color: Tokens.note),
                      textAlign: TextAlign.right,
                    ),
                  ),
                Text(
                  '\u25B6',
                  style: TextStyle(
                    fontSize: 11,
                    color: enabled ? Tokens.gold : Tokens.frame,
                  ),
                ),
              ],
            ),
          ],
        ),
      ),
    );
  }
}

class NordicSelectorRow extends StatelessWidget {
  const NordicSelectorRow({
    super.key,
    required this.label,
    required this.value,
    this.onPrev,
    this.onNext,
  });

  final String label;
  final String value;
  final VoidCallback? onPrev;
  final VoidCallback? onNext;

  @override
  Widget build(BuildContext context) {
    return NordicRow(
      child: Row(
        children: <Widget>[
          Expanded(child: Text(label, style: jost(size: 15))),
          ArrowButton(
            glyph: '\u25C0',
            semanticLabel: '$label: previous',
            onTap: onPrev,
          ),
          ConstrainedBox(
            constraints: const BoxConstraints(minWidth: 66),
            child: Padding(
              padding: const EdgeInsets.symmetric(horizontal: 4),
              child: Text(
                value,
                textAlign: TextAlign.center,
                style: jost(size: 15, color: Tokens.value),
              ),
            ),
          ),
          ArrowButton(
            glyph: '\u25B6',
            semanticLabel: '$label: next',
            onTap: onNext,
          ),
        ],
      ),
    );
  }
}

class ArrowButton extends StatelessWidget {
  const ArrowButton({
    super.key,
    required this.glyph,
    this.semanticLabel,
    this.onTap,
  });

  final String glyph;
  final String? semanticLabel;
  final VoidCallback? onTap;

  @override
  Widget build(BuildContext context) {
    return Semantics(
      button: true,
      label: semanticLabel,
      child: GestureDetector(
        behavior: HitTestBehavior.opaque,
        onTap: onTap,
        child: SizedBox(
          width: 36,
          height: 44,
          child: Center(
            child: Text(
              glyph,
              style: const TextStyle(fontSize: 11, color: Tokens.gold),
            ),
          ),
        ),
      ),
    );
  }
}

class DiamondCheck extends StatelessWidget {
  const DiamondCheck({super.key, required this.value, this.onChanged});
  final bool value;
  final VoidCallback? onChanged;

  @override
  Widget build(BuildContext context) {
    return GestureDetector(
      behavior: HitTestBehavior.opaque,
      onTap: onChanged == null ? null : () => onChanged!(),
      child: Transform.rotate(
        angle: 0.7853981633974483, // 45 degrees
        child: Container(
          width: 24,
          height: 24,
          decoration: BoxDecoration(
            color: value ? Tokens.gold : Colors.transparent,
            border: Border.all(
              color: value ? Tokens.gold : const Color(0xFFB9B3A3),
              width: 2,
            ),
          ),
          child: value
              ? Center(
                  child: Container(
                    width: 10,
                    height: 10,
                    color: Tokens.bg,
                  ),
                )
              : null,
        ),
      ),
    );
  }
}

class NordicCheckRow extends StatelessWidget {
  const NordicCheckRow({
    super.key,
    required this.label,
    required this.value,
    required this.onChanged,
    this.subtitle,
  });

  final String label;
  final bool value;
  final ValueChanged<bool>? onChanged;
  final String? subtitle;

  @override
  Widget build(BuildContext context) {
    return GestureDetector(
      behavior: HitTestBehavior.opaque,
      onTap: onChanged == null ? null : () => onChanged!(!value),
      child: NordicRow(
        child: Row(
          children: <Widget>[
            Expanded(
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                mainAxisAlignment: MainAxisAlignment.center,
                children: <Widget>[
                  Text(label, style: jost(size: 15)),
                  if (subtitle != null)
                    Padding(
                      padding: const EdgeInsets.only(top: 2),
                      child: Text(
                        subtitle!,
                        style: jost(size: 12, color: Tokens.note),
                      ),
                    ),
                ],
              ),
            ),
            Padding(
              padding: const EdgeInsets.only(right: 8),
              child: DiamondCheck(value: value),
            ),
          ],
        ),
      ),
    );
  }
}

class NordicNote extends StatelessWidget {
  const NordicNote(this.text, {super.key, this.color = Tokens.note});

  final String text;
  final Color color;

  @override
  Widget build(BuildContext context) {
    return Padding(
      padding: const EdgeInsets.fromLTRB(4, 4, 4, 8),
      child: Text(text, style: jost(size: 13, color: color)),
    );
  }
}

class NordicSectionHeader extends StatelessWidget {
  const NordicSectionHeader(this.text, {super.key});
  final String text;

  @override
  Widget build(BuildContext context) {
    return Padding(
      padding: const EdgeInsets.only(top: 14, bottom: 2),
      child: Text(
        '\u25C6 ${text.toUpperCase()}',
        style: cinzel(size: 13, letterSpacing: 2, color: Tokens.gold),
      ),
    );
  }
}

class NordicFooter extends StatelessWidget {
  const NordicFooter({
    super.key,
    required this.onContinue,
    required this.onPlay,
    this.continueEnabled = true,
    this.playEnabled = true,
    this.continueLabel = 'CONTINUE',
    this.playLabel = 'PLAY',
  });

  final VoidCallback? onContinue;
  final VoidCallback? onPlay;
  final bool continueEnabled;
  final bool playEnabled;
  final String continueLabel;
  final String playLabel;

  @override
  Widget build(BuildContext context) {
    return Column(
      children: <Widget>[
        // F54: developer credit + source notice removed per user request
        // (reference 0.60.4 had them here; intentionally not reproduced).
        const SizedBox(height: 10),
        Row(
          children: <Widget>[
            Expanded(
              flex: 2,
              child: GestureDetector(
                // F74: the tap is always wired — a dimmed (disabled) button
                // explains why instead of being unresponsive (the callback
                // decides between launching and showing an explanation).
                behavior: HitTestBehavior.opaque,
                onTap: onContinue,
                child: Container(
                  height: kButtonHeight,
                  alignment: Alignment.center,
                  decoration: BoxDecoration(
                    border: Border.all(
                      color: continueEnabled
                          ? Tokens.frost
                          : Tokens.frost.withOpacity(0.4),
                      width: 1,
                    ),
                  ),
                  child: Text(
                    continueLabel,
                    style: cinzel(
                      size: 14,
                      color: continueEnabled
                          ? Tokens.continueText
                          : Tokens.continueText.withOpacity(0.4),
                    ),
                  ),
                ),
              ),
            ),
            const SizedBox(width: 10),
            Expanded(
              flex: 3,
              child: GestureDetector(
                behavior: HitTestBehavior.opaque,
                onTap: onPlay, // F74: always wired (see Continue above)
                child: Container(
                  height: kButtonHeight,
                  alignment: Alignment.center,
                  decoration: BoxDecoration(
                    color: playEnabled
                        ? Tokens.gold
                        : Tokens.gold.withOpacity(0.35),
                  ),
                  child: Text(
                    playLabel,
                    style: cinzel(
                      size: 19,
                      letterSpacing: 4,
                      color: Tokens.playText,
                    ),
                  ),
                ),
              ),
            ),
          ],
        ),
      ],
    );
  }
}

/// Sub-page scaffold: header back row + scrolling content + footer optional.
class NordicSubPage extends StatelessWidget {
  const NordicSubPage({
    super.key,
    required this.title,
    required this.child,
    this.footer,
  });

  final String title;
  final Widget child;
  final Widget? footer;

  @override
  Widget build(BuildContext context) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.stretch,
      children: <Widget>[
        NordicRow(
          child: Row(
            children: <Widget>[
              GestureDetector(
                behavior: HitTestBehavior.opaque,
                // F54: submenus are state-stack pages (LauncherState.
                // _submenuStack), not Navigator routes — the back arrow must
                // pop the state stack, not the (single-route) Navigator.
                onTap: () =>
                    Provider.of<LauncherState>(context, listen: false).popSubmenu(),
                child: Padding(
                  padding: const EdgeInsets.fromLTRB(4, 8, 12, 8),
                  child: Text(
                    '\u25C0',
                    style: TextStyle(fontSize: 11, color: Tokens.gold),
                  ),
                ),
              ),
              Expanded(
                child: Text(
                  title.toUpperCase(),
                  style: cinzel(
                    size: 13,
                    letterSpacing: 1,
                    color: Tokens.activeTab,
                  ),
                ),
              ),
            ],
          ),
        ),
        Expanded(child: SingleChildScrollView(child: child)),
        if (footer != null) footer!,
      ],
    );
  }
}
