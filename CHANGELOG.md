# Changelog

All notable changes to **CUI Visual Designer** are documented in this file.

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
