# Skyrim Recompiled: launcher restyle (Nordic theme)

## Task for the coding agent
Restyle the existing Android launcher to match `mockup/*.html` (390 px wide reference).
1. First find how the launcher UI is drawn (Android XML, Compose, SDL, ImGui, other) and use that. Do not add a WebView or rewrite the launcher.
2. Change looks only. Keep every setting, its behaviour, saved values, scrolling and all text, including the developer credit and source notice.
3. The mockup is a visual reference. If the app has settings the mockup lacks, keep them and style them the same way.
4. Do one tab first, build, and check it on the device before the others.

## Tokens
| Token | Value | Use |
|---|---|---|
| bg | #101216 | background |
| text | #E6E1D3 | labels |
| muted | #A8A293 | notes, footer |
| value | #D9C489 | selected values |
| gold | #C9A961 | accents, arrows, Play |
| frost | #6F8FA3 | Continue border |
| frame | #6F6A5C | double border, rules |
| divider | #2B2E33 | row separators |
| ready | #A9CF8E | Ready status |

## Type
Cinzel 600 (title, tabs, section headers, buttons) and Jost 400/500 (rows). Both are OFL fonts from Google Fonts: bundle the TTF files in the app.

## Layout
- Screen padding 10, then a 3 px double frame with inner padding 14.
- Header: centred title, version between two thin rules, language button.
- Tabs: equal width, 44 high; active has a 2 px gold underline and a diamond.
- Rows: at least 44 high, 1 px divider.
- Checkbox: 15 px square rotated 45 degrees; gold when checked.
- Buttons: 52 high; Continue outlined (flex 2), Play filled gold (flex 3).

## Assets
Do not add Bethesda logos, emblems, fonts or other game art.
