// Pure tree search/filtering for the designer outline panel.
// Used by media/designer.js in the webview and tested directly in Node.
(function (root, factory) {
  if (typeof module === 'object' && module.exports) module.exports = factory();
  else root.CuiOutline = factory();
})(typeof self !== 'undefined' ? self : this, function () {
  'use strict';

  const TEXT_KEYS = ['label', 'text', 'title', 'name', 'placeholder', 'opens', 'closes', 'on_click', 'on_change', 'on_submit', 'icon', 'bind'];

  function normalizeTokens(query) {
    return String(query || '').trim().toLowerCase().split(/\s+/).filter(Boolean);
  }

  function haystackOf(node, byType, names) {
    const spec = byType && byType[node.type];
    const p = node.props || {};
    const type = String(node.type || '').toLowerCase();
    const parts = [
      String(node.id || '').toLowerCase(),
      type,
      type.replace(/_/g, ' '),
      spec ? String(spec.title || '').toLowerCase() : '',
      spec ? String(spec.group || '').toLowerCase() : '',
    ];
    if (names && typeof names.get === 'function') {
      const bound = names.get(node.id);
      if (bound) parts.push(String(bound).toLowerCase());
    }
    for (const k of TEXT_KEYS) {
      if (p[k] !== undefined && p[k] !== null && p[k] !== '') {
        parts.push(String(p[k]).toLowerCase());
      }
    }
    return parts.join(' ');
  }

  function matchesNode(node, tokens, byType, names) {
    if (!tokens.length) return true;
    const hay = haystackOf(node, byType, names);
    return tokens.every((t) => hay.includes(t));
  }

  // Filters a design tree by free-text query (matching node id, C type, title,
  // group, state field, or text/event props). Keeps ancestor nodes of any match
  // so tree hierarchy stays readable, marking direct matches with `matched: true`
  // and context-only ancestors with `matched: false`.
  function filterOutline(rootNode, opts = {}) {
    const query = String(opts.query || '');
    const byType = opts.byType || {};
    const names = opts.names || null;
    const tokens = normalizeTokens(query);
    const active = tokens.length > 0;
    const rows = [];
    let total = 0;

    if (!rootNode) {
      return { active, query, total: 0, matched: 0, rows, matches: [] };
    }

    function visit(node, depth) {
      total++;
      const selfMatched = matchesNode(node, tokens, byType, names);
      const entry = { node, depth, matched: selfMatched };
      const idx = rows.length;
      rows.push(entry);

      let childMatched = false;
      for (const child of node.children || []) {
        if (visit(child, depth + 1)) childMatched = true;
      }

      if (!active || selfMatched || childMatched) return true;
      // Remove non-matching subtree from rows
      rows.splice(idx);
      return false;
    }

    visit(rootNode, 0);
    const matches = rows.filter((r) => r.matched).map((r) => r.node);
    return {
      active,
      query,
      total,
      matched: matches.length,
      rows,
      matches,
    };
  }

  return { normalizeTokens, haystackOf, matchesNode, filterOutline };
});
