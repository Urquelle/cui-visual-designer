# CUI Visual Designer for VS Code

Build [CUI](https://github.com/yappologistic/CUI) interfaces visually with drag and drop, a real WebAssembly live preview, and instant C99 code generation. A design is a `*.cui.json` file: VS Code opens it in the visual designer, and saving writes `<name>.ui.h` and `<name>.ui.c` next to it.

Maintained in [Urquelle/cui-visual-designer](https://github.com/Urquelle/cui-visual-designer) for [yappologistic/CUI](https://github.com/yappologistic/CUI) (originally proposed in [yappologistic/CUI#139](https://github.com/yappologistic/CUI/issues/139)).

![The designer with a login form: the palette, the live preview with the selected button, and its properties](docs/designer-login.png)

## What it does

- **Full CUI Palette (271 components across 20 groups):** Search instantly by name, C type, group, or description with <kbd>/</kbd> or <kbd>Ctrl+K</kbd> (<kbd>Cmd+K</kbd>), narrow by group dropdown, collapse/expand all groups, navigate matches with <kbd>↑</kbd>/<kbd>↓</kbd> and insert with <kbd>Enter</kbd> — or drag and click directly onto the preview.
  - **Layout (12):** `column`, `row`, `grid`, `scroll`, `accordion`, `split`, `reorder_list`, `spotlight`, `card`, `separator`, `spacer`, `expandable_card`
  - **Overlays (15):** `dialog`, `dialog_footer`, `sheet`, `popover`, `confirm_popover`, `hover_card`, `menu`, `context_menu`, `menu_item`, `menu_label`, `menu_separator`, `command_palette`, `toast`, `tooltip`, `veil`
  - **Text (12):** `heading`, `text`, `link`, `kbd`, `icon`, `expandable_text`, `shimmer_text`, `gradient_text`, `number_roll`, `typewriter`, `text_reveal`, `word_rotate`
  - **Controls (26):** `button`, `icon_button`, `checkbox`, `switch`, `slider`, `input`, `textarea`, `select`, `segmented`, `tabs`, `radio_group`, `search`, `number`, `chip`, `rating`, `range_slider`, `date_picker`, `calendar`, `color_picker`, `tag_input`, `otp`, `radio_cards`, `button_group`, `copy_button`, `hold_button`, `control_tile`
  - **Actions (10):** `split_button`, `toggle_group`, `confirm_button`, `status_button`, `theme_switcher`, `theme_toggle`, `reactions`, `speed_dial`, `user_menu`, `swipe_item`
  - **Inputs (14):** `inline_edit`, `scrub`, `money`, `shortcut_recorder`, `multi_select`, `date_range`, `time_picker`, `wheel_picker`, `range_calendar`, `time_dial`, `emoji_picker`, `dropzone`, `avatar_upload`, `signature_pad`
  - **Dials (12):** `knob`, `fader`, `ruler_slider`, `ratio_slider`, `step_slider`, `gradient_slider`, `aspect_picker`, `seed_field`, `histogram_slider`, `level_meter`, `palette_strip`, `option_action`
  - **Navigation (7):** `nav_section`, `nav_item`, `breadcrumb`, `pagination`, `stepper`, `path_bar`, `tab_bar`
  - **App Chrome (22):** `title_bar`, `menu_bar`, `menu_bar_menu`, `toolbar`, `toolbar_group`, `toolbar_button`, `toolbar_primary`, `toolbar_radio`, `toolbar_cycle`, `toolbar_separator`, `toolbar_spacer`, `doc_tabs`, `status_bar`, `status_bar_text`, `status_bar_item`, `status_bar_progress`, `status_bar_spacer`, `dock`, `dock_item`, `dock_separator`, `dockspace`, `dock_panel`
  - **Data (5):** `tree`, `table`, `data_grid`, `tree_table`, `filter_bar`
  - **Charts (18):** `line_chart`, `bar_chart`, `donut_chart`, `sparkline`, `heatmap`, `calendar_heatmap`, `treemap`, `radar_chart`, `funnel`, `split_bar`, `waffle`, `sankey`, `bar_list`, `activity_rings`, `scatter_chart`, `candlestick`, `dot_chart`, `event_track`
  - **Code (5):** `code_block`, `json_view`, `markdown`, `code_editor`, `diff_view`
  - **AI & Chat (19):** `chat_divider`, `chat_message`, `typing_indicator`, `comment`, `reasoning`, `tool_call`, `agent_plan`, `agent_status`, `citation`, `source_list`, `context_meter`, `response_actions`, `prompt_suggestions`, `model_picker`, `chat_composer`, `voice_orb`, `voice_wave`, `voice_note`, `voice_session`
  - **Planning (6):** `kanban`, `kanban_column`, `kanban_card`, `week_calendar`, `month_calendar`, `gantt`
  - **Media (8):** `carousel`, `carousel_slide`, `card_stack`, `waveform`, `now_playing`, `image_compare`, `image_viewer`, `cropper`
  - **Tool Panels (19):** `inspector`, `inspector_group`, `prop_float`, `prop_int`, `prop_text`, `prop_bool`, `prop_enum`, `prop_color`, `prop_vec`, `log_view`, `terminal`, `hex_view`, `flame_graph`, `curve_editor`, `gradient_editor`, `timeline_editor`, `kv_editor`, `file_browser`, `file_picker`
  - **Dev Tools (20):** `problems`, `pipeline`, `query_builder`, `schedule_picker`, `keymap`, `commit_graph`, `graph_view`, `waterfall`, `trace_view`, `regex_tester`, `test_explorer`, `stack_trace`, `request_bar`, `response_status`, `uptime`, `time_histogram`, `coverage`, `blame`, `feature_flags`, `api_explorer`
  - **Canvas (11):** `node_editor`, `node_card`, `board`, `board_item`, `format_bar`, `result_card`, `selection_bar`, `live_cursors`, `presence_pill`, `selection_ring`, `canvas_controls`
  - **Feedback (15):** `progress`, `badge`, `alert`, `spinner`, `skeleton`, `skeleton_group`, `checklist`, `password_strength`, `progress_ring`, `empty_state`, `banner`, `countdown`, `status_spinner`, `loader`, `status_tag`
  - **Display (15):** `avatar`, `avatar_group`, `image`, `gauge`, `pattern_meter`, `list_item`, `metric`, `timeline_item`, `meter`, `counter`, `radial_gauge`, `readout`, `presence`, `ticker`, `dot_display`
- **Dockable panels:** Palette, outline, and inspector sit in resizable, reorderable columns beside the preview. Drag column splitters to resize (double-click resets to default width) and drag panel headers to move or dock panels. VS Code persists your panel layout, folded groups, and C code scope across designs.
- **Byte-for-byte WebAssembly preview:** Runs the real CUI library compiled to WebAssembly with its software renderer. Switch between **Design** mode (select, drag, reorder) and **Try it** mode (live interaction with real keyboard/mouse input and event reporting). Every sample is verified for **0 differing bytes** between the live preview and the compiled generated C code.
- **Outline & Properties:** Search and filter large outlines by component type, title, label, state field, handler, or ID (<kbd>Ctrl+F</kbd> / <kbd>Cmd+F</kbd>, preserving ancestor context with <kbd>↑</kbd>/<kbd>↓</kbd>/<kbd>Enter</kbd>/<kbd>Esc</kbd>), switch viewport dimensions via toolbar presets (*Mobile*, *Dialog*, *Compact*, *Tablet*, *Window*, *Desktop*, *Wide*) or custom `W`/`H` values, and edit every component option in place. <kbd>Del</kbd> deletes, <kbd>Alt+↑/↓</kbd> reorders, <kbd>Ctrl+D</kbd> duplicates, <kbd>Esc</kbd> selects the parent. *Wrap in row* and *Wrap in column* wrap any selection. Buttons and links can wire *Opens* and *Closes* to dialogs, sheets, popovers, command palettes, file pickers, toasts, and veils.
- **Live C code tab:** Inspect generated C99 live with an **All | Selected** toggle (view either the full `.ui.h`/`.ui.c` files or just the selected component's state, static data, init, and build snippet) and one-click **Copy .h / Copy .c / Copy all** buttons. Saving or clicking *Generate C* (or *CUI: Generate C Code*) writes `<name>.ui.h` and `<name>.ui.c` to disk.
- **Undo, redo, save & JSON Schema:** Designs are plain JSON (`*.cui.json`) with built-in VS Code schema validation and autocompletion (`schemas/cui.schema.json`), full VS Code undo/redo, and *Reopen Editor With… → Text Editor*.

![A larger design: a split view with navigation, a scroll area, an accordion with a grid of fields, a stepper and pagination](docs/designer-workspace.png)

![A dialog over a table and a data grid; the selection inside the dialog keeps it open in the designer](docs/designer-dialog-table.png)

![The panels moved: the components alone on the left, the outline above the properties on the right, some palette groups folded](docs/designer-panels.png)

![A sign-up form with password strength, a one-time code, tags, a combobox, a color picker, radio cards, a button group, copy and hold buttons, metrics, a progress ring and a timeline](docs/designer-signup.png)

![Studio layout with a banner, toggle group, confirm and split buttons, multi-select, date range, money and time fields, wheel, knobs, fader, creative sliders, gauge, counter, countdown and expandable card](docs/designer-studio.png)

## The generated code

For `login.cui.json` with the C prefix `login`:

```c
/* login.ui.h */
typedef struct login_ui {         /* one field per control that keeps a value */
    char email[256];
    bool remember;
    int theme;
} login_ui;
void login_on_sign_in(cui_ctx *ui, login_ui *s);   /* the event handlers you named: you write them */
void login_ui_init(login_ui *s);                   /* the values set in the designer */
void login_ui_build(cui_ctx *ui, login_ui *s);     /* call it every frame */
```

```c
/* your code */
#include "login.ui.h"

void login_on_sign_in(cui_ctx *ui, login_ui *s) { (void)ui; printf("sign in as %s\n", s->email); }

static void frame(cui_ctx *ui, void *user) { login_ui_build(ui, user); }

int main(void) {
    static login_ui s;
    login_ui_init(&s);
    return cui_app_run(&(cui_app_desc){ .title = "Login", .width = 440, .height = 560 }, frame, &s);
}
```

A control's state field is its *State field* property, or an identifier derived from its label. An event handler is called when *On click*, *On change*, or *On Enter* names a C function. For tables whose *Data* is set to *code*, the generated header also declares:

```c
int team_file_rows(team_ui *s);                                 /* how many rows */
const char *team_file_cell(team_ui *s, int row, int column);   /* the text of one cell */
```

Do not edit the generated `.ui.h` / `.ui.c` files directly — the next save overwrites them.

## Samples

The `samples/` folder includes 12 complete designs exercising all 271 components:
`login`, `settings`, `signup`, `studio`, `team`, `workspace`, `overlays`, `ide`, `charts`, `showcase`, `ai-media`, and `devtools`.

## Build and run

Needs Node.js, Python 3.8+, `clang` with the `wasm32` target, `wasm-ld`, and `tar`. On the first build, the pinned revision of [yappologistic/CUI](https://github.com/yappologistic/CUI) from `cui.json` is fetched into `build/cui/` automatically (set `CUI_DIR=/path/to/CUI` to build against a local checkout instead):

```sh
npm run build                    # builds media/designer.wasm and media/runtime.js
code --extensionDevelopmentPath="$PWD" samples
```

To package and install locally:

```sh
npm run package
code --install-extension cui-visual-designer-1.2.0.vsix
```

To publish a release automatically to the VS Code Marketplace, bump `version` in `package.json`, push to GitHub, and create the matching tag `v<version>` (requires the `VSCE_PAT` repository secret; see `docs/ci-cd.md`).

To work on the webview without VS Code, `node test/serve.js` serves it at http://localhost:8790/ with a stand-in for the VS Code API (`?design=samples/devtools.cui.json` loads another design).

## How it works

| File | What it is |
|---|---|
| `native/designer.c` | The WebAssembly preview interpreter: receives the component tree (`dsg_add`, `dsg_set`), builds every frame using the real CUI library, and reports node rectangles for selection and drag-and-drop. |
| `media/components.js` | Metadata for all 271 components, their properties, defaults, and C option mappings. |
| `media/palette.js` | Pure search, relevance ranking, and group filtering for the component palette. |
| `media/outline.js` | Pure tree search and ancestor-preserving filtering for the outline panel. |
| `media/presets.js` | Curated viewport size presets and dimension matching for the preview toolbar. |
| `media/codegen.js` | C99 code generator (`generate` for full `.ui.h`/`.ui.c` files and `generateNode` for selected-component snippets). |
| `media/designer.js` | The webview editor: palette, outline, stage overlay, drag and drop, property panel, C code view, and *Try it* input. |
| `media/layout.js` | Dockable columns, splitters, and drag-by-header panel docking. |
| `schemas/cui.schema.json` | JSON Schema for `*.cui.json` validation and IntelliSense in VS Code. |
| `extension.js` | VS Code custom editor provider for `*.cui.json`, commands, and generate-on-save. |

`native/designer.c` and `media/codegen.js` make the same CUI calls with the same options; `test/parity.test.js` and `test/fidelity.mjs` enforce 1:1 parity continuously in CI.

## Checks

```sh
npm test
# or individually:
node test/parity.test.js           # 1:1 JS <-> C <-> JSON schema & CUI header parity (icons, colors, spinner styles), 100% sample coverage
node test/codegen.test.js          # every sample's generated C compiles (clang -Wall -Wextra -Werror) + generateNode tests
node test/fidelity.mjs             # every sample's generated C, compiled to wasm, matches the live preview byte for byte
node test/palette.test.js          # palette search, ranking, group filter, and webview markup tests
node test/outline.test.js          # outline tree filtering, ancestor context, and markup tests
node test/presets.test.js          # preview viewport presets, matching, and schema bounds tests
node test/extension.test.js        # extension activation, webview HTML/CSP, edits both ways, generate on save, layout prefs
node test/scroll.test.mjs          # design-mode scene scrolling, clipping, outline filter, and preset integration tests
node test/smoke.mjs                # preview module builds a tree, reports rectangles, and renders pixels
```

## Scope & limitations

- Code generation is one-way (`*.cui.json` → `.ui.h` / `.ui.c`); hand-written C is not parsed back into JSON.
- Dynamic data-bound expressions, runtime loops, and conditional UI visibility live in your own C code alongside the generated layout.
- Tables and data grids render text cells directly from the designer (custom cell widgets, sorting, and inline cell editing are implemented in your C callbacks when *Data* is set to *code*).
