// Resolves and (when needed) fetches the pinned CUI source tree.
// Resolution order:
//   1. CUI_DIR environment variable (local checkout for offline/parallel work)
//   2. Cached GitHub archive in build/cui/<rev> matching cui.json
'use strict';

const { createHash } = require('node:crypto');
const { execFileSync } = require('node:child_process');
const { existsSync, mkdirSync, readFileSync, renameSync, rmSync, writeFileSync } = require('node:fs');
const path = require('node:path');

const REPO_ROOT = path.resolve(__dirname, '..');
const MANIFEST_PATH = path.join(REPO_ROOT, 'cui.json');

function readCuiManifest() {
  const data = JSON.parse(readFileSync(MANIFEST_PATH, 'utf8'));
  if (!data.repo || !data.rev) {
    throw new Error(`Invalid cui.json: expected "repo" and "rev" fields in ${MANIFEST_PATH}`);
  }
  return data;
}

function validateCuiDir(dir, sourceLabel) {
  const required = ['include/cui/cui.h', 'include/cui/cui_icons.h', 'src/cui_internal.h', 'web/host/web_host.h'];
  for (const rel of required) {
    if (!existsSync(path.join(dir, rel))) {
      throw new Error(`Invalid CUI directory (${sourceLabel}): missing ${rel} in ${dir}`);
    }
  }
  return dir;
}

function getCachedCuiDir(manifest = readCuiManifest()) {
  return path.join(REPO_ROOT, 'build', 'cui', manifest.rev);
}

// Synchronous lookup used by test scripts after `npm run build` (or with CUI_DIR).
function resolveCuiDir() {
  if (process.env.CUI_DIR && process.env.CUI_DIR.trim()) {
    return validateCuiDir(path.resolve(process.env.CUI_DIR.trim()), 'CUI_DIR');
  }
  const manifest = readCuiManifest();
  const cached = getCachedCuiDir(manifest);
  const marker = path.join(cached, '.cui-ready');
  if (existsSync(marker) && readFileSync(marker, 'utf8').trim() === manifest.rev) {
    return validateCuiDir(cached, `cache ${manifest.rev.slice(0, 12)}`);
  }
  throw new Error(
    `CUI source not found at ${cached}. Run "npm run build" to fetch pinned CUI (${manifest.rev.slice(0, 12)}) or set CUI_DIR.`
  );
}

// Ensures the pinned CUI sources are available locally, fetching from GitHub if not cached.
async function ensureCuiDir() {
  if (process.env.CUI_DIR && process.env.CUI_DIR.trim()) {
    const dir = validateCuiDir(path.resolve(process.env.CUI_DIR.trim()), 'CUI_DIR');
    console.log(`cui: using local CUI_DIR=${dir}`);
    return dir;
  }

  const manifest = readCuiManifest();
  const cached = getCachedCuiDir(manifest);
  const marker = path.join(cached, '.cui-ready');
  if (existsSync(marker) && readFileSync(marker, 'utf8').trim() === manifest.rev) {
    return validateCuiDir(cached, `cache ${manifest.rev.slice(0, 12)}`);
  }

  const baseRepo = manifest.repo.replace(/\.git$/, '').replace(/\/+$/, '');
  const archiveUrl = `${baseRepo}/archive/${manifest.rev}.tar.gz`;
  console.log(`cui: fetching ${archiveUrl}`);

  const response = await fetch(archiveUrl, { redirect: 'follow' });
  if (!response.ok) {
    throw new Error(`Failed to fetch CUI archive (${response.status} ${response.statusText}): ${archiveUrl}`);
  }
  const archiveBytes = Buffer.from(await response.arrayBuffer());
  const actualSha256 = createHash('sha256').update(archiveBytes).digest('hex');

  if (manifest.sha256 && manifest.sha256.toLowerCase() !== actualSha256) {
    throw new Error(
      `SHA-256 mismatch for CUI archive ${manifest.rev}:\n  expected: ${manifest.sha256}\n  actual:   ${actualSha256}`
    );
  }

  const cacheParent = path.dirname(cached);
  mkdirSync(cacheParent, { recursive: true });
  const stamp = `${process.pid}-${Date.now()}`;
  const archivePath = path.join(cacheParent, `${manifest.rev}-${stamp}.tar.gz`);
  const stagingDir = path.join(cacheParent, `.tmp-${manifest.rev}-${stamp}`);

  try {
    writeFileSync(archivePath, archiveBytes);
    mkdirSync(stagingDir, { recursive: true });
    execFileSync('tar', ['-xzf', archivePath, '--strip-components=1', '-C', stagingDir], { stdio: 'inherit' });
    validateCuiDir(stagingDir, `fetched ${manifest.rev.slice(0, 12)}`);
    writeFileSync(path.join(stagingDir, '.cui-ready'), `${manifest.rev}\n`, 'utf8');
    if (existsSync(cached)) rmSync(cached, { recursive: true, force: true });
    renameSync(stagingDir, cached);
    console.log(`cui: cached ${manifest.rev.slice(0, 12)} (sha256=${actualSha256})`);
    return cached;
  } finally {
    if (existsSync(archivePath)) rmSync(archivePath, { force: true });
    if (existsSync(stagingDir)) rmSync(stagingDir, { recursive: true, force: true });
  }
}

module.exports = {
  REPO_ROOT,
  readCuiManifest,
  getCachedCuiDir,
  resolveCuiDir,
  ensureCuiDir,
};

if (require.main === module) {
  ensureCuiDir().then(
    (dir) => console.log(dir),
    (err) => {
      console.error(err.message || err);
      process.exit(1);
    }
  );
}
