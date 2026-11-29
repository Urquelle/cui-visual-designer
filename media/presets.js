// Standard preview viewport presets for the designer toolbar.
// Used by media/designer.js in the webview and tested directly in Node.
(function (root, factory) {
  if (typeof module === 'object' && module.exports) module.exports = factory();
  else root.CuiPresets = factory();
})(typeof self !== 'undefined' ? self : this, function () {
  'use strict';

  const PREVIEW_PRESETS = Object.freeze([
    Object.freeze({ id: 'mobile', label: 'Mobile', width: 390, height: 844 }),
    Object.freeze({ id: 'dialog', label: 'Dialog', width: 480, height: 360 }),
    Object.freeze({ id: 'compact', label: 'Compact', width: 640, height: 480 }),
    Object.freeze({ id: 'tablet', label: 'Tablet', width: 768, height: 1024 }),
    Object.freeze({ id: 'window', label: 'Window', width: 960, height: 640 }),
    Object.freeze({ id: 'desktop', label: 'Desktop', width: 1280, height: 800 }),
    Object.freeze({ id: 'wide', label: 'Wide', width: 1440, height: 900 }),
  ]);

  function presetLabel(p) {
    return `${p.label} (${p.width}×${p.height})`;
  }

  function findPresetById(id) {
    return PREVIEW_PRESETS.find((p) => p.id === id) || null;
  }

  function matchPreset(width, height) {
    const w = Number(width), h = Number(height);
    if (!Number.isFinite(w) || !Number.isFinite(h)) return null;
    return PREVIEW_PRESETS.find((p) => p.width === w && p.height === h) || null;
  }

  return { PREVIEW_PRESETS, presetLabel, findPresetById, matchPreset };
});
