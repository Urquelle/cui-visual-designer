/* The CUI designer's live preview: the webview sends in a tree of components
 * (dsg_reset, dsg_add, dsg_set, dsg_commit) and this file builds it with the
 * real components every frame. It is linked with web/host/web_host.c like the
 * documentation site's modules, which provides the instance, input and
 * rendering exports. The generated C code (media/codegen.js) makes the same
 * calls with the same options, so the preview is what the app will draw. */
#include "cui_internal.h"
#include <cui/cui_icons.h>
#include "web_host.h"

#define DSG_EXPORT(name) __attribute__((export_name(#name)))

enum { DSG_MAX_NODES = 1024, DSG_MAX_PROPS = 32, DSG_MAX_ITEMS = 32, DSG_MAX_EVENTS = 64, DSG_TEXT_CAP = 256, DSG_MAX_COLUMNS = 16 };

typedef enum dsg_kind {
    /* containers first: dsg_is_container relies on it */
    DSG_COLUMN, DSG_ROW, DSG_GRID, DSG_CARD, DSG_SCROLL, DSG_ACCORDION, DSG_SPLIT, DSG_DIALOG, DSG_SHEET, DSG_BUTTON_GROUP, DSG_EXPANDABLE_CARD, DSG_DIALOG_FOOTER,
    DSG_POPOVER, DSG_HOVER_CARD, DSG_MENU, DSG_CONTEXT_MENU, DSG_TREE, DSG_REORDER_LIST,
    DSG_TITLE_BAR, DSG_MENU_BAR, DSG_MENU_BAR_MENU, DSG_TOOLBAR, DSG_TOOLBAR_GROUP, DSG_STATUS_BAR, DSG_DOCK, DSG_DOCKSPACE, DSG_DOCK_PANEL,
    DSG_USER_MENU, DSG_SWIPE_ITEM, DSG_SKELETON_GROUP, DSG_SPOTLIGHT, DSG_VEIL,
    DSG_REASONING, DSG_KANBAN, DSG_KANBAN_COLUMN, DSG_KANBAN_CARD, DSG_CAROUSEL, DSG_CAROUSEL_SLIDE, DSG_CARD_STACK,
    DSG_INSPECTOR, DSG_INSPECTOR_GROUP, DSG_NODE_EDITOR, DSG_NODE_CARD, DSG_BOARD, DSG_BOARD_ITEM,
    DSG_HEADING, DSG_TEXT, DSG_LINK, DSG_KBD, DSG_ICON, DSG_BUTTON, DSG_ICON_BUTTON,
    DSG_CHECKBOX, DSG_SWITCH, DSG_SLIDER, DSG_INPUT, DSG_TEXTAREA,
    DSG_SELECT, DSG_SEGMENTED, DSG_TABS, DSG_RADIO_GROUP,
    DSG_SEARCH, DSG_NUMBER, DSG_CHIP, DSG_RATING, DSG_RANGE_SLIDER, DSG_DATE_PICKER, DSG_CALENDAR,
    DSG_NAV_SECTION, DSG_NAV_ITEM, DSG_BREADCRUMB, DSG_PAGINATION, DSG_STEPPER, DSG_PATH_BAR, DSG_TAB_BAR,
    DSG_TOOLBAR_BUTTON, DSG_TOOLBAR_PRIMARY, DSG_TOOLBAR_RADIO, DSG_TOOLBAR_CYCLE, DSG_TOOLBAR_SEPARATOR, DSG_TOOLBAR_SPACER,
    DSG_DOC_TABS, DSG_STATUS_BAR_TEXT, DSG_STATUS_BAR_ITEM, DSG_STATUS_BAR_PROGRESS, DSG_STATUS_BAR_SPACER,
    DSG_DOCK_ITEM, DSG_DOCK_SEPARATOR, DSG_FILTER_BAR, DSG_TREE_TABLE,
    DSG_LINE_CHART, DSG_BAR_CHART, DSG_DONUT_CHART, DSG_SPARKLINE,
    DSG_HEATMAP, DSG_CALENDAR_HEATMAP, DSG_TREEMAP, DSG_RADAR_CHART,
    DSG_FUNNEL, DSG_SPLIT_BAR, DSG_WAFFLE, DSG_SANKEY,
    DSG_BAR_LIST, DSG_ACTIVITY_RINGS, DSG_SCATTER_CHART, DSG_CANDLESTICK,
    DSG_DOT_CHART, DSG_EVENT_TRACK,
    DSG_PROGRESS, DSG_BADGE, DSG_ALERT, DSG_SPINNER, DSG_SKELETON, DSG_EMPTY_STATE,
    DSG_AVATAR, DSG_AVATAR_GROUP, DSG_IMAGE, DSG_GAUGE, DSG_PATTERN_METER, DSG_LIST_ITEM, DSG_METER, DSG_SEPARATOR, DSG_SPACER, DSG_TABLE, DSG_DATA_GRID,
    DSG_CONFIRM_POPOVER, DSG_MENU_ITEM, DSG_MENU_LABEL, DSG_MENU_SEPARATOR, DSG_COMMAND_PALETTE, DSG_TOAST, DSG_TOOLTIP,
    DSG_COLOR_PICKER, DSG_TAG_INPUT, DSG_OTP, DSG_RADIO_CARDS, DSG_COPY_BUTTON, DSG_HOLD_BUTTON,
    DSG_PASSWORD_STRENGTH, DSG_PROGRESS_RING, DSG_METRIC, DSG_TIMELINE_ITEM,
    /* from "More components" */
    DSG_EXPANDABLE_TEXT, DSG_SHIMMER_TEXT, DSG_GRADIENT_TEXT,
    DSG_SPLIT_BUTTON, DSG_TOGGLE_GROUP, DSG_CONFIRM_BUTTON, DSG_STATUS_BUTTON,
    DSG_INLINE_EDIT, DSG_SCRUB, DSG_MONEY, DSG_SHORTCUT_RECORDER, DSG_MULTI_SELECT, DSG_DATE_RANGE, DSG_TIME_PICKER, DSG_WHEEL_PICKER,
    DSG_KNOB, DSG_FADER, DSG_RULER_SLIDER, DSG_RATIO_SLIDER, DSG_STEP_SLIDER, DSG_GRADIENT_SLIDER, DSG_ASPECT_PICKER, DSG_SEED_FIELD,
    DSG_BANNER, DSG_COUNTDOWN, DSG_STATUS_SPINNER, DSG_LOADER, DSG_STATUS_TAG,
    DSG_COUNTER, DSG_RADIAL_GAUGE, DSG_READOUT,
    DSG_THEME_SWITCHER, DSG_THEME_TOGGLE, DSG_REACTIONS, DSG_SPEED_DIAL, DSG_CONTROL_TILE,
    DSG_RANGE_CALENDAR, DSG_TIME_DIAL, DSG_HISTOGRAM_SLIDER, DSG_LEVEL_METER, DSG_EMOJI_PICKER,
    DSG_DROPZONE, DSG_AVATAR_UPLOAD, DSG_SIGNATURE_PAD, DSG_CHECKLIST, DSG_PALETTE_STRIP, DSG_OPTION_ACTION,
    DSG_CODE_BLOCK, DSG_JSON_VIEW, DSG_MARKDOWN, DSG_CODE_EDITOR, DSG_DIFF_VIEW,
    DSG_PRESENCE, DSG_TICKER, DSG_DOT_DISPLAY, DSG_NUMBER_ROLL, DSG_TYPEWRITER, DSG_TEXT_REVEAL, DSG_WORD_ROTATE,
    DSG_CHAT_DIVIDER, DSG_CHAT_MESSAGE, DSG_TYPING_INDICATOR, DSG_COMMENT,
    DSG_TOOL_CALL, DSG_AGENT_PLAN, DSG_AGENT_STATUS, DSG_CITATION, DSG_SOURCE_LIST,
    DSG_CONTEXT_METER, DSG_RESPONSE_ACTIONS, DSG_PROMPT_SUGGESTIONS, DSG_MODEL_PICKER, DSG_CHAT_COMPOSER,
    DSG_VOICE_ORB, DSG_VOICE_WAVE, DSG_VOICE_NOTE, DSG_VOICE_SESSION,
    DSG_WEEK_CALENDAR, DSG_MONTH_CALENDAR, DSG_GANTT,
    DSG_WAVEFORM, DSG_NOW_PLAYING, DSG_IMAGE_COMPARE, DSG_IMAGE_VIEWER, DSG_CROPPER,
    DSG_PROP_FLOAT, DSG_PROP_INT, DSG_PROP_TEXT, DSG_PROP_BOOL, DSG_PROP_ENUM, DSG_PROP_COLOR, DSG_PROP_VEC,
    DSG_LOG_VIEW, DSG_TERMINAL, DSG_HEX_VIEW, DSG_FLAME_GRAPH, DSG_CURVE_EDITOR, DSG_GRADIENT_EDITOR,
    DSG_TIMELINE_EDITOR, DSG_KV_EDITOR, DSG_FILE_BROWSER, DSG_FILE_PICKER,
    DSG_PROBLEMS, DSG_PIPELINE, DSG_QUERY_BUILDER, DSG_SCHEDULE_PICKER, DSG_KEYMAP, DSG_COMMIT_GRAPH,
    DSG_GRAPH_VIEW, DSG_WATERFALL, DSG_TRACE_VIEW, DSG_REGEX_TESTER, DSG_TEST_EXPLORER, DSG_STACK_TRACE,
    DSG_REQUEST_BAR, DSG_RESPONSE_STATUS, DSG_UPTIME, DSG_TIME_HISTOGRAM, DSG_COVERAGE, DSG_BLAME,
    DSG_FEATURE_FLAGS, DSG_API_EXPLORER,
    DSG_FORMAT_BAR, DSG_RESULT_CARD, DSG_SELECTION_BAR, DSG_LIVE_CURSORS, DSG_PRESENCE_PILL,
    DSG_SELECTION_RING, DSG_CANVAS_CONTROLS,
    DSG_KIND_COUNT
} dsg_kind;
#define dsg_is_container(k) ((k) <= DSG_BOARD_ITEM)

/* The names media/components.js uses for the same kinds. */
static const char *const dsg_kind_names[DSG_KIND_COUNT] = {
    "column", "row", "grid", "card", "scroll", "accordion", "split", "dialog", "sheet", "button_group", "expandable_card", "dialog_footer",
    "popover", "hover_card", "menu", "context_menu", "tree", "reorder_list",
    "title_bar", "menu_bar", "menu_bar_menu", "toolbar", "toolbar_group", "status_bar", "dock", "dockspace", "dock_panel",
    "user_menu", "swipe_item", "skeleton_group", "spotlight", "veil",
    "reasoning", "kanban", "kanban_column", "kanban_card", "carousel", "carousel_slide", "card_stack",
    "inspector", "inspector_group", "node_editor", "node_card", "board", "board_item",
    "heading", "text", "link", "kbd", "icon", "button", "icon_button",
    "checkbox", "switch", "slider", "input", "textarea",
    "select", "segmented", "tabs", "radio_group",
    "search", "number", "chip", "rating", "range_slider", "date_picker", "calendar",
    "nav_section", "nav_item", "breadcrumb", "pagination", "stepper", "path_bar", "tab_bar",
    "toolbar_button", "toolbar_primary", "toolbar_radio", "toolbar_cycle", "toolbar_separator", "toolbar_spacer",
    "doc_tabs", "status_bar_text", "status_bar_item", "status_bar_progress", "status_bar_spacer",
    "dock_item", "dock_separator", "filter_bar", "tree_table",
    "line_chart", "bar_chart", "donut_chart", "sparkline",
    "heatmap", "calendar_heatmap", "treemap", "radar_chart",
    "funnel", "split_bar", "waffle", "sankey",
    "bar_list", "activity_rings", "scatter_chart", "candlestick",
    "dot_chart", "event_track",
    "progress", "badge", "alert", "spinner", "skeleton", "empty_state",
    "avatar", "avatar_group", "image", "gauge", "pattern_meter", "list_item", "meter", "separator", "spacer", "table", "data_grid",
    "confirm_popover", "menu_item", "menu_label", "menu_separator", "command_palette", "toast", "tooltip",
    "color_picker", "tag_input", "otp", "radio_cards", "copy_button", "hold_button",
    "password_strength", "progress_ring", "metric", "timeline_item",
    "expandable_text", "shimmer_text", "gradient_text",
    "split_button", "toggle_group", "confirm_button", "status_button",
    "inline_edit", "scrub", "money", "shortcut_recorder", "multi_select", "date_range", "time_picker", "wheel_picker",
    "knob", "fader", "ruler_slider", "ratio_slider", "step_slider", "gradient_slider", "aspect_picker", "seed_field",
    "banner", "countdown", "status_spinner", "loader", "status_tag",
    "counter", "radial_gauge", "readout",
    "theme_switcher", "theme_toggle", "reactions", "speed_dial", "control_tile",
    "range_calendar", "time_dial", "histogram_slider", "level_meter", "emoji_picker",
    "dropzone", "avatar_upload", "signature_pad", "checklist", "palette_strip", "option_action",
    "code_block", "json_view", "markdown", "code_editor", "diff_view",
    "presence", "ticker", "dot_display", "number_roll", "typewriter", "text_reveal", "word_rotate",
    "chat_divider", "chat_message", "typing_indicator", "comment",
    "tool_call", "agent_plan", "agent_status", "citation", "source_list",
    "context_meter", "response_actions", "prompt_suggestions", "model_picker", "chat_composer",
    "voice_orb", "voice_wave", "voice_note", "voice_session",
    "week_calendar", "month_calendar", "gantt",
    "waveform", "now_playing", "image_compare", "image_viewer", "cropper",
    "prop_float", "prop_int", "prop_text", "prop_bool", "prop_enum", "prop_color", "prop_vec",
    "log_view", "terminal", "hex_view", "flame_graph", "curve_editor", "gradient_editor",
    "timeline_editor", "kv_editor", "file_browser", "file_picker",
    "problems", "pipeline", "query_builder", "schedule_picker", "keymap", "commit_graph",
    "graph_view", "waterfall", "trace_view", "regex_tester", "test_explorer", "stack_trace",
    "request_bar", "response_status", "uptime", "time_histogram", "coverage", "blame",
    "feature_flags", "api_explorer",
    "format_bar", "result_card", "selection_bar", "live_cursors", "presence_pill",
    "selection_ring", "canvas_controls",
};

typedef struct dsg_prop { char *key, *value; } dsg_prop;

typedef struct dsg_chart_data {
    char *text_a, *text_b, *text_c;
    float *floats;
    int float_count;
    int rows, cols;
    double doubles[32];
    int double_count;
    const char *labels_a[64];
    int label_a_count;
    const char *labels_b[64];
    int label_b_count;
    cui_viz_item viz[32];
    int viz_count;
    cui_series series[8];
    cui_dot_series dot_series[8];
    cui_scatter_series scatter_series[8];
    float *series_vals[8];
    cui_vec2 *scatter_pts[8];
    float *scatter_sizes[8];
    int series_count, dot_count;
    cui_sankey_link links[64];
    int link_count;
    cui_candle candles[64];
    int candle_count;
    bool has_candle_labels;
} dsg_chart_data;

typedef struct dsg_more_data {
    char *text_a, *text_b;
    char *code_buf;
    cui_reaction reactions[16];
    cui_speed_action speed_actions[16];
    cui_swipe_action swipe_left[8], swipe_right[8];
    cui_check_step check_steps[16];
    cui_presence_user presence_users[32];
    cui_ticker_item ticker_items[32];
    cui_color palette_colors[16];
    bool palette_locked[16];
    uint32_t palette_seed;
    int count_a, count_b;
} dsg_more_data;

typedef struct dsg_p5_data {
    char *text_a;
    cui_plan_step plan_steps[16];
    cui_source sources[16];
    cui_prompt_suggestion prompts[16];
    cui_model models[16];
    cui_cal_event week_events[32];
    cui_month_event month_events[32];
    cui_gantt_task gantt_tasks[32];
    cui_voice_note voice_note;
    cui_now_playing now_playing;
    cui_image_view image_view;
    cui_rect crop;
    cui_date date_b;
    int count;
} dsg_p5_data;

typedef struct dsg_node_pin { int id; const char *label; int type; } dsg_node_pin;
typedef struct dsg_node_link_rec { int id, from, to; } dsg_node_link_rec;
typedef struct dsg_board_link_rec {
    int id, from, to;
    const char *label;
    cui_board_path path;
    cui_board_dash dash;
    cui_board_cap end_cap;
    cui_tone tone;
} dsg_board_link_rec;

typedef struct dsg_p6_data {
    char *text_a, *text_b, *text_c;
    float *floats[16];
    int count_a, count_b, count_c;
    union {
        float vec[4];
        struct { cui_log_line lines[64]; char text[4096]; cui_log_buffer buf; } log;
        struct { char text[4096]; cui_terminal_line lines[64]; cui_terminal_buffer buf; } term;
        struct { uint8_t bytes[512]; cui_hex_range ranges[16]; cui_hex_selection sel; } hex;
        struct { cui_flame_span spans[64]; cui_flame_view view; int selected; } flame;
        struct { cui_curve_key keys[16]; } curve;
        struct { cui_gradient_stop stops[16]; } grad;
        struct { cui_timeline_track tracks[16]; cui_timeline_clip clips[16]; float time; } timeline;
        struct { cui_kv_pair pairs[32]; } kv;
        struct { cui_diagnostic diags[64]; } problems;
        struct { const char *stages[32]; cui_pipeline_job jobs[32]; } pipeline;
        struct { cui_query_field fields[16]; const char *choices[16][16]; cui_query_node nodes[32]; } query;
        struct { const char *cats[32]; cui_keymap_binding bindings[64]; } keymap;
        struct { cui_commit commits[64]; } commits;
        struct { cui_graph_node nodes[32]; cui_graph_edge edges[64]; } graph;
        struct { cui_net_request reqs[32]; } waterfall;
        struct { cui_trace_track tracks[16]; cui_trace_span spans[64]; cui_trace_marker markers[16]; cui_trace_view view; int selected; } trace;
        struct { char pattern[256]; char text[1024]; } regex;
        struct { cui_test_item items[64]; } tests;
        struct { cui_stack_frame frames[32]; } stack;
        struct { cui_uptime_service svcs[16]; } uptime;
        struct { cui_histogram_series series[8]; double start, end; int buckets; } thist;
        struct { cui_coverage_file files[32]; } cov;
        struct { cui_blame_commit commits[32]; const char *lines[64]; int line_commit[64]; } blame;
        struct { const char *envs[8]; cui_feature_flag flags[16]; } fflags;
        struct { cui_api_endpoint eps[32]; } api;
        struct { cui_node_view view; dsg_node_link_rec links[32]; } node_ed;
        struct { float x, y; dsg_node_pin inputs[16], outputs[16]; } node_card;
        struct { cui_node_view view; dsg_board_link_rec links[32]; } board;
        struct { cui_rect rect; } board_item;
        struct { cui_text_format fmt; } fmt_bar;
        struct { cui_selection_action acts[8]; } sel_bar;
        struct { cui_live_user users[16]; } live;
        struct { cui_node_view view; } canvas;
    } u;
} dsg_p6_data;

typedef struct dsg_node {
    dsg_kind kind;
    int parent, first, last, next;
    dsg_prop props[DSG_MAX_PROPS];
    int prop_count;
    char *items_text;                     /* "items" with its lines split in place */
    const char *items[DSG_MAX_ITEMS];
    int item_count;
    /* live values, so the preview can be tried out like the app */
    bool on;
    float value, high;                    /* a slider's value or a split's ratio; a range's low and high */
    int index;
    double number;
    cui_date date;
    cui_color color;
    char text[DSG_TEXT_CAP];
    bool shown;                           /* a dialog or sheet that was open in the latest frame */
    /* a table's "columns" and "rows", split in place */
    char *columns_text, *rows_text;
    int column_count, row_count;
    cui_table_column table_columns[DSG_MAX_COLUMNS];
    cui_grid_column grid_columns[DSG_MAX_COLUMNS];
    const char **cells;                   /* row_count * column_count, "" where a row is short */
    char *choices_text;                   /* radio cards' "choices", split in place */
    cui_choice choices[DSG_MAX_ITEMS];
    int choice_count;
    char *commands_text;                  /* command palette's "commands", split in place */
    cui_command commands[DSG_MAX_ITEMS];
    int command_count;
    char *parts_text;                     /* pattern meter's "parts", split in place */
    cui_meter_part meter_parts[DSG_MAX_ITEMS];
    int meter_part_count;
    int order[DSG_MAX_ITEMS];             /* reorder list's display order */
    int order_count;
    int icon_count;                       /* toolbar radio's icon count */
    char *tabs_text;                      /* doc_tabs / tab_bar items, split in place */
    cui_doc_tab doc_tabs[DSG_MAX_ITEMS];
    cui_tab_bar_item tab_bar_items[DSG_MAX_ITEMS];
    int tab_count;
    char *filters_text;                   /* filter bar's "filters", split in place */
    cui_filter_field filter_fields[DSG_MAX_COLUMNS];
    const char *filter_opts[DSG_MAX_COLUMNS][DSG_MAX_ITEMS];
    int filter_count;
    uint32_t filter_masks[DSG_MAX_COLUMNS];
    cui_tree_node tree_nodes[64];
    int tree_node_count;
    dsg_chart_data *chart;                /* heap-allocated data for Charts group */
    dsg_more_data *more;                  /* heap-allocated data for Package 4+ components */
    dsg_p5_data *p5;                      /* heap-allocated data for Package 5 components */
    dsg_p6_data *p6;                      /* heap-allocated data for Package 6 components */
    float spark[DSG_MAX_ITEMS];           /* a metric's sparkline */
    int spark_count;
    bool flags[DSG_MAX_ITEMS];            /* the items that are on: a toggle group's, a multi-select's */
    const char *icons[DSG_MAX_ITEMS];     /* "icons" beside the items, NULL where a line names none */
    bool has_icons;
    char *labels_text;                    /* a step slider's "labels", split in place */
    const char *labels[DSG_MAX_ITEMS];
    int label_count;
    int hour, minute;
    cui_date_range range;
    cui_key_combo combo;
    uint32_t seed;
    bool locked;
    int ui_node;                          /* its first node in the latest frame, or -1 */
} dsg_node;

static dsg_node dsg_nodes[DSG_MAX_NODES];
static int dsg_node_count;
static bool dsg_design_mode = true;       /* empty containers get a size to drop into */
static cui_ctx *dsg_last_ui;              /* the context of the latest frame, for dsg_rect */
static int dsg_events[DSG_MAX_EVENTS];    /* nodes whose event fired, oldest first */
static int dsg_event_count;
static float dsg_rect_out[4];
static int dsg_selected = -1;             /* the node selected in the designer, which shows the dialog it is in */

typedef struct dsg_icon { const char *name, *glyph; } dsg_icon;
static const dsg_icon dsg_icons[] = {
#include "dsg_icons.inc"                  /* generated from cui_icons.h by build.sh */
};
enum { DSG_ICON_COUNT = (int)(sizeof dsg_icons / sizeof dsg_icons[0]) };

/* ---------------------------------------------------------------- the document */

static void dsg_free_chart(dsg_chart_data *c) {
    if (!c) return;
    free(c->text_a); free(c->text_b); free(c->text_c);
    free(c->floats);
    for (int k = 0; k < 8; k++) {
        free(c->series_vals[k]);
        free(c->scatter_pts[k]);
        free(c->scatter_sizes[k]);
    }
    free(c);
}

static void dsg_free_more(dsg_more_data *m) {
    if (!m) return;
    free(m->text_a); free(m->text_b); free(m->code_buf);
    free(m);
}

static void dsg_free_p5(dsg_p5_data *p) {
    if (!p) return;
    free(p->text_a);
    free(p);
}

static void dsg_free_p6(dsg_p6_data *p) {
    if (!p) return;
    free(p->text_a); free(p->text_b); free(p->text_c);
    for (int k = 0; k < 16; k++) free(p->floats[k]);
    free(p);
}

static void dsg_free_node(dsg_node *n) {
    for (int k = 0; k < n->prop_count; k++) { free(n->props[k].key); free(n->props[k].value); }
    free(n->items_text);
    free(n->columns_text);
    free(n->rows_text);
    free(n->cells);
    free(n->choices_text);
    free(n->commands_text);
    free(n->parts_text);
    free(n->tabs_text);
    free(n->filters_text);
    free(n->labels_text);
    dsg_free_chart(n->chart);
    dsg_free_more(n->more);
    dsg_free_p5(n->p5);
    dsg_free_p6(n->p6);
    memset(n, 0, sizeof *n);
}

DSG_EXPORT(dsg_reset) void dsg_reset(void) {
    for (int i = 0; i < dsg_node_count; i++) dsg_free_node(&dsg_nodes[i]);
    dsg_node_count = 0;
    dsg_event_count = 0;
}

/* Adds a node of `kind` as the last child of `parent` (-1 for the root).
 * Returns its index, or -1 for an unknown kind or a full document. */
DSG_EXPORT(dsg_add) int dsg_add(const char *kind, int parent) {
    int k = 0;
    while (k < DSG_KIND_COUNT && strcmp(dsg_kind_names[k], kind) != 0) k++;
    if (k == DSG_KIND_COUNT || dsg_node_count == DSG_MAX_NODES) return -1;
    if (parent >= dsg_node_count) return -1;
    int i = dsg_node_count++;
    dsg_node *n = &dsg_nodes[i];
    memset(n, 0, sizeof *n);
    n->kind = (dsg_kind)k;
    n->parent = parent;
    n->first = n->last = n->next = -1;
    n->ui_node = -1;
    if (parent >= 0) {
        dsg_node *p = &dsg_nodes[parent];
        if (p->last >= 0) dsg_nodes[p->last].next = i; else p->first = i;
        p->last = i;
    }
    return i;
}

static const char *dsg_get(const dsg_node *n, const char *key) {
    for (int k = 0; k < n->prop_count; k++)
        if (strcmp(n->props[k].key, key) == 0) return n->props[k].value;
    return NULL;
}

/* The lines of text, in a copy kept in *store and split in place; a last empty
 * line is dropped. Returns how many, at most DSG_MAX_ITEMS. media/codegen.js lines. */
static int dsg_split_lines(char **store, const char *text, const char **out) {
    free(*store);
    *store = strdup(text);
    int count = 0;
    char *s = *store;
    while (*s && count < DSG_MAX_ITEMS) {
        out[count++] = s;
        char *nl = strchr(s, '\n');
        if (!nl) break;
        *nl = 0;
        s = nl + 1;
    }
    return count;
}
static void dsg_split_items(dsg_node *n, const char *text) { n->item_count = dsg_split_lines(&n->items_text, text, n->items); }

DSG_EXPORT(dsg_set) void dsg_set(int i, const char *key, const char *value) {
    if (i < 0 || i >= dsg_node_count) return;
    dsg_node *n = &dsg_nodes[i];
    for (int k = 0; k < n->prop_count; k++)
        if (strcmp(n->props[k].key, key) == 0) { free(n->props[k].value); n->props[k].value = strdup(value); goto stored; }
    if (n->prop_count == DSG_MAX_PROPS) return;
    n->props[n->prop_count].key = strdup(key);
    n->props[n->prop_count].value = strdup(value);
    n->prop_count++;
stored:
    if (strcmp(key, "items") == 0) dsg_split_items(n, value);
}

