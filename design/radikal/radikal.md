CRITICAL: FLUTTER MOBILE UI PORT

The HTML Radikal interface is the visual and functional reference for the Flutter Android frontend.

The objective is to recreate ALL Radikal interface sections in Flutter, not simply redesign the HTML.

REQUIREMENTS

1. Inspect the entire HTML and identify every page, submenu, panel, dialog, navigation element and interactive component belonging to the Radikal interface.

2. Inspect the existing Flutter project and understand its current architecture, navigation, state management and backend integration.

3. Reimplement ALL Radikal interface sections in Flutter.

4. Match the original Radikal visual identity as closely as possible, including:
   
   - Layout composition
   - Typography
   - Colors
   - Icons
   - Buttons
   - Navigation
   - Panels
   - Settings presentation
   - Interactive states
   - Visual decorations

5. Adapt the HTML desktop layout intelligently for Android mobile screens. Do not blindly copy desktop dimensions.

6. Support portrait and landscape where practical. Preserve the original landscape experience where it is essential.

7. Replace all applicable branding:
   BESTRIM RECOMPILED 0.12.13

8. Remove the specified old developer attribution from the new frontend.

FUNCTIONALITY

- Preserve existing Flutter backend integrations.
- Preserve configuration handling.
- Preserve file management.
- Preserve input and controller configuration.
- Preserve graphics configuration.
- Preserve launcher and game launch functionality.
- Connect every recreated UI control to the appropriate existing functionality.
- Do not create fake buttons or placeholder interactions.

IMPLEMENTATION STRATEGY

- HTML is the design reference.
- Flutter is the implementation target.
- Existing Flutter functionality takes priority over visual imitation.
- Reuse existing Dart components when appropriate.
- Create reusable Flutter widgets for repeated Radikal components.
- Do not embed the HTML inside a WebView as a substitute for Flutter implementation.
- Do not rewrite unrelated backend code.

VALIDATION

Compare the HTML reference and Flutter implementation screen by screen.

Ensure every Radikal page and its functionality has been accounted for.

Report:

- All identified Radikal screens.
- All implemented Flutter screens.
- Components reused or created.
- Functionality successfully connected.
- Any remaining implementation gaps.

Do not claim completion until the entire Radikal interface has been implemented and tested.