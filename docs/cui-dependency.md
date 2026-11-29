# Abhängigkeit zu CUI — Analyse, Bewertung und Vorgehen

> Zugehöriges Beads-Issue: `cui-vscode-djk`  
> Stand: 2026-11-29

Die Extension `cui-visual-designer` stammte ursprünglich aus dem Unterverzeichnis `editors/vscode` eines Forks des CUI-Monorepos (`Urquelle/CUI`, Upstream `yappologistic/CUI`) und liegt nun in einem eigenständigen, mit **Jujutsu (`jj`)** verwalteten Repository (`cui-vscode`).

Dieses Dokument erfasst alle bestehenden Abhängigkeiten zu CUI, bewertet die daraus resultierenden Risiken und erarbeitet das konkrete Vorgehen für Build (`cui-vscode-ct0`) und CI/CD (`cui-vscode-46b`).

---

## 1. Ermittelte Abhängigkeiten zu CUI

### 1.1 Build-Zeit: Direkte C-/WASM-Quellcode-Abhängigkeiten

Für die Live-Vorschau kompiliert der Build die echte CUI-Bibliothek zusammen mit dem Designer-Interpreter (`native/designer.c`) per `clang --target=wasm32` und `wasm-ld` zu `media/designer.wasm` (~567 KB) und kopiert `media/runtime.js` (~7 KB).

Benötigte Dateien aus dem CUI-Repository:

| CUI-Pfad | Verwendung in `cui-vscode` | Art der Kopplung |
|---|---|---|
| `include/cui/cui.h` | Öffentliche CUI-API (Build & `codegen.test.js`) | Public API |
| `include/cui/cui_icons.h` | Icon-Konstanten; Build erzeugt daraus `build/dsg_icons.inc` für `native/designer.c` | Public API + Header-Parsing |
| `src/cui_internal.h` | Direkt inkludiert von `native/designer.c:7` | **Interna (White-Box)** |
| `src/cui_*.c` | Alle CUI-Quellcodedateien, kompiliert zu `wasm32`-Objekten | Quellcode-Build |
| `src/render/cui_render_sw.c` | Software-Renderer für den Preview-Framebuffer | Quellcode-Build |
| `web/shim/include/*` & `web/shim/libc.c` | Freestanding-`libc`-Shim für `wasm32` | **Interne Web-Doku-Infrastruktur** |
| `web/host/web_host.h` & `web/host/web_host.c` | WASM-Host-Schnittstelle (`web_boot`, `web_alloc`, `web_free`, `inst_*`) | **Interne Web-Doku-Infrastruktur** |
| `web/site/js/runtime.js` | Unverändert nach `media/runtime.js` kopiert (WASM-Loader & JS-Bindings `js_*`, `math_*`) | **Interne Web-Doku-Infrastruktur** |

**Wichtige Detail-Erkenntnis zu `src/cui_internal.h`:**  
`native/designer.c` benötigt `cui_internal.h` aktuell für genau **vier Zeilen** (Zeilen 1319, 1322, 1324, 1356–1357):
- `ui->node_count` (Anzahl angelegter UI-Nodes vor/nach dem Rendern eines Designer-Knotens)
- `ui->nodes[first].first` (Auswahl des inneren Panels bei Dialog/Sheet statt Scrim)
- `dsg_last_ui->nodes[k].rect` (Abfrage der berechneten Layout-Rechtecke für Selektion und Drop-Targets)

### 1.2 Test-Zeit-Abhängigkeiten

| Test | CUI-Abhängigkeit | Aktueller Status im Standalone-Repo |
|---|---|---|
| `test/extension.test.js` | **Keine** | Läuft sofort grün (`node test/extension.test.js`) |
| `test/smoke.mjs` | Nur gebaute `media/designer.wasm` + `media/runtime.js` | Fehlt, da Build-Artefakte nicht erzeugt sind |
| `test/codegen.test.js` | Benötigt `CUI/include` (`clang -std=c99 -fsyntax-only -Wall -Wextra -Werror`) | Defekter Relativpfad `../../..` |
| `test/fidelity.mjs` | Benötigt `CUI/include`, `CUI/src`, `CUI/web/shim/include`, `CUI/web/host/web_host.h`, `build/obj/*.o`, `media/runtime.js`, `media/designer.wasm` | Defekte Relativpfade `../..` und `../../../../web/host/web_host.h` |

