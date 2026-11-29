# CI/CD & automatische Veröffentlichung im VS Code Marketplace

Dieses Repository nutzt GitHub Actions unter `https://github.com/Urquelle/cui-visual-designer`:

## Workflows

| Workflow | Datei | Auslöser | Aufgaben |
|---|---|---|---|
| **CI** | `.github/workflows/ci.yml` | Push (alle Branches, ohne `v*`-Tags), Pull Requests, manuell | Installiert `clang`/`lld`/`llvm` + Node 22, cached `build/cui` per `cui.json`, führt `npm run build`, `npm test` (alle 9 Suites inkl. Parität & Pixel-Fidelity) und `vsce package` aus und lädt die `.vsix` als Artefakt hoch. |
| **Release & Publish** | `.github/workflows/release.yml` | Tag-Push `v*` (z. B. `v1.1.0`), manuell (`dry_run`-Option) | Prüft Übereinstimmung zwischen Tag und `package.json`-Version, baut, testet, paketiert `.vsix` mit Commit-gepinnten Screenshot-URLs, veröffentlicht im VS Code Marketplace (`vsce publish --packagePath`) und erstellt das passende GitHub Release inkl. `.vsix`-Anhang und Release-Notizen aus `CHANGELOG.md` (läuft auch dann durch, wenn der Marketplace-Upload fehlschlägt, solange Build, Tests und `.vsix`-Paketierung erfolgreich waren). |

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

Da das Repository ein nicht-colocated Jujutsu-Repo ist, laufen Bookmark-, Tag- und Push-Befehle vollständig über `jj`:

1. Änderungen seit dem letzten Release fortlaufend in `CHANGELOG.md` unter `## [Unreleased]` pflegen; beim Release auf `## [1.1.1] - YYYY-MM-DD` umschreiben, Version in `package.json` erhöhen und committen:
   ```sh
   jj commit -m "Release v1.1.1"
   ```
2. Bookmark `main` und Release-Tag `v1.1.1` auf den Release-Commit setzen und pushen:
   ```sh
   jj bookmark set main -r '@-'
   jj tag set v1.1.1 -r '@-'
   jj git push --bookmark main --tag v1.1.1
   ```
3. GitHub Actions startet automatisch **Release & Publish**, verifiziert Build & Tests, veröffentlicht die neue Version im VS Code Marketplace und erstellt das GitHub Release mit den Release-Notizen aus `CHANGELOG.md` + `.vsix`-Anhang (auch falls das Marketplace-Publishing fehlschlagen sollte).

> **Tipp (Dry-Run vor dem ersten Release):** Über *Actions → Release & Publish → Run workflow* mit `dry_run = true` lässt sich die gesamte Release-Pipeline testen, ohne tatsächlich im Marketplace zu veröffentlichen.
