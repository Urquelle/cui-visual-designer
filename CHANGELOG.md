# Changelog

All notable changes to **CUI Visual Designer** are documented in this file.

## [Unreleased]

## [1.2.0] - 2026-12-03

### Changed
- **CUI `cui-api.json` integration & upstream bump:** Bumped pinned CUI to `bca8c1d` (includes `tools/export_api.py` v1), replaced manual `cui_icons.h` / `cui.h` regex parsing in `scripts/build.mjs` and `test/parity.test.js` with `build/cui-api.json`, and expanded `test/parity.test.js` to validate all 271 component option fields, typed enums, accents, icons, colors, doc coverage, and CUI call symbols against `cui-api.json`.
- **Release workflow resilience & notes:** GitHub Releases now use the matching version section from `CHANGELOG.md` (`scripts/release-notes.js`) as release notes and still run when `Publish to VS Code Marketplace` fails (as long as build, tests, and VSIX packaging succeeded).

## [1.1.0] - 2026-11-29

### Added
- **Design-mode scene scrolling:** Scrollable CUI scenes and nested `scroll` containers can now be scrolled with the mouse wheel directly in *Design* mode, with scroll-aware hit testing and overlay clipping (`test/scroll.test.mjs`).
- **Outline search filter:** Filter the outline tree by node ID, C type, component title, group, state field, text/label, or handler name (`Ctrl+F` / `Cmd+F`), preserving ancestor context rows with `↑`/`↓`/`Enter`/`Esc` keyboard navigation and live match counter (`test/outline.test.js`).
- **Preview size presets:** Quick viewport size selector in the toolbar (*Mobile 390×844*, *Dialog 480×360*, *Compact 640×480*, *Tablet 768×1024*, *Window 960×640*, *Desktop 1280×800*, *Wide 1440×900*, plus automatic *Custom* sync with manual `W`/`H` edits, `test/presets.test.js`).
- **Full CUI `40a53ba` color & spinner parity:** Added all 7 newer semantic `CUI_COLOR_*` tokens (`surface_raised`, `border_subtle`, `border_strong`, `accent_strong`, `accent_foreground`, `hover`, `scrim`) and all 7 newer `cui_spinner_style` styles (`fill_drain`, `upload`, `download`, `transfer`, `scan`, `spiral`, `plasma`) across palette options, C99 codegen, and the WebAssembly preview, locked down by `test/parity.test.js`.

### Fixed
- Emit `(void)s;` in generated `*_ui_build` functions for stateless designs so they compile cleanly under `clang -Wall -Wextra -Werror`.

## [1.0.0] - 2026-11-29

### Added
- General Availability release (preview status removed).
- Full coverage of **271 CUI components** across **20 palette groups** (`Layout`, `Overlays`, `Text`, `Controls`, `Actions`, `Inputs`, `Dials`, `Navigation`, `App Chrome`, `Data`, `Charts`, `Code`, `AI & Chat`, `Planning`, `Media`, `Tool Panels`, `Dev Tools`, `Canvas`, `Feedback`, `Display`).
- Palette search and filter bar (`/` or `Ctrl+K` / `Cmd+K`, multi-token matching across title, C type, group, and notes, group dropdown, Fold/Expand All toggle, `↑`/`↓`/`Enter`/`Esc` keyboard workflow).
- One-click **Copy .h / Copy .c / Copy all** buttons and an **All / Selected** scope toggle in the *C code* tab to inspect and copy C code for either the whole document or just the selected component.
- JSON Schema validation and IntelliSense for `*.cui.json` files (`schemas/cui.schema.json`).
- 12 sample layouts covering 100% of all components, verified byte-for-byte with `test/fidelity.mjs`.
- Automated parity & icon verification suite (`test/parity.test.js`) and palette search tests (`test/palette.test.js`).
- Standalone build fetching pinned `yappologistic/CUI` sources via `cui.json` plus GitHub Actions CI/CD and Marketplace publishing workflows.

### Changed
- Optimized WebAssembly preview builds with `-Os` for smaller VSIX packaging and faster webview startup.
- Updated drag-and-drop orientation (`axisOf`) for horizontal containers (`title_bar`, `menu_bar`, `toolbar`, `toolbar_group`, `status_bar`, `dock`, `kanban`, `carousel`).
- Wired `file_picker` and `veil` into button *Opens* / *Closes* bindings.

## [0.3.0] - 2026-11-29

### Added
- Initial standalone VS Code extension with live WebAssembly CUI preview, drag-and-drop editor, dockable panels, live C99 code generation (`.ui.h` / `.ui.c`), and 93 initial components.