### 1.3 Semantische / API-Vertrags-Abhängigkeiten (implizit)

Auch ohne Quellcode-Dateien bestehen enge semantische Verträge zwischen Designer und CUI-Version:
- `media/components.js` & `media/codegen.js`: Bilden 93 CUI-Komponenten, deren Option-Structs, Enum-Werte (`CUI_ALIGN_*`, `CUI_BUTTON_*`, `CUI_TONE_*`, `CUI_COLOR_*` usw.) und die generierten `#include <cui/cui.h>` / `#include <cui/cui_icons.h>` ab.
- `media/designer.js`: Spiegelt Enum-Reihenfolgen aus `cui.h` (`KEYS` = `cui_key`, `ACCENTS` = `cui_accent`, `CURSORS`) und ruft direkt Exporte aus `web_host.c` (`inst_*`, `web_free`) auf.
- `native/designer.c`: Muss 1:1 mit `media/codegen.js` übereinstimmen (abgesichert durch den Pixelvergleich in `test/fidelity.mjs`).

### 1.4 Gebrochene Monorepo-Annahmen & Altlasten

Folgende Stellen setzen noch die alte Pfadstruktur `CUI/editors/vscode` voraus:
- `build.sh:9-10` — `ROOT="$(cd "$HERE/../.." && pwd)"`, `WEB="$ROOT/web"`; nutzt zudem `bash` und GNU-`sed` (`\L\1\E`), was unter Windows ohne Zusatz-Tools fehlschlägt (lokal vorhanden: `clang`, `wasm-ld`, `node`, `python`; nicht vorhanden: `sed`).
- `native/designer.c:9` — `#include "../../../web/host/web_host.h"`
- `test/codegen.test.js:6` — `path.resolve(__dirname, '../../..')`
- `test/fidelity.mjs:16,69` — `path.resolve(HERE, '../..')` und `#include "../../../../web/host/web_host.h"`
- `media/designer.js:647` — Fehlermeldung nennt `editors/vscode/build.sh`
- `package.json:10` — `repository` verweist auf `Urquelle/CUI.git` mit `"directory": "editors/vscode"`
- `README.md` — Bild-Links (`raw.githubusercontent.com/Urquelle/CUI/.../editors/vscode/docs/...`) und Build-Befehle verweisen noch auf das Monorepo-Unterverzeichnis.

### 1.5 Laufzeit-Abhängigkeit für Endnutzer (`.vsix`)

Für Endnutzer besteht **keine** Abhängigkeit zum CUI-Quellcode: Das gepackte `.vsix` liefert `media/designer.wasm` und `media/runtime.js` vollständig selbst mit.

---

## 2. Bewertung

