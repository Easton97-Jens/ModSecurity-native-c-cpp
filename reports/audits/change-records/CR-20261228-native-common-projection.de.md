# Change Record: CR-20261228-native-common-projection

**Sprache:** [English](CR-20261228-native-common-projection.md) | Deutsch



## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261228-native-common-projection |
| Datum (UTC) | 2026-12-28 |
| Basis-Revision | `a0ccc76eb1a91c65a7c38cd23a3101d156831d03` |

## Motivation und Problemstellung

Der erste offizielle native Submodul-Update-Lauf stoppt bei der Common-Dokumentationsprojektion mit `unrecognized Common prose contract`. Zwei alte Service-Textumschreibungen erwarten entfernte Envoy-/Traefik-Prosa. Die native Common-Konfigurationsreferenz beschreibt bereits den aktuellen C-Runtime-Parser. [Fehlgeschlagener Updater-Lauf](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/actions/runs/52235876017).

## Akzeptanzkriterien

- Native Runtime-Parserreferenzen erhalten und Updater-Änderungen daran ablehnen.
- Registrierte Design-/Direktivenprojektionen und alle bestehenden Herkunfts-, Modus- und Pfadkontrollen erhalten.
- Fehler reproduzieren, vollständige Projektionssuite und kanonische Workflow-Linter bestehen.
- C/C++-Laufzeitquellen und Framework-/MRTS-Pins unverändert lassen.

## Implementierungsentscheidung und Begründung

Die beiden veralteten Common-Konfigurationsprosaeinträge entfallen aus dem Projektorregister. Dieselben Pfade entfallen aus Wartungsbranch-Allowlist, tatsächlicher Publisher-Raw-Diff-Prüfung und Stagingliste. Dadurch hat der Projektionsschreiber weniger Ausgabepfade. Unbekannte Prosa der übrigen registrierten Dokumente wird weiterhin abgelehnt; ein permissiver Fallback wird nicht eingeführt.

## Geänderte Dateien

- `ci/tools/submodule-document-projection.py`: alte Service-Textumschreibungen entfernen.
- `.github/workflows/update-submodules.yml`: zugehörige Publisher-Pfade einschränken.
- `ci/tools/test-common-design-projection.py`: drei Regressionsmethoden für versionierte native Dokumente, Ablehnung als Projektionsziel und tatsächliche Publisher-Pfadablehnung.
- Dieser Change Record und sein englisches Gegenstück. Keine Indexänderung.

## Ausgeführte Befehle

Die Befehle liefen im eigenen Linux-Checkout. `run` bezeichnet den Task-Root, `root=$run/src/native-common-projection-candidate` und `frame=$run/src/framework-native-crs-ready-clean` (db6a405). Python stammt aus der vorhandenen Framework-eigenen Umgebung.

| Exakter Befehl | Beobachtetes Ergebnis |
| --- | --- |
| `"$run/venv/bin/python" -B ci/tools/test-common-design-projection.py -v` | 0; 29 Tests bestehen |
| `"$run/venv/bin/python" -B ci/tools/submodule-document-projection.py project-common-documents --repo-root "$root" --parent-sha a0ccc76eb1a91c65a7c38cd23a3101d156831d03` | 0; sechs versionierte Dokumente bleiben bytegleich |
| `"$run/venv/bin/python" -B ci/tools/submodule-document-projection.py restore-common-documents --repo-root "$root" --parent-sha a0ccc76eb1a91c65a7c38cd23a3101d156831d03` | 0; Roundtrip erhält die nativen Dokumente |
| `"$run/venv/bin/python" -B "$frame/connector_suite/modsecurity_connector_ci/tools/lint_workflows.py"` | 0; kanonischer Workflow-Adapter |
| `"$run/runtime/ci-tools/security-tools/zizmor" --offline .github/workflows` | 0; vorhandene 62 Suppressions unverändert |

Vor dem Fix liefen die drei neuen Testmethoden ausdrücklich gegen den unveränderten Basisprojektor/-workflow. Sie reproduzierten vier fehlgeschlagene Subtests und einen Error in drei Testmethoden. Die vollständige korrigierte Suite besteht. Ein erster Lint-Aufruf nutzte das falsche RUNNER_TEMP-Werkzeugverzeichnis; der korrigierte Aufruf nutzt das vorhandene `$run/runtime/ci-tools` und besteht. Kein Werkzeug wurde installiert oder ersetzt.

## Security-Auswirkung

Dies ist eine Kompatibilitätskorrektur der Dokumentationsprojektion. Die registrierte Schreiboberfläche wird verkleinert. Parent-/Kandidatenidentität, exakte Origins, Gitlink-Modi, Artefaktversiegelung, private Namespace-Kontrollen, Non-Fork-/master-Publisher-Grenzen und unabhängige Gates bleiben erhalten. Der Kandidat kann native Parserreferenzen nicht als Projektionsausgaben liefern.

## Runtime-Evidence

Für diesen reinen CI-Patch wurde keine Connector-Runtime-Evidence erhoben oder beansprucht. Ausgeführter Projektor und Dateisystem-/Git-Kontrollen belegen ausschließlich Dokumentationsübernahme. Andere Abnahmeläufe behalten ihre eigenen Quellumfänge.

## Bekannte Einschränkungen

Der vollständige gehostete Updater wurde mit dieser Korrektur auf master noch nicht wiederholt. Gewöhnliche native Checks benötigen weiterhin die offizielle Übernahme des neueren Frameworks. Bevor der ausschließlich von master veröffentlichende Updater den Abhängigkeits-PR erzeugen kann, braucht die Bootstrap-Reparatur eine gesondert freigegebene Integration.

## Verbleibende Risiken

Spätere Updater-Stufen können weitere unabhängige Probleme zeigen. Der fokussierte Erfolg belegt weder eine grüne gehostete Pipeline noch einen abgeschlossenen Abhängigkeitshandoff oder ein Produktionsrelease.

## Nicht ausgeführte Prüfungen mit Begründung

Gehostete Prüfungen des aktuellen Heads und der offizielle Post-Merge-Updater warten auf Veröffentlichung/Integration. Native Runtime-, Protokoll-, Last- und Stabilitätstests wurden für diesen ausschließlich die CI-Projektion ändernden Patch nicht wiederholt; frühere Nachweise werden nicht umetikettiert.

## Finaler Diff- und Review-Status

Der Review umfasst die drei CI-Dateien und dieses Record-Paar. Abhängigkeitspins, C/C++-Implementierungen, Credentials, Scannerbefunde und lokale Rohlogs sind nicht enthalten. Vor Veröffentlichung müssen Secrets- sowie finale Record-/Diffprüfungen bestehen; aktuelle gehostete Ergebnisse bleiben getrennt.
