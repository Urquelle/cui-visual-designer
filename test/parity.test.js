// Verifies 1:1 parity across components.js, native/designer.c, schemas/cui.schema.json,
// icon names in build/dsg_icons.inc, and 100% component coverage across samples/*.cui.json.
// Run: node test/parity.test.js
'use strict';
const fs = require('fs');
const path = require('path');
const assert = require('assert');

const HERE = path.resolve(__dirname, '..');
const { list: COMPONENTS, groups: GROUPS } = require('../media/components.js');

// 1. JS <-> C 1:1 parity
const cSrc = fs.readFileSync(path.join(HERE, 'native/designer.c'), 'utf8');
const kindMatch = cSrc.match(/dsg_kind_names\[[^\]]*\]\s*=\s*\{([\s\S]*?)\};/);
assert.ok(kindMatch, 'dsg_kind_names found in native/designer.c');
const cNames = [...kindMatch[1].matchAll(/"([^"]+)"/g)].map((m) => m[1]);
const jsNames = COMPONENTS.map((c) => c.type);
const onlyJs = jsNames.filter((t) => !cNames.includes(t));
const onlyC = cNames.filter((t) => !jsNames.includes(t));
assert.deepStrictEqual(onlyJs, [], 'every JS component exists in native/designer.c');
assert.deepStrictEqual(onlyC, [], 'every C kind exists in media/components.js');
assert.strictEqual(new Set(jsNames).size, jsNames.length, 'no duplicate component types in components.js');
assert.strictEqual(new Set(cNames).size, cNames.length, 'no duplicate kind names in designer.c');

// 2. Every component's group is listed in GROUPS
const groupSet = new Set(GROUPS);
for (const c of COMPONENTS) {
  assert.ok(groupSet.has(c.group), `unknown group "${c.group}" on ${c.type}`);
}

// 3. JSON Schema enum matches components.js 1:1
const schema = JSON.parse(fs.readFileSync(path.join(HERE, 'schemas/cui.schema.json'), 'utf8'));
const schemaTypes = schema.definitions.node.properties.type.enum;
assert.deepStrictEqual(schemaTypes, jsNames, 'schemas/cui.schema.json enum matches media/components.js');

// 4. Icons in defaults and samples exist in build/dsg_icons.inc
const iconInc = path.join(HERE, 'build/dsg_icons.inc');
assert.ok(fs.existsSync(iconInc), 'build/dsg_icons.inc exists (run npm run build first)');
const validIcons = new Set([...fs.readFileSync(iconInc, 'utf8').matchAll(/"([^"]+)"/g)].map((m) => m[1]));
for (const c of COMPONENTS) {
  if (c.defaults && c.defaults.icon) {
    assert.ok(validIcons.has(c.defaults.icon), `invalid default icon "${c.defaults.icon}" on ${c.type}`);
  }
}

// 5. 100% component coverage across samples/*.cui.json and valid sample icons
const samplesDir = path.join(HERE, 'samples');
const sampleFiles = fs.readdirSync(samplesDir).filter((f) => f.endsWith('.cui.json'));
const used = new Set();
function walk(n, file) {
  used.add(n.type);
  if (n.props && n.props.icon) {
    assert.ok(validIcons.has(n.props.icon), `invalid icon "${n.props.icon}" in ${file} (${n.id})`);
  }
  for (const ch of n.children || []) walk(ch, file);
}
for (const f of sampleFiles) {
  const doc = JSON.parse(fs.readFileSync(path.join(samplesDir, f), 'utf8'));
  walk(doc.root, f);
}
const uncovered = jsNames.filter((t) => !used.has(t));
assert.deepStrictEqual(uncovered, [], 'every component is exercised by at least one sample');

console.log(`ok   parity: ${jsNames.length} JS == ${cNames.length} C == ${schemaTypes.length} schema, ${validIcons.size} icons valid, 100% covered across ${sampleFiles.length} samples`);
