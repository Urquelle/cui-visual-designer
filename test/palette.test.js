// Tests palette search, group filtering, ranking, and webview markup.
// Run: node test/palette.test.js
'use strict';
const fs = require('fs');
const path = require('path');
const assert = require('assert');
const { list: COMPONENTS, groups: GROUPS } = require('../media/components.js');
const { normalizeTokens, filterPalette } = require('../media/palette.js');

// 1. Default unfiltered state shows every component across all groups
const all = filterPalette(COMPONENTS, GROUPS);
assert.strictEqual(all.active, false);
assert.strictEqual(all.total, COMPONENTS.length);
assert.strictEqual(all.matched, COMPONENTS.length);
assert.strictEqual(all.groups.length, GROUPS.length);
assert.strictEqual(all.items.length, COMPONENTS.length);

// 2. Search by exact C type (with underscores) and space-separated tokens
const flameByType = filterPalette(COMPONENTS, GROUPS, { query: 'flame_graph' });
assert.strictEqual(flameByType.active, true);
assert.strictEqual(flameByType.matched, 1);
assert.strictEqual(flameByType.items[0].type, 'flame_graph');
assert.strictEqual(flameByType.groups.length, 1);
assert.strictEqual(flameByType.groups[0].group, 'Tool Panels');

const flameByWords = filterPalette(COMPONENTS, GROUPS, { query: 'FLAME graph' });
assert.strictEqual(flameByWords.matched, 1);
assert.strictEqual(flameByWords.items[0].type, 'flame_graph');

// 3. Exact match ranks first within its group
const btn = filterPalette(COMPONENTS, GROUPS, { query: 'button' });
assert.ok(btn.matched > 1);
const controlsGroup = btn.groups.find((g) => g.group === 'Controls');
assert.ok(controlsGroup && controlsGroup.items[0].type === 'button', 'exact match ranks first in Controls');

// 4. Search by group name and multi-token group + component query
const chartGroupQuery = filterPalette(COMPONENTS, GROUPS, { query: 'charts' });
assert.strictEqual(chartGroupQuery.matched, COMPONENTS.filter((c) => c.group === 'Charts' || /charts/i.test(`${c.title} ${c.type} ${c.note || ''}`)).length);
const multi = filterPalette(COMPONENTS, GROUPS, { query: 'ai voice' });
assert.ok(multi.matched >= 4, 'matches AI voice widgets');
assert.ok(multi.items.every((c) => c.group === 'AI & Chat'));

// 5. Search by component note text
const whiteboard = filterPalette(COMPONENTS, GROUPS, { query: 'whiteboard' });
assert.ok(whiteboard.items.some((c) => c.type === 'board'), 'matches board via its note');

// 6. Group dropdown filter alone and combined with query
const onlyCanvas = filterPalette(COMPONENTS, GROUPS, { group: 'Canvas' });
assert.strictEqual(onlyCanvas.active, true);
assert.strictEqual(onlyCanvas.groups.length, 1);
assert.strictEqual(onlyCanvas.groups[0].group, 'Canvas');
assert.strictEqual(onlyCanvas.matched, COMPONENTS.filter((c) => c.group === 'Canvas').length);

const combo = filterPalette(COMPONENTS, GROUPS, { query: 'node', group: 'Canvas' });
assert.deepStrictEqual(combo.items.map((c) => c.type), ['node_editor', 'node_card']);

// 7. No-match query returns empty groups and 0 items
const none = filterPalette(COMPONENTS, GROUPS, { query: 'zzzz_nonexistent_widget' });
assert.strictEqual(none.active, true);
assert.strictEqual(none.matched, 0);
assert.strictEqual(none.groups.length, 0);
assert.strictEqual(none.items.length, 0);

// 8. Token normalization trims and collapses whitespace
assert.deepStrictEqual(normalizeTokens('  Kanban   Card \t '), ['kanban', 'card']);
assert.deepStrictEqual(normalizeTokens('   '), []);

// 9. Markup in media/designer.html includes search/filter controls and palette.js script
const html = fs.readFileSync(path.join(__dirname, '..', 'media/designer.html'), 'utf8');
assert.match(html, /id="pal-search"/);
assert.match(html, /id="pal-clear"/);
assert.match(html, /id="pal-group"/);
assert.match(html, /id="pal-toggle-fold"/);
assert.match(html, /id="pal-count"/);
assert.match(html, /<script nonce="\{\{nonce\}\}" src="\{\{media\}\}\/palette\.js"><\/script>/);

console.log(`ok   palette: search, ranking, group filter, notes, markup (${COMPONENTS.length} components across ${GROUPS.length} groups)`);
