// Pure search and group filtering for the component palette.
// Used by media/designer.js in the webview and tested directly in Node.
(function (root, factory) {
  if (typeof module === 'object' && module.exports) module.exports = factory();
  else root.CuiPalette = factory();
})(typeof self !== 'undefined' ? self : this, function () {
  'use strict';

  function normalizeTokens(query) {
    return String(query || '').trim().toLowerCase().split(/\s+/).filter(Boolean);
  }

  function haystackOf(c) {
    const type = String(c.type || '').toLowerCase();
    return `${String(c.title || '').toLowerCase()} ${type} ${type.replace(/_/g, ' ')} ${String(c.group || '').toLowerCase()} ${String(c.note || '').toLowerCase()}`;
  }

  function matchesComponent(c, tokens, group) {
    if (group && c.group !== group) return false;
    if (!tokens.length) return true;
    const hay = haystackOf(c);
    return tokens.every((t) => hay.includes(t));
  }

  function rankComponent(c, tokens) {
    if (!tokens.length) return 0;
    const title = String(c.title || '').toLowerCase();
    const type = String(c.type || '').toLowerCase();
    const full = tokens.join(' ');
    const under = tokens.join('_');
    if (title === full || type === under || type === full) return 4;
    if (title.startsWith(full) || type.startsWith(under) || type.startsWith(full)) return 3;
    if (tokens.every((t) => title.includes(t) || type.includes(t))) return 2;
    return 1;
  }

  // Filters components by free-text query (matching title, type, group, or note)
  // and optional group name. Returns grouped results and a flat ordered item list.
  function filterPalette(components, groups, opts = {}) {
    const query = String(opts.query || '');
    const group = String(opts.group || '');
    const tokens = normalizeTokens(query);
    const active = tokens.length > 0 || group.length > 0;
    const grouped = [];
    const flat = [];

    for (const g of groups) {
      if (group && g !== group) continue;
      const allInGroup = components.filter((c) => c.group === g);
      let items = allInGroup.filter((c) => matchesComponent(c, tokens, group));
      if (tokens.length) {
        items = items
          .map((c, idx) => ({ c, idx, rank: rankComponent(c, tokens) }))
          .sort((a, b) => b.rank - a.rank || a.idx - b.idx)
          .map((x) => x.c);
      }
      if (!active || items.length > 0) {
        grouped.push({ group: g, total: allInGroup.length, items });
        for (const c of items) flat.push(c);
      }
    }

    return {
      active,
      query,
      group,
      total: components.length,
      matched: flat.length,
      groups: grouped,
      items: flat,
    };
  }

  return { normalizeTokens, matchesComponent, rankComponent, filterPalette };
});
