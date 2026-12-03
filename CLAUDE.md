# Project Instructions for AI Agents

This file provides instructions and context for AI coding agents working on this project.

<!-- BEGIN BEADS INTEGRATION v:1 profile:minimal hash:1105d646 -->
## Beads Issue Tracker

This project uses **bd (beads)** for issue tracking. Run `bd prime` to see full workflow context and commands.

### Quick Reference

```bash
bd ready              # Find available work
bd show <id>          # View issue details
bd update <id> --claim  # Claim work
bd close <id>         # Complete work
```

### Rules

- Use `bd` for ALL task tracking — do NOT use TodoWrite, TaskCreate, or markdown TODO lists
- Run `bd prime` for detailed command reference and session close protocol
- Use `bd remember` for persistent knowledge — do NOT use MEMORY.md files

**Architecture in one line:** issues live in a local Dolt DB; sync uses `refs/dolt/data` on your git remote; `.beads/issues.jsonl` is a passive export. See https://github.com/gastownhall/beads/blob/main/docs/core-concepts/sync-concepts.md for details and anti-patterns.

## Agent Context Profiles

The managed Beads block is task-tracking guidance, not permission to override repository, user, or orchestrator instructions.

- **Conservative (default)**: Use `bd` for task tracking. Do not run git commits, git pushes, or Dolt remote sync unless explicitly asked. At handoff, report changed files, validation, and suggested next commands.
- **Minimal**: Keep tool instruction files as pointers to `bd prime`; use the same conservative git policy unless active instructions say otherwise.
- **Team-maintainer**: Only when the repository explicitly opts in, agents may close beads, run quality gates, commit, and push as part of session close. A current "do not commit" or "do not push" instruction still wins.

## Session Completion

This protocol applies when ending a Beads implementation workflow. It is subordinate to explicit user, repository, and orchestrator instructions.

1. **File issues for remaining work** - Create beads for anything that needs follow-up
2. **Run quality gates** (if code changed) - Tests, linters, builds
3. **Update issue status** - Close finished work, update in-progress items
4. **Handle git/sync by active profile**:
   ```bash
   # Conservative/minimal/default: report status and proposed commands; wait for approval.
   git status

   # Team-maintainer opt-in only, unless current instructions forbid it:
   git pull --rebase
   git push
   git status
   ```
5. **Hand off** - Summarize changes, validation, issue status, and any blocked sync/commit/push step

**Critical rules:**
- Explicit user or orchestrator instructions override this Beads block.
- Do not commit or push without clear authority from the active profile or the current user request.
- If a required sync or push is blocked, stop and report the exact command and error.
<!-- END BEADS INTEGRATION -->


## Build & Test

Requires Node.js, Python 3.8+ (for CUI's `tools/export_api.py`), `clang` (`wasm32` target), `wasm-ld`, and `tar`. The pinned CUI source from `cui.json` is fetched automatically into `build/cui/` (override with `CUI_DIR=/path/to/CUI`).

```sh
npm run build      # fetch pinned CUI (if needed) and build media/designer.wasm + media/runtime.js
npm test           # parity, codegen, fidelity, palette, outline, presets, extension, scroll, and smoke tests
npm run package    # build .vsix via @vscode/vsce
```

## Architecture Overview

Standalone VS Code custom editor extension for `*.cui.json` files (managed with Jujutsu `jj`). See `docs/cui-dependency.md` for the CUI dependency architecture.

## Conventions & Patterns

- Repository VCS is Jujutsu (`jj`), not Git.
- Generated build artifacts (`build/`, `media/designer.wasm`, `media/runtime.js`, `*.vsix`) are ignored and rebuilt from pinned `cui.json`.
- Always keep an `## [Unreleased]` section at the top of `CHANGELOG.md` updated with all notable changes (Added / Changed / Fixed) since the last release; on release, promote it to `## [<version>] - YYYY-MM-DD` so `.github/workflows/release.yml` publishes those notes directly into the GitHub Release via `scripts/release-notes.js`.