static float dsg_num(const dsg_node *n, const char *key, float fallback) {
    const char *v = dsg_get(n, key);
    if (!v || !*v) return fallback;
    return strtof(v, NULL);
}
static bool dsg_flag(const dsg_node *n, const char *key) {
    const char *v = dsg_get(n, key);
    return v && strcmp(v, "true") == 0;
}
/* A string option: NULL when empty, as the generated code leaves it out. */
static const char *dsg_opt(const dsg_node *n, const char *key) {
    const char *v = dsg_get(n, key);
    return v && *v ? v : NULL;
}
static const char *dsg_str(const dsg_node *n, const char *key) {
    const char *v = dsg_get(n, key);
    return v ? v : "";
}
static int dsg_enum(const dsg_node *n, const char *key, const char *const *names, int count) {
    const char *v = dsg_get(n, key);
    if (v) for (int k = 0; k < count; k++) if (strcmp(names[k], v) == 0) return k;
    return 0;
}
/* "" or "fit", "fill", "200" (points) or "50%" */
static cui_size dsg_size(const dsg_node *n, const char *key) {
    const char *v = dsg_get(n, key);
    if (!v || !*v || strcmp(v, "fit") == 0) return CUI_FIT;
    if (strcmp(v, "fill") == 0) return CUI_FILL;
    char *end;
    float x = strtof(v, &end);
    return *end == '%' ? CUI_PCT(x) : CUI_PX(x);
}
static const char *dsg_find_icon(const char *name) {
    if (name && *name) for (int k = 0; k < DSG_ICON_COUNT; k++) if (strcmp(dsg_icons[k].name, name) == 0) return dsg_icons[k].glyph;
    return NULL;
}
static const char *dsg_icon_glyph(const dsg_node *n, const char *key) { return dsg_find_icon(dsg_get(n, key)); }

/* "2026-11-26"; anything else is no date. */
static cui_date dsg_parse_date(const char *v) {
    cui_date d = { 0, 0, 0 };
    int part[3] = { 0, 0, 0 }, k = 0, digits = 0;
    for (; v && *v && k < 3; v++) {
        if (*v >= '0' && *v <= '9') { part[k] = part[k] * 10 + (*v - '0'); digits++; }
        else if (*v == '-' && digits) { k++; digits = 0; }
        else return d;
    }
    if (k == 2 && digits && part[1] >= 1 && part[1] <= 12 && part[2] >= 1 && part[2] <= 31) { d.year = part[0]; d.month = part[1]; d.day = part[2]; }
    return d;
}

/* Leading and trailing blanks off, in place. */
static char *dsg_trim(char *s) {
    while (*s == ' ' || *s == '\t' || *s == '\r') s++;
    size_t len = strlen(s);
    while (len && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r')) s[--len] = 0;
    return s;
}

/* One line of "columns": "Title, 120, right". After the title come a width
 * (points, "fill" or a percentage) and an alignment, in any order.
 * media/codegen.js parseColumns reads it the same way. */
static void dsg_parse_column(char *line, cui_table_column *t, cui_grid_column *g) {
    memset(t, 0, sizeof *t);
    memset(g, 0, sizeof *g);
    for (int k = 0; line; k++) {
        char *comma = strchr(line, ',');
        if (comma) *comma = 0;
        char *v = dsg_trim(line);
        if (k == 0) t->title = g->title = v;
        else if (strcmp(v, "left") == 0) t->align = g->align = CUI_TEXT_LEFT;
        else if (strcmp(v, "right") == 0) t->align = g->align = CUI_TEXT_RIGHT;
        else if (strcmp(v, "center") == 0) t->align = g->align = CUI_TEXT_CENTER;
        else if (strcmp(v, "end") == 0) t->align = g->align = CUI_TEXT_END;
        else if (strcmp(v, "fill") == 0) t->width = CUI_FILL;
        else if (*v) {
            char *end;
            float x = strtof(v, &end);
            if (end != v && *end == '%') t->width = CUI_PCT(x);
            else if (end != v) { t->width = CUI_PX(x); g->width = x; }
        }
        line = comma ? comma + 1 : NULL;
    }
}

/* "columns" one per line, "rows" one per line with cells between "|"; blank lines are skipped. */
static void dsg_parse_table(dsg_node *n) {
    free(n->columns_text); free(n->rows_text); free(n->cells);
    n->columns_text = strdup(dsg_str(n, "columns"));
    n->rows_text = strdup(dsg_str(n, "rows"));
    n->column_count = n->row_count = 0;
    n->cells = NULL;
    for (char *line = n->columns_text; line && n->column_count < DSG_MAX_COLUMNS;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        if (*dsg_trim(line)) { dsg_parse_column(line, &n->table_columns[n->column_count], &n->grid_columns[n->column_count]); n->column_count++; }
        line = nl ? nl + 1 : NULL;
    }
    int lines = 1;
    for (const char *c = n->rows_text; *c; c++) lines += *c == '\n';
    n->cells = calloc((size_t)lines * (size_t)(n->column_count ? n->column_count : 1), sizeof *n->cells);
    for (char *line = n->rows_text; line;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        char *row = dsg_trim(line);
        if (*row && n->column_count) {
            const char **out = n->cells + (size_t)n->row_count * (size_t)n->column_count;
            for (int c = 0; c < n->column_count; c++) {
                char *bar = row ? strchr(row, '|') : NULL;
                if (bar) *bar = 0;
                out[c] = row ? dsg_trim(row) : "";
                row = bar ? bar + 1 : NULL;
            }
            n->row_count++;
        }
        line = nl ? nl + 1 : NULL;
    }
}

/* "#3b82f6" or "3b82f6"; anything else is no color, as in media/codegen.js parseHex. */
static cui_color dsg_parse_hex(const char *v) {
    cui_color c = { 0, 0, 0, 0 };
    if (!v) return c;
    if (*v == '#') v++;
    unsigned x = 0;
    for (int k = 0; k < 6; k++) {
        char h = v[k];
        int d = h >= '0' && h <= '9' ? h - '0' : h >= 'a' && h <= 'f' ? h - 'a' + 10 : h >= 'A' && h <= 'F' ? h - 'A' + 10 : -1;
        if (d < 0) return c;
        x = x * 16 + (unsigned)d;
    }
    if (v[6]) return c;
    c.r = (uint8_t)(x >> 16); c.g = (uint8_t)(x >> 8); c.b = (uint8_t)x; c.a = 255;
    return c;
}

/* Radio cards' "choices": one per line, "title | description | icon | badge"; blank
 * lines are skipped, empty parts are left out. As in media/codegen.js parseChoices. */
static void dsg_parse_choices(dsg_node *n) {
    free(n->choices_text);
    n->choices_text = strdup(dsg_str(n, "choices"));
    n->choice_count = 0;
    for (char *line = n->choices_text; line && n->choice_count < DSG_MAX_ITEMS;) {
        char *nl = strchr(line, '\n');
        if (nl) *nl = 0;
        char *rest = dsg_trim(line);
        if (*rest) {
            const char *part[4] = { NULL, NULL, NULL, NULL };
            for (int k = 0; k < 4 && rest; k++) {
                char *bar = strchr(rest, '|');
                if (bar) *bar = 0;
                char *t = dsg_trim(rest);
                part[k] = *t ? t : NULL;
                rest = bar ? bar + 1 : NULL;
            }
            cui_choice *ch = &n->choices[n->choice_count++];
            ch->title = part[0] ? part[0] : "";
            ch->description = part[1];
            ch->icon = dsg_find_icon(part[2]);
            ch->badge = part[3];
        }
        line = nl ? nl + 1 : NULL;
    }
}

/* A metric's "spark": numbers between commas; a part that is not a plain number is
 * skipped. As in media/codegen.js parseSpark. */
static void dsg_parse_spark(dsg_node *n) {
    n->spark_count = 0;
    const char *v = dsg_str(n, "spark");
    while (*v && n->spark_count < DSG_MAX_ITEMS) {
        const char *comma = strchr(v, ',');
        size_t len = comma ? (size_t)(comma - v) : strlen(v);
        char tok[48];
        if (len < sizeof tok) {
            memcpy(tok, v, len);
            tok[len] = 0;
            char *t = dsg_trim(tok), *end;
            bool plain = *t != 0;
            for (const char *c = t; *c; c++) if (!strchr("0123456789.eE+-", *c)) plain = false;
            float x = plain ? strtof(t, &end) : 0;
            if (plain && !*end) n->spark[n->spark_count++] = x;
        }
        if (!comma) break;
        v = comma + 1;
    }
}

/* A one-time code field's box count, 1..12, 6 when unset: media/codegen.js otpLength. */
static int dsg_otp_length(const dsg_node *n) {
    int len = (int)dsg_num(n, "length", 6);
    return len < 1 ? 1 : len > 12 ? 12 : len;
}

/* The kinds whose state is text, which a password strength meter can rate. */
static bool dsg_holds_text(dsg_kind k) {
    return k == DSG_INPUT || k == DSG_TEXTAREA || k == DSG_SEARCH || k == DSG_TAG_INPUT || k == DSG_OTP || k == DSG_INLINE_EDIT || k == DSG_FILTER_BAR || k == DSG_CHAT_COMPOSER || k == DSG_PROP_TEXT || k == DSG_FILE_BROWSER || k == DSG_SCHEDULE_PICKER;
}

/* "0, 2": the items that are on; a part that is not a number below the item count is
 * skipped. As in media/codegen.js parseIndexes. */
static void dsg_parse_flags(dsg_node *n) {
    memset(n->flags, 0, sizeof n->flags);
    for (const char *v = dsg_str(n, "value");;) {
        const char *comma = strchr(v, ',');
        size_t len = comma ? (size_t)(comma - v) : strlen(v);
        const char *t = v;
        while (len && (*t == ' ' || *t == '\t' || *t == '\r' || *t == '\n')) { t++; len--; }
        while (len && (t[len - 1] == ' ' || t[len - 1] == '\t' || t[len - 1] == '\r' || t[len - 1] == '\n')) len--;
        bool digits = len > 0;
        long x = 0;
        for (size_t k = 0; k < len && digits; k++) {
            if (t[k] < '0' || t[k] > '9') digits = false;
            else if (x < 100000) x = x * 10 + (t[k] - '0');
        }
        if (digits && x < n->item_count) n->flags[x] = true;
        if (!comma) break;
        v = comma + 1;
    }
}

/* "icons": one name per line beside the items, as in media/codegen.js iconsOpt. */
static void dsg_parse_icons(dsg_node *n) {
    memset(n->icons, 0, sizeof n->icons);
    n->has_icons = false;
    const char *v = dsg_str(n, "icons");
    for (int k = 0; k < n->item_count; k++) {
        const char *nl = strchr(v, '\n');
        size_t len = nl ? (size_t)(nl - v) : strlen(v);
        char name[64];
        if (len < sizeof name) {
            memcpy(name, v, len);
            name[len] = 0;
            n->icons[k] = dsg_find_icon(dsg_trim(name));
            if (n->icons[k]) n->has_icons = true;
        }
        if (!nl) break;
        v = nl + 1;
    }
}

/* "09:30": one or two digits, a colon, one or two digits; anything else is 0:00.
 * As in media/codegen.js parseTime. */
static void dsg_parse_time(const char *v, int *hour, int *minute) {
    *hour = *minute = 0;
    if (!v) return;
    while (*v == ' ' || *v == '\t') v++;
    int part[2] = { 0, 0 };
    for (int k = 0; k < 2; k++) {
        int digits = 0;
        while (*v >= '0' && *v <= '9' && digits < 3) { part[k] = part[k] * 10 + (*v++ - '0'); digits++; }
        if (digits < 1 || digits > 2) return;
        if (k == 0 && *v++ != ':') return;
    }
    while (*v == ' ' || *v == '\t') v++;
    if (*v || part[0] > 23 || part[1] > 59) return;
    *hour = part[0];
    *minute = part[1];
}

/* A seed: a whole number 0..4294967295, else 0, as in media/codegen.js seedOf. */
static uint32_t dsg_parse_seed(const char *v) {
    if (!v || !*v) return 0;
    char *end;
    double d = strtod(v, &end);
    while (*end == ' ' || *end == '\t') end++;
    if (*end || !(d >= 0 && d < 4294967296.0)) return 0;
    return (uint32_t)d;
}

static const char *const dsg_work_names[] = { "idle", "busy", "success", "error" };

static const char *const dsg_color_names[] = { "", "background", "surface", "surface_raised", "surface_muted", "foreground", "secondary", "muted",
                                               "border", "border_subtle", "border_strong", "accent", "accent_strong", "accent_subtle",
                                               "accent_foreground", "success", "warning", "danger", "info", "hover", "scrim" };
static cui_color dsg_color_by_name(const char *v) {
    static const cui_color colors[] = { { 0, 0, 0, 0 }, CUI_COLOR_BACKGROUND, CUI_COLOR_SURFACE, CUI_COLOR_SURFACE_RAISED, CUI_COLOR_SURFACE_MUTED,
                                        CUI_COLOR_FOREGROUND, CUI_COLOR_TEXT_SECONDARY, CUI_COLOR_TEXT_MUTED, CUI_COLOR_BORDER,
                                        CUI_COLOR_BORDER_SUBTLE, CUI_COLOR_BORDER_STRONG, CUI_COLOR_ACCENT, CUI_COLOR_ACCENT_STRONG,
                                        CUI_COLOR_ACCENT_SUBTLE, CUI_COLOR_ACCENT_FOREGROUND, CUI_COLOR_SUCCESS, CUI_COLOR_WARNING,
                                        CUI_COLOR_DANGER, CUI_COLOR_INFO, CUI_COLOR_HOVER, CUI_COLOR_SCRIM };
    if (v) for (int k = 0; k < (int)(sizeof dsg_color_names / sizeof dsg_color_names[0]); k++)
        if (strcmp(dsg_color_names[k], v) == 0) return colors[k];
    return colors[0];
}

/* Command palette's "commands": "title | icon | group | shortcut" per line, as in media/codegen.js parseCommands. */
static void dsg_parse_commands(dsg_node *n) {
    free(n->commands_text);
    n->commands_text = strdup(dsg_str(n, "commands"));
    n->command_count = 0;
    for (char *s = n->commands_text; *s && n->command_count < DSG_MAX_ITEMS;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[4] = { "", "", "", "" };
            for (int k = 0; k < 4 && line; k++) {
                char *bar = k < 3 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            cui_command *c = &n->commands[n->command_count++];
            memset(c, 0, sizeof *c);
            c->title = part[0];
            c->icon = *part[1] ? dsg_find_icon(part[1]) : NULL;
            c->group = *part[2] ? part[2] : NULL;
            c->shortcut = *part[3] ? part[3] : NULL;
        }
        if (!nl) break;
        s = nl + 1;
    }
}

/* Pattern meter's "parts": "name | value | color | density" per line, as in media/codegen.js parseMeterParts. */
static void dsg_parse_meter_parts(dsg_node *n) {
    free(n->parts_text);
    n->parts_text = strdup(dsg_str(n, "parts"));
    n->meter_part_count = 0;
    for (char *s = n->parts_text; *s && n->meter_part_count < DSG_MAX_ITEMS;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[4] = { "", "", "", "" };
            for (int k = 0; k < 4 && line; k++) {
                char *bar = k < 3 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            cui_meter_part *pt = &n->meter_parts[n->meter_part_count++];
            memset(pt, 0, sizeof *pt);
            pt->name = part[0];
            pt->value = *part[1] ? strtof(part[1], NULL) : 0;
            pt->color = dsg_color_by_name(part[2]);
            pt->density = *part[3] ? strtof(part[3], NULL) : 0;
        }
        if (!nl) break;
        s = nl + 1;
    }
}

/* Toolbar radio's "icons": non-empty icon names, one per line. */
static void dsg_parse_radio_icons(dsg_node *n) {
    memset(n->icons, 0, sizeof n->icons);
    n->icon_count = 0;
    for (const char *v = dsg_str(n, "icons"); *v && n->icon_count < DSG_MAX_ITEMS;) {
        const char *nl = strchr(v, '\n');
        size_t len = nl ? (size_t)(nl - v) : strlen(v);
        char name[64];
        if (len < sizeof name) {
            memcpy(name, v, len);
            name[len] = 0;
            char *t = dsg_trim(name);
            if (*t) {
                const char *g = dsg_find_icon(t);
                n->icons[n->icon_count++] = g ? g : "";
            }
        }
        if (!nl) break;
        v = nl + 1;
    }
}

/* Document tabs: "title | icon | tooltip | dirty" per line, as in media/codegen.js parseDocTabs. */
static void dsg_parse_doc_tabs(dsg_node *n) {
    free(n->tabs_text);
    n->tabs_text = strdup(dsg_str(n, "tabs"));
    n->tab_count = 0;
    for (char *s = n->tabs_text; *s && n->tab_count < DSG_MAX_ITEMS;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[4] = { "", "", "", "" };
            for (int k = 0; k < 4 && line; k++) {
                char *bar = k < 3 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            cui_doc_tab *t = &n->doc_tabs[n->tab_count++];
            memset(t, 0, sizeof *t);
            t->title = part[0];
            t->icon = *part[1] ? dsg_find_icon(part[1]) : NULL;
            t->tooltip = *part[2] ? part[2] : NULL;
            t->dirty = strcmp(part[3], "true") == 0 || strcmp(part[3], "1") == 0 || strcmp(part[3], "dirty") == 0;
        }
        if (!nl) break;
        s = nl + 1;
    }
}

/* Tab bar items: "label | icon | badge" per line, as in media/codegen.js parseTabBar. */
static void dsg_parse_tab_bar(dsg_node *n) {
    free(n->tabs_text);
    n->tabs_text = strdup(dsg_str(n, "tabs"));
    n->tab_count = 0;
    for (char *s = n->tabs_text; *s && n->tab_count < DSG_MAX_ITEMS;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            cui_tab_bar_item *t = &n->tab_bar_items[n->tab_count++];
            memset(t, 0, sizeof *t);
            t->label = part[0];
            t->icon = *part[1] ? dsg_find_icon(part[1]) : NULL;
            int b = *part[2] ? (int)strtol(part[2], NULL, 10) : 0;
            t->badge = b > 0 ? b : 0;
        }
        if (!nl) break;
        s = nl + 1;
    }
}

/* Filter bar fields: "name | icon | opt1, opt2, ..." per line, as in media/codegen.js parseFilters. */
static void dsg_parse_filters(dsg_node *n) {
    free(n->filters_text);
    n->filters_text = strdup(dsg_str(n, "filters"));
    n->filter_count = 0;
    memset(n->filter_masks, 0, sizeof n->filter_masks);
    for (char *s = n->filters_text; *s && n->filter_count < DSG_MAX_COLUMNS;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            int idx = n->filter_count++;
            cui_filter_field *f = &n->filter_fields[idx];
            memset(f, 0, sizeof *f);
            f->name = part[0];
            f->icon = *part[1] ? dsg_find_icon(part[1]) : NULL;
            int oc = 0;
            for (char *o = part[2]; *o && oc < DSG_MAX_ITEMS;) {
                char *comma = strchr(o, ',');
                if (comma) *comma = 0;
                char *ot = dsg_trim(o);
                if (*ot) n->filter_opts[idx][oc++] = ot;
                if (!comma) break;
                o = comma + 1;
            }
            f->options = oc ? n->filter_opts[idx] : NULL;
            f->option_count = oc;
        }
        if (!nl) break;
        s = nl + 1;
    }
}

/* Tree table: columns as data_grid, rows indented by 2 spaces per level, as in media/codegen.js parseTreeRows. */
static void dsg_parse_tree_table(dsg_node *n) {
    free(n->columns_text); free(n->rows_text); free(n->cells);
    n->columns_text = strdup(dsg_str(n, "columns"));
    n->rows_text = strdup(dsg_str(n, "rows"));
    n->cells = NULL;
    n->column_count = n->row_count = n->tree_node_count = 0;
    for (char *s = n->columns_text; *s && n->column_count < DSG_MAX_COLUMNS;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            dsg_parse_column(line, &n->table_columns[n->column_count], &n->grid_columns[n->column_count]);
            n->column_count++;
        }
        if (!nl) break;
        s = nl + 1;
    }
    if (!n->column_count) return;
    int cap = 64;
    n->cells = calloc((size_t)(cap * n->column_count), sizeof n->cells[0]);
    int last_at_depth[16], last_child[64];
    for (int d = 0; d < 16; d++) last_at_depth[d] = -1;
    for (int k = 0; k < 64; k++) last_child[k] = -1;
    for (char *s = n->rows_text; *s && n->tree_node_count < 64;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        int spaces = 0;
        for (char *p = s; *p == ' ' || *p == '\t'; p++) spaces += (*p == '\t' ? 2 : 1);
        char *line = dsg_trim(s);
        if (*line) {
            int depth = spaces / 2;
            if (depth > 15) depth = 15;
            int idx = n->tree_node_count++;
            int parent = -1;
            for (int d = depth - 1; d >= 0; d--) {
                if (last_at_depth[d] >= 0) { parent = last_at_depth[d]; break; }
            }
            n->tree_nodes[idx] = (cui_tree_node){ parent, -1, -1, 0 };
            if (parent >= 0) {
                if (n->tree_nodes[parent].first_child < 0) n->tree_nodes[parent].first_child = idx;
                else n->tree_nodes[last_child[parent]].next_sibling = idx;
                last_child[parent] = idx;
                n->tree_nodes[parent].flags |= CUI_TREE_HAS_CHILDREN | CUI_TREE_OPEN;
            } else if (last_at_depth[0] >= 0) {
                n->tree_nodes[last_at_depth[0]].next_sibling = idx;
            }
            last_at_depth[depth] = idx;
            for (int d = depth + 1; d < 16; d++) last_at_depth[d] = -1;
            char *p = line;
            for (int c = 0; c < n->column_count; c++) {
                char *bar = p ? strchr(p, '|') : NULL;
                if (bar) *bar = 0;
                n->cells[idx * n->column_count + c] = p ? dsg_trim(p) : "";
                p = bar ? bar + 1 : NULL;
            }
        }
        if (!nl) break;
        s = nl + 1;
    }
    n->row_count = n->tree_node_count;
}

/* Chart parsers (matching media/codegen.js) */
static int dsg_parse_floats_str(const char *v, float *out, int max) {
    int count = 0;
    while (v && *v && count < max) {
        const char *comma = strchr(v, ',');
        size_t len = comma ? (size_t)(comma - v) : strlen(v);
        char tok[48];
        if (len < sizeof tok) {
            memcpy(tok, v, len);
            tok[len] = 0;
            char *t = dsg_trim(tok), *end;
            bool plain = *t != 0;
            for (const char *c = t; *c; c++) if (!strchr("0123456789.eE+-", *c)) plain = false;
            float x = plain ? strtof(t, &end) : 0;
            if (plain && !*end) out[count++] = x;
        }
        if (!comma) break;
        v = comma + 1;
    }
    return count;
}

static int dsg_parse_csv(char **store, const char *text, const char **out, int max) {
    free(*store);
    *store = strdup(text);
    int count = 0;
    for (char *s = *store; *s && count < max;) {
        char *comma = strchr(s, ',');
        if (comma) *comma = 0;
        char *t = dsg_trim(s);
        if (*t) out[count++] = t;
        if (!comma) break;
        s = comma + 1;
    }
    return count;
}

static dsg_chart_data *dsg_alloc_chart(dsg_node *n) {
    dsg_free_chart(n->chart);
    n->chart = calloc(1, sizeof(dsg_chart_data));
    return n->chart;
}

static void dsg_parse_chart_series(dsg_node *n, int pad_to) {
    dsg_chart_data *cd = dsg_alloc_chart(n);
    cd->text_a = strdup(dsg_str(n, "series"));
    if (n->kind == DSG_LINE_CHART || n->kind == DSG_BAR_CHART)
        cd->label_a_count = dsg_parse_csv(&cd->text_b, dsg_str(n, "labels"), cd->labels_a, 64);
    else if (n->kind == DSG_RADAR_CHART)
        cd->label_a_count = dsg_parse_csv(&cd->text_b, dsg_str(n, "axes"), cd->labels_a, 16);
    int raw_counts[8] = { 0 };
    float tmp[64];
    int max_len = 0;
    for (char *s = cd->text_a; *s && cd->series_count < 8;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            int cnt = dsg_parse_floats_str(part[1], tmp, 64);
            if (cnt > 0) {
                int idx = cd->series_count++;
                raw_counts[idx] = cnt;
                if (cnt > max_len) max_len = cnt;
                int alloc_n = pad_to > 0 ? pad_to : cnt;
                cd->series_vals[idx] = calloc((size_t)(alloc_n > cnt ? alloc_n : cnt), sizeof(float));
                memcpy(cd->series_vals[idx], tmp, (size_t)cnt * sizeof(float));
                cd->series[idx].name = part[0];
                cd->series[idx].values = cd->series_vals[idx];
                cd->series[idx].count = pad_to > 0 ? pad_to : cnt;
                cd->series[idx].color = dsg_color_by_name(part[2]);
                cd->dot_series[idx].name = part[0];
                cd->dot_series[idx].values = cd->series_vals[idx];
                cd->dot_series[idx].accent = strcmp(part[2], "accent") == 0 || strcmp(part[2], "true") == 0 || strcmp(part[2], "1") == 0;
            }
        }
        if (!nl) break;
        s = nl + 1;
    }
    if (n->kind == DSG_DOT_CHART && max_len > 0) {
        cd->dot_count = max_len;
        for (int k = 0; k < cd->series_count; k++) {
            if (raw_counts[k] < max_len) {
                float *padded = calloc((size_t)max_len, sizeof(float));
                memcpy(padded, cd->series_vals[k], (size_t)raw_counts[k] * sizeof(float));
                free(cd->series_vals[k]);
                cd->series_vals[k] = padded;
                cd->dot_series[k].values = padded;
            }
        }
    }
}

static void dsg_parse_viz(dsg_node *n) {
    dsg_chart_data *cd = dsg_alloc_chart(n);
    cd->text_a = strdup(dsg_str(n, "items"));
    float tmp[32];
    for (char *s = cd->text_a; *s && cd->viz_count < 32;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            int idx = cd->viz_count++;
            cd->viz[idx].label = part[0];
            cd->viz[idx].value = *part[1] ? strtof(part[1], NULL) : 0;
            cd->viz[idx].color = dsg_color_by_name(part[2]);
            cd->labels_a[idx] = part[0];
            tmp[idx] = cd->viz[idx].value;
        }
        if (!nl) break;
        s = nl + 1;
    }
    if (cd->viz_count > 0) {
        cd->floats = malloc((size_t)cd->viz_count * sizeof(float));
        memcpy(cd->floats, tmp, (size_t)cd->viz_count * sizeof(float));
        cd->float_count = cd->viz_count;
    }
}

static void dsg_parse_chart_floats(dsg_node *n, int max) {
    dsg_chart_data *cd = dsg_alloc_chart(n);
    cd->floats = calloc((size_t)max, sizeof(float));
    cd->float_count = dsg_parse_floats_str(dsg_str(n, "values"), cd->floats, max);
    if (n->kind == DSG_EVENT_TRACK) {
        int c = cd->float_count > 32 ? 32 : cd->float_count;
        cd->double_count = c;
        for (int k = 0; k < c; k++) cd->doubles[k] = (double)cd->floats[k];
    }
}

static void dsg_parse_heatmap(dsg_node *n) {
    dsg_chart_data *cd = dsg_alloc_chart(n);
    cd->text_a = strdup(dsg_str(n, "values"));
    cd->label_a_count = dsg_parse_csv(&cd->text_b, dsg_str(n, "row_labels"), cd->labels_a, 16);
    cd->label_b_count = dsg_parse_csv(&cd->text_c, dsg_str(n, "col_labels"), cd->labels_b, 16);
    float rows_tmp[16][16];
    int row_lens[16];
    int rows = 0, cols = 0;
    for (char *s = cd->text_a; *s && rows < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        int cnt = dsg_parse_floats_str(s, rows_tmp[rows], 16);
        if (cnt > 0) {
            row_lens[rows] = cnt;
            if (cnt > cols) cols = cnt;
            rows++;
        }
        if (!nl) break;
        s = nl + 1;
    }
    cd->rows = rows;
    cd->cols = cols;
    if (rows > 0 && cols > 0) {
        cd->floats = calloc((size_t)(rows * cols), sizeof(float));
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < row_lens[r]; c++) cd->floats[r * cols + c] = rows_tmp[r][c];
        cd->float_count = rows * cols;
    }
}

