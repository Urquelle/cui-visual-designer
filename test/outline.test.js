// Tests outline tree filtering, ancestor preservation, multi-token search, and webview markup.
// Run: node test/outline.test.js
'use strict';
const fs = require('fs');
const path = require('path');
const assert = require('assert');
const { byType } = require('../media/components.js');
const { resolveNames } = require('../media/codegen.js');
const { normalizeTokens, filterOutline } = require('../media/outline.js');

const loginDoc = JSON.parse(fs.readFileSync(path.join(__dirname, '../samples/login.cui.json'), 'utf8'));
const loginNames = resolveNames(loginDoc);

const devtoolsDoc = JSON.parse(fs.readFileSync(path.join(__dirname, '../samples/devtools.cui.json'), 'utf8'));
const devtoolsNames = resolveNames(devtoolsDoc);

// 1. Unfiltered outline includes every node in document order
const allLogin = filterOutline(loginDoc.root, { byType, names: loginNames });
assert.strictEqual(allLogin.active, false);
assert.ok(allLogin.total > 5, 'login sample has multiple nodes');
assert.strictEqual(allLogin.matched, allLogin.total);
assert.strictEqual(allLogin.rows.length, allLogin.total);
assert.ok(allLogin.rows.every((r) => r.matched === true));
assert.strictEqual(allLogin.rows[0].node.id, loginDoc.root.id);
assert.strictEqual(allLogin.rows[0].depth, 0);

// 2. Filtering keeps matching leaf AND its ancestor path (with matched=false on context-only ancestors)
const emailRes = filterOutline(loginDoc.root, { query: 'email', byType, names: loginNames });
assert.strictEqual(emailRes.active, true);
assert.ok(emailRes.matched >= 1, 'matches Email field in login');
assert.ok(emailRes.rows.length > emailRes.matched, 'includes ancestor rows for tree context');
assert.strictEqual(emailRes.rows[0].node.id, loginDoc.root.id, 'root is preserved as ancestor');
assert.strictEqual(emailRes.rows[0].matched, false, 'root is context-only ancestor');
assert.ok(emailRes.matches.some((n) => n.type === 'input'), 'matched node is input');

// 3. Search by C type (underscore or spaces), component title, group, node ID, and event handler
const byIdRes = filterOutline(loginDoc.root, { query: emailRes.matches[0].id, byType, names: loginNames });
assert.strictEqual(byIdRes.matched, 1);
assert.strictEqual(byIdRes.matches[0].id, emailRes.matches[0].id);

const flameBySpace = filterOutline(devtoolsDoc.root, { query: 'flame graph', byType, names: devtoolsNames });
assert.ok(flameBySpace.matched >= 1, 'matches flame_graph via space-separated tokens');
assert.ok(flameBySpace.matches.some((n) => n.type === 'flame_graph'));

const flameByUnderscore = filterOutline(devtoolsDoc.root, { query: 'flame_graph', byType, names: devtoolsNames });
assert.ok(flameByUnderscore.matches.some((n) => n.type === 'flame_graph'), 'matches exact C type flame_graph');
const flameByBind = filterOutline(devtoolsDoc.root, { query: 'cpu_flame', byType, names: devtoolsNames });
assert.strictEqual(flameByBind.matched, 1, 'matches flame_graph uniquely via state field');
assert.strictEqual(flameByBind.matches[0].type, 'flame_graph');
assert.ok(flameBySpace.matches.some((n) => n.id === flameByBind.matches[0].id), 'space-separated query includes the flame_graph node');

const byHandler = filterOutline(loginDoc.root, { query: 'login_on_sign_in', byType, names: loginNames });
assert.deepStrictEqual(byHandler.matches.map((n) => n.id), ['n6', 'n10'], 'matches both on_submit input and on_click button via handler name');

// 4. Multi-token query combines type/title + label/bind
const multi = filterOutline(loginDoc.root, { query: 'button anmelden', byType, names: loginNames });
assert.strictEqual(multi.matched, 1);
assert.strictEqual(multi.matches[0].id, 'n10');

// 4b. Parent + child matches stay in visual pre-order
const cardAndChildren = filterOutline(loginDoc.root, { query: 'n', byType, names: loginNames });
assert.strictEqual(cardAndChildren.matches[0].id, 'n1', 'parent appears before descendants in matches');
assert.strictEqual(cardAndChildren.matches[1].id, 'n2', 'matches preserve pre-order traversal');

// 5. Large document filter (devtools) narrows down cleanly without losing depth order
const devAll = filterOutline(devtoolsDoc.root, { byType, names: devtoolsNames });
assert.ok(devAll.total >= 50, `devtools has large node tree (${devAll.total})`);
const devEditors = filterOutline(devtoolsDoc.root, { query: 'editor', byType, names: devtoolsNames });
assert.ok(devEditors.matched >= 3 && devEditors.matched < devAll.total);
for (let i = 1; i < devEditors.rows.length; i++) {
  assert.ok(devEditors.rows[i].depth <= devEditors.rows[i - 1].depth + 1, 'depths remain structurally valid');
}

// 6. No-match query returns empty rows and 0 matches
const empty = filterOutline(loginDoc.root, { query: 'zzzz_does_not_exist', byType, names: loginNames });
assert.strictEqual(empty.active, true);
assert.strictEqual(empty.total, allLogin.total);
assert.strictEqual(empty.matched, 0);
assert.strictEqual(empty.rows.length, 0);
assert.strictEqual(empty.matches.length, 0);

// 7. Null root and whitespace-only query handled safely
const nullRes = filterOutline(null, { query: 'btn', byType });
assert.strictEqual(nullRes.total, 0);
assert.strictEqual(nullRes.rows.length, 0);
assert.deepStrictEqual(normalizeTokens('  Button\tSave  '), ['button', 'save']);

// 8. Markup in media/designer.html includes outline search controls and outline.js script
const html = fs.readFileSync(path.join(__dirname, '..', 'media/designer.html'), 'utf8');
assert.match(html, /id="outline-search"/);
assert.match(html, /id="outline-clear"/);
assert.match(html, /id="outline-count"/);
assert.match(html, /<script nonce="\{\{nonce\}\}" src="\{\{media\}\}\/outline\.js"><\/script>/);

console.log(`ok   outline: tree filter, ancestor context, id/type/handler search, markup (login=${allLogin.total}, devtools=${devAll.total} nodes)`);
