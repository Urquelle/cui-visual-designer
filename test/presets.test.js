// Tests preview viewport presets, matching, bounds against JSON Schema, and webview markup.
// Run: node test/presets.test.js
'use strict';
const fs = require('fs');
const path = require('path');
const assert = require('assert');
const { PREVIEW_PRESETS, presetLabel, findPresetById, matchPreset } = require('../media/presets.js');

const schema = JSON.parse(fs.readFileSync(path.join(__dirname, '../schemas/cui.schema.json'), 'utf8'));
const wMin = schema.properties.preview.properties.width.minimum;
const wMax = schema.properties.preview.properties.width.maximum;
const hMin = schema.properties.preview.properties.height.minimum;
const hMax = schema.properties.preview.properties.height.maximum;

// 1. All presets have unique IDs, unique WxH pairs, labels, and fit schema bounds
assert.ok(PREVIEW_PRESETS.length >= 5, 'provides curated viewport presets');
const ids = new Set();
const sizes = new Set();
for (const p of PREVIEW_PRESETS) {
  assert.ok(p.id && !ids.has(p.id), `unique preset id: ${p.id}`);
  ids.add(p.id);
  const key = `${p.width}x${p.height}`;
  assert.ok(!sizes.has(key), `unique preset size: ${key}`);
  sizes.add(key);
  assert.ok(p.width >= wMin && p.width <= wMax, `${p.id} width within schema bounds`);
  assert.ok(p.height >= hMin && p.height <= hMax, `${p.id} height within schema bounds`);
  assert.strictEqual(presetLabel(p), `${p.label} (${p.width}×${p.height})`);
}

// 2. Lookup by ID
assert.strictEqual(findPresetById('mobile')?.width, 390);
assert.strictEqual(findPresetById('mobile')?.height, 844);
assert.strictEqual(findPresetById('desktop')?.width, 1280);
assert.strictEqual(findPresetById('desktop')?.height, 800);
assert.strictEqual(findPresetById('dialog')?.width, 480);
assert.strictEqual(findPresetById('dialog')?.height, 360);
assert.strictEqual(findPresetById('nonexistent'), null);

// 3. Matching width/height to preset (including numeric strings and custom fallback)
assert.strictEqual(matchPreset(390, 844)?.id, 'mobile');
assert.strictEqual(matchPreset('1280', '800')?.id, 'desktop');
assert.strictEqual(matchPreset(960, 640)?.id, 'window');
assert.strictEqual(matchPreset(440, 560), null, 'custom size returns null');
assert.strictEqual(matchPreset(NaN, 360), null, 'invalid dimensions return null');

// 4. Markup in media/designer.html includes preset select and presets.js script
const html = fs.readFileSync(path.join(__dirname, '..', 'media/designer.html'), 'utf8');
assert.match(html, /id="preset"/);
assert.match(html, /<script nonce="\{\{nonce\}\}" src="\{\{media\}\}\/presets\.js"><\/script>/);

console.log(`ok   presets: ${PREVIEW_PRESETS.length} presets valid, matching, schema bounds, markup`);
