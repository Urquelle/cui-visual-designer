# CI/CD & automatische Veröffentlichung im VS Code Marketplace

Dieses Repository nutzt GitHub Actions unter `https://github.com/Urquelle/cui-visual-designer`:

## Workflows

| Workflow | Datei | Auslöser | Aufgaben |
|---|---|---|---|
| **CI** | `.github/workflows/ci.yml` | Push (alle Branches, ohne `v*`-Tags), Pull Requests, manuell | Installiert `clang`/`lld`/`llvm` + Node 22, cached `build/cui` per `cui.json`, führt `npm run build`, `npm test` (alle 6 Suites inkl. Parität & Pixel-Fidelity) und `vsce package` aus und lädt die `.vsix` als Artefakt hoch. |
| **Release & Publish** | `.github/workflows/release.yml` | Tag-Push `v*` (z. B. `v0.3.1`), manuell (`dry_run`-Option) | Prüft Übereinstimmung zwischen Tag und `package.json`-Version, baut, testet, paketiert `.vsix` mit Commit-gepinnten Screenshot-URLs, veröffentlicht im VS Code Marketplace (`vsce publish --packagePath`) und erstellt das passende GitHub Release inkl. `.vsix`-Anhang. |

## Einmalige Einrichtung in GitHub

1. **Azure DevOps Personal Access Token (PAT) erstellen:**
   - In Azure DevOps unter *User Settings → Personal Access Tokens → New Token*
   - **Organization:** *All accessible organizations*
   - **Scope:** *Marketplace → Manage*
2. **Secret im GitHub-Repository hinterlegen:**
   - `https://github.com/Urquelle/cui-visual-designer/settings/secrets/actions`
   - Neues Repository-Secret anlegen:
     - Name: **`VSCE_PAT`**
     - Value: der erstellte Azure DevOps PAT

## Neue Version veröffentlichen

1. Version in `package.json` erhöhen (z. B. `0.3.0` → `0.3.1`).
2. Änderungen mit Jujutsu committen und pushen:
   ```sh
   jj describe -m "Release v0.3.1"
   jj bookmark set main -r @
   jj git push --bookmark main
   ```
3. Release-Tag `v0.3.1` erzeugen (entspricht exakt `v<version>` aus `package.json`):
   - Entweder direkt über GitHub (*Releases → Draft a new release → Choose a tag: `v0.3.1`*), oder lokal über Git:
     ```sh
     git tag v0.3.1 <commit-sha>
     git push origin v0.3.1
     ```
4. GitHub Actions startet automatisch **Release & Publish**, verifiziert Build & Tests, veröffentlicht die neue Version im VS Code Marketplace und hängt die `.vsix` an das GitHub Release an.

> **Tipp (Dry-Run vor dem ersten Release):** Über *Actions → Release & Publish → Run workflow* mit `dry_run = true` lässt sich die gesamte Release-Pipeline testen, ohne tatsächlich im Marketplace zu veröffentlichen.