| Dimension | Einschätzung | Begründung |
|---|---|---|
| **Kopplungstiefe** | **Hoch (Source- & Interna-Level)** | Nicht nur Public Headers: CUI-Quellcode, `src/cui_internal.h` und `web/`-Hilfscode werden gemeinsam nach WASM kompiliert. Ein rein binärer Bezug von CUI ist nicht möglich. |
| **API-Drift-Risiko** | **Hoch** | CUI entwickelt sich aktiv weiter; Änderungen an `cui_internal.h`, `web_host.h` oder Komponenten-Optionen brechen den Build sofort. Ein ungepinntes Verfolgen von `main` würde Builds und CI unzuverlässig machen → **striktes Pinning auf einen exakten Commit (oder Tag) ist Pflicht**. |
| **VCS-Kompatibilität (`jj`)** | **Kritische Rahmenbedingung** | Dieses Repo nutzt **Jujutsu (`jj`)**. Native Unterstützung für Git-Submodule ist in `jj` weiterhin unvollständig und führt zu Reibung im Arbeitsalltag → **Git-Submodule sind ungeeignet**. |
| **Plattform / Toolchain** | **Mittel → leicht lösbar** | `clang` + `wasm-ld` + `node` sind lokal (Windows) und in CI (Linux/Ubuntu) gut verfügbar. `build.sh` scheitert unter Windows an `bash`/GNU-`sed`. Ein Node.js-Build-Skript eliminiert diese Hürde plattformübergreifend. |
| **Lizenz** | **Unkritisch (MIT / MIT)** | Sowohl `yappologistic/CUI` als auch `cui-vscode` stehen unter der MIT-Lizenz. Quellcode-Fetch, ggf. Vendoring sowie das Bundeln von `designer.wasm` und `runtime.js` im `.vsix` sind lizenzrechtlich sauber (MIT-Hinweis beibehalten). |
| **Endnutzer-Erfahrung** | **Sehr gut** | Vollständig gekapseltes `.vsix` ohne externe Laufzeitabhängigkeiten. |

---

## 3. Vergleich der Optionen & empfohlenes Vorgehen

### Option A (Empfohlen): Gepinnter Source-Fetch per Manifest (`cui.json`) + lokaler `CUI_DIR`-Override

Eine kleine Lock-Datei im Repo (z. B. `cui.json`) pinnt die exakte CUI-Version:

```json
{
  "repo": "https://github.com/yappologistic/CUI",
  "rev": "<40-stelliger-commit-sha>",
  "sha256": "<optional-tarball-sha256>"
}
```

Ein Node-Skript (aufgerufen durch `npm run build` / `npm test`) löst das CUI-Verzeichnis in klarer Reihenfolge auf:
1. Ist `CUI_DIR` gesetzt (z. B. lokaler Checkout beim gleichzeitigen Entwickeln an CUI + Designer), wird dieses Verzeichnis genutzt.
2. Sonst lädt das Skript das GitHub-Archiv (`.tar.gz`/`.zip`) des gepinnten Commits einmalig in ein ignoriertes Cache-Verzeichnis (z. B. `build/cui/<rev>/`) herunter, prüft optional den SHA-256-Hash und entpackt es dort.

**Vorteile:**
- **100 % Jujutsu-kompatibel** (keine `.gitmodules`, kein fremder C-Code in `jj diff` / `jj log`).
- **Reproduzierbare Builds** lokal und in CI durch exakten Commit-Pin (plus Hash-Prüfung).
- **Bewusste, kontrollierte CUI-Updates**: Commit in `cui.json` erhöhen → `npm run build && npm test` (inkl. `codegen.test.js` & `fidelity.mjs`) → eventuelle Anpassungen an `components.js` / `codegen.js` / `designer.c` → sauberer Commit.
- **Plattformübergreifend** (Windows & Linux) ohne Abhängigkeit zu `git`, `bash` oder GNU-`sed`.
- **CI-freundlich**: GitHub Actions kann `build/cui` direkt über den Hash von `cui.json` cachen.

**Nachteile:**
- Einmaliger Netzwerkzugriff pro neuer CUI-Revision (außer `CUI_DIR` ist gesetzt).
- Abhängig von der Erreichbarkeit des gewählten GitHub-Repos für diesen Commit (durch Cache / eigenen Fork abfederbar).

### Option B (Alternative): Minimales Vendoring in `vendor/cui/`

Ein Sync-Skript kopiert ausschließlich die benötigten Teilmengen (`LICENSE`, `include/`, `src/`, `web/shim/`, `web/host/`, `web/site/js/runtime.js`) samt `UPSTREAM.json` direkt ins Repository.

**Vorteile:**
- Vollständig offline-fähig, auch wenn Upstream verschwindet oder Force-Pushes macht.
- Reguläre Dateien → vollständig `jj`-kompatibel.

