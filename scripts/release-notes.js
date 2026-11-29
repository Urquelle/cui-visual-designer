// Extracts the release notes section for a given version from CHANGELOG.md.
// Usage: node scripts/release-notes.js <version> [changelogPath]
'use strict';
const fs = require('node:fs');
const path = require('node:path');

function extractReleaseNotes(markdown, version) {
  const clean = String(version || '').replace(/^v/i, '').trim();
  if (!clean) return '';
  const escaped = clean.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
  const lines = String(markdown || '').split(/\r?\n/);
  const headingRe = new RegExp(`^##\\s+\\[${escaped}\\](?:\\s|$)`);
  const nextHeadingRe = /^##\s+\[/;

  let start = -1;
  for (let i = 0; i < lines.length; i++) {
    if (headingRe.test(lines[i])) {
      start = i + 1;
      break;
    }
  }
  if (start < 0) return '';

  const out = [];
  for (let i = start; i < lines.length; i++) {
    if (nextHeadingRe.test(lines[i])) break;
    out.push(lines[i]);
  }
  return out.join('\n').trim();
}

if (require.main === module) {
  const version = process.argv[2];
  const file = process.argv[3] || path.join(__dirname, '..', 'CHANGELOG.md');
  if (!version || !fs.existsSync(file)) process.exit(0);
  const notes = extractReleaseNotes(fs.readFileSync(file, 'utf8'), version);
  if (notes) process.stdout.write(notes + '\n');
}

module.exports = { extractReleaseNotes };