static void dsg_parse_sankey(dsg_node *n) {
    dsg_chart_data *cd = dsg_alloc_chart(n);
    cd->label_a_count = dsg_split_lines(&cd->text_a, dsg_str(n, "nodes"), cd->labels_a);
    cd->text_b = strdup(dsg_str(n, "links"));
    for (char *s = cd->text_b; *s && cd->link_count < 64;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            int from = (int)strtol(part[0], NULL, 10);
            int to = (int)strtol(part[1], NULL, 10);
            float val = strtof(part[2], NULL);
            if (*part[0] && *part[1] && from >= 0 && from < cd->label_a_count && to >= 0 && to < cd->label_a_count && val > 0) {
                cd->links[cd->link_count++] = (cui_sankey_link){ from, to, val };
            }
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_scatter(dsg_node *n) {
    dsg_chart_data *cd = dsg_alloc_chart(n);
    cd->text_a = strdup(dsg_str(n, "series"));
    for (char *s = cd->text_a; *s && cd->series_count < 8;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            cui_vec2 pts[32];
            float szs[32];
            int pc = 0;
            bool has_sz = false;
            for (char *p = part[1]; *p && pc < 32;) {
                char *comma = strchr(p, ',');
                if (comma) *comma = 0;
                char *tok = dsg_trim(p);
                char *c1 = strchr(tok, ':');
                if (c1) {
                    *c1 = 0;
                    char *c2 = strchr(c1 + 1, ':');
                    if (c2) *c2 = 0;
                    pts[pc] = (cui_vec2){ strtof(dsg_trim(tok), NULL), strtof(dsg_trim(c1 + 1), NULL) };
                    if (c2 && *dsg_trim(c2 + 1)) { has_sz = true; szs[pc] = strtof(dsg_trim(c2 + 1), NULL); }
                    else szs[pc] = 0;
                    pc++;
                }
                if (!comma) break;
                p = comma + 1;
            }
            if (pc > 0) {
                int idx = cd->series_count++;
                cd->scatter_pts[idx] = malloc((size_t)pc * sizeof(cui_vec2));
                memcpy(cd->scatter_pts[idx], pts, (size_t)pc * sizeof(cui_vec2));
                if (has_sz) {
                    cd->scatter_sizes[idx] = malloc((size_t)pc * sizeof(float));
                    memcpy(cd->scatter_sizes[idx], szs, (size_t)pc * sizeof(float));
                }
                cd->scatter_series[idx] = (cui_scatter_series){
                    .name = part[0], .points = cd->scatter_pts[idx], .sizes = cd->scatter_sizes[idx],
                    .count = pc, .color = dsg_color_by_name(part[2])
                };
            }
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_candles(dsg_node *n) {
    dsg_chart_data *cd = dsg_alloc_chart(n);
    cd->text_a = strdup(dsg_str(n, "candles"));
    for (char *s = cd->text_a; *s && cd->candle_count < 64;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[6] = { "", "", "", "", "", "" };
            for (int k = 0; k < 6 && line; k++) {
                char *bar = k < 5 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            int idx = cd->candle_count++;
            cd->labels_a[idx] = part[0];
            if (*part[0]) cd->has_candle_labels = true;
            cd->candles[idx] = (cui_candle){
                .open = strtof(part[1], NULL), .high = strtof(part[2], NULL),
                .low = strtof(part[3], NULL), .close = strtof(part[4], NULL),
                .volume = strtof(part[5], NULL)
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static cui_tone dsg_tone_by_name(const char *v) {
    static const char *const names[] = { "neutral", "info", "success", "warning", "danger", "violet", "teal", "rose", "accent" };
    if (v) for (int k = 0; k < 9; k++) if (strcmp(names[k], v) == 0) return (cui_tone)k;
    return CUI_TONE_NEUTRAL;
}

static dsg_more_data *dsg_alloc_more(dsg_node *n) {
    dsg_free_more(n->more);
    n->more = calloc(1, sizeof(dsg_more_data));
    return n->more;
}

static void dsg_parse_reactions(dsg_node *n) {
    dsg_more_data *m = dsg_alloc_more(n);
    m->text_a = strdup(dsg_str(n, "items"));
    for (char *s = m->text_a; *s && m->count_a < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            const char *ic = *part[0] ? dsg_find_icon(part[0]) : NULL;
            m->reactions[m->count_a++] = (cui_reaction){
                .icon = ic ? ic : CUI_ICON_HEART,
                .count = (int)strtol(part[1], NULL, 10),
                .active = strcmp(part[2], "true") == 0 || strcmp(part[2], "1") == 0
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_speed_actions(dsg_node *n) {
    dsg_more_data *m = dsg_alloc_more(n);
    m->text_a = strdup(dsg_str(n, "actions"));
    for (char *s = m->text_a; *s && m->count_a < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *bar = strchr(line, '|');
            if (bar) *bar = 0;
            char *lbl = dsg_trim(line);
            char *ic_name = bar ? dsg_trim(bar + 1) : "";
            const char *ic = *ic_name ? dsg_find_icon(ic_name) : NULL;
            m->speed_actions[m->count_a++] = (cui_speed_action){ .icon = ic ? ic : CUI_ICON_PLUS, .label = lbl };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static int dsg_parse_swipe_side(char **store, const char *text, cui_swipe_action *out) {
    *store = strdup(text);
    int count = 0;
    for (char *s = *store; *s && count < 8;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            out[count++] = (cui_swipe_action){
                .icon = *part[1] ? dsg_find_icon(part[1]) : NULL,
                .label = part[0],
                .tone = dsg_tone_by_name(part[2])
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
    return count;
}

static void dsg_parse_swipe(dsg_node *n) {
    dsg_more_data *m = dsg_alloc_more(n);
    m->count_a = dsg_parse_swipe_side(&m->text_a, dsg_str(n, "left"), m->swipe_left);
    m->count_b = dsg_parse_swipe_side(&m->text_b, dsg_str(n, "right"), m->swipe_right);
}

static void dsg_parse_checklist(dsg_node *n) {
    dsg_more_data *m = dsg_alloc_more(n);
    m->text_a = strdup(dsg_str(n, "steps"));
    for (char *s = m->text_a; *s && m->count_a < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[4] = { "", "", "", "" };
            for (int k = 0; k < 4 && line; k++) {
                char *bar = k < 3 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            m->check_steps[m->count_a++] = (cui_check_step){
                .title = part[0],
                .description = *part[1] ? part[1] : NULL,
                .action = *part[2] ? part[2] : NULL,
                .done = strcmp(part[3], "true") == 0 || strcmp(part[3], "1") == 0
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_presence(dsg_node *n) {
    dsg_more_data *m = dsg_alloc_more(n);
    m->text_a = strdup(dsg_str(n, "users"));
    for (char *s = m->text_a; *s && m->count_a < 32;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            m->presence_users[m->count_a++] = (cui_presence_user){
                .name = part[0],
                .color = dsg_color_by_name(part[1]),
                .idle = strcmp(part[2], "idle") == 0 || strcmp(part[2], "true") == 0 || strcmp(part[2], "1") == 0
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_ticker(dsg_node *n) {
    dsg_more_data *m = dsg_alloc_more(n);
    m->text_a = strdup(dsg_str(n, "items"));
    for (char *s = m->text_a; *s && m->count_a < 32;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            m->ticker_items[m->count_a++] = (cui_ticker_item){
                .label = part[0],
                .value = *part[1] ? part[1] : NULL,
                .delta = *part[2] ? strtof(part[2], NULL) : 0
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_palette(dsg_node *n) {
    dsg_more_data *m = dsg_alloc_more(n);
    m->palette_seed = 7u;
    m->text_a = strdup(dsg_str(n, "colors"));
    for (char *s = m->text_a; *s && m->count_a < 16;) {
        char *comma = strchr(s, ',');
        if (comma) *comma = 0;
        cui_color col = dsg_parse_hex(dsg_trim(s));
        if (col.a) m->palette_colors[m->count_a++] = col;
        if (!comma) break;
        s = comma + 1;
    }
}

static cui_task_status dsg_task_status_by_name(const char *v) {
    static const char *const names[] = { "pending", "running", "done", "failed", "skipped" };
    if (v) for (int k = 0; k < 5; k++) if (strcmp(names[k], v) == 0) return (cui_task_status)k;
    return CUI_TASK_PENDING;
}

static dsg_p5_data *dsg_alloc_p5(dsg_node *n) {
    dsg_free_p5(n->p5);
    n->p5 = calloc(1, sizeof(dsg_p5_data));
    return n->p5;
}

static void dsg_parse_plan_steps(dsg_node *n) {
    dsg_p5_data *p = dsg_alloc_p5(n);
    p->text_a = strdup(dsg_str(n, "steps"));
    for (char *s = p->text_a; *s && p->count < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            p->plan_steps[p->count++] = (cui_plan_step){
                .title = part[0],
                .detail = *part[1] ? part[1] : NULL,
                .status = dsg_task_status_by_name(part[2])
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_sources(dsg_node *n) {
    dsg_p5_data *p = dsg_alloc_p5(n);
    p->text_a = strdup(dsg_str(n, "sources"));
    for (char *s = p->text_a; *s && p->count < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            p->sources[p->count++] = (cui_source){
                .title = *part[0] ? part[0] : NULL,
                .url = part[1],
                .snippet = *part[2] ? part[2] : NULL
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_prompts(dsg_node *n) {
    dsg_p5_data *p = dsg_alloc_p5(n);
    p->text_a = strdup(dsg_str(n, "items"));
    for (char *s = p->text_a; *s && p->count < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[3] = { "", "", "" };
            for (int k = 0; k < 3 && line; k++) {
                char *bar = k < 2 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            p->prompts[p->count++] = (cui_prompt_suggestion){
                .icon = *part[2] ? dsg_find_icon(part[2]) : NULL,
                .title = part[0],
                .detail = *part[1] ? part[1] : NULL
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_models(dsg_node *n) {
    dsg_p5_data *p = dsg_alloc_p5(n);
    p->text_a = strdup(dsg_str(n, "models"));
    for (char *s = p->text_a; *s && p->count < 16;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[4] = { "", "", "", "" };
            for (int k = 0; k < 4 && line; k++) {
                char *bar = k < 3 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            p->models[p->count++] = (cui_model){
                .name = part[0],
                .detail = *part[1] ? part[1] : NULL,
                .badge = *part[2] ? part[2] : NULL,
                .icon = *part[3] ? dsg_find_icon(part[3]) : NULL
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_week_events(dsg_node *n) {
    dsg_p5_data *p = dsg_alloc_p5(n);
    p->text_a = strdup(dsg_str(n, "events"));
    for (char *s = p->text_a; *s && p->count < 32;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[6] = { "", "", "", "", "", "" };
            for (int k = 0; k < 6 && line; k++) {
                char *bar = k < 5 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            int day = *part[1] ? (int)strtol(part[1], NULL, 10) : 0;
            if (day < 0) day = 0;
            if (day > 6) day = 6;
            p->week_events[p->count++] = (cui_cal_event){
                .title = part[0],
                .detail = *part[5] ? part[5] : NULL,
                .day = day,
                .start = *part[2] ? strtof(part[2], NULL) : 9.0f,
                .end = *part[3] ? strtof(part[3], NULL) : 10.0f,
                .tone = dsg_tone_by_name(part[4])
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_month_events(dsg_node *n) {
    dsg_p5_data *p = dsg_alloc_p5(n);
    p->text_a = strdup(dsg_str(n, "events"));
    for (char *s = p->text_a; *s && p->count < 32;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[6] = { "", "", "", "", "", "" };
            for (int k = 0; k < 6 && line; k++) {
                char *bar = k < 5 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            cui_date sd = dsg_parse_date(part[1]);
            if (!sd.year) sd = (cui_date){ 2026, 11, 1 };
            cui_date ed = dsg_parse_date(part[2]);
            if (!ed.year) ed = sd;
            p->month_events[p->count++] = (cui_month_event){
                .title = part[0],
                .start = sd,
                .end = ed,
                .time = *part[3] ? strtof(part[3], NULL) : 0,
                .all_day = strcmp(part[4], "true") == 0 || strcmp(part[4], "1") == 0,
                .tone = dsg_tone_by_name(part[5])
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static void dsg_parse_gantt_tasks(dsg_node *n) {
    dsg_p5_data *p = dsg_alloc_p5(n);
    p->text_a = strdup(dsg_str(n, "tasks"));
    for (char *s = p->text_a; *s && p->count < 32;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) {
            char *part[7] = { "", "", "", "", "", "", "" };
            for (int k = 0; k < 7 && line; k++) {
                char *bar = k < 6 ? strchr(line, '|') : NULL;
                if (bar) *bar = 0;
                part[k] = dsg_trim(line);
                line = bar ? bar + 1 : NULL;
            }
            p->gantt_tasks[p->count++] = (cui_gantt_task){
                .name = part[0],
                .owner = *part[1] ? part[1] : NULL,
                .start = *part[2] ? (int)strtol(part[2], NULL, 10) : 0,
                .end = *part[3] ? (int)strtol(part[3], NULL, 10) : 1,
                .progress = *part[4] ? strtof(part[4], NULL) : 0,
                .tone = dsg_tone_by_name(part[5]),
                .depends_on = *part[6] ? (int)strtol(part[6], NULL, 10) : -1
            };
        }
        if (!nl) break;
        s = nl + 1;
    }
}

static dsg_p6_data *dsg_alloc_p6(dsg_node *n) {
    if (!n->p6) n->p6 = calloc(1, sizeof *n->p6);
    return n->p6;
}

static bool dsg_eqi(const char *a, const char *b) {
    if (!a || !b) return false;
    while (*a && *b) {
        char ca = *a >= 'A' && *a <= 'Z' ? (char)(*a + 32) : *a;
        char cb = *b >= 'A' && *b <= 'Z' ? (char)(*b + 32) : *b;
        if (ca != cb) return false;
        a++; b++;
    }
    return *a == 0 && *b == 0;
}

static int dsg_split_bars(char *line, char **out, int max) {
    for (int k = 0; k < max; k++) out[k] = "";
    int count = 0;
    for (int k = 0; k < max && line; k++) {
        char *bar = k < max - 1 ? strchr(line, '|') : NULL;
        if (bar) *bar = 0;
        out[k] = dsg_trim(line);
        count = k + 1;
        line = bar ? bar + 1 : NULL;
    }
    return count;
}

static cui_job_status dsg_job_status_by_name(const char *s) {
    if (dsg_eqi(s, "running")) return CUI_JOB_RUNNING;
    if (dsg_eqi(s, "passed")) return CUI_JOB_PASSED;
    if (dsg_eqi(s, "failed")) return CUI_JOB_FAILED;
    if (dsg_eqi(s, "skipped")) return CUI_JOB_SKIPPED;
    if (dsg_eqi(s, "canceled")) return CUI_JOB_CANCELED;
    return CUI_JOB_PENDING;
}

static cui_key dsg_key_by_name(const char *s) {
    if (!s || !*s) return CUI_KEY_NONE;
    if (s[1] == 0) {
        char c = s[0];
        if (c >= 'a' && c <= 'z') c = (char)(c - 32);
        if (c >= 'A' && c <= 'Z') return (cui_key)(CUI_KEY_A + (c - 'A'));
        if (c >= '0' && c <= '9') return (cui_key)(CUI_KEY_0 + (c - '0'));
        if (c == '-') return CUI_KEY_MINUS;
        if (c == '=') return CUI_KEY_EQUAL;
        if (c == ',') return CUI_KEY_COMMA;
        if (c == '.') return CUI_KEY_PERIOD;
        if (c == '/') return CUI_KEY_SLASH;
    }
    if ((s[0] == 'F' || s[0] == 'f') && s[1] >= '1' && s[1] <= '9') {
        int n = (int)strtol(s + 1, NULL, 10);
        if (n >= 1 && n <= 12) return (cui_key)(CUI_KEY_F1 + (n - 1));
    }
    if (dsg_eqi(s, "tab")) return CUI_KEY_TAB;
    if (dsg_eqi(s, "enter")) return CUI_KEY_ENTER;
    if (dsg_eqi(s, "esc") || dsg_eqi(s, "escape")) return CUI_KEY_ESCAPE;
    if (dsg_eqi(s, "backspace")) return CUI_KEY_BACKSPACE;
    if (dsg_eqi(s, "del") || dsg_eqi(s, "delete")) return CUI_KEY_DELETE;
    if (dsg_eqi(s, "space")) return CUI_KEY_SPACE;
    if (dsg_eqi(s, "left")) return CUI_KEY_LEFT;
    if (dsg_eqi(s, "right")) return CUI_KEY_RIGHT;
    if (dsg_eqi(s, "up")) return CUI_KEY_UP;
    if (dsg_eqi(s, "down")) return CUI_KEY_DOWN;
    if (dsg_eqi(s, "home")) return CUI_KEY_HOME;
    if (dsg_eqi(s, "end")) return CUI_KEY_END;
    if (dsg_eqi(s, "page_up")) return CUI_KEY_PAGE_UP;
    if (dsg_eqi(s, "page_down")) return CUI_KEY_PAGE_DOWN;
    if (dsg_eqi(s, "minus")) return CUI_KEY_MINUS;
    if (dsg_eqi(s, "equal")) return CUI_KEY_EQUAL;
    if (dsg_eqi(s, "comma")) return CUI_KEY_COMMA;
    if (dsg_eqi(s, "period")) return CUI_KEY_PERIOD;
    if (dsg_eqi(s, "slash")) return CUI_KEY_SLASH;
    return CUI_KEY_NONE;
}

static int dsg_mods_by_name(const char *s) {
    int m = 0;
    if (!s) return 0;
    char buf[128];
    snprintf(buf, sizeof buf, "%s", s);
    char *p = buf;
    while (*p) {
        while (*p == '+' || *p == ' ' || *p == '\t' || *p == ',') p++;
        if (!*p) break;
        char *start = p;
        while (*p && *p != '+' && *p != ' ' && *p != '\t' && *p != ',') p++;
        char saved = *p;
        *p = 0;
        if (dsg_eqi(start, "shift")) m |= CUI_MOD_SHIFT;
        else if (dsg_eqi(start, "ctrl") || dsg_eqi(start, "control")) m |= CUI_MOD_CTRL;
        else if (dsg_eqi(start, "alt") || dsg_eqi(start, "opt")) m |= CUI_MOD_ALT;
        else if (dsg_eqi(start, "super") || dsg_eqi(start, "cmd") || dsg_eqi(start, "meta")) m |= CUI_MOD_SUPER;
        if (saved) p++;
    }
    return m;
}

static int dsg_split_nonempty(char **store, const char *text, const char **out, int max) {
    free(*store);
    *store = strdup(text ? text : "");
    int count = 0;
    for (char *s = *store; *s && count < max;) {
        char *nl = strchr(s, '\n');
        if (nl) *nl = 0;
        char *line = dsg_trim(s);
        if (*line) out[count++] = line;
        if (!nl) break;
        s = nl + 1;
    }
    return count;
}

static void dsg_commit_p6(dsg_node *n) {
    switch (n->kind) {
    case DSG_PROP_VEC: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        dsg_parse_floats_str(dsg_str(n, "value"), p->u.vec, 4);
        break;
    }
    case DSG_LOG_VIEW: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        cui_log_init(&p->u.log.buf, p->u.log.lines, 64, p->u.log.text, sizeof p->u.log.text);
        p->text_a = strdup(dsg_str(n, "lines"));
        int idx = 0;
        for (char *s = p->text_a; *s && idx < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *bar = strchr(line, '|');
                cui_log_level lvl = CUI_LOG_INFO;
                const char *msg = line;
                if (bar) {
                    *bar = 0;
                    char *lt = dsg_trim(line);
                    if (dsg_eqi(lt, "trace")) lvl = CUI_LOG_TRACE;
                    else if (dsg_eqi(lt, "debug")) lvl = CUI_LOG_DEBUG;
                    else if (dsg_eqi(lt, "warn")) lvl = CUI_LOG_WARN;
                    else if (dsg_eqi(lt, "error")) lvl = CUI_LOG_ERROR;
                    msg = dsg_trim(bar + 1);
                }
                cui_log_append_text(&p->u.log.buf, lvl, (double)idx * 1.25, msg, -1);
                idx++;
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_TERMINAL: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        cui_terminal_init(&p->u.term.buf, p->u.term.text, sizeof p->u.term.text, p->u.term.lines, 64);
        const char *out = dsg_opt(n, "output");
        if (out) cui_terminal_write(&p->u.term.buf, out, -1);
        break;
    }
    case DSG_HEX_VIEW: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        const char *s = dsg_str(n, "bytes");
        while (*s && p->count_a < 512) {
            while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r' || *s == ',') s++;
            if (!*s) break;
            char *end = NULL;
            unsigned long v = strtoul(s, &end, 16);
            if (end == s) break;
            if (v <= 255) p->u.hex.bytes[p->count_a++] = (uint8_t)v;
            s = end;
        }
        p->text_a = strdup(dsg_str(n, "ranges"));
        for (char *r = p->text_a; *r && p->count_b < 16;) {
            char *nl = strchr(r, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(r);
            if (*line) {
                char *part[4];
                dsg_split_bars(line, part, 4);
                long off = strtol(part[0], NULL, 10), len = strtol(part[1], NULL, 10);
                cui_tone tn = *part[2] ? dsg_tone_by_name(part[2]) : CUI_TONE_INFO;
                p->u.hex.ranges[p->count_b++] = (cui_hex_range){
                    .offset = off > 0 ? (size_t)off : 0, .length = len > 0 ? (size_t)len : 0,
                    .tone = tn, .label = *part[3] ? part[3] : NULL
                };
            }
            if (!nl) break;
            r = nl + 1;
        }
        break;
    }
    case DSG_FLAME_GRAPH: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->u.flame.selected = -1;
        p->text_a = strdup(dsg_str(n, "spans"));
        for (char *s = p->text_a; *s && p->count_a < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[4];
                dsg_split_bars(line, part, 4);
                int dp = (int)strtol(part[3], NULL, 10);
                p->u.flame.spans[p->count_a++] = (cui_flame_span){
                    .name = part[0], .start = strtod(part[1], NULL), .end = strtod(part[2], NULL), .depth = dp > 0 ? dp : 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        if (p->count_a > 1) cui_flame_sort(p->u.flame.spans, p->count_a);
        break;
    }
    case DSG_CURVE_EDITOR: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "keys"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                uint8_t mode = CUI_CURVE_SMOOTH;
                if (dsg_eqi(part[2], "free")) mode = CUI_CURVE_FREE;
                else if (dsg_eqi(part[2], "linear")) mode = CUI_CURVE_LINEAR;
                else if (dsg_eqi(part[2], "step")) mode = CUI_CURVE_STEP;
                p->u.curve.keys[p->count_a++] = (cui_curve_key){ .x = strtof(part[0], NULL), .y = strtof(part[1], NULL), .mode = mode };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_GRADIENT_EDITOR: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "stops"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[2];
                dsg_split_bars(line, part, 2);
                float pos = strtof(part[0], NULL);
                if (pos < 0) pos = 0;
                if (pos > 1) pos = 1;
                cui_color c = dsg_parse_hex(part[1]);
                if (!c.a) c = (cui_color){ 59, 130, 246, 255 };
                p->u.grad.stops[p->count_a++] = (cui_gradient_stop){ .pos = pos, .color = c };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_TIMELINE_EDITOR: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->u.timeline.time = dsg_num(n, "value", 0);
        p->text_a = strdup(dsg_str(n, "tracks"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[5];
                dsg_split_bars(line, part, 5);
                int k = p->count_a++;
                float cs = strtof(part[2], NULL), ce = strtof(part[3], NULL);
                bool has_clip = *part[2] && *part[3] && ce > cs;
                if (has_clip) {
                    p->u.timeline.clips[k] = (cui_timeline_clip){ .start = cs, .end = ce, .name = *part[4] ? part[4] : part[0] };
                }
                p->u.timeline.tracks[k] = (cui_timeline_track){
                    .name = part[0], .icon = *part[1] ? dsg_find_icon(part[1]) : NULL,
                    .clips = has_clip ? &p->u.timeline.clips[k] : NULL, .clip_count = has_clip ? 1 : 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_KV_EDITOR: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "pairs"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[4];
                dsg_split_bars(line, part, 4);
                cui_kv_pair *kv = &p->u.kv.pairs[p->count_a++];
                snprintf(kv->key, sizeof kv->key, "%s", part[0]);
                snprintf(kv->value, sizeof kv->value, "%s", part[1]);
                kv->enabled = !(*part[2] && (dsg_eqi(part[2], "false") || strcmp(part[2], "0") == 0));
                kv->secret = dsg_eqi(part[3], "true") || strcmp(part[3], "1") == 0;
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_PROBLEMS: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "diagnostics"));
        for (char *s = p->text_a; *s && p->count_a < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[7];
                dsg_split_bars(line, part, 7);
                cui_severity sev = CUI_SEVERITY_ERROR;
                if (dsg_eqi(part[0], "warning")) sev = CUI_SEVERITY_WARNING;
                else if (dsg_eqi(part[0], "info")) sev = CUI_SEVERITY_INFO;
                else if (dsg_eqi(part[0], "hint")) sev = CUI_SEVERITY_HINT;
                p->u.problems.diags[p->count_a++] = (cui_diagnostic){
                    .severity = sev, .message = part[1],
                    .file = *part[2] ? part[2] : NULL,
                    .line = (int)strtol(part[3], NULL, 10), .column = (int)strtol(part[4], NULL, 10),
                    .source = *part[5] ? part[5] : NULL, .code = *part[6] ? part[6] : NULL
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_PIPELINE: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->count_a = dsg_split_nonempty(&p->text_a, dsg_str(n, "stages"), p->u.pipeline.stages, 32);
        p->text_b = strdup(dsg_str(n, "jobs"));
        for (char *s = p->text_b; *s && p->count_b < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[5];
                dsg_split_bars(line, part, 5);
                int stg = (int)strtol(part[1], NULL, 10);
                if (stg < 0) stg = 0;
                if (p->count_a > 0 && stg >= p->count_a) stg = p->count_a - 1;
                p->u.pipeline.jobs[p->count_b++] = (cui_pipeline_job){
                    .name = part[0], .stage = stg, .status = dsg_job_status_by_name(part[2]),
                    .duration = *part[3] ? strtof(part[3], NULL) : -1.0f,
                    .allow_failure = dsg_eqi(part[4], "true") || strcmp(part[4], "1") == 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_QUERY_BUILDER: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "fields"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                int k = p->count_a++;
                cui_query_type tp = CUI_QUERY_TEXT;
                if (dsg_eqi(part[1], "number")) tp = CUI_QUERY_NUMBER;
                else if (dsg_eqi(part[1], "choice")) tp = CUI_QUERY_CHOICE;
                else if (dsg_eqi(part[1], "bool")) tp = CUI_QUERY_BOOL;
                int cc = 0;
                for (char *c = part[2]; *c && cc < 16;) {
                    char *cm = strchr(c, ',');
                    if (cm) *cm = 0;
                    char *ct = dsg_trim(c);
                    if (*ct) p->u.query.choices[k][cc++] = ct;
                    if (!cm) break;
                    c = cm + 1;
                }
                p->u.query.fields[k] = (cui_query_field){
                    .name = part[0], .type = tp, .choices = cc ? p->u.query.choices[k] : NULL, .choice_count = cc
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        p->u.query.nodes[0] = (cui_query_node){ .depth = 0, .group = true, .any = dsg_flag(n, "any") };
        p->count_b = 1;
        p->text_b = strdup(dsg_str(n, "rules"));
        for (char *s = p->text_b; *s && p->count_b < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                int fi = (int)strtol(part[0], NULL, 10), op = (int)strtol(part[1], NULL, 10);
                if (fi < 0) fi = 0;
                if (p->count_a > 0 && fi >= p->count_a) fi = p->count_a - 1;
                if (op < 0) op = 0;
                cui_query_node *qn = &p->u.query.nodes[p->count_b++];
                qn->depth = 1; qn->group = false; qn->field = fi; qn->op = op;
                snprintf(qn->value, sizeof qn->value, "%s", part[2]);
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_KEYMAP: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->count_a = dsg_split_nonempty(&p->text_a, dsg_str(n, "categories"), p->u.keymap.cats, 32);
        p->text_b = strdup(dsg_str(n, "bindings"));
        for (char *s = p->text_b; *s && p->count_b < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[4];
                dsg_split_bars(line, part, 4);
                int cat = (int)strtol(part[3], NULL, 10);
                p->u.keymap.bindings[p->count_b++] = (cui_keymap_binding){
                    .combo = { dsg_mods_by_name(part[0]), dsg_key_by_name(part[1]) },
                    .action = part[2], .category = cat > 0 ? cat : 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_COMMIT_GRAPH: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "commits"));
        for (char *s = p->text_a; *s && p->count_a < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[7];
                dsg_split_bars(line, part, 7);
                int p0 = *part[5] ? (int)strtol(part[5], NULL, 10) : -1;
                int p1 = *part[6] ? (int)strtol(part[6], NULL, 10) : -1;
                p->u.commits.commits[p->count_a++] = (cui_commit){
                    .hash = part[0], .message = part[1], .author = part[2], .date = part[3],
                    .refs = *part[4] ? part[4] : NULL, .parent = { p0, p1 }
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_GRAPH_VIEW: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "nodes"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                p->u.graph.nodes[p->count_a++] = (cui_graph_node){
                    .label = part[0], .detail = *part[1] ? part[1] : NULL, .tone = dsg_tone_by_name(part[2])
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        p->text_b = strdup(dsg_str(n, "edges"));
        for (char *s = p->text_b; *s && p->count_b < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[2];
                dsg_split_bars(line, part, 2);
                int from = (int)strtol(part[0], NULL, 10), to = (int)strtol(part[1], NULL, 10);
                if (from >= 0 && from < p->count_a && to >= 0 && to < p->count_a)
                    p->u.graph.edges[p->count_b++] = (cui_graph_edge){ .from = from, .to = to };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_WATERFALL: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "requests"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[7];
                dsg_split_bars(line, part, 7);
                cui_net_request *r = &p->u.waterfall.reqs[p->count_a++];
                r->name = part[0];
                r->method = *part[1] ? part[1] : "GET";
                r->status = (int)strtol(part[2], NULL, 10);
                r->type = *part[3] ? part[3] : "fetch";
                r->size = strtod(part[4], NULL);
                r->start = strtod(part[5], NULL);
                dsg_parse_floats_str(part[6], r->timing, 6);
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_TRACE_VIEW: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->u.trace.selected = -1;
        const char *tnames[16];
        p->count_a = dsg_split_nonempty(&p->text_a, dsg_str(n, "tracks"), tnames, 16);
        for (int k = 0; k < p->count_a; k++) p->u.trace.tracks[k] = (cui_trace_track){ .name = tnames[k] };
        p->text_b = strdup(dsg_str(n, "spans"));
        for (char *s = p->text_b; *s && p->count_b < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[5];
                dsg_split_bars(line, part, 5);
                int tr = (int)strtol(part[3], NULL, 10), dp = (int)strtol(part[4], NULL, 10);
                if (tr < 0) tr = 0;
                if (p->count_a > 0 && tr >= p->count_a) tr = p->count_a - 1;
                p->u.trace.spans[p->count_b++] = (cui_trace_span){
                    .name = part[0], .start = strtod(part[1], NULL), .end = strtod(part[2], NULL),
                    .track = tr, .depth = dp > 0 ? dp : 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        if (p->count_b > 1) cui_trace_sort(p->u.trace.spans, p->count_b);
        p->text_c = strdup(dsg_str(n, "markers"));
        for (char *s = p->text_c; *s && p->count_c < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                cui_tone tn = *part[2] ? dsg_tone_by_name(part[2]) : CUI_TONE_INFO;
                p->u.trace.markers[p->count_c++] = (cui_trace_marker){ .name = part[0], .time = strtod(part[1], NULL), .tone = tn };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_REGEX_TESTER: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        snprintf(p->u.regex.pattern, sizeof p->u.regex.pattern, "%s", dsg_str(n, "pattern"));
        snprintf(p->u.regex.text, sizeof p->u.regex.text, "%s", dsg_str(n, "text"));
        break;
    }
    case DSG_TEST_EXPLORER: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "items"));
        for (char *s = p->text_a; *s && p->count_a < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[5];
                dsg_split_bars(line, part, 5);
                int dp = (int)strtol(part[1], NULL, 10);
                p->u.tests.items[p->count_a++] = (cui_test_item){
                    .name = part[0], .depth = dp > 0 ? dp : 0, .status = dsg_job_status_by_name(part[2]),
                    .duration = *part[3] ? strtof(part[3], NULL) : -1.0f,
                    .message = *part[4] ? part[4] : NULL
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_STACK_TRACE: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "frames"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[5];
                dsg_split_bars(line, part, 5);
                p->u.stack.frames[p->count_a++] = (cui_stack_frame){
                    .function = part[0], .file = part[1],
                    .line = (int)strtol(part[2], NULL, 10), .column = (int)strtol(part[3], NULL, 10),
                    .external = dsg_eqi(part[4], "true") || strcmp(part[4], "1") == 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_UPTIME: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "services"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[2];
                dsg_split_bars(line, part, 2);
                float *vals = calloc(90, sizeof(float));
                int cnt = dsg_parse_floats_str(part[1], vals, 90);
                if (cnt > 0) {
                    int k = p->count_a++;
                    p->floats[k] = vals;
                    p->u.uptime.svcs[k] = (cui_uptime_service){ .name = part[0], .days = vals, .day_count = cnt };
                } else free(vals);
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_TIME_HISTOGRAM: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "series"));
        int max_b = 0;
        for (char *s = p->text_a; *s && p->count_a < 8;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                float *vals = calloc(64, sizeof(float));
                int cnt = dsg_parse_floats_str(part[2], vals, 64);
                if (cnt > 0) {
                    int k = p->count_a++;
                    p->floats[k] = vals;
                    if (cnt > max_b) max_b = cnt;
                    cui_tone tn = *part[1] ? dsg_tone_by_name(part[1]) : CUI_TONE_INFO;
                    p->u.thist.series[k] = (cui_histogram_series){ .name = part[0], .counts = vals, .tone = tn };
                } else free(vals);
            }
            if (!nl) break;
            s = nl + 1;
        }
        p->u.thist.buckets = max_b;
        break;
    }
    case DSG_COVERAGE: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "files"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[7];
                dsg_split_bars(line, part, 7);
                p->u.cov.files[p->count_a++] = (cui_coverage_file){
                    .path = part[0],
                    .lines = (int)strtol(part[1], NULL, 10), .lines_hit = (int)strtol(part[2], NULL, 10),
                    .branches = (int)strtol(part[3], NULL, 10), .branches_hit = (int)strtol(part[4], NULL, 10),
                    .functions = (int)strtol(part[5], NULL, 10), .functions_hit = (int)strtol(part[6], NULL, 10)
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_BLAME: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "commits"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[4];
                dsg_split_bars(line, part, 4);
                p->u.blame.commits[p->count_a++] = (cui_blame_commit){
                    .hash = part[0], .author = part[1], .summary = part[2], .time = strtoll(part[3], NULL, 10)
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        p->text_b = strdup(dsg_str(n, "lines"));
        for (char *s = p->text_b; *s && p->count_b < 64;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *check = s;
            while (*check == ' ' || *check == '\t' || *check == '\r') check++;
            if (*check) {
                char *bar = strchr(s, '|');
                int ci = 0;
                const char *code = s;
                if (bar) {
                    *bar = 0;
                    ci = (int)strtol(dsg_trim(s), NULL, 10);
                    if (ci < 0) ci = 0;
                    if (p->count_a > 0 && ci >= p->count_a) ci = p->count_a - 1;
                    code = bar + 1;
                    if (*code == ' ') code++;
                }
                p->u.blame.line_commit[p->count_b] = ci;
                p->u.blame.lines[p->count_b++] = code;
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_FEATURE_FLAGS: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->count_a = dsg_split_nonempty(&p->text_a, dsg_str(n, "envs"), p->u.fflags.envs, 8);
        p->text_b = strdup(dsg_str(n, "flags"));
        for (char *s = p->text_b; *s && p->count_b < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[4];
                dsg_split_bars(line, part, 4);
                cui_feature_flag *fl = &p->u.fflags.flags[p->count_b++];
                fl->key = part[0];
                fl->description = part[1];
                int k = 0;
                for (char *c = part[2]; *c && k < 8;) {
                    char *cm = strchr(c, ',');
                    if (cm) *cm = 0;
                    char *t = dsg_trim(c);
                    fl->on[k++] = strcmp(t, "1") == 0 || dsg_eqi(t, "true");
                    if (!cm) break;
                    c = cm + 1;
                }
                k = 0;
                for (char *c = part[3]; *c && k < 8;) {
                    char *cm = strchr(c, ',');
                    if (cm) *cm = 0;
                    int r = (int)strtol(dsg_trim(c), NULL, 10);
                    fl->rollout[k++] = r < 0 ? 0 : r > 100 ? 100 : r;
                    if (!cm) break;
                    c = cm + 1;
                }
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_API_EXPLORER: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "endpoints"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[5];
                dsg_split_bars(line, part, 5);
                p->u.api.eps[p->count_a++] = (cui_api_endpoint){
                    .method = *part[0] ? part[0] : "GET", .path = part[1], .summary = part[2],
                    .tag = *part[3] ? part[3] : NULL,
                    .deprecated = dsg_eqi(part[4], "true") || strcmp(part[4], "1") == 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_NODE_EDITOR: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "links"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                p->u.node_ed.links[p->count_a++] = (dsg_node_link_rec){
                    (int)strtol(part[0], NULL, 10), (int)strtol(part[1], NULL, 10), (int)strtol(part[2], NULL, 10)
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_NODE_CARD: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->u.node_card.x = dsg_num(n, "x", 30);
        p->u.node_card.y = dsg_num(n, "y", 30);
        p->text_a = strdup(dsg_str(n, "inputs"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                int tp = (int)strtol(part[2], NULL, 10);
                p->u.node_card.inputs[p->count_a++] = (dsg_node_pin){ (int)strtol(part[0], NULL, 10), part[1], tp > 0 ? tp : 0 };
            }
            if (!nl) break;
            s = nl + 1;
        }
        p->text_b = strdup(dsg_str(n, "outputs"));
        for (char *s = p->text_b; *s && p->count_b < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                int tp = (int)strtol(part[2], NULL, 10);
                p->u.node_card.outputs[p->count_b++] = (dsg_node_pin){ (int)strtol(part[0], NULL, 10), part[1], tp > 0 ? tp : 0 };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_BOARD: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "links"));
        for (char *s = p->text_a; *s && p->count_a < 32;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[8];
                dsg_split_bars(line, part, 8);
                cui_board_path bp = CUI_BOARD_CURVE;
                if (dsg_eqi(part[4], "straight")) bp = CUI_BOARD_STRAIGHT;
                else if (dsg_eqi(part[4], "elbow")) bp = CUI_BOARD_ELBOW;
                cui_board_dash bd = CUI_BOARD_SOLID;
                if (dsg_eqi(part[5], "dashed")) bd = CUI_BOARD_DASHED;
                else if (dsg_eqi(part[5], "dotted")) bd = CUI_BOARD_DOTTED;
                cui_board_cap bc = CUI_BOARD_CAP_NONE;
                if (dsg_eqi(part[6], "arrow")) bc = CUI_BOARD_CAP_ARROW;
                else if (dsg_eqi(part[6], "dot")) bc = CUI_BOARD_CAP_DOT;
                p->u.board.links[p->count_a++] = (dsg_board_link_rec){
                    .id = (int)strtol(part[0], NULL, 10), .from = (int)strtol(part[1], NULL, 10), .to = (int)strtol(part[2], NULL, 10),
                    .label = *part[3] ? part[3] : NULL, .path = bp, .dash = bd, .end_cap = bc, .tone = dsg_tone_by_name(part[7])
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_BOARD_ITEM: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->u.board_item.rect = (cui_rect){ dsg_num(n, "x", 40), dsg_num(n, "y", 40), dsg_num(n, "w", 180), dsg_num(n, "h", 0) };
        break;
    }
    case DSG_FORMAT_BAR: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        cui_format_align al = CUI_FORMAT_ALIGN_LEFT;
        const char *as = dsg_str(n, "align");
        if (strcmp(as, "center") == 0) al = CUI_FORMAT_ALIGN_CENTER;
        else if (strcmp(as, "right") == 0) al = CUI_FORMAT_ALIGN_RIGHT;
        else if (strcmp(as, "justify") == 0) al = CUI_FORMAT_ALIGN_JUSTIFY;
        cui_format_list li = CUI_FORMAT_LIST_NONE;
        const char *ls = dsg_str(n, "list");
        if (strcmp(ls, "bullets") == 0) li = CUI_FORMAT_LIST_BULLETS;
        else if (strcmp(ls, "numbers") == 0) li = CUI_FORMAT_LIST_NUMBERS;
        else if (strcmp(ls, "checks") == 0) li = CUI_FORMAT_LIST_CHECKS;
        p->u.fmt_bar.fmt = (cui_text_format){
            .color = dsg_tone_by_name(dsg_str(n, "color")),
            .bold = dsg_flag(n, "bold"), .underline = dsg_flag(n, "underline"), .link = dsg_flag(n, "link"),
            .style = (int)dsg_num(n, "style", 0), .size = dsg_num(n, "size", 16),
            .align = al, .list = li
        };
        break;
    }
    case DSG_SELECTION_BAR: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "actions"));
        for (char *s = p->text_a; *s && p->count_a < 8;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[3];
                dsg_split_bars(line, part, 3);
                p->u.sel_bar.acts[p->count_a++] = (cui_selection_action){
                    .icon = *part[0] ? dsg_find_icon(part[0]) : NULL, .label = part[1], .tone = dsg_tone_by_name(part[2])
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_LIVE_CURSORS: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "users"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[6];
                dsg_split_bars(line, part, 6);
                p->u.live.users[p->count_a++] = (cui_live_user){
                    .name = part[0], .tone = dsg_tone_by_name(part[1]),
                    .x = strtof(part[2], NULL), .y = strtof(part[3], NULL),
                    .says = *part[4] ? part[4] : NULL,
                    .away = dsg_eqi(part[5], "true") || strcmp(part[5], "1") == 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_PRESENCE_PILL: {
        dsg_p6_data *p = dsg_alloc_p6(n);
        p->text_a = strdup(dsg_str(n, "users"));
        for (char *s = p->text_a; *s && p->count_a < 16;) {
            char *nl = strchr(s, '\n');
            if (nl) *nl = 0;
            char *line = dsg_trim(s);
            if (*line) {
                char *part[4];
                dsg_split_bars(line, part, 4);
                p->u.live.users[p->count_a++] = (cui_live_user){
                    .name = part[0], .tone = dsg_tone_by_name(part[1]),
                    .speaking = dsg_eqi(part[2], "true") || strcmp(part[2], "1") == 0,
                    .away = dsg_eqi(part[3], "true") || strcmp(part[3], "1") == 0
                };
            }
            if (!nl) break;
            s = nl + 1;
        }
        break;
    }
    case DSG_CANVAS_CONTROLS:
        dsg_alloc_p6(n);
        break;
    default: break;
    }
}

/* Sets the live values from the document, after it was sent in. */
DSG_EXPORT(dsg_commit) void dsg_commit(void) {
    for (int i = 0; i < dsg_node_count; i++) {
        dsg_node *n = &dsg_nodes[i];
        n->on = dsg_flag(n, "value");
        n->value = (n->kind == DSG_RANGE_SLIDER || n->kind == DSG_HISTOGRAM_SLIDER) ? dsg_num(n, "low", 0) : dsg_num(n, "value", 0);
        n->high = dsg_num(n, "high", 0);
        n->index = n->kind == DSG_TOAST ? 0
                 : (int)dsg_num(n, "value", n->kind == DSG_TABLE || n->kind == DSG_DATA_GRID || n->kind == DSG_PATH_BAR || n->kind == DSG_TREE_TABLE || n->kind == DSG_TREEMAP || n->kind == DSG_EVENT_TRACK || n->kind == DSG_DIFF_VIEW ? -1 : 0);
        if (n->kind == DSG_TABLE || n->kind == DSG_DATA_GRID) dsg_parse_table(n);
        if (n->kind == DSG_TREE_TABLE) dsg_parse_tree_table(n);
        if (n->kind == DSG_LINE_CHART || n->kind == DSG_BAR_CHART || n->kind == DSG_DOT_CHART) dsg_parse_chart_series(n, 0);
        if (n->kind == DSG_RADAR_CHART) {
            char *tmp = NULL;
            const char *axes[16];
            int na = dsg_parse_csv(&tmp, dsg_str(n, "axes"), axes, 16);
            free(tmp);
            dsg_parse_chart_series(n, na);
        }
        if (n->kind == DSG_DONUT_CHART || n->kind == DSG_TREEMAP || n->kind == DSG_FUNNEL ||
            n->kind == DSG_SPLIT_BAR || n->kind == DSG_WAFFLE || n->kind == DSG_BAR_LIST || n->kind == DSG_ACTIVITY_RINGS) dsg_parse_viz(n);
        if (n->kind == DSG_SPARKLINE) dsg_parse_chart_floats(n, 64);
        if (n->kind == DSG_CALENDAR_HEATMAP) dsg_parse_chart_floats(n, 366);
        if (n->kind == DSG_EVENT_TRACK) dsg_parse_chart_floats(n, 32);
        if (n->kind == DSG_HISTOGRAM_SLIDER) {
            dsg_chart_data *cd = dsg_alloc_chart(n);
            cd->floats = calloc(64, sizeof(float));
            cd->float_count = dsg_parse_floats_str(dsg_str(n, "bins"), cd->floats, 64);
        }
        if (n->kind == DSG_LEVEL_METER) {
            dsg_chart_data *cd = dsg_alloc_chart(n);
            cd->floats = calloc(8, sizeof(float));
            cd->float_count = dsg_parse_floats_str(dsg_str(n, "levels"), cd->floats, 8);
        }
        if (n->kind == DSG_HEATMAP) dsg_parse_heatmap(n);
        if (n->kind == DSG_SANKEY) dsg_parse_sankey(n);
        if (n->kind == DSG_SCATTER_CHART) dsg_parse_scatter(n);
        if (n->kind == DSG_CANDLESTICK) dsg_parse_candles(n);
        if (n->kind == DSG_REACTIONS) dsg_parse_reactions(n);
        if (n->kind == DSG_SPEED_DIAL) dsg_parse_speed_actions(n);
        if (n->kind == DSG_SWIPE_ITEM) dsg_parse_swipe(n);
        if (n->kind == DSG_CHECKLIST) dsg_parse_checklist(n);
        if (n->kind == DSG_PRESENCE) dsg_parse_presence(n);
        if (n->kind == DSG_TICKER) dsg_parse_ticker(n);
        if (n->kind == DSG_PALETTE_STRIP) dsg_parse_palette(n);
        if (n->kind == DSG_CODE_EDITOR) {
            dsg_more_data *m = dsg_alloc_more(n);
            m->code_buf = calloc(4096, 1);
            snprintf(m->code_buf, 4096, "%s", dsg_str(n, "value"));
        }
        if (n->kind == DSG_COMMENT) {
            n->index = (int)dsg_num(n, "likes", 0);
            n->on = dsg_flag(n, "liked");
        }
        if (n->kind == DSG_AGENT_PLAN) dsg_parse_plan_steps(n);
        if (n->kind == DSG_SOURCE_LIST) dsg_parse_sources(n);
        if (n->kind == DSG_PROMPT_SUGGESTIONS) dsg_parse_prompts(n);
        if (n->kind == DSG_MODEL_PICKER) dsg_parse_models(n);
        if (n->kind == DSG_CONTEXT_METER) {
            dsg_chart_data *cd = dsg_alloc_chart(n);
            cd->text_a = strdup(dsg_str(n, "parts"));
            for (char *s = cd->text_a; *s && cd->viz_count < 32;) {
                char *nl = strchr(s, '\n');
                if (nl) *nl = 0;
                char *line = dsg_trim(s);
                if (*line) {
                    char *part[3] = { "", "", "" };
                    for (int k = 0; k < 3 && line; k++) {
                        char *bar = k < 2 ? strchr(line, '|') : NULL;
                        if (bar) *bar = 0;
                        part[k] = dsg_trim(line);
                        line = bar ? bar + 1 : NULL;
                    }
                    cd->viz[cd->viz_count++] = (cui_viz_item){
                        .label = part[0],
                        .value = *part[1] ? strtof(part[1], NULL) : 0,
                        .color = dsg_color_by_name(part[2])
                    };
                }
                if (!nl) break;
                s = nl + 1;
            }
        }
        if (n->kind == DSG_VOICE_WAVE || n->kind == DSG_VOICE_NOTE || n->kind == DSG_VOICE_SESSION) {
            dsg_chart_data *cd = dsg_alloc_chart(n);
            cd->floats = calloc(128, sizeof(float));
            cd->float_count = dsg_parse_floats_str(dsg_str(n, "levels"), cd->floats, 128);
            if (n->kind == DSG_VOICE_NOTE) {
                dsg_p5_data *p5 = dsg_alloc_p5(n);
                p5->voice_note = (cui_voice_note){
                    .levels = cd->floats, .count = cd->float_count,
                    .position = dsg_num(n, "position", 0), .duration = dsg_num(n, "duration", 15), .speed = 1.0f
                };
            }
        }
        if (n->kind == DSG_WAVEFORM) {
            dsg_chart_data *cd = dsg_alloc_chart(n);
            cd->floats = calloc(128, sizeof(float));
            cd->float_count = dsg_parse_floats_str(dsg_str(n, "peaks"), cd->floats, 128);
        }
        if (n->kind == DSG_WEEK_CALENDAR) dsg_parse_week_events(n);
        if (n->kind == DSG_MONTH_CALENDAR) dsg_parse_month_events(n);
        if (n->kind == DSG_GANTT) dsg_parse_gantt_tasks(n);
        if (n->kind == DSG_NOW_PLAYING) {
            dsg_p5_data *p5 = dsg_alloc_p5(n);
            p5->now_playing = (cui_now_playing){
                .title = dsg_str(n, "title"), .artist = dsg_str(n, "artist"),
                .art_color = dsg_color_by_name(dsg_get(n, "art_color")),
                .position = dsg_num(n, "position", 0), .duration = dsg_num(n, "duration", 180),
                .playing = dsg_flag(n, "playing")
            };
        }
        if (n->kind == DSG_IMAGE_COMPARE) n->value = dsg_num(n, "value", 0.5f);
        if (n->kind == DSG_IMAGE_VIEWER || n->kind == DSG_CROPPER) dsg_alloc_p5(n);
        const char *v = dsg_get(n, "value");
        n->number = v && *v ? strtod(v, NULL) : 0;
        n->date = dsg_parse_date(v);
        if (n->kind == DSG_MONTH_CALENDAR) {
            n->date = dsg_parse_date(dsg_get(n, "month"));
            if (!n->date.year) n->date = (cui_date){ 2026, 11, 1 };
        }
        snprintf(n->text, sizeof n->text, "%s", dsg_holds_text(n->kind) && n->kind != DSG_OTP ? dsg_str(n, "value") : "");
        if (n->kind == DSG_OTP) {   /* printable ASCII, at most one character per box: media/codegen.js otpInit */
            int len = dsg_otp_length(n), k = 0;
            for (const char *c = dsg_str(n, "value"); *c && k < len; c++) if (*c >= 0x20 && *c < 0x7f) n->text[k++] = *c;
            n->text[k] = 0;
        }
        n->color = dsg_parse_hex(v);
        if (n->kind == DSG_RADIO_CARDS) dsg_parse_choices(n);
        if (n->kind == DSG_COMMAND_PALETTE) dsg_parse_commands(n);
        if (n->kind == DSG_PATTERN_METER) dsg_parse_meter_parts(n);
        if (n->kind == DSG_TOOLBAR_RADIO) dsg_parse_radio_icons(n);
        if (n->kind == DSG_DOC_TABS) dsg_parse_doc_tabs(n);
        if (n->kind == DSG_TAB_BAR) dsg_parse_tab_bar(n);
        if (n->kind == DSG_FILTER_BAR) dsg_parse_filters(n);
        if (n->kind == DSG_REORDER_LIST) {
            int count = 0;
            for (int c = n->first; c >= 0 && count < DSG_MAX_ITEMS; c = dsg_nodes[c].next) n->order[count] = count, count++;
            n->order_count = count;
        }
        if (n->kind == DSG_METRIC) dsg_parse_spark(n);
        if (n->kind == DSG_TOGGLE_GROUP || n->kind == DSG_MULTI_SELECT) dsg_parse_flags(n);
        if (n->kind == DSG_TOGGLE_GROUP || n->kind == DSG_MULTI_SELECT || n->kind == DSG_SPLIT_BUTTON) dsg_parse_icons(n);
        if (n->kind == DSG_STEP_SLIDER) n->label_count = dsg_split_lines(&n->labels_text, dsg_str(n, "labels"), n->labels);
        if (n->kind == DSG_STATUS_BUTTON || n->kind == DSG_STATUS_SPINNER) n->index = dsg_enum(n, "value", dsg_work_names, 4);
        dsg_parse_time(v, &n->hour, &n->minute);
        n->range.start = dsg_parse_date(dsg_get(n, "start"));
        n->range.end = dsg_parse_date(dsg_get(n, "end"));
        memset(&n->combo, 0, sizeof n->combo);
        n->seed = dsg_parse_seed(v);
        n->locked = dsg_flag(n, "locked");
        if (n->kind == DSG_REQUEST_BAR) {
            snprintf(n->text, sizeof n->text, "%s", dsg_str(n, "url"));
            static const char *const http_m[] = { "get", "post", "put", "patch", "delete", "head", "options" };
            n->index = dsg_enum(n, "method", http_m, 7);
        }
        dsg_commit_p6(n);
    }
}

/* ---------------------------------------------------------------- building */

static const char *const dsg_align_names[] = { "", "start", "center", "end", "stretch" };
static const char *const dsg_justify_names[] = { "start", "center", "end", "between", "around" };
static const char *const dsg_variant_names[] = { "default", "secondary", "primary", "outline", "ghost", "danger", "link" };
static const char *const dsg_control_size_names[] = { "md", "sm", "lg" };
static const char *const dsg_tone_names[] = { "neutral", "info", "success", "warning", "danger", "violet", "teal", "rose", "accent" };
static const char *const dsg_tabs_variant_names[] = { "underline", "pill" };
static const char *const dsg_dir_names[] = { "column", "row" };
static const char *const dsg_spinner_names[] = { "arc", "comet", "dot_matrix", "fill_drain", "radar", "ripple", "upload", "download",
                                                 "transfer", "orbit", "bounce", "scan", "pulse", "spiral", "plasma" };
static const cui_spinner_style dsg_spinner_styles[] = { CUI_SPINNER_ARC, CUI_SPINNER_COMET, CUI_SPINNER_DOT_MATRIX, CUI_SPINNER_FILL_DRAIN,
                                                        CUI_SPINNER_RADAR, CUI_SPINNER_RIPPLE, CUI_SPINNER_UPLOAD, CUI_SPINNER_DOWNLOAD,
                                                        CUI_SPINNER_TRANSFER, CUI_SPINNER_ORBIT, CUI_SPINNER_BOUNCE, CUI_SPINNER_SCAN,
                                                        CUI_SPINNER_PULSE, CUI_SPINNER_SPIRAL, CUI_SPINNER_PLASMA };
static const char *const dsg_status_names[] = { "", "online", "busy", "away", "offline" };
static const char *const dsg_tag_status_names[] = { "pending", "in_progress", "submitted", "in_review", "success", "failed", "expired", "custom" };
static const char *const dsg_loader_names[] = { "dots", "bars", "pulse", "orbit", "grid" };
static const char *const dsg_track_names[] = { "hue", "temperature", "opacity" };
static const char *const dsg_placement_names[] = { "bottom_start", "bottom", "bottom_end", "top_start", "top", "top_end", "right_start", "left_start", "right", "left" };
static const char *const dsg_toolbar_style_names[] = { "plain", "grouped", "floating" };
static const char *const dsg_axis_units_names[] = { "number", "hours" };
static const char *const dsg_diff_mode_names[] = { "split", "inline" };
static const char *const dsg_text_align_names[] = { "start", "center", "right", "left", "end" };
static const char *const dsg_task_status_names[] = { "pending", "running", "done", "failed", "skipped" };
static const char *const dsg_voice_state_names[] = { "idle", "listening", "thinking", "speaking", "muted" };
static const char *const dsg_voice_owner_names[] = { "you", "reply" };
static const char *const dsg_timeline_ruler_names[] = { "frames", "seconds", "timecode" };
#define DSG_ENUM(n, key, names) dsg_enum((n), (key), (names), (int)(sizeof(names) / sizeof(names[0])))

/* A theme color by its name in media/components.js; zero (the component's default) for none. */
static cui_color dsg_color(const dsg_node *n, const char *key) { return dsg_color_by_name(dsg_get(n, key)); }

static void dsg_event(int i) {
    if (dsg_event_count < DSG_MAX_EVENTS) dsg_events[dsg_event_count++] = i;
}

/* A button's "opens" and "closes": the state field/id of a dialog, sheet, command palette, file picker, veil, toast or popover. */
static void dsg_open_by_field(const dsg_node *n, const char *key, bool open) {
    const char *field = dsg_opt(n, key);
    if (!field) return;
    for (int k = 0; k < dsg_node_count; k++) {
        dsg_kind kind = dsg_nodes[k].kind;
        if (strcmp(dsg_str(&dsg_nodes[k], "bind"), field) != 0) continue;
        if (kind == DSG_DIALOG || kind == DSG_SHEET || kind == DSG_COMMAND_PALETTE || kind == DSG_TOAST || kind == DSG_FILE_PICKER || kind == DSG_VEIL)
            dsg_nodes[k].on = open;
        else if ((kind == DSG_POPOVER || kind == DSG_CONFIRM_POPOVER) && dsg_last_ui) {
            if (open) cui_popover_open(dsg_last_ui, field);
            else cui_popover_close(dsg_last_ui, field);
        }
    }
}
static void dsg_clicked(int i) {
    dsg_open_by_field(&dsg_nodes[i], "opens", true);
    dsg_open_by_field(&dsg_nodes[i], "closes", false);
    dsg_event(i);
}

/* Is the designer's selection n or inside it? */
static bool dsg_selection_inside(const dsg_node *n) {
    for (int k = dsg_selected; k >= 0 && k < dsg_node_count; k = dsg_nodes[k].parent)
        if (&dsg_nodes[k] == n) return true;
    return false;
}

/* The controls with a state need an id; the generated code uses the same one. */
static const char *dsg_id(const dsg_node *n) { return dsg_str(n, "bind"); }

static void dsg_build_node(cui_ctx *ui, int i);
static void dsg_build_children(cui_ctx *ui, const dsg_node *n) {
    for (int c = n->first; c >= 0; c = dsg_nodes[c].next) dsg_build_node(ui, c);
}

static cui_box dsg_box_opts(const dsg_node *n) {
    cui_box b = { 0 };
    b.width = dsg_size(n, "width");
    b.height = dsg_size(n, "height");
    b.pad = dsg_num(n, "pad", 0);
    b.gap = dsg_num(n, "gap", 0);
    b.align = (cui_align)DSG_ENUM(n, "align", dsg_align_names);
    b.justify = (cui_justify)DSG_ENUM(n, "justify", dsg_justify_names);
    b.wrap = dsg_flag(n, "wrap");
    b.bg = dsg_color(n, "bg");
    b.border = dsg_num(n, "border", 0);
    b.radius = dsg_num(n, "radius", 0);
    if (n->kind == DSG_GRID) {
        b.dir = CUI_GRID;
        b.columns = (int)dsg_num(n, "columns", 0);
        b.min_column_width = dsg_num(n, "min_column_width", 0);
    }
    if (dsg_design_mode && n->first < 0) { b.min_width = 96; b.min_height = 40; }
    return b;
}

/* An empty container in design mode: room to drop into. */
static void dsg_drop_room(cui_ctx *ui, const dsg_node *n) {
    if (dsg_design_mode && n->first < 0) cui_gap(ui, 40);
}

/* A dialog or sheet: open while its state says so, and in design mode also while
 * the selection is in it, so it can be edited. */
static void dsg_build_modal(cui_ctx *ui, dsg_node *n) {
    bool forced = true, was = n->on;
    bool *open = dsg_design_mode && dsg_selection_inside(n) ? &forced : &n->on;
    if (n->kind == DSG_DIALOG) {
        cui_dialog_opts o = { 0 };
        o.description = dsg_opt(n, "description");
        o.width = dsg_num(n, "width", 0);
        o.no_close_button = dsg_flag(n, "no_close_button");
        o.persistent = dsg_flag(n, "persistent");
        o.draggable = dsg_flag(n, "draggable");
        n->shown = cui_dialog_begin(ui, dsg_str(n, "title"), open, &o);
    } else {
        static const char *const sides[] = { "right", "left", "bottom", "top" };
        cui_sheet_opts o = { 0 };
        o.side = (cui_side)DSG_ENUM(n, "side", sides);
        o.size = dsg_num(n, "size", 0);
        o.description = dsg_opt(n, "description");
        n->shown = cui_sheet_begin(ui, dsg_str(n, "title"), open, &o);
    }
    if (n->shown) {
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        if (n->kind == DSG_DIALOG) cui_dialog_end(ui); else cui_sheet_end(ui);
    }
    if (n->on != was) dsg_event((int)(n - dsg_nodes));
}

static void dsg_build_container(cui_ctx *ui, dsg_node *n) {
    if (n->kind == DSG_DIALOG || n->kind == DSG_SHEET) { dsg_build_modal(ui, n); return; }
    if (n->kind == DSG_POPOVER) {
        cui_popover_opts o = { 0 };
        o.placement = (cui_placement)DSG_ENUM(n, "placement", dsg_placement_names);
        o.width = dsg_num(n, "width", 0);
        o.pad = dsg_num(n, "pad", 0);
        o.gap = dsg_num(n, "gap", 0);
        if (dsg_design_mode && dsg_selection_inside(n)) cui_popover_open(ui, dsg_id(n));
        n->shown = cui_popover_begin(ui, dsg_id(n), &o);
        if (n->shown) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_popover_end(ui);
        }
        return;
    }
    if (n->kind == DSG_HOVER_CARD) {
        cui_hover_card_opts o = { 0 };
        o.placement = (cui_placement)DSG_ENUM(n, "placement", dsg_placement_names);
        o.width = dsg_num(n, "width", 0);
        o.delay = dsg_num(n, "delay", 0);
        if (cui_hover_card_begin(ui, dsg_id(n), &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_hover_card_end(ui);
        }
        return;
    }
    if (n->kind == DSG_MENU) {
        cui_menu_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.variant = (cui_button_variant)DSG_ENUM(n, "variant", dsg_variant_names);
        o.placement = (cui_placement)DSG_ENUM(n, "placement", dsg_placement_names);
        o.width = dsg_num(n, "width", 0);
        o.icon_only = dsg_flag(n, "icon_only");
        if (cui_menu_begin(ui, dsg_str(n, "label"), &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_menu_end(ui);
        }
        return;
    }
    if (n->kind == DSG_CONTEXT_MENU) {
        if (cui_context_menu_begin(ui, dsg_id(n))) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_context_menu_end(ui);
        }
        return;
    }
    if (n->kind == DSG_TREE) {
        cui_tree_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.leaf = dsg_flag(n, "leaf");
        o.selected = dsg_flag(n, "selected");
        bool was = n->on;
        bool open = cui_tree_begin(ui, dsg_str(n, "label"), &n->on, &o);
        if (cui_tree_clicked(ui)) dsg_event((int)(n - dsg_nodes));
        if (open) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_tree_end(ui);
        }
        if (n->on != was) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_REORDER_LIST) {
        int kids[DSG_MAX_ITEMS], count = 0;
        for (int c = n->first; c >= 0 && count < DSG_MAX_ITEMS; c = dsg_nodes[c].next) kids[count++] = c;
        if (count == 0) { dsg_drop_room(ui, n); return; }
        if (n->order_count != count) { n->order_count = count; for (int k = 0; k < count; k++) n->order[k] = k; }
        cui_reorder_begin(ui, dsg_id(n), n->order, count);
        for (int pos = 0; pos < count; pos++) {
            int idx = n->order[pos];
            cui_reorder_item_begin(ui, pos);
            if (idx >= 0 && idx < count) dsg_build_node(ui, kids[idx]);
            cui_reorder_item_end(ui);
        }
        if (cui_reorder_end(ui)) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_TITLE_BAR) {
        cui_title_bar_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.title = dsg_opt(n, "title");
        o.no_border = dsg_flag(n, "no_border");
        o.no_window_buttons = dsg_flag(n, "no_window_buttons");
        cui_title_bar_begin(ui, dsg_id(n), &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_title_bar_end(ui);
        return;
    }
    if (n->kind == DSG_MENU_BAR) {
        cui_menu_bar_opts o = { 0 };
        o.no_border = dsg_flag(n, "no_border");
        cui_menu_bar_begin(ui, dsg_id(n), &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_menu_bar_end(ui);
        return;
    }
    if (n->kind == DSG_MENU_BAR_MENU) {
        cui_menu_bar_menu_opts o = { 0 };
        o.width = dsg_num(n, "width", 0);
        o.disabled = dsg_flag(n, "disabled");
        if (cui_menu_bar_menu_begin(ui, dsg_str(n, "label"), &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_menu_bar_menu_end(ui);
        }
        return;
    }
    if (n->kind == DSG_TOOLBAR) {
        cui_toolbar_opts o = { 0 };
        o.no_border = dsg_flag(n, "no_border");
        o.style = (cui_toolbar_style)DSG_ENUM(n, "style", dsg_toolbar_style_names);
        cui_toolbar_begin(ui, dsg_id(n), &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_toolbar_end(ui);
        return;
    }
    if (n->kind == DSG_TOOLBAR_GROUP) {
        cui_toolbar_group_begin(ui);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_toolbar_group_end(ui);
        return;
    }
    if (n->kind == DSG_STATUS_BAR) {
        cui_status_bar_opts o = { 0 };
        o.no_border = dsg_flag(n, "no_border");
        cui_status_bar_begin(ui, dsg_id(n), &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_status_bar_end(ui);
        return;
    }
    if (n->kind == DSG_DOCK) {
        cui_dock_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.magnify = dsg_num(n, "magnify", 0);
        cui_dock_begin(ui, dsg_id(n), &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_dock_end(ui);
        return;
    }
    if (n->kind == DSG_DOCKSPACE) {
        cui_dockspace_opts o = { 0 };
        o.layout = dsg_opt(n, "layout");
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.min_panel_width = dsg_num(n, "min_panel_width", 0);
        o.min_panel_height = dsg_num(n, "min_panel_height", 0);
        o.shortcuts = dsg_flag(n, "shortcuts");
        cui_dockspace_begin_ex(ui, dsg_id(n), &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_dockspace_end(ui);
        return;
    }
    if (n->kind == DSG_DOCK_PANEL) {
        cui_dock_panel_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.dirty = dsg_flag(n, "dirty");
        bool was = n->on;
        if (cui_dock_panel_begin_ex(ui, dsg_str(n, "title"), &n->on, &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_dock_panel_end(ui);
        }
        if (n->on != was) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_USER_MENU) {
        cui_user_menu_opts o = { 0 };
        o.detail = dsg_opt(n, "detail");
        o.status = dsg_opt(n, "status");
        o.compact = dsg_flag(n, "compact");
        o.placement = (cui_placement)DSG_ENUM(n, "placement", dsg_placement_names);
        o.width = dsg_num(n, "width", 0);
        if (cui_user_menu_begin(ui, dsg_str(n, "name"), &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_user_menu_end(ui);
        }
        return;
    }
    if (n->kind == DSG_SWIPE_ITEM) {
        dsg_more_data *m = n->more;
        cui_swipe_item_begin(ui, dsg_id(n), m && m->count_a ? m->swipe_left : NULL, m ? m->count_a : 0,
                             m && m->count_b ? m->swipe_right : NULL, m ? m->count_b : 0);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        if (cui_swipe_item_end(ui) >= 0) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_SKELETON_GROUP) {
        cui_skeleton_group_opts o = { 0 };
        o.dither = dsg_flag(n, "dither");
        o.width = dsg_size(n, "width");
        o.gap = dsg_num(n, "gap", 0);
        cui_skeleton_group_begin_ex(ui, &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_skeleton_group_end(ui);
        return;
    }
    if (n->kind == DSG_SPOTLIGHT) {
        cui_spotlight_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.pad = dsg_num(n, "pad", 0);
        o.gap = dsg_num(n, "gap", 0);
        o.color = dsg_color(n, "color");
        o.beam = dsg_flag(n, "beam");
        cui_spotlight_begin(ui, dsg_id(n), &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_spotlight_end(ui);
        return;
    }
    if (n->kind == DSG_VEIL) {
        cui_veil_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.hint = dsg_opt(n, "hint");
        o.toggle = dsg_flag(n, "toggle");
        o.radius = dsg_num(n, "radius", 0);
        o.color = dsg_color(n, "color");
        o.width = dsg_size(n, "width");
        if (cui_veil_begin_ex(ui, dsg_id(n), &n->on, &o)) dsg_event((int)(n - dsg_nodes));
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_veil_end(ui);
        return;
    }
    if (n->kind == DSG_REASONING) {
        cui_reasoning_opts o = { 0 };
        o.thinking = dsg_flag(n, "thinking");
        o.seconds = dsg_num(n, "seconds", 0);
        o.title = dsg_opt(n, "title");
        if (cui_reasoning_begin(ui, dsg_id(n), &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_reasoning_end(ui);
        }
        return;
    }
    if (n->kind == DSG_KANBAN) {
        cui_kanban_begin(ui, dsg_id(n));
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_kanban_move mv;
        if (cui_kanban_end(ui, &mv)) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_KANBAN_COLUMN) {
        int count = 0;
        for (int c = n->first; c >= 0; c = dsg_nodes[c].next) count++;
        cui_kanban_column_opts o = { 0 };
        o.dot = dsg_color(n, "dot");
        o.limit = (int)dsg_num(n, "limit", 0);
        o.width = dsg_num(n, "width", 0);
        cui_kanban_column_begin_ex(ui, dsg_str(n, "title"), count, &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_kanban_column_end(ui);
        return;
    }
    if (n->kind == DSG_KANBAN_CARD) {
        if (cui_kanban_card_begin(ui, (int)dsg_num(n, "card_id", 1))) dsg_clicked((int)(n - dsg_nodes));
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_kanban_card_end(ui);
        return;
    }
    if (n->kind == DSG_CAROUSEL) {
        int count = 0;
        for (int c = n->first; c >= 0; c = dsg_nodes[c].next) count++;
        cui_carousel_opts o = { 0 };
        o.height = dsg_num(n, "height", 0);
        o.auto_advance = dsg_num(n, "auto_advance", 0);
        o.gap = dsg_num(n, "gap", 0);
        o.no_arrows = dsg_flag(n, "no_arrows");
        o.no_dots = dsg_flag(n, "no_dots");
        o.loop = dsg_flag(n, "loop");
        cui_carousel_begin(ui, dsg_id(n), count, &n->index, &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_carousel_end(ui);
        return;
    }
    if (n->kind == DSG_CAROUSEL_SLIDE) {
        cui_carousel_slide_begin(ui);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_carousel_slide_end(ui);
        return;
    }
    if (n->kind == DSG_CARD_STACK) {
        int count = 0;
        for (int c = n->first; c >= 0; c = dsg_nodes[c].next) count++;
        cui_card_stack_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.visible = (int)dsg_num(n, "visible", 0);
        cui_card_stack_begin(ui, dsg_id(n), count, &o);
        int k = 0;
        for (int c = n->first; c >= 0; c = dsg_nodes[c].next, k++) {
            cui_card_stack_item_begin(ui, k);
            dsg_build_node(ui, c);
            cui_card_stack_item_end(ui);
        }
        if (cui_card_stack_end(ui) != 0) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_INSPECTOR) {
        cui_inspector_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.label_width = dsg_num(n, "label_width", 0);
        if (cui_inspector_begin_ex(ui, dsg_id(n), &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_inspector_end(ui);
        }
        return;
    }
    if (n->kind == DSG_INSPECTOR_GROUP) {
        bool was = n->on;
        if (cui_inspector_group(ui, dsg_str(n, "title"), &n->on)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
        }
        if (n->on != was) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_NODE_EDITOR) {
        dsg_p6_data *p = n->p6;
        if (!p) return;
        cui_node_editor_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.min_zoom = dsg_num(n, "min_zoom", 0);
        o.max_zoom = dsg_num(n, "max_zoom", 0);
        o.no_grid = dsg_flag(n, "no_grid");
        o.minimap = dsg_flag(n, "minimap");
        if (cui_node_editor_begin_ex(ui, dsg_id(n), &p->u.node_ed.view, &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            for (int k = 0; k < p->count_a; k++) {
                dsg_node_link_rec *l = &p->u.node_ed.links[k];
                cui_node_link(ui, l->id, l->from, l->to);
            }
            cui_node_editor_end(ui);
        }
        return;
    }
    if (n->kind == DSG_NODE_CARD) {
        dsg_p6_data *p = n->p6;
        if (!p) return;
        cui_node_opts o = { 0 };
        o.width = dsg_num(n, "width", 0);
        o.icon = dsg_icon_glyph(n, "icon");
        cui_node_begin_ex(ui, (int)dsg_num(n, "node_id", 1), &p->u.node_card.x, &p->u.node_card.y, dsg_str(n, "title"), &o);
        for (int k = 0; k < p->count_a; k++) {
            cui_pin_opts po = { .type = p->u.node_card.inputs[k].type };
            cui_node_input_ex(ui, p->u.node_card.inputs[k].id, p->u.node_card.inputs[k].label, &po);
        }
        if (n->first >= 0) {
            cui_node_content_begin(ui);
            dsg_build_children(ui, n);
            cui_node_content_end(ui);
        }
        for (int k = 0; k < p->count_b; k++) {
            cui_pin_opts po = { .type = p->u.node_card.outputs[k].type };
            cui_node_output_ex(ui, p->u.node_card.outputs[k].id, p->u.node_card.outputs[k].label, &po);
        }
        cui_node_end(ui);
        return;
    }
    if (n->kind == DSG_BOARD) {
        dsg_p6_data *p = n->p6;
        if (!p) return;
        cui_board_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.snap = dsg_num(n, "snap", 0);
        o.no_grid = dsg_flag(n, "no_grid");
        o.minimap = dsg_flag(n, "minimap");
        o.drag_selects = dsg_flag(n, "drag_selects");
        o.read_only = dsg_flag(n, "read_only");
        o.no_connect = dsg_flag(n, "no_connect");
        if (cui_board_begin_ex(ui, dsg_id(n), &p->u.board.view, &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            for (int k = 0; k < p->count_a; k++) {
                dsg_board_link_rec *l = &p->u.board.links[k];
                cui_board_link_opts lo = { 0 };
                lo.path = l->path; lo.dash = l->dash; lo.end_cap = l->end_cap;
                lo.label = l->label; lo.tone = l->tone;
                cui_board_link_ex(ui, l->id, l->from, l->to, &lo);
            }
            cui_board_end(ui);
        }
        return;
    }
    if (n->kind == DSG_BOARD_ITEM) {
        dsg_p6_data *p = n->p6;
        if (!p) return;
        cui_board_item_opts o = { 0 };
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.pad = dsg_num(n, "pad", 0);
        o.radius = dsg_num(n, "radius", 0);
        o.fixed_size = dsg_flag(n, "fixed_size");
        o.locked = dsg_flag(n, "locked");
        if (cui_board_item_begin_ex(ui, (int)dsg_num(n, "item_id", 1), &p->u.board_item.rect, &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_board_item_end(ui);
        }
        return;
    }
    if (n->kind == DSG_DIALOG_FOOTER) {
        cui_dialog_footer_begin(ui);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_dialog_footer_end(ui);
        return;
    }
    if (n->kind == DSG_BUTTON_GROUP) {
        cui_button_group_begin(ui);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_button_group_end(ui);
        return;
    }
    if (n->kind == DSG_EXPANDABLE_CARD) {
        cui_expandable_card_opts o = { 0 };
        o.description = dsg_opt(n, "description");
        o.icon = dsg_icon_glyph(n, "icon");
        o.badge = dsg_opt(n, "badge");
        o.badge_tone = (cui_tone)DSG_ENUM(n, "badge_tone", dsg_tone_names);
        bool was = n->on;
        if (cui_expandable_card_begin(ui, dsg_str(n, "title"), &n->on, &o)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_expandable_card_end(ui);
        }
        if (n->on != was) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_SCROLL) {
        cui_scroll_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.pad = dsg_num(n, "pad", 0);
        o.gap = dsg_num(n, "gap", 0);
        o.fade_edges = dsg_flag(n, "fade_edges");
        cui_scroll_begin(ui, &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_scroll_end(ui);
        return;
    }
    if (n->kind == DSG_ACCORDION) {
        bool was = n->on;
        if (cui_accordion_begin(ui, dsg_str(n, "title"), &n->on)) {
            dsg_drop_room(ui, n);
            dsg_build_children(ui, n);
            cui_accordion_end(ui);
        }
        if (n->on != was) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_SPLIT) {
        cui_split_opts o = { 0 };
        o.vertical = dsg_flag(n, "vertical");
        o.min_first = dsg_num(n, "min_first", 0);
        o.min_second = dsg_num(n, "min_second", 0);
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        float was = n->value;
        cui_split_begin(ui, dsg_id(n), &n->value, &o);
        if (n->first >= 0) dsg_build_node(ui, n->first);
        else dsg_drop_room(ui, n);
        cui_split_next(ui);
        for (int c = n->first >= 0 ? dsg_nodes[n->first].next : -1; c >= 0; c = dsg_nodes[c].next) dsg_build_node(ui, c);
        cui_split_end(ui);
        if (n->value != was) dsg_event((int)(n - dsg_nodes));
        return;
    }
    if (n->kind == DSG_CARD) {
        cui_card_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.pad = dsg_num(n, "pad", 0);
        o.gap = dsg_num(n, "gap", 0);
        o.dir = DSG_ENUM(n, "dir", dsg_dir_names) ? CUI_ROW : CUI_COLUMN;
        o.align = (cui_align)DSG_ENUM(n, "align", dsg_align_names);
        o.muted = dsg_flag(n, "muted");
        o.hoverable = dsg_flag(n, "hoverable");
        if (dsg_design_mode && n->first < 0) o.min_width = 96;
        cui_card_begin(ui, &o);
        dsg_drop_room(ui, n);
        dsg_build_children(ui, n);
        cui_card_end(ui);
        return;
    }
    cui_box b = dsg_box_opts(n);
    if (n->kind == DSG_ROW) cui_row_begin(ui, &b);
    else if (n->kind == DSG_COLUMN) cui_column_begin(ui, &b);
    else cui_box_begin(ui, &b);
    dsg_build_children(ui, n);
    cui_box_end(ui);
}

/* The kinds from "More components" (docs/components-more.md). */
static void dsg_build_more(cui_ctx *ui, int i) {
    dsg_node *n = &dsg_nodes[i];
    switch (n->kind) {
    case DSG_EXPANDABLE_TEXT: {
        cui_expandable_text_opts o = { 0 };
        o.lines = (int)dsg_num(n, "lines", 0);
        cui_expandable_text_ex(ui, dsg_id(n), dsg_str(n, "text"), &o);
        break;
    }
    case DSG_SHIMMER_TEXT: {
        cui_text_fx_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.nowrap = dsg_flag(n, "nowrap");
        cui_shimmer_text_ex(ui, dsg_str(n, "text"), &o);
        break;
    }
    case DSG_GRADIENT_TEXT: {
        cui_gradient_text_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.animate = dsg_flag(n, "animate");
        cui_gradient_text_ex(ui, dsg_str(n, "text"), &o);
        break;
    }
    case DSG_SPLIT_BUTTON: {   /* 0 for the main part, 1 + i for menu item i */
        cui_split_button_opts o = { 0 };
        o.variant = (cui_button_variant)DSG_ENUM(n, "variant", dsg_variant_names);
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        o.icon = dsg_icon_glyph(n, "icon");
        o.item_icons = n->has_icons ? n->icons : NULL;
        o.disabled = dsg_flag(n, "disabled");
        int r = cui_split_button_ex(ui, dsg_str(n, "label"), n->items, n->item_count, &o);
        if (r >= 0) { n->index = r; dsg_clicked(i); }
        break;
    }
    case DSG_TOGGLE_GROUP: {
        cui_toggle_group_opts o = { 0 };
        o.icons = n->has_icons ? n->icons : NULL;
        o.exclusive = dsg_flag(n, "exclusive");
        o.icon_only = dsg_flag(n, "icon_only");
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        if (cui_toggle_group_ex(ui, dsg_id(n), n->items, n->item_count, n->flags, &o)) dsg_event(i);
        break;
    }
    case DSG_CONFIRM_BUTTON: {
        cui_confirm_opts o = { 0 };
        o.confirm_label = dsg_opt(n, "confirm_label");
        o.icon = dsg_icon_glyph(n, "icon");
        o.variant = (cui_button_variant)DSG_ENUM(n, "variant", dsg_variant_names);
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        o.timeout = dsg_num(n, "timeout", 0);
        if (cui_confirm_button_ex(ui, dsg_str(n, "label"), &o)) dsg_clicked(i);
        break;
    }
    case DSG_STATUS_BUTTON: {
        cui_status_button_opts o = { 0 };
        o.busy_label = dsg_opt(n, "busy_label");
        o.success_label = dsg_opt(n, "success_label");
        o.error_label = dsg_opt(n, "error_label");
        o.icon = dsg_icon_glyph(n, "icon");
        o.variant = (cui_button_variant)DSG_ENUM(n, "variant", dsg_variant_names);
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        if (cui_status_button_ex(ui, dsg_str(n, "label"), (cui_status)n->index, &o)) dsg_clicked(i);
        break;
    }
    case DSG_INLINE_EDIT: {
        cui_inline_edit_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.placeholder = dsg_opt(n, "placeholder");
        o.width = dsg_size(n, "width");
        if (cui_inline_edit_ex(ui, dsg_id(n), n->text, sizeof n->text, &o) & CUI_CHANGED) dsg_event(i);
        break;
    }
    case DSG_SCRUB: {
        cui_scrub_opts o = { 0 };
        o.step = dsg_num(n, "step", 0);
        o.format = dsg_opt(n, "format");
        o.suffix = dsg_opt(n, "suffix");
        o.icon = dsg_icon_glyph(n, "icon");
        o.width = dsg_size(n, "width");
        if (cui_scrub_ex(ui, dsg_str(n, "label"), &n->value, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o)) dsg_event(i);
        break;
    }
    case DSG_MONEY: {
        cui_money_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.symbol = dsg_opt(n, "symbol");
        o.code = dsg_opt(n, "code");
        o.decimals = (int)dsg_num(n, "decimals", 0);
        o.width = dsg_size(n, "width");
        o.hint = dsg_opt(n, "hint");
        if (cui_money_input_ex(ui, dsg_id(n), &n->number, &o)) dsg_event(i);
        break;
    }
    case DSG_SHORTCUT_RECORDER: {
        cui_shortcut_recorder_opts o = { 0 };
        o.placeholder = dsg_opt(n, "placeholder");
        o.width = dsg_size(n, "width");
        if (cui_shortcut_recorder_ex(ui, dsg_id(n), &n->combo, &o)) dsg_event(i);
        break;
    }
    case DSG_MULTI_SELECT: {
        cui_multi_select_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.placeholder = dsg_opt(n, "placeholder");
        o.icons = n->has_icons ? n->icons : NULL;
        o.searchable = dsg_flag(n, "searchable");
        o.max_chips = (int)dsg_num(n, "max_chips", 0);
        o.width = dsg_size(n, "width");
        if (cui_multi_select_ex(ui, dsg_id(n), n->items, n->item_count, n->flags, &o)) dsg_event(i);
        break;
    }
    case DSG_DATE_RANGE: {
        cui_date_range_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.placeholder = dsg_opt(n, "placeholder");
        o.width = dsg_size(n, "width");
        o.no_presets = dsg_flag(n, "no_presets");
        if (cui_date_range_picker_ex(ui, dsg_id(n), &n->range, &o)) dsg_event(i);
        break;
    }
    case DSG_TIME_PICKER: {
        cui_time_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.twelve_hour = dsg_flag(n, "twelve_hour");
        o.minute_step = (int)dsg_num(n, "minute_step", 0);
        o.width = dsg_size(n, "width");
        if (cui_time_picker_ex(ui, dsg_id(n), &n->hour, &n->minute, &o)) dsg_event(i);
        break;
    }
    case DSG_WHEEL_PICKER: {
        cui_wheel_opts o = { 0 };
        o.rows = (int)dsg_num(n, "rows", 0);
        o.width = dsg_size(n, "width");
        o.loop = dsg_flag(n, "loop");
        if (cui_wheel_picker_ex(ui, dsg_id(n), n->items, n->item_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_KNOB: {
        cui_knob_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.format = dsg_opt(n, "format");
        o.unit = dsg_opt(n, "unit");
        o.size = dsg_num(n, "size", 0);
        o.step = dsg_num(n, "step", 0);
        o.bipolar = dsg_flag(n, "bipolar");
        o.hide_value = dsg_flag(n, "hide_value");
        o.disabled = dsg_flag(n, "disabled");
        if (cui_knob_ex(ui, dsg_id(n), &n->value, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o)) dsg_event(i);
        break;
    }
    case DSG_FADER: {
        cui_fader_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.format = dsg_opt(n, "format");
        o.unit = dsg_opt(n, "unit");
        o.length = dsg_num(n, "length", 0);
        o.horizontal = dsg_flag(n, "horizontal");
        o.step = dsg_num(n, "step", 0);
        o.hide_value = dsg_flag(n, "hide_value");
        o.disabled = dsg_flag(n, "disabled");
        if (cui_fader_ex(ui, dsg_id(n), &n->value, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o)) dsg_event(i);
        break;
    }
    case DSG_RULER_SLIDER: {
        cui_ruler_opts o = { 0 };
        o.step = dsg_num(n, "step", 0);
        o.major_every = (int)dsg_num(n, "major_every", 0);
        o.format = dsg_opt(n, "format");
        o.unit = dsg_opt(n, "unit");
        o.width = dsg_size(n, "width");
        if (cui_ruler_slider_ex(ui, dsg_str(n, "label"), &n->value, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o)) dsg_event(i);
        break;
    }
    case DSG_RATIO_SLIDER: {
        cui_ratio_slider_opts o = { 0 };
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.height = dsg_num(n, "height", 0);
        o.width = dsg_size(n, "width");
        o.disabled = dsg_flag(n, "disabled");
        if (cui_ratio_slider_ex(ui, dsg_str(n, "first"), dsg_str(n, "second"), &n->value, &o)) dsg_event(i);
        break;
    }
    case DSG_STEP_SLIDER: {   /* the stop names only with one for every stop: it shows labels[value - min] */
        cui_step_slider_opts o = { 0 };
        int lo = (int)dsg_num(n, "min", 0), hi = (int)dsg_num(n, "max", 0);
        if (hi >= lo && n->label_count >= hi - lo + 1) o.labels = n->labels;
        o.format = dsg_opt(n, "format");
        o.disabled = dsg_flag(n, "disabled");
        if (cui_step_slider_ex(ui, dsg_str(n, "label"), &n->index, lo, hi, &o) & CUI_WELL_CHANGED) dsg_event(i);
        break;
    }
    case DSG_GRADIENT_SLIDER: {
        cui_gradient_slider_opts o = { 0 };
        o.track = (cui_gradient_track)DSG_ENUM(n, "track", dsg_track_names);
        o.step = dsg_num(n, "step", 0);
        o.format = dsg_opt(n, "format");
        o.swatch = dsg_flag(n, "swatch");
        o.disabled = dsg_flag(n, "disabled");
        if (cui_gradient_slider_ex(ui, dsg_str(n, "label"), &n->value, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o) & CUI_WELL_CHANGED) dsg_event(i);
        break;
    }
    case DSG_ASPECT_PICKER: {
        cui_aspect_picker_opts o = { 0 };
        o.custom = dsg_flag(n, "custom");
        o.base = (int)dsg_num(n, "base", 0);
        if (cui_aspect_picker_ex(ui, dsg_str(n, "label"), &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_SEED_FIELD: {
        cui_seed_field_opts o = { 0 };
        o.value = dsg_opt(n, "caption");
        if (cui_seed_field_ex(ui, dsg_str(n, "label"), &n->seed, &n->locked, &o) & CUI_WELL_CHANGED) dsg_event(i);
        break;
    }
    case DSG_BANNER: {   /* in design mode it shows even when its state says hidden, so it can be selected */
        cui_banner_opts o = { 0 };
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.icon = dsg_icon_glyph(n, "icon");
        o.action = dsg_opt(n, "action");
        o.dismissible = dsg_flag(n, "dismissible");
        bool forced = true;
        if (cui_banner_ex(ui, dsg_str(n, "text"), dsg_design_mode ? &forced : &n->on, &o)) dsg_clicked(i);
        break;
    }
    case DSG_COUNTDOWN: {
        cui_countdown_opts o = { 0 };
        o.hide_days = dsg_flag(n, "hide_days");
        o.compact = dsg_flag(n, "compact");
        const char *v = dsg_get(n, "seconds");
        cui_countdown_ex(ui, dsg_id(n), v && *v ? strtod(v, NULL) : 0, &o);
        break;
    }
    case DSG_STATUS_SPINNER: {
        cui_status_spinner_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.keep = dsg_flag(n, "keep");
        cui_status_spinner_ex(ui, dsg_id(n), (cui_status)n->index, &o);
        break;
    }
    case DSG_LOADER: {
        cui_loader_opts o = { 0 };
        o.style = (cui_loader_style)DSG_ENUM(n, "style", dsg_loader_names);
        o.size = dsg_num(n, "size", 0);
        o.color = dsg_color(n, "color");
        cui_loader_ex(ui, &o);
        break;
    }
    case DSG_STATUS_TAG: {
        cui_status_tag_opts o = { 0 };
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        o.removable = dsg_flag(n, "removable");
        o.icon = dsg_icon_glyph(n, "icon");
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        if (cui_status_tag_ex(ui, dsg_opt(n, "label"), (cui_tag_status)DSG_ENUM(n, "status", dsg_tag_status_names), &o)) dsg_clicked(i);
        break;
    }
    case DSG_COUNTER: {
        cui_counter_opts o = { 0 };
        o.format = dsg_opt(n, "format");
        o.size = dsg_num(n, "size", 0);
        o.group_thousands = dsg_flag(n, "group_thousands");
        cui_counter_ex(ui, dsg_id(n), n->number, &o);
        break;
    }
    case DSG_RADIAL_GAUGE: {
        cui_radial_gauge_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.unit = dsg_opt(n, "unit");
        o.format = dsg_opt(n, "format");
        o.detail = dsg_opt(n, "detail");
        o.size = dsg_num(n, "size", 0);
        o.sweep = dsg_num(n, "sweep", 0);
        cui_radial_gauge_ex(ui, dsg_id(n), dsg_num(n, "value", 0), dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o);
        break;
    }
    case DSG_READOUT: {
        cui_readout_opts o = { 0 };
        o.unit = dsg_opt(n, "unit");
        o.detail = dsg_opt(n, "detail");
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.accent = dsg_flag(n, "accent");
        o.width = dsg_size(n, "width");
        cui_readout_ex(ui, dsg_str(n, "label"), dsg_str(n, "value"), &o);
        break;
    }
    default: break;
    }
}

static void dsg_build_control(cui_ctx *ui, int i) {
    dsg_node *n = &dsg_nodes[i];
    switch (n->kind) {
    case DSG_HEADING: cui_heading(ui, dsg_str(n, "text"), (int)dsg_num(n, "level", 2)); break;
    case DSG_TEXT: {
        const char *style = dsg_str(n, "style"), *t = dsg_str(n, "text");
        if (strcmp(style, "label") == 0) cui_label(ui, t);
        else if (strcmp(style, "secondary") == 0) cui_secondary(ui, t);
        else if (strcmp(style, "muted") == 0) cui_muted(ui, t);
        else if (strcmp(style, "code") == 0) cui_code(ui, t);
        else cui_text(ui, t);
        break;
    }
    case DSG_LINK: if (cui_link(ui, dsg_str(n, "text"))) dsg_clicked(i); break;
    case DSG_KBD: cui_kbd(ui, dsg_str(n, "text")); break;
    case DSG_ICON: {
        const char *g = dsg_icon_glyph(n, "icon");
        cui_icon(ui, g ? g : CUI_ICON_STAR, dsg_num(n, "size", 0), dsg_color(n, "color"));
        break;
    }
    case DSG_BUTTON:
    case DSG_ICON_BUTTON: {
        cui_button_opts o = { 0 };
        o.variant = (cui_button_variant)DSG_ENUM(n, "variant", dsg_variant_names);
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        o.disabled = dsg_flag(n, "disabled");
        o.tooltip = dsg_opt(n, "tooltip");
        bool clicked;
        if (n->kind == DSG_BUTTON) {
            o.icon = dsg_icon_glyph(n, "icon");
            o.full_width = dsg_flag(n, "full_width");
            o.width = dsg_size(n, "width");
            clicked = cui_button_ex(ui, dsg_str(n, "label"), &o);
        } else {
            const char *g = dsg_icon_glyph(n, "icon");
            clicked = cui_icon_button_ex(ui, g ? g : CUI_ICON_PLUS, &o);
        }
        if (clicked) dsg_clicked(i);
        break;
    }
    case DSG_CHECKBOX:
    case DSG_SWITCH: {
        cui_check_opts o = { 0 };
        o.description = dsg_opt(n, "description");
        o.disabled = dsg_flag(n, "disabled");
        bool changed = n->kind == DSG_CHECKBOX ? cui_checkbox_ex(ui, dsg_str(n, "label"), &n->on, &o)
                                               : cui_switch_ex(ui, dsg_str(n, "label"), &n->on, &o);
        if (changed) dsg_event(i);
        break;
    }
    case DSG_SLIDER: {
        cui_slider_opts o = { 0 };
        o.step = dsg_num(n, "step", 0);
        o.show_value = dsg_flag(n, "show_value");
        o.disabled = dsg_flag(n, "disabled");
        o.width = dsg_size(n, "width");
        if (cui_slider_ex(ui, dsg_str(n, "label"), &n->value, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o)) dsg_event(i);
        break;
    }
    case DSG_INPUT:
    case DSG_TEXTAREA: {
        cui_input_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.placeholder = dsg_opt(n, "placeholder");
        o.hint = dsg_opt(n, "hint");
        o.disabled = dsg_flag(n, "disabled");
        o.width = dsg_size(n, "width");
        int r;
        if (n->kind == DSG_INPUT) {
            o.icon = dsg_icon_glyph(n, "icon");
            o.password = dsg_flag(n, "password");
            o.clearable = dsg_flag(n, "clearable");
            r = cui_input_ex(ui, dsg_id(n), n->text, sizeof n->text, &o);
            if (r & CUI_SUBMITTED) dsg_event(i);
        } else {
            o.height = dsg_num(n, "height", 0);
            r = cui_textarea_ex(ui, dsg_id(n), n->text, sizeof n->text, &o);
            if (r & CUI_CHANGED) dsg_event(i);
        }
        break;
    }
    case DSG_SELECT: {
        cui_select_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.placeholder = dsg_opt(n, "placeholder");
        o.searchable = dsg_flag(n, "searchable");
        o.disabled = dsg_flag(n, "disabled");
        o.width = dsg_size(n, "width");
        if (cui_select_ex(ui, dsg_id(n), n->items, n->item_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_SEGMENTED: {
        cui_segmented_opts o = { 0 };
        o.full_width = dsg_flag(n, "full_width");
        if (cui_segmented_ex(ui, dsg_id(n), n->items, n->item_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_TABS: {
        cui_tabs_opts o = { 0 };
        o.variant = (cui_tabs_variant)DSG_ENUM(n, "variant", dsg_tabs_variant_names);
        o.full_width = dsg_flag(n, "full_width");
        if (cui_tabs_ex(ui, dsg_id(n), n->items, n->item_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_RADIO_GROUP:
        if (cui_radio_group(ui, dsg_id(n), n->items, n->item_count, &n->index)) dsg_event(i);
        break;
    case DSG_SEARCH: {
        cui_input_opts o = { 0 };
        o.placeholder = dsg_opt(n, "placeholder");
        o.disabled = dsg_flag(n, "disabled");
        o.width = dsg_size(n, "width");
        if (cui_search_ex(ui, dsg_id(n), n->text, sizeof n->text, &o) & CUI_SUBMITTED) dsg_event(i);
        break;
    }
    case DSG_NUMBER: {
        cui_number_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.step = dsg_num(n, "step", 0);
        o.decimals = (int)dsg_num(n, "decimals", 0);
        o.suffix = dsg_opt(n, "suffix");
        o.disabled = dsg_flag(n, "disabled");
        o.width = dsg_size(n, "width");
        if (cui_number_ex(ui, dsg_id(n), &n->number, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o)) dsg_event(i);
        break;
    }
    case DSG_CHIP: {
        cui_chip_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.disabled = dsg_flag(n, "disabled");
        if (cui_chip_ex(ui, dsg_str(n, "label"), &n->on, &o)) dsg_event(i);
        break;
    }
    case DSG_RATING: if (cui_rating(ui, dsg_id(n), &n->index, (int)dsg_num(n, "max", 5))) dsg_event(i); break;
    case DSG_RANGE_SLIDER:
        if (cui_range_slider(ui, dsg_str(n, "label"), &n->value, &n->high, dsg_num(n, "min", 0), dsg_num(n, "max", 100))) dsg_event(i);
        break;
    case DSG_DATE_PICKER: {
        cui_date_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.placeholder = dsg_opt(n, "placeholder");
        o.width = dsg_size(n, "width");
        if (cui_date_picker_ex(ui, dsg_id(n), &n->date, &o)) dsg_event(i);
        break;
    }
    case DSG_NAV_SECTION: cui_nav_section(ui, dsg_str(n, "title")); break;
    case DSG_NAV_ITEM: {
        cui_nav_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.badge = dsg_opt(n, "badge");
        o.selected = dsg_flag(n, "selected");
        o.group = dsg_opt(n, "group");
        if (cui_nav_item_ex(ui, dsg_str(n, "label"), &o)) dsg_event(i);
        break;
    }
    case DSG_BREADCRUMB: if (cui_breadcrumb(ui, n->items, n->item_count) >= 0) dsg_event(i); break;
    case DSG_PAGINATION: if (cui_pagination(ui, dsg_id(n), &n->index, (int)dsg_num(n, "count", 1))) dsg_event(i); break;
    case DSG_STEPPER: cui_stepper(ui, n->items, n->item_count, (int)dsg_num(n, "current", 0)); break;
    case DSG_SPINNER: {
        cui_spinner_opts o = { 0 };
        o.style = dsg_spinner_styles[DSG_ENUM(n, "style", dsg_spinner_names)];
        o.color = dsg_color(n, "color");
        cui_spinner_ex(ui, dsg_num(n, "size", 0), &o);
        break;
    }
    case DSG_SKELETON: cui_skeleton(ui, dsg_size(n, "width"), dsg_num(n, "height", 0)); break;
    case DSG_EMPTY_STATE: {
        cui_empty_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.description = dsg_opt(n, "description");
        o.action = dsg_opt(n, "action");
        if (cui_empty_state_ex(ui, dsg_str(n, "title"), &o)) dsg_event(i);
        break;
    }
    case DSG_AVATAR: {
        cui_avatar_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        int st = DSG_ENUM(n, "status", dsg_status_names);
        o.status = st ? dsg_status_names[st] : NULL;
        o.square = dsg_flag(n, "square");
        cui_avatar_ex(ui, dsg_str(n, "name"), &o);
        break;
    }
    case DSG_LIST_ITEM: {
        cui_list_item_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.subtitle = dsg_opt(n, "subtitle");
        o.trailing = dsg_opt(n, "trailing");
        o.avatar = dsg_opt(n, "avatar");
        o.selected = dsg_flag(n, "selected");
        if (cui_list_item_ex(ui, dsg_str(n, "title"), &o)) dsg_event(i);
        break;
    }
    case DSG_TABLE: {
        if (!n->column_count) break;
        cui_table_opts o = { 0 };
        o.height = dsg_size(n, "height");
        o.striped = dsg_flag(n, "striped");
        o.compact = dsg_flag(n, "compact");
        o.selectable = dsg_flag(n, "selectable");
        if (cui_table_begin_ex(ui, dsg_id(n), n->table_columns, n->column_count, &o)) {
            for (int r = 0; r < n->row_count; r++) {
                if (cui_table_row(ui, n->index == r)) { n->index = r; dsg_event(i); }
                for (int c = 0; c < n->column_count; c++) cui_table_cell_text(ui, n->cells[r * n->column_count + c]);
            }
            cui_table_end(ui);
        }
        break;
    }
    case DSG_DATA_GRID: {
        if (!n->column_count) break;
        cui_grid_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.row_height = dsg_num(n, "row_height", 0);
        o.striped = dsg_flag(n, "striped");
        int first = 0, last = 0;
        if (cui_data_grid_begin_ex(ui, dsg_id(n), n->grid_columns, n->column_count, n->row_count, &first, &last, &o)) {
            for (int r = first; r < last; r++) {
                if (cui_data_grid_row(ui, r)) { n->index = r; dsg_event(i); }
                for (int c = 0; c < n->column_count; c++) cui_data_grid_cell_text(ui, n->cells[r * n->column_count + c]);
            }
            cui_data_grid_end(ui);
        }
        break;
    }
    case DSG_METER: cui_meter(ui, dsg_str(n, "label"), dsg_num(n, "used", 0), dsg_num(n, "total", 0), dsg_str(n, "unit")); break;
    case DSG_PROGRESS: {
        cui_progress_opts o = { 0 };
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.label = dsg_opt(n, "label");
        o.show_value = dsg_flag(n, "show_value");
        o.width = dsg_size(n, "width");
        cui_progress_ex(ui, dsg_num(n, "value", 0), &o);
        break;
    }
    case DSG_BADGE: {
        cui_badge_opts o = { 0 };
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.dot = dsg_flag(n, "dot");
        o.solid = dsg_flag(n, "solid");
        cui_badge_ex(ui, dsg_str(n, "text"), &o);
        break;
    }
    case DSG_ALERT: {
        cui_alert_opts o = { 0 };
        o.description = dsg_opt(n, "description");
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.icon = dsg_icon_glyph(n, "icon");
        cui_alert_ex(ui, dsg_str(n, "title"), &o);
        break;
    }
    case DSG_SEPARATOR: cui_separator(ui); break;
    case DSG_SPACER: cui_spacer(ui); break;
    case DSG_CALENDAR: if (cui_calendar(ui, dsg_id(n), &n->date)) dsg_event(i); break;
    case DSG_CONFIRM_POPOVER: {
        cui_confirm_popover_opts o = { 0 };
        o.title = dsg_opt(n, "title");
        o.description = dsg_opt(n, "description");
        o.confirm_label = dsg_opt(n, "confirm_label");
        o.cancel_label = dsg_opt(n, "cancel_label");
        o.danger = dsg_flag(n, "danger");
        o.placement = (cui_placement)DSG_ENUM(n, "placement", dsg_placement_names);
        if (cui_confirm_popover_ex(ui, dsg_id(n), &o)) dsg_clicked(i);
        break;
    }
    case DSG_MENU_ITEM: {
        cui_menu_item_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.shortcut = dsg_opt(n, "shortcut");
        o.danger = dsg_flag(n, "danger");
        o.disabled = dsg_flag(n, "disabled");
        o.checked = dsg_flag(n, "checked");
        if (cui_menu_item_ex(ui, dsg_str(n, "label"), &o)) dsg_clicked(i);
        break;
    }
    case DSG_MENU_LABEL: cui_menu_label(ui, dsg_str(n, "text")); break;
    case DSG_MENU_SEPARATOR: cui_menu_separator(ui); break;
    case DSG_TOOLTIP: cui_tooltip(ui, dsg_str(n, "text")); break;
    case DSG_COMMAND_PALETTE: {
        bool forced = true;
        bool *open = dsg_design_mode && dsg_selection_inside(n) ? &forced : &n->on;
        n->shown = *open;
        int r = cui_command_palette(ui, open, n->command_count ? n->commands : NULL, n->command_count);
        if (r >= 0) { n->index = r; dsg_clicked(i); }
        break;
    }
    case DSG_TOAST: {
        if (n->on) {
            cui_toast_opts o = { 0 };
            o.description = dsg_opt(n, "description");
            o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
            o.duration = dsg_num(n, "duration", 0);
            o.action = dsg_opt(n, "action");
            o.show_timer = dsg_flag(n, "show_timer");
            n->on = false;
            n->index = cui_toast_ex(ui, dsg_str(n, "title"), &o);
        }
        if (n->index && cui_toast_action_clicked(ui, n->index)) dsg_clicked(i);
        break;
    }
    case DSG_GAUGE: cui_gauge(ui, dsg_str(n, "label"), dsg_num(n, "value", 0), dsg_num(n, "size", 0)); break;
    case DSG_AVATAR_GROUP: cui_avatar_group(ui, n->items, n->item_count, (int)dsg_num(n, "max_visible", 0), dsg_num(n, "size", 0)); break;
    case DSG_IMAGE: {
        cui_image_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.radius = dsg_num(n, "radius", 0);
        o.tint = dsg_color(n, "tint");
        cui_image_ex(ui, 0, &o);
        break;
    }
    case DSG_PATTERN_METER: {
        cui_pattern_meter_opts o = { 0 };
        o.total = dsg_num(n, "total", 0);
        o.label = dsg_opt(n, "label");
        o.unit = dsg_opt(n, "unit");
        o.format = dsg_opt(n, "format");
        o.free_label = dsg_opt(n, "free_label");
        o.grayscale = dsg_flag(n, "grayscale");
        o.no_legend = dsg_flag(n, "no_legend");
        o.height = dsg_num(n, "height", 0);
        o.width = dsg_size(n, "width");
        cui_pattern_meter_ex(ui, dsg_id(n), n->meter_part_count ? n->meter_parts : NULL, n->meter_part_count, &o);
        break;
    }
    case DSG_PATH_BAR: {
        cui_path_bar_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.placeholder = dsg_opt(n, "placeholder");
        o.size = (cui_control_size)DSG_ENUM(n, "size", dsg_control_size_names);
        o.width = dsg_size(n, "width");
        o.no_edit = dsg_flag(n, "no_edit");
        cui_path_bar_result r = cui_path_bar_ex(ui, dsg_id(n), n->items, n->item_count, &o);
        if (r.clicked >= 0) { n->index = r.clicked; dsg_clicked(i); }
        break;
    }
    case DSG_TAB_BAR: {
        cui_tab_bar_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.labels_on_selected_only = dsg_flag(n, "labels_on_selected_only");
        if (cui_tab_bar_ex(ui, dsg_id(n), n->tab_count ? n->tab_bar_items : NULL, n->tab_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_TOOLBAR_BUTTON:
    case DSG_TOOLBAR_PRIMARY: {
        cui_tool_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.tooltip = dsg_opt(n, "tooltip");
        o.shortcut = dsg_opt(n, "shortcut");
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.disabled = dsg_flag(n, "disabled");
        o.flyout = dsg_flag(n, "flyout");
        bool hit = n->kind == DSG_TOOLBAR_PRIMARY
            ? cui_toolbar_primary_ex(ui, dsg_icon_glyph(n, "icon"), &o)
            : cui_toolbar_button_ex(ui, dsg_icon_glyph(n, "icon"), &o);
        if (hit) dsg_clicked(i);
        break;
    }
    case DSG_TOOLBAR_RADIO: {
        if (!n->icon_count) break;
        cui_toolbar_radio_opts o = { 0 };
        if (n->item_count >= n->icon_count) o.labels = n->items;
        if (cui_toolbar_radio_ex(ui, dsg_id(n), n->icons, n->icon_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_TOOLBAR_CYCLE: {
        cui_tool_opts o = { 0 };
        o.tooltip = dsg_opt(n, "tooltip");
        o.shortcut = dsg_opt(n, "shortcut");
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.disabled = dsg_flag(n, "disabled");
        if (cui_toolbar_cycle_ex(ui, dsg_id(n), n->items, n->item_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_TOOLBAR_SEPARATOR: cui_toolbar_separator(ui); break;
    case DSG_TOOLBAR_SPACER: cui_toolbar_spacer(ui); break;
    case DSG_DOC_TABS: {
        cui_doc_tabs_opts o = { 0 };
        o.shortcuts = dsg_flag(n, "shortcuts");
        o.no_close = dsg_flag(n, "no_close");
        o.no_reorder = dsg_flag(n, "no_reorder");
        cui_doc_tabs_result r = cui_doc_tabs_ex(ui, dsg_id(n), n->tab_count ? n->doc_tabs : NULL, n->tab_count, &n->index, &o);
        if (r.changed) dsg_event(i);
        break;
    }
    case DSG_STATUS_BAR_TEXT: {
        cui_status_item_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.tooltip = dsg_opt(n, "tooltip");
        o.disabled = dsg_flag(n, "disabled");
        cui_status_bar_text_ex(ui, dsg_str(n, "text"), &o);
        break;
    }
    case DSG_STATUS_BAR_ITEM: {
        cui_status_item_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.tooltip = dsg_opt(n, "tooltip");
        o.disabled = dsg_flag(n, "disabled");
        if (cui_status_bar_item_ex(ui, dsg_str(n, "label"), &o)) dsg_clicked(i);
        break;
    }
    case DSG_STATUS_BAR_PROGRESS: {
        cui_status_progress_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.indeterminate = dsg_flag(n, "indeterminate");
        o.width = dsg_num(n, "width", 0);
        cui_status_bar_progress_ex(ui, dsg_num(n, "value", 0), &o);
        break;
    }
    case DSG_STATUS_BAR_SPACER: cui_status_bar_spacer(ui); break;
    case DSG_DOCK_ITEM: {
        cui_dock_item_opts o = { 0 };
        o.color = dsg_color(n, "color");
        o.running = dsg_flag(n, "running");
        o.badge = (int)dsg_num(n, "badge", 0);
        const char *ic = dsg_icon_glyph(n, "icon");
        if (cui_dock_item_ex(ui, ic ? ic : CUI_ICON_TERMINAL, dsg_str(n, "label"), &o)) dsg_clicked(i);
        break;
    }
    case DSG_DOCK_SEPARATOR: cui_dock_separator(ui); break;
    case DSG_FILTER_BAR:
        if (n->filter_count && cui_filter_bar(ui, dsg_id(n), n->filter_fields, n->filter_count, n->filter_masks, n->text, sizeof n->text)) dsg_event(i);
        break;
    case DSG_TREE_TABLE: {
        if (!n->column_count || !n->tree_node_count) break;
        cui_tree_table_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.row_height = dsg_num(n, "row_height", 0);
        o.cursor = &n->index;
        o.guides = dsg_flag(n, "guides");
        o.draggable = dsg_flag(n, "draggable");
        cui_tree_table_begin_ex(ui, dsg_id(n), n->grid_columns, n->column_count, n->tree_nodes, n->tree_node_count, &o);
        for (int r; (r = cui_tree_table_row(ui)) >= 0;) {
            const char *ic = (n->tree_nodes[r].flags & CUI_TREE_HAS_CHILDREN) ? CUI_ICON_FOLDER : CUI_ICON_FILE;
            cui_tree_table_name(ui, n->cells[r * n->column_count], ic);
            for (int c = 1; c < n->column_count; c++) cui_data_grid_cell_text(ui, n->cells[r * n->column_count + c]);
        }
        cui_tree_table_events ev = cui_tree_table_end(ui);
        if (ev.activated >= 0) dsg_event(i);
        break;
    }
    case DSG_LINE_CHART:
    case DSG_BAR_CHART: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->series_count) break;
        cui_chart_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        if (cd->label_a_count) { o.labels = cd->labels_a; o.label_count = cd->label_a_count; }
        o.area = dsg_flag(n, "area");
        o.no_grid = dsg_flag(n, "no_grid");
        o.no_legend = dsg_flag(n, "no_legend");
        o.stacked = dsg_flag(n, "stacked");
        o.smooth = dsg_flag(n, "smooth");
        o.dither = dsg_flag(n, "dither");
        o.format = dsg_opt(n, "format");
        o.min = dsg_num(n, "min", 0);
        o.max = dsg_num(n, "max", 0);
        if (n->kind == DSG_LINE_CHART) cui_line_chart_ex(ui, dsg_id(n), cd->series, cd->series_count, &o);
        else cui_bar_chart_ex(ui, dsg_id(n), cd->series, cd->series_count, &o);
        break;
    }
    case DSG_DONUT_CHART: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->viz_count) break;
        cui_chart_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.no_legend = dsg_flag(n, "no_legend");
        o.format = dsg_opt(n, "format");
        cui_donut_chart_ex(ui, dsg_id(n), cd->floats, cd->labels_a, cd->viz_count, &o);
        break;
    }
    case DSG_SPARKLINE: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->float_count) break;
        cui_size w = dsg_size(n, "width");
        if (w.kind == CUI_SIZE_FIT) w = CUI_PX(120);
        cui_color col = dsg_color(n, "color");
        if (!col.a) col = CUI_COLOR_ACCENT;
        cui_sparkline(ui, cd->floats, cd->float_count, w, dsg_num(n, "height", 28), col);
        break;
    }
    case DSG_HEATMAP: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->rows || !cd->cols) break;
        cui_heatmap_opts o = { 0 };
        if (cd->label_a_count >= cd->rows) o.row_labels = cd->labels_a;
        if (cd->label_b_count >= cd->cols) o.col_labels = cd->labels_b;
        o.cell = dsg_num(n, "cell", 0);
        o.min = dsg_num(n, "min", 0);
        o.max = dsg_num(n, "max", 0);
        o.color = dsg_color(n, "color");
        o.format = dsg_opt(n, "format");
        o.width = dsg_size(n, "width");
        if (cui_heatmap_ex(ui, dsg_id(n), cd->floats, cd->rows, cd->cols, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_CALENDAR_HEATMAP: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->float_count) break;
        cui_date start = dsg_parse_date(dsg_get(n, "start"));
        if (!start.year) start = (cui_date){ 2026, 1, 1 };
        cui_calendar_heatmap_opts o = { 0 };
        o.cell = dsg_num(n, "cell", 0);
        o.color = dsg_color(n, "color");
        o.format = dsg_opt(n, "format");
        o.unit = dsg_opt(n, "unit");
        if (cui_calendar_heatmap_ex(ui, dsg_id(n), start, cd->floats, cd->float_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_TREEMAP: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->viz_count) break;
        cui_treemap_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.format = dsg_opt(n, "format");
        o.selected = &n->index;
        if (cui_treemap_ex(ui, dsg_id(n), cd->viz, cd->viz_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_RADAR_CHART: {
        dsg_chart_data *cd = n->chart;
        if (!cd || cd->label_a_count < 3 || !cd->series_count) break;
        cui_radar_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.max = dsg_num(n, "max", 0);
        o.format = dsg_opt(n, "format");
        o.no_legend = dsg_flag(n, "no_legend");
        if (cui_radar_chart_ex(ui, dsg_id(n), cd->series, cd->series_count, cd->labels_a, cd->label_a_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_FUNNEL: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->viz_count) break;
        cui_funnel_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.format = dsg_opt(n, "format");
        o.color = dsg_color(n, "color");
        if (cui_funnel_ex(ui, dsg_id(n), cd->viz, cd->viz_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_SPLIT_BAR: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->viz_count) break;
        cui_split_bar_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.format = dsg_opt(n, "format");
        o.no_legend = dsg_flag(n, "no_legend");
        if (cui_split_bar_ex(ui, dsg_id(n), cd->viz, cd->viz_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_WAFFLE: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->viz_count) break;
        cui_waffle_opts o = { 0 };
        o.cell = dsg_num(n, "cell", 0);
        o.columns = (int)dsg_num(n, "columns", 0);
        o.rows = (int)dsg_num(n, "rows", 0);
        o.format = dsg_opt(n, "format");
        if (cui_waffle_ex(ui, dsg_id(n), cd->viz, cd->viz_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_SANKEY: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->label_a_count || !cd->link_count) break;
        cui_sankey_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.format = dsg_opt(n, "format");
        o.node_width = dsg_num(n, "node_width", 0);
        if (cui_sankey_ex(ui, dsg_id(n), cd->labels_a, cd->label_a_count, cd->links, cd->link_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_BAR_LIST: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->viz_count) break;
        cui_bar_list_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.format = dsg_opt(n, "format");
        o.max_rows = (int)dsg_num(n, "max_rows", 0);
        o.keep_order = dsg_flag(n, "keep_order");
        o.color = dsg_color(n, "color");
        if (cui_bar_list_ex(ui, dsg_id(n), cd->viz, cd->viz_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_ACTIVITY_RINGS: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->viz_count) break;
        cui_rings_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.thickness = dsg_num(n, "thickness", 0);
        o.center = dsg_opt(n, "center");
        o.caption = dsg_opt(n, "caption");
        o.legend = dsg_flag(n, "legend");
        if (cui_activity_rings_ex(ui, dsg_id(n), cd->viz, cd->viz_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_SCATTER_CHART: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->series_count) break;
        cui_scatter_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.x_label = dsg_opt(n, "x_label");
        o.y_label = dsg_opt(n, "y_label");
        o.x_format = dsg_opt(n, "x_format");
        o.y_format = dsg_opt(n, "y_format");
        o.no_legend = dsg_flag(n, "no_legend");
        if (cui_scatter_chart_ex(ui, dsg_id(n), cd->scatter_series, cd->series_count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_CANDLESTICK: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->candle_count) break;
        cui_candlestick_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        if (cd->has_candle_labels) o.labels = cd->labels_a;
        o.format = dsg_opt(n, "format");
        o.no_volume = dsg_flag(n, "no_volume");
        o.ohlc = dsg_flag(n, "ohlc");
        o.up = dsg_color(n, "up");
        o.down = dsg_color(n, "down");
        cui_candlestick_ex(ui, dsg_id(n), cd->candles, cd->candle_count, &o);
        break;
    }
    case DSG_DOT_CHART: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->series_count || !cd->dot_count) break;
        cui_dot_chart_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.x_min = dsg_num(n, "x_min", 0);
        o.x_max = dsg_num(n, "x_max", 0);
        o.x_units = (cui_axis_units)DSG_ENUM(n, "x_units", dsg_axis_units_names);
        o.x_format = dsg_opt(n, "x_format");
        o.x_step = dsg_num(n, "x_step", 0);
        o.min = dsg_num(n, "min", 0);
        o.max = dsg_num(n, "max", 0);
        o.format = dsg_opt(n, "format");
        o.unit = dsg_opt(n, "unit");
        o.pitch = dsg_num(n, "pitch", 0);
        o.no_grid = dsg_flag(n, "no_grid");
        o.no_axis = dsg_flag(n, "no_axis");
        o.no_readout = dsg_flag(n, "no_readout");
        if (cui_dot_chart_ex(ui, dsg_id(n), cd->dot_series, cd->series_count, cd->dot_count, &o).clicked) dsg_event(i);
        break;
    }
    case DSG_EVENT_TRACK: {
        dsg_chart_data *cd = n->chart;
        if (!cd) break;
        cui_event_track_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.step = dsg_num(n, "step", 0);
        o.units = (cui_axis_units)DSG_ENUM(n, "units", dsg_axis_units_names);
        o.format = dsg_opt(n, "format");
        o.label_step = dsg_num(n, "label_step", 0);
        o.selected = &n->index;
        o.no_add = dsg_flag(n, "no_add");
        o.no_remove = dsg_flag(n, "no_remove");
        o.no_axis = dsg_flag(n, "no_axis");
        if (cui_event_track_ex(ui, dsg_id(n), cd->doubles, &cd->double_count, 32, dsg_num(n, "min", 0), dsg_num(n, "max", 24), &o).changed) dsg_event(i);
        break;
    }
    case DSG_THEME_SWITCHER:
        if (cui_theme_switcher(ui, &n->index, dsg_flag(n, "with_system"))) dsg_event(i);
        break;
    case DSG_THEME_TOGGLE:
        if (cui_theme_toggle(ui)) dsg_clicked(i);
        break;
    case DSG_REACTIONS: {
        dsg_more_data *m = n->more;
        if (m && m->count_a && cui_reactions(ui, dsg_id(n), m->reactions, m->count_a) >= 0) dsg_event(i);
        break;
    }
    case DSG_SPEED_DIAL: {
        dsg_more_data *m = n->more;
        if (!m || !m->count_a) break;
        cui_speed_dial_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.placement = (cui_placement)DSG_ENUM(n, "placement", dsg_placement_names);
        o.tooltip = dsg_opt(n, "tooltip");
        if (cui_speed_dial_ex(ui, dsg_id(n), m->speed_actions, m->count_a, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_CONTROL_TILE: {
        cui_tile_opts o = { 0 };
        o.icon = dsg_icon_glyph(n, "icon");
        o.detail = dsg_opt(n, "detail");
        o.color = dsg_color(n, "color");
        o.width = dsg_size(n, "width");
        o.wide = dsg_flag(n, "wide");
        if (cui_control_tile_ex(ui, dsg_str(n, "label"), &n->on, &o)) dsg_event(i);
        break;
    }
    case DSG_RANGE_CALENDAR:
        if (cui_range_calendar(ui, dsg_id(n), &n->range, (int)dsg_num(n, "months", 1))) dsg_event(i);
        break;
    case DSG_TIME_DIAL:
        if (cui_time_dial(ui, dsg_id(n), &n->hour, &n->minute, dsg_num(n, "size", 0))) dsg_event(i);
        break;
    case DSG_HISTOGRAM_SLIDER: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->float_count) break;
        cui_histogram_opts o = { 0 };
        o.height = dsg_num(n, "height", 0);
        o.format = dsg_opt(n, "format");
        if (cui_histogram_slider_ex(ui, dsg_str(n, "label"), cd->floats, cd->float_count, &n->value, &n->high, dsg_num(n, "min", 0), dsg_num(n, "max", 100), &o)) dsg_event(i);
        break;
    }
    case DSG_LEVEL_METER: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->float_count) break;
        cui_level_meter_opts o = { 0 };
        o.length = dsg_num(n, "length", 0);
        o.thickness = dsg_num(n, "thickness", 0);
        o.horizontal = dsg_flag(n, "horizontal");
        o.scale = dsg_flag(n, "scale");
        o.segmented = dsg_flag(n, "segmented");
        cui_level_meter_ex(ui, dsg_id(n), cd->floats, cd->float_count, &o);
        break;
    }
    case DSG_EMOJI_PICKER: {
        cui_emoji_picker_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.size = dsg_num(n, "size", 0);
        o.placeholder = dsg_opt(n, "placeholder");
        o.no_search = dsg_flag(n, "no_search");
        o.no_preview = dsg_flag(n, "no_preview");
        o.no_tone = dsg_flag(n, "no_tone");
        if (cui_emoji_picker_ex(ui, dsg_id(n), &o) != NULL) dsg_event(i);
        break;
    }
    case DSG_DROPZONE: {
        cui_dropzone_opts o = { 0 };
        o.title = dsg_opt(n, "title");
        o.description = dsg_opt(n, "description");
        o.icon = dsg_icon_glyph(n, "icon");
        o.accept = dsg_opt(n, "accept");
        o.height = dsg_num(n, "height", 0);
        o.width = dsg_size(n, "width");
        o.compact = dsg_flag(n, "compact");
        if (cui_dropzone_ex(ui, dsg_id(n), &o) != 0) dsg_event(i);
        break;
    }
    case DSG_AVATAR_UPLOAD: {
        cui_texture tex = 0;
        if (cui_avatar_upload(ui, dsg_id(n), dsg_str(n, "name"), &tex, dsg_num(n, "size", 0)) != 0) dsg_event(i);
        break;
    }
    case DSG_SIGNATURE_PAD: {
        cui_signature_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.placeholder = dsg_opt(n, "placeholder");
        o.ink = dsg_color(n, "ink");
        if (cui_signature_pad_ex(ui, dsg_id(n), &o)) dsg_event(i);
        break;
    }
    case DSG_CHECKLIST: {
        dsg_more_data *m = n->more;
        if (!m || !m->count_a) break;
        cui_checklist_opts o = { 0 };
        o.title = dsg_opt(n, "title");
        o.description = dsg_opt(n, "description");
        if (cui_checklist_ex(ui, dsg_id(n), m->check_steps, m->count_a, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_PALETTE_STRIP: {
        dsg_more_data *m = n->more;
        if (!m || !m->count_a) break;
        cui_palette_strip_opts o = { 0 };
        o.seed = &m->palette_seed;
        o.value = dsg_opt(n, "caption");
        o.no_shuffle = dsg_flag(n, "no_shuffle");
        o.height = dsg_num(n, "height", 0);
        o.plain = dsg_flag(n, "plain");
        if (cui_palette_strip_ex(ui, dsg_str(n, "label"), m->palette_colors, m->palette_locked, m->count_a, &o) != 0) dsg_event(i);
        break;
    }
    case DSG_OPTION_ACTION: {
        cui_option_action_opts o = { 0 };
        o.tooltip = dsg_opt(n, "tooltip");
        o.value = dsg_opt(n, "caption");
        o.plain = dsg_flag(n, "plain");
        const char *ic = dsg_icon_glyph(n, "icon");
        if (cui_option_action_ex(ui, dsg_str(n, "label"), n->items, n->item_count, &n->index, ic ? ic : CUI_ICON_DOWNLOAD, &o) & CUI_WELL_ACTION) dsg_event(i);
        break;
    }
    case DSG_CODE_BLOCK: {
        cui_code_opts o = { 0 };
        o.lang = dsg_opt(n, "lang");
        o.title = dsg_opt(n, "title");
        o.line_numbers = dsg_flag(n, "line_numbers");
        o.highlight_from = (int)dsg_num(n, "highlight_from", 0);
        o.highlight_to = (int)dsg_num(n, "highlight_to", 0);
        o.max_height = dsg_num(n, "max_height", 0);
        o.size = dsg_num(n, "size", 0);
        o.no_header = dsg_flag(n, "no_header");
        cui_code_block_ex(ui, dsg_id(n), dsg_str(n, "code"), &o);
        break;
    }
    case DSG_JSON_VIEW: {
        cui_json_opts o = { 0 };
        o.expand_depth = (int)dsg_num(n, "expand_depth", 0);
        o.max_height = dsg_num(n, "max_height", 0);
        cui_json_view_ex(ui, dsg_id(n), dsg_str(n, "json"), &o);
        break;
    }
    case DSG_MARKDOWN: {
        cui_markdown_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.fit_content = dsg_flag(n, "fit_content");
        o.size = dsg_num(n, "size", 0);
        o.color = dsg_color(n, "color");
        o.compact = dsg_flag(n, "compact");
        cui_markdown_ex(ui, dsg_id(n), dsg_str(n, "text"), &o);
        break;
    }
    case DSG_CODE_EDITOR: {
        dsg_more_data *m = n->more;
        if (!m || !m->code_buf) break;
        cui_code_editor_opts o = { 0 };
        o.lang = dsg_opt(n, "lang");
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.size = dsg_num(n, "size", 0);
        o.tab_size = (int)dsg_num(n, "tab_size", 0);
        o.read_only = dsg_flag(n, "read_only");
        o.no_line_numbers = dsg_flag(n, "no_line_numbers");
        o.placeholder = dsg_opt(n, "placeholder");
        if (cui_code_editor_ex(ui, dsg_id(n), m->code_buf, 4096, &o).changed) dsg_event(i);
        break;
    }
    case DSG_DIFF_VIEW: {
        cui_diff_opts o = { 0 };
        o.mode = (cui_diff_mode)DSG_ENUM(n, "mode", dsg_diff_mode_names);
        o.language = dsg_opt(n, "language");
        o.old_title = dsg_opt(n, "old_title");
        o.new_title = dsg_opt(n, "new_title");
        o.current = &n->index;
        o.no_fold = dsg_flag(n, "no_fold");
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        cui_diff_view_ex(ui, dsg_id(n), dsg_str(n, "old_text"), dsg_str(n, "new_text"), &o);
        break;
    }
    case DSG_PRESENCE: {
        dsg_more_data *m = n->more;
        if (m && m->count_a) cui_presence(ui, dsg_id(n), m->presence_users, m->count_a, (int)dsg_num(n, "max_visible", 0), dsg_num(n, "size", 0));
        break;
    }
    case DSG_TICKER: {
        dsg_more_data *m = n->more;
        if (!m || !m->count_a) break;
        cui_ticker_opts o = { 0 };
        o.speed = dsg_num(n, "speed", 0);
        o.height = dsg_num(n, "height", 0);
        cui_ticker_ex(ui, dsg_id(n), m->ticker_items, m->count_a, &o);
        break;
    }
    case DSG_DOT_DISPLAY: {
        cui_dot_display_opts o = { 0 };
        o.pitch = dsg_num(n, "pitch", 0);
        o.color = dsg_color(n, "color");
        o.accent = dsg_flag(n, "accent");
        o.no_dim = dsg_flag(n, "no_dim");
        o.marquee = dsg_flag(n, "marquee");
        o.align = (cui_text_align)DSG_ENUM(n, "align", dsg_text_align_names);
        o.width = dsg_size(n, "width");
        cui_dot_display_ex(ui, dsg_str(n, "text"), &o);
        break;
    }
    case DSG_NUMBER_ROLL:
    case DSG_TYPEWRITER:
    case DSG_TEXT_REVEAL:
    case DSG_WORD_ROTATE: {
        cui_text_fx_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.color = dsg_color(n, "color");
        o.speed = dsg_num(n, "speed", 0);
        o.delay = dsg_num(n, "delay", 0);
        o.caret = dsg_flag(n, "caret");
        if (n->kind == DSG_NUMBER_ROLL) cui_number_roll_ex(ui, dsg_id(n), dsg_str(n, "text"), &o);
        else if (n->kind == DSG_TYPEWRITER) cui_typewriter_ex(ui, dsg_id(n), dsg_str(n, "text"), &o);
        else if (n->kind == DSG_TEXT_REVEAL) cui_text_reveal_ex(ui, dsg_id(n), dsg_str(n, "text"), &o);
        else cui_word_rotate_ex(ui, dsg_id(n), n->items, n->item_count, dsg_num(n, "interval", 2), &o);
        break;
    }
    case DSG_CHAT_DIVIDER: cui_chat_divider(ui, dsg_str(n, "label")); break;
    case DSG_CHAT_MESSAGE: {
        cui_chat_opts o = { 0 };
        o.mine = dsg_flag(n, "mine");
        o.author = dsg_opt(n, "author");
        o.time = dsg_opt(n, "time");
        o.status = dsg_opt(n, "status");
        o.grouped = dsg_flag(n, "grouped");
        o.last_in_group = dsg_flag(n, "last_in_group");
        o.markdown = dsg_flag(n, "markdown");
        cui_chat_message_ex(ui, dsg_str(n, "text"), &o);
        break;
    }
    case DSG_TYPING_INDICATOR: cui_typing_indicator(ui, dsg_str(n, "name")); break;
    case DSG_COMMENT: {
        cui_comment_opts o = { 0 };
        o.time = dsg_opt(n, "time");
        o.depth = (int)dsg_num(n, "depth", 0);
        o.likes = &n->index;
        o.liked = &n->on;
        o.edited = dsg_flag(n, "edited");
        o.badge = dsg_opt(n, "badge");
        if (cui_comment_ex(ui, dsg_id(n), dsg_str(n, "author"), dsg_str(n, "text"), &o) != 0) dsg_event(i);
        break;
    }
    case DSG_TOOL_CALL: {
        cui_tool_call_opts o = { 0 };
        o.status = (cui_task_status)DSG_ENUM(n, "status", dsg_task_status_names);
        o.icon = dsg_icon_glyph(n, "icon");
        o.detail = dsg_opt(n, "detail");
        o.input = dsg_opt(n, "input");
        o.output = dsg_opt(n, "output");
        o.seconds = dsg_num(n, "seconds", 0);
        cui_tool_call_ex(ui, dsg_id(n), dsg_str(n, "name"), &o);
        break;
    }
    case DSG_AGENT_PLAN: {
        dsg_p5_data *p = n->p5;
        if (!p || !p->count) break;
        cui_agent_plan_opts o = { 0 };
        o.title = dsg_opt(n, "title");
        if (cui_agent_plan_ex(ui, dsg_id(n), p->plan_steps, p->count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_AGENT_STATUS: {
        cui_agent_status_opts o = { 0 };
        o.status = (cui_task_status)DSG_ENUM(n, "status", dsg_task_status_names);
        o.seconds = dsg_num(n, "seconds", 0);
        o.icon = dsg_icon_glyph(n, "icon");
        cui_agent_status_ex(ui, dsg_str(n, "text"), &o);
        break;
    }
    case DSG_CITATION: {
        cui_source src = { .title = dsg_opt(n, "title"), .url = dsg_str(n, "url"), .snippet = dsg_opt(n, "snippet") };
        if (cui_citation(ui, (int)dsg_num(n, "number", 1), &src)) dsg_clicked(i);
        break;
    }
    case DSG_SOURCE_LIST: {
        dsg_p5_data *p = n->p5;
        if (p && p->count && cui_source_list(ui, dsg_id(n), p->sources, p->count) >= 0) dsg_event(i);
        break;
    }
    case DSG_CONTEXT_METER: {
        dsg_chart_data *cd = n->chart;
        cui_context_opts o = { 0 };
        if (cd && cd->viz_count) { o.parts = cd->viz; o.part_count = cd->viz_count; }
        o.unit = dsg_opt(n, "unit");
        cui_context_meter_ex(ui, dsg_id(n), dsg_num(n, "used", 0), dsg_num(n, "limit", 128000), &o);
        break;
    }
    case DSG_RESPONSE_ACTIONS: {
        cui_response_actions_opts o = { 0 };
        o.copy_text = dsg_opt(n, "copy_text");
        o.vote = &n->index;
        o.no_regenerate = dsg_flag(n, "no_regenerate");
        o.no_share = dsg_flag(n, "no_share");
        if (cui_response_actions_ex(ui, dsg_id(n), &o) != 0) dsg_event(i);
        break;
    }
    case DSG_PROMPT_SUGGESTIONS: {
        dsg_p5_data *p = n->p5;
        if (!p || !p->count) break;
        cui_prompt_suggestions_opts o = { 0 };
        o.columns = (int)dsg_num(n, "columns", 0);
        if (cui_prompt_suggestions_ex(ui, dsg_id(n), p->prompts, p->count, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_MODEL_PICKER: {
        dsg_p5_data *p = n->p5;
        if (!p || !p->count) break;
        cui_model_picker_opts o = { 0 };
        o.ghost = dsg_flag(n, "ghost");
        o.placement = (cui_placement)DSG_ENUM(n, "placement", dsg_placement_names);
        if (cui_model_picker_ex(ui, dsg_id(n), p->models, p->count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_CHAT_COMPOSER: {
        cui_composer_opts o = { 0 };
        o.placeholder = dsg_opt(n, "placeholder");
        o.busy = dsg_flag(n, "busy");
        o.max_lines = (int)dsg_num(n, "max_lines", 0);
        o.width = dsg_size(n, "width");
        o.mic = dsg_flag(n, "mic");
        if (cui_chat_composer_ex(ui, dsg_id(n), n->text, sizeof n->text, &o) & CUI_COMPOSER_SEND) dsg_event(i);
        break;
    }
    case DSG_VOICE_ORB: {
        cui_voice_orb_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.color = dsg_color(n, "color");
        if (cui_voice_orb_ex(ui, dsg_id(n), (cui_voice_state)DSG_ENUM(n, "state", dsg_voice_state_names), dsg_num(n, "level", 0), &o)) dsg_clicked(i);
        break;
    }
    case DSG_VOICE_WAVE: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->float_count) break;
        cui_voice_wave_opts o = { 0 };
        o.clip = dsg_flag(n, "clip");
        if (dsg_flag(n, "seekable")) o.progress = &n->value;
        o.owner = (cui_voice_owner)DSG_ENUM(n, "owner", dsg_voice_owner_names);
        o.color = dsg_color(n, "color");
        o.pitch = dsg_num(n, "pitch", 0);
        o.width = dsg_size(n, "width");
        if (cui_voice_wave_ex(ui, dsg_id(n), cd->floats, cd->float_count, &o)) dsg_event(i);
        break;
    }
    case DSG_VOICE_NOTE: {
        dsg_p5_data *p = n->p5;
        if (!p || !p->voice_note.count) break;
        cui_voice_note_opts o = { 0 };
        o.mine = dsg_flag(n, "mine");
        o.width = dsg_size(n, "width");
        if (cui_voice_note_ex(ui, dsg_id(n), &p->voice_note, &o) != 0) dsg_event(i);
        break;
    }
    case DSG_VOICE_SESSION: {
        dsg_chart_data *cd = n->chart;
        cui_voice_session_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.transcript = dsg_opt(n, "transcript");
        o.upcoming = dsg_opt(n, "upcoming");
        o.speaker = (cui_voice_owner)DSG_ENUM(n, "speaker", dsg_voice_owner_names);
        o.muted = &n->on;
        o.no_end = dsg_flag(n, "no_end");
        o.width = dsg_size(n, "width");
        if (cui_voice_session_ex(ui, dsg_id(n), (cui_voice_state)DSG_ENUM(n, "state", dsg_voice_state_names),
            cd && cd->float_count ? cd->floats : NULL, cd ? cd->float_count : 0, &o) != 0) dsg_event(i);
        break;
    }
    case DSG_WEEK_CALENDAR: {
        dsg_p5_data *p = n->p5;
        cui_date sd = dsg_parse_date(dsg_get(n, "start"));
        if (!sd.year) sd = (cui_date){ 2026, 11, 23 };
        cui_week_opts o = { 0 };
        o.start_hour = dsg_num(n, "start_hour", 0);
        o.end_hour = dsg_num(n, "end_hour", 0);
        o.hour_height = dsg_num(n, "hour_height", 0);
        o.height = dsg_size(n, "height");
        o.read_only = dsg_flag(n, "read_only");
        if (cui_week_calendar_ex(ui, dsg_id(n), sd, p && p->count ? p->week_events : NULL, p ? p->count : 0, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_MONTH_CALENDAR: {
        dsg_p5_data *p = n->p5;
        if (!p) break;
        cui_month_opts o = { 0 };
        o.selected = &p->date_b;
        o.cell_height = dsg_num(n, "cell_height", 0);
        o.hour12 = dsg_flag(n, "hour12");
        o.today = dsg_parse_date(dsg_get(n, "today"));
        if (cui_month_calendar_ex(ui, dsg_id(n), &n->date, p->count ? p->month_events : NULL, p->count, &o).event >= 0) dsg_event(i);
        break;
    }
    case DSG_GANTT: {
        dsg_p5_data *p = n->p5;
        if (!p || !p->count) break;
        cui_date od = dsg_parse_date(dsg_get(n, "origin"));
        if (!od.year) od = (cui_date){ 2026, 11, 1 };
        cui_gantt_opts o = { 0 };
        o.day_width = dsg_num(n, "day_width", 0);
        o.row_height = dsg_num(n, "row_height", 0);
        o.height = dsg_size(n, "height");
        o.today = (int)dsg_num(n, "today", 0);
        o.read_only = dsg_flag(n, "read_only");
        if (cui_gantt_ex(ui, dsg_id(n), p->gantt_tasks, p->count, od, (int)dsg_num(n, "days", 21), &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_WAVEFORM: {
        dsg_chart_data *cd = n->chart;
        if (!cd || !cd->float_count) break;
        cui_waveform_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.bar = dsg_num(n, "bar", 0);
        o.gap = dsg_num(n, "gap", 0);
        o.color = dsg_color(n, "color");
        if (cui_waveform_ex(ui, dsg_id(n), cd->floats, cd->float_count, &n->value, &o)) dsg_event(i);
        break;
    }
    case DSG_NOW_PLAYING: {
        dsg_p5_data *p = n->p5;
        if (!p) break;
        cui_now_playing_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.compact = dsg_flag(n, "compact");
        if (cui_now_playing_ex(ui, dsg_id(n), &p->now_playing, &o) != 0) dsg_event(i);
        break;
    }
    case DSG_IMAGE_COMPARE: {
        cui_compare_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.before_label = dsg_opt(n, "before_label");
        o.after_label = dsg_opt(n, "after_label");
        if (cui_image_compare_ex(ui, dsg_id(n), 0, 0, &n->value, &o)) dsg_event(i);
        break;
    }
    case DSG_IMAGE_VIEWER: {
        dsg_p5_data *p = n->p5;
        if (!p) break;
        cui_image_viewer_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.max_zoom = dsg_num(n, "max_zoom", 0);
        o.no_toolbar = dsg_flag(n, "no_toolbar");
        o.checkerboard = dsg_flag(n, "checkerboard");
        cui_image_viewer_ex(ui, dsg_id(n), 0, (int)dsg_num(n, "image_w", 640), (int)dsg_num(n, "image_h", 400), &p->image_view, &o);
        break;
    }
    case DSG_CROPPER: {
        dsg_p5_data *p = n->p5;
        if (!p) break;
        cui_cropper_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.aspect = dsg_num(n, "aspect", 0);
        o.round = dsg_flag(n, "round");
        if (cui_cropper_ex(ui, dsg_id(n), 0, (int)dsg_num(n, "image_w", 640), (int)dsg_num(n, "image_h", 400), &p->crop, &o)) dsg_event(i);
        break;
    }
    case DSG_PROP_FLOAT: {
        cui_prop_opts o = { 0 };
        o.min = dsg_num(n, "min", 0); o.max = dsg_num(n, "max", 0); o.step = dsg_num(n, "step", 0);
        o.format = dsg_opt(n, "format"); o.suffix = dsg_opt(n, "suffix"); o.tooltip = dsg_opt(n, "tooltip"); o.disabled = dsg_flag(n, "disabled");
        if (cui_prop_float_ex(ui, dsg_str(n, "label"), &n->value, &o)) dsg_event(i);
        break;
    }
    case DSG_PROP_INT: {
        cui_prop_opts o = { 0 };
        o.min = dsg_num(n, "min", 0); o.max = dsg_num(n, "max", 0); o.step = dsg_num(n, "step", 0);
        o.suffix = dsg_opt(n, "suffix"); o.tooltip = dsg_opt(n, "tooltip"); o.disabled = dsg_flag(n, "disabled");
        if (cui_prop_int_ex(ui, dsg_str(n, "label"), &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_PROP_TEXT: {
        cui_prop_opts o = { 0 };
        o.placeholder = dsg_opt(n, "placeholder"); o.tooltip = dsg_opt(n, "tooltip"); o.disabled = dsg_flag(n, "disabled");
        if (cui_prop_text_ex(ui, dsg_str(n, "label"), n->text, sizeof n->text, &o)) dsg_event(i);
        break;
    }
    case DSG_PROP_BOOL: {
        cui_prop_opts o = { 0 };
        o.checkbox = dsg_flag(n, "checkbox"); o.tooltip = dsg_opt(n, "tooltip"); o.disabled = dsg_flag(n, "disabled");
        if (cui_prop_bool_ex(ui, dsg_str(n, "label"), &n->on, &o)) dsg_event(i);
        break;
    }
    case DSG_PROP_ENUM: {
        cui_prop_opts o = { 0 };
        o.tooltip = dsg_opt(n, "tooltip"); o.disabled = dsg_flag(n, "disabled");
        if (cui_prop_enum_ex(ui, dsg_str(n, "label"), n->item_count ? n->items : NULL, n->item_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_PROP_COLOR: {
        cui_prop_opts o = { 0 };
        o.tooltip = dsg_opt(n, "tooltip"); o.disabled = dsg_flag(n, "disabled");
        if (cui_prop_color_ex(ui, dsg_str(n, "label"), &n->color, &o)) dsg_event(i);
        break;
    }
    case DSG_PROP_VEC: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        int cnt = (int)dsg_num(n, "components", 3);
        if (cnt < 2) cnt = 2;
        if (cnt > 4) cnt = 4;
        cui_prop_opts o = { 0 };
        o.min = dsg_num(n, "min", 0); o.max = dsg_num(n, "max", 0); o.step = dsg_num(n, "step", 0);
        o.suffix = dsg_opt(n, "suffix"); o.tooltip = dsg_opt(n, "tooltip"); o.disabled = dsg_flag(n, "disabled");
        if (cui_prop_vec_ex(ui, dsg_str(n, "label"), p->u.vec, cnt, &o)) dsg_event(i);
        break;
    }
    case DSG_LOG_VIEW: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_log_view_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.timestamps = dsg_flag(n, "timestamps");
        o.no_toolbar = dsg_flag(n, "no_toolbar");
        o.size = dsg_num(n, "size", 0);
        cui_log_view_ex(ui, dsg_id(n), &p->u.log.buf, &o);
        break;
    }
    case DSG_TERMINAL: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_terminal_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.size = dsg_num(n, "size", 0);
        o.prompt = dsg_opt(n, "prompt");
        o.no_input = dsg_flag(n, "no_input");
        if (cui_terminal_ex(ui, dsg_id(n), &p->u.term.buf, &o).command) dsg_event(i);
        break;
    }
    case DSG_HEX_VIEW: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_hex_view_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        const char *bs = dsg_opt(n, "base");
        if (bs) o.base = strtoull(bs, NULL, 0);
        o.bytes_per_row = (int)dsg_num(n, "bytes_per_row", 0);
        if (p->count_b) { o.ranges = p->u.hex.ranges; o.range_count = p->count_b; }
        o.no_ascii = dsg_flag(n, "no_ascii");
        o.no_header = dsg_flag(n, "no_header");
        o.size = dsg_num(n, "size", 0);
        if (cui_hex_view_ex(ui, dsg_id(n), p->u.hex.bytes, (size_t)p->count_a, &p->u.hex.sel, &o).selection_changed) dsg_event(i);
        break;
    }
    case DSG_FLAME_GRAPH: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_flame_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.row_height = dsg_num(n, "row_height", 0);
        if (cui_flame_graph_ex(ui, dsg_id(n), p->u.flame.spans, p->count_a, &p->u.flame.view, &p->u.flame.selected, &o).selection_changed) dsg_event(i);
        break;
    }
    case DSG_CURVE_EDITOR: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_curve_opts o = { 0 };
        o.x_min = dsg_num(n, "x_min", 0); o.x_max = dsg_num(n, "x_max", 0);
        o.y_min = dsg_num(n, "y_min", 0); o.y_max = dsg_num(n, "y_max", 0);
        o.width = dsg_size(n, "width"); o.height = dsg_num(n, "height", 0);
        o.x_label = dsg_opt(n, "x_label"); o.y_label = dsg_opt(n, "y_label");
        o.snap = dsg_flag(n, "snap");
        o.show_playhead = dsg_flag(n, "show_playhead");
        o.playhead = dsg_num(n, "playhead", 0);
        if (cui_curve_editor_ex(ui, dsg_id(n), p->u.curve.keys, &p->count_a, 16, &o).changed) dsg_event(i);
        break;
    }
    case DSG_GRADIENT_EDITOR: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_gradient_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        if (cui_gradient_editor_ex(ui, dsg_id(n), p->u.grad.stops, &p->count_a, 16, &o).changed) dsg_event(i);
        break;
    }
    case DSG_TIMELINE_EDITOR: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_timeline_editor_opts o = { 0 };
        o.start = dsg_num(n, "start", 0); o.end = dsg_num(n, "end", 0);
        o.fps = dsg_num(n, "fps", 0);
        o.ruler = DSG_ENUM(n, "ruler", dsg_timeline_ruler_names);
        o.width = dsg_size(n, "width"); o.height = dsg_num(n, "height", 0);
        o.toggles = dsg_flag(n, "toggles");
        if (cui_timeline_editor_ex(ui, dsg_id(n), p->u.timeline.tracks, p->count_a, &p->u.timeline.time, &o).changed) dsg_event(i);
        break;
    }
    case DSG_KV_EDITOR: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_kv_editor_opts o = { 0 };
        o.key_placeholder = dsg_opt(n, "key_placeholder");
        o.value_placeholder = dsg_opt(n, "value_placeholder");
        o.no_toggles = dsg_flag(n, "no_toggles");
        o.no_secrets = dsg_flag(n, "no_secrets");
        o.read_only = dsg_flag(n, "read_only");
        o.width = dsg_size(n, "width");
        if (cui_kv_editor_ex(ui, dsg_id(n), p->u.kv.pairs, &p->count_a, 32, &o)) dsg_event(i);
        break;
    }
    case DSG_FILE_BROWSER: {
        cui_file_browser_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_size(n, "height");
        o.filter = dsg_opt(n, "filter");
        o.folders_only = dsg_flag(n, "folders_only");
        o.hidden = dsg_flag(n, "hidden");
        o.no_places = dsg_flag(n, "no_places");
        if (cui_file_browser_ex(ui, dsg_id(n), n->text, sizeof n->text, &o).picked) dsg_event(i);
        break;
    }
    case DSG_FILE_PICKER: {
        cui_file_picker_opts o = { 0 };
        o.title = dsg_opt(n, "title");
        o.save = dsg_flag(n, "save");
        o.folders = dsg_flag(n, "folders");
        o.start = dsg_opt(n, "start");
        o.name = dsg_opt(n, "name");
        o.filter = dsg_opt(n, "filter");
        o.filter_label = dsg_opt(n, "filter_label");
        if (cui_file_picker_ex(ui, dsg_id(n), &n->on, n->text, sizeof n->text, &o)) dsg_event(i);
        break;
    }
    case DSG_PROBLEMS: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_problems_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.no_toolbar = dsg_flag(n, "no_toolbar");
        if (cui_problems_ex(ui, dsg_id(n), p->count_a ? p->u.problems.diags : NULL, p->count_a, &o).activated >= 0) dsg_event(i);
        break;
    }
    case DSG_PIPELINE: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_pipeline_opts o = { 0 };
        o.width = dsg_size(n, "width");
        if (cui_pipeline_ex(ui, dsg_id(n), p->u.pipeline.stages, p->count_a, p->count_b ? p->u.pipeline.jobs : NULL, p->count_b, &o).clicked >= 0) dsg_event(i);
        break;
    }
    case DSG_QUERY_BUILDER: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_query_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.max_depth = (int)dsg_num(n, "max_depth", 0);
        o.read_only = dsg_flag(n, "read_only");
        if (cui_query_builder_ex(ui, dsg_id(n), p->u.query.fields, p->count_a, p->u.query.nodes, &p->count_b, 32, &o)) dsg_event(i);
        break;
    }
    case DSG_SCHEDULE_PICKER: {
        cui_schedule_opts o = { 0 };
        o.width = dsg_size(n, "width");
        const char *ns = dsg_opt(n, "now");
        if (ns) o.now = strtoll(ns, NULL, 10);
        o.utc = dsg_flag(n, "utc");
        o.next_count = (int)dsg_num(n, "next_count", 0);
        if (cui_schedule_picker_ex(ui, dsg_id(n), n->text, sizeof n->text, &o).changed) dsg_event(i);
        break;
    }
    case DSG_KEYMAP: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_keymap_opts o = { 0 };
        o.width = dsg_size(n, "width");
        if (p->count_a) { o.categories = p->u.keymap.cats; o.category_count = p->count_a; }
        o.no_function_row = dsg_flag(n, "no_function_row");
        if (cui_keymap_ex(ui, dsg_id(n), p->count_b ? p->u.keymap.bindings : NULL, p->count_b, &o).clicked != CUI_KEY_NONE) dsg_event(i);
        break;
    }
    case DSG_COMMIT_GRAPH: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_commit_graph_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        if (cui_commit_graph_ex(ui, dsg_id(n), p->count_a ? p->u.commits.commits : NULL, p->count_a, &o).clicked >= 0) dsg_event(i);
        break;
    }
    case DSG_GRAPH_VIEW: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_graph_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.top_down = dsg_flag(n, "top_down");
        if (cui_graph_view_ex(ui, dsg_id(n), p->u.graph.nodes, p->count_a, p->count_b ? p->u.graph.edges : NULL, p->count_b, &o).clicked >= 0) dsg_event(i);
        break;
    }
    case DSG_WATERFALL: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_waterfall_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.dom_loaded = dsg_num(n, "dom_loaded", 0);
        o.loaded = dsg_num(n, "loaded", 0);
        if (cui_waterfall_ex(ui, dsg_id(n), p->count_a ? p->u.waterfall.reqs : NULL, p->count_a, &o).clicked >= 0) dsg_event(i);
        break;
    }
    case DSG_TRACE_VIEW: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a || !p->count_b) break;
        cui_trace_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.row_height = dsg_num(n, "row_height", 0);
        if (p->count_c) { o.markers = p->u.trace.markers; o.marker_count = p->count_c; }
        if (cui_trace_view_ex(ui, dsg_id(n), p->u.trace.tracks, p->count_a, p->u.trace.spans, p->count_b, &p->u.trace.view, &p->u.trace.selected, &o).selection_changed) dsg_event(i);
        break;
    }
    case DSG_REGEX_TESTER: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_regex_tester_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        cui_regex_tester_ex(ui, dsg_id(n), p->u.regex.pattern, sizeof p->u.regex.pattern, p->u.regex.text, sizeof p->u.regex.text, &o);
        break;
    }
    case DSG_TEST_EXPLORER: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_test_explorer_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        if (cui_test_explorer_ex(ui, dsg_id(n), p->count_a ? p->u.tests.items : NULL, p->count_a, &o).activated >= 0) dsg_event(i);
        break;
    }
    case DSG_STACK_TRACE: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_stack_trace_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.title = dsg_opt(n, "title");
        o.message = dsg_opt(n, "message");
        o.lang = dsg_opt(n, "lang");
        if (cui_stack_trace_ex(ui, dsg_id(n), p->count_a ? p->u.stack.frames : NULL, p->count_a, &o).clicked >= 0) dsg_event(i);
        break;
    }
    case DSG_REQUEST_BAR: {
        cui_request_bar_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.loading = dsg_flag(n, "loading");
        o.placeholder = dsg_opt(n, "placeholder");
        if (cui_request_bar_ex(ui, dsg_id(n), &n->index, n->text, sizeof n->text, &o).send) dsg_event(i);
        break;
    }
    case DSG_RESPONSE_STATUS: {
        const char *sec = dsg_get(n, "seconds"), *byt = dsg_get(n, "bytes");
        cui_response_status(ui, (int)dsg_num(n, "status", 200), sec && *sec ? strtod(sec, NULL) : 0, byt && *byt ? strtod(byt, NULL) : 0);
        break;
    }
    case DSG_UPTIME: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_uptime_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.last_day = dsg_parse_date(dsg_get(n, "last_day"));
        cui_uptime_ex(ui, dsg_id(n), p->u.uptime.svcs, p->count_a, &o);
        break;
    }
    case DSG_TIME_HISTOGRAM: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a || !p->u.thist.buckets) break;
        cui_time_histogram_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.utc = dsg_flag(n, "utc");
        const char *ss = dsg_get(n, "start"), *bs = dsg_get(n, "bucket_seconds");
        double st = ss && *ss ? strtod(ss, NULL) : 1795860000.0;
        double bk = bs && *bs ? strtod(bs, NULL) : 300.0;
        if (cui_time_histogram_ex(ui, dsg_id(n), st, bk, p->u.thist.buckets, p->u.thist.series, p->count_a, &p->u.thist.start, &p->u.thist.end, &o).selection_changed) dsg_event(i);
        break;
    }
    case DSG_COVERAGE: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_coverage_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.low = dsg_num(n, "low", 0);
        o.high = dsg_num(n, "high", 0);
        if (cui_coverage_ex(ui, dsg_id(n), p->count_a ? p->u.cov.files : NULL, p->count_a, &o).activated >= 0) dsg_event(i);
        break;
    }
    case DSG_BLAME: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a || !p->count_b) break;
        cui_blame_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        o.lang = dsg_opt(n, "lang");
        const char *ns = dsg_opt(n, "now");
        if (ns) o.now = strtoll(ns, NULL, 10);
        o.first_line = (int)dsg_num(n, "first_line", 0);
        if (cui_blame_ex(ui, dsg_id(n), p->u.blame.lines, p->u.blame.line_commit, p->count_b, p->u.blame.commits, p->count_a, &o).clicked >= 0) dsg_event(i);
        break;
    }
    case DSG_FEATURE_FLAGS: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a || !p->count_b) break;
        cui_feature_flags_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        if (cui_feature_flags_ex(ui, dsg_id(n), p->u.fflags.flags, p->count_b, p->u.fflags.envs, p->count_a, &o).flag >= 0) dsg_event(i);
        break;
    }
    case DSG_API_EXPLORER: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_api_explorer_opts o = { 0 };
        o.width = dsg_size(n, "width");
        o.height = dsg_num(n, "height", 0);
        if (cui_api_explorer_ex(ui, dsg_id(n), p->count_a ? p->u.api.eps : NULL, p->count_a, &o).try_it >= 0) dsg_event(i);
        break;
    }
    case DSG_FORMAT_BAR: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_format_bar_opts o = { 0 };
        o.no_delete = dsg_flag(n, "no_delete");
        o.no_more = dsg_flag(n, "no_more");
        if (cui_format_bar_ex(ui, dsg_id(n), &p->u.fmt_bar.fmt, &o) != 0) dsg_event(i);
        break;
    }
    case DSG_RESULT_CARD: {
        cui_result_card_opts o = { 0 };
        o.caption = dsg_opt(n, "caption");
        o.badge = dsg_opt(n, "badge");
        o.badge_tone = (cui_tone)DSG_ENUM(n, "badge_tone", dsg_tone_names);
        o.aspect = dsg_num(n, "aspect", 0);
        o.width = dsg_size(n, "width");
        if (cui_result_card_ex(ui, dsg_id(n), 0, dsg_str(n, "title"), &o)) dsg_clicked(i);
        break;
    }
    case DSG_SELECTION_BAR: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_selection_bar_opts o = { 0 };
        o.count_format = dsg_opt(n, "count_format");
        o.no_escape = dsg_flag(n, "no_escape");
        if (cui_selection_bar_ex(ui, dsg_id(n), (int)dsg_num(n, "count", 0), p->count_a ? p->u.sel_bar.acts : NULL, p->count_a, &o) >= 0) dsg_event(i);
        break;
    }
    case DSG_LIVE_CURSORS: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_live_cursors_opts o = { 0 };
        o.no_glide = dsg_flag(n, "no_glide");
        cui_live_cursors_ex(ui, dsg_id(n), p->u.live.users, p->count_a, &o);
        break;
    }
    case DSG_PRESENCE_PILL: {
        dsg_p6_data *p = n->p6;
        if (!p || !p->count_a) break;
        cui_presence_pill_opts o = { 0 };
        o.size = dsg_num(n, "size", 0);
        o.max_visible = (int)dsg_num(n, "max_visible", 0);
        cui_presence_pill_ex(ui, dsg_id(n), p->u.live.users, p->count_a, &o);
        break;
    }
    case DSG_SELECTION_RING: {
        cui_selection_ring_opts o = { 0 };
        o.name = dsg_opt(n, "name");
        o.radius = dsg_num(n, "radius", 0);
        cui_color col = dsg_color(n, "color");
        if (!col.a) col = CUI_COLOR_ACCENT;
        cui_selection_ring_ex(ui, col, &o);
        break;
    }
    case DSG_CANVAS_CONTROLS: {
        dsg_p6_data *p = n->p6;
        if (!p) break;
        cui_canvas_controls_opts o = { 0 };
        o.no_fit = dsg_flag(n, "no_fit");
        o.start_side = dsg_flag(n, "start_side");
        if (cui_canvas_controls_ex(ui, dsg_id(n), &p->u.canvas.view, &o) != 0) dsg_event(i);
        break;
    }
    case DSG_COLOR_PICKER: if (cui_color_picker(ui, dsg_id(n), &n->color)) dsg_event(i); break;
    case DSG_TAG_INPUT: {
        cui_tag_opts o = { 0 };
        o.label = dsg_opt(n, "label");
        o.placeholder = dsg_opt(n, "placeholder");
        o.max_tags = (int)dsg_num(n, "max_tags", 0);
        o.width = dsg_size(n, "width");
        if (cui_tag_input_ex(ui, dsg_id(n), n->text, sizeof n->text, &o)) dsg_event(i);
        break;
    }
    case DSG_OTP: if (cui_otp_input(ui, dsg_id(n), n->text, dsg_otp_length(n))) dsg_event(i); break;
    case DSG_RADIO_CARDS: {
        cui_radio_cards_opts o = { 0 };
        o.columns = (int)dsg_num(n, "columns", 0);
        if (cui_radio_cards_ex(ui, dsg_id(n), n->choice_count ? n->choices : NULL, n->choice_count, &n->index, &o)) dsg_event(i);
        break;
    }
    case DSG_COPY_BUTTON: if (cui_copy_button(ui, dsg_id(n), dsg_str(n, "text"))) dsg_event(i); break;
    case DSG_HOLD_BUTTON: {
        cui_hold_opts o = { 0 };
        o.duration = dsg_num(n, "duration", 0);
        o.icon = dsg_icon_glyph(n, "icon");
        o.variant = (cui_button_variant)DSG_ENUM(n, "variant", dsg_variant_names);
        if (cui_hold_button_ex(ui, dsg_str(n, "label"), &o)) dsg_clicked(i);
        break;
    }
    case DSG_PASSWORD_STRENGTH: {   /* rates the live text of the field named by "of" */
        const char *of = dsg_opt(n, "of"), *pw = "";
        for (int k = 0; of && k < dsg_node_count; k++)
            if (dsg_holds_text(dsg_nodes[k].kind) && strcmp(dsg_str(&dsg_nodes[k], "bind"), of) == 0) { pw = dsg_nodes[k].text; break; }
        cui_password_strength(ui, pw);
        break;
    }
    case DSG_PROGRESS_RING: cui_progress_ring(ui, dsg_str(n, "label"), dsg_num(n, "value", 0), dsg_num(n, "size", 0)); break;
    case DSG_METRIC: {
        cui_metric_opts o = { 0 };
        o.delta = dsg_num(n, "delta", 0);
        o.delta_label = dsg_opt(n, "delta_label");
        o.lower_is_better = dsg_flag(n, "lower_is_better");
        if (n->spark_count) { o.spark = n->spark; o.spark_count = n->spark_count; }
        o.icon = dsg_icon_glyph(n, "icon");
        o.width = dsg_size(n, "width");
        cui_metric_ex(ui, dsg_str(n, "label"), dsg_str(n, "value"), &o);
        break;
    }
    case DSG_TIMELINE_ITEM: {
        cui_timeline_opts o = { 0 };
        o.time = dsg_opt(n, "time");
        o.description = dsg_opt(n, "description");
        o.icon = dsg_icon_glyph(n, "icon");
        o.tone = (cui_tone)DSG_ENUM(n, "tone", dsg_tone_names);
        o.last = dsg_flag(n, "last");
        cui_timeline_item_ex(ui, dsg_str(n, "title"), &o);
        break;
    }
    default: dsg_build_more(ui, i); break;
    }
}

static void dsg_build_node(cui_ctx *ui, int i) {
    dsg_node *n = &dsg_nodes[i];
    int first = ui->node_count;
    if (dsg_is_container(n->kind)) dsg_build_container(ui, n);
    else dsg_build_control(ui, i);
    n->ui_node = ui->node_count > first ? first : -1;
    /* a dialog's first node is the scrim over the whole window; select its panel instead */
    if ((n->kind == DSG_DIALOG || n->kind == DSG_SHEET || n->kind == DSG_COMMAND_PALETTE) && n->shown && ui->nodes[first].first >= 0) n->ui_node = ui->nodes[first].first;
}

/* ---------------------------------------------------------------- web_host.h */

int web_content_count(void) { return 1; }
const char *web_content_name(int i) { (void)i; return "designer"; }
float web_content_width(int i) { (void)i; return 480; }
float web_content_height(int i) { (void)i; return 360; }
int web_content_accent(int i) { (void)i; return -1; }
int web_content_theme(int i) { (void)i; return -1; }
int web_content_warmup(int i) { (void)i; return 0; }
void web_content_input(int i, cui_ctx *ui, int f) { (void)i; (void)ui; (void)f; }
void web_content_build(int i, cui_ctx *ui, int f) {
    (void)i; (void)f;
    dsg_last_ui = ui;
    for (int k = 0; k < dsg_node_count; k++) { dsg_nodes[k].ui_node = -1; dsg_nodes[k].shown = false; }
    if (dsg_node_count > 0) dsg_build_node(ui, 0);
}

/* ---------------------------------------------------------------- queries */

DSG_EXPORT(dsg_set_design_mode) void dsg_set_design_mode(int on) { dsg_design_mode = on != 0; }
DSG_EXPORT(dsg_set_selected) void dsg_set_selected(int i) { dsg_selected = i; }
/* Was dialog or sheet i open in the latest frame? */
DSG_EXPORT(dsg_shown) int dsg_shown(int i) { return i >= 0 && i < dsg_node_count && dsg_nodes[i].shown; }

/* The rectangle of node i in the latest frame (x, y, w, h in points), or NULL
 * when it was not built. */
DSG_EXPORT(dsg_rect) const float *dsg_rect(int i) {
    if (!dsg_last_ui || i < 0 || i >= dsg_node_count) return NULL;
    int k = dsg_nodes[i].ui_node;
    if (k < 0 || k >= dsg_last_ui->node_count) return NULL;
    cui_rect r = dsg_last_ui->nodes[k].rect;
    dsg_rect_out[0] = r.x; dsg_rect_out[1] = r.y; dsg_rect_out[2] = r.w; dsg_rect_out[3] = r.h;
    return dsg_rect_out;
}

/* The oldest node whose event fired (a click, a change, Enter), or -1. */
DSG_EXPORT(dsg_take_event) int dsg_take_event(void) {
    if (dsg_event_count == 0) return -1;
    int i = dsg_events[0];
    memmove(dsg_events, dsg_events + 1, (size_t)(dsg_event_count - 1) * sizeof dsg_events[0]);
    dsg_event_count--;
    return i;
}

DSG_EXPORT(dsg_icon_count) int dsg_icon_count(void) { return DSG_ICON_COUNT; }
DSG_EXPORT(dsg_icon_name) const char *dsg_icon_name(int k) { return k >= 0 && k < DSG_ICON_COUNT ? dsg_icons[k].name : ""; }