**Nachteile:**
- Dupliziert den CUI-Quellcode im eigenen Repo; größere Diffs bei jedem CUI-Update; Risiko unbeabsichtigter lokaler Patches in `vendor/cui/`.

### Option C (Nicht empfohlen): Git-Submodule

- Wegen mangelnder nativer `jj`-Submodule-Unterstützung klar ausgeschlossen.

---

## 4. Beschlossenes Vorgehen & Umsetzungsplan

### Festgelegte Entscheidungen
- **Bezugsstrategie:** **Option A** — Gepinnter Source-Fetch über `cui.json` (Repo-URL + exakter Commit-SHA + optionaler SHA-256-Hash) in das ignorierte Cache-Verzeichnis `build/cui/<rev>/`, kombiniert mit optionalem lokalem `CUI_DIR`-Override für Offline- und Parallel-Entwicklung.
- **Maßgebliche Quelle:** **`https://github.com/yappologistic/CUI`** (Upstream-Hauptrepository).

### Umsetzungsplan (Übergang in `cui-vscode-ct0` & `cui-vscode-46b`)

1. **Basis-Commit ermitteln & in `cui.json` pinnen**:
   - Den passenden `yappologistic/CUI`-Commit bestimmen, der mit dem aktuellen Stand `0.3.0` (`native/designer.c`, `media/components.js`, `media/codegen.js`, alle 6 Samples inkl. `fidelity.mjs`) vollständig baut und grün testet, und in `cui.json` festschreiben.
2. **Hardcodierte Monorepo-Pfade bereinigen**:
   - `native/designer.c:9`: `#include "../../../web/host/web_host.h"` → `#include "web_host.h"` (über `-I <CUI_DIR>/web/host`).
   - `test/fidelity.mjs:69`: `#include "../../../../web/host/web_host.h"` → `#include "web_host.h"` (über `-I <CUI_DIR>/web/host`).
   - `test/codegen.test.js` & `test/fidelity.mjs`: CUI-Pfad über gemeinsamen Resolver (`CUI_DIR` bzw. `build/cui/<rev>`) beziehen statt `../../..`.
   - `media/designer.js:647`: Hinweistext auf `npm run build` statt `editors/vscode/build.sh` aktualisieren.
3. **Plattformübergreifenden Build umsetzen (`cui-vscode-ct0`)**:
   - `build.sh` durch `scripts/build.mjs` (Node.js) ersetzen (oder `build.sh` als dünnen Wrapper behalten):
     - CUI auflösen / herunterladen (`scripts/cui.mjs`)
     - `build/dsg_icons.inc` in JS aus `include/cui/cui_icons.h` erzeugen (kein GNU-`sed` mehr nötig)
     - Parallel-Kompilierung mit `clang --target=wasm32` und Linken mit `wasm-ld` → `media/designer.wasm`
     - `web/site/js/runtime.js` → `media/runtime.js` kopieren
   - `.gitignore` ergänzen: `build/`, `media/designer.wasm`, `media/runtime.js` (generierte Build-Artefakte gehören nicht ins VCS).
   - `package.json` (`repository`, `scripts.build`, `scripts.package`, `scripts.test`) und `README.md` (Links, Build-Anleitung) auf das Standalone-Repo aktualisieren.
   - `npm run build`, `npm test` (alle 4 Tests inkl. `fidelity.mjs`) und `npm run package` verifizieren.
4. **Mittelfristige Entkopplung (optionales Follow-up)**:
   - Die 4 Zeilen `cui_internal.h`-Zugriff in `native/designer.c` hinter einem winzigen Adapter isolieren (oder langfristig eine kleine öffentliche Rect-Query-Funktion in CUI anregen), um Bruchstellen bei CUI-Updates zu minimieren.
5. **CI/CD & Marketplace (`cui-vscode-46b`)**:
   - Workflow installiert LLVM (`clang` + `wasm-ld`) und Node.js, cached `build/cui` anhand `cui.json`, führt `npm run build`, `npm test` und bei Release-Tags `vsce package` / `vsce publish` aus.
