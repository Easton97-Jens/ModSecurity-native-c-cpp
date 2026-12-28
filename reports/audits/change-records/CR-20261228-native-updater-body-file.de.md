# Change Record: CR-20261228-native-updater-body-file

**Sprache:** [English](CR-20261228-native-updater-body-file.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261228-native-updater-body-file |
| Datum (UTC) | 2026-12-28 |
| Basis-Revision | `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` |

## Motivation und Problemstellung

Der Publisher für vorhandene PRs verwendet pr_body sowohl für den entfernten Beschreibungstext als auch für den Namen der erzeugten Markdown-Datei. Eine wiederholte Identitätsprüfung ersetzt den Dateinamen vor gh pr edit --body-file durch die vorhandene Beschreibung. Der offizielle Updater kann deshalb seinen Wartungsbranch aktualisieren und anschließend die Beschreibung des Draft-PRs nicht aktualisieren.

## Akzeptanzkriterien

Ein vorhandener autorisierter Draft-PR muss nach erneuter Identitätsprüfung die erzeugte Beschreibungsdatei lesen. Kurze und lange vorhandene Beschreibungen müssen funktionieren. Falscher Head, Nicht-Draft-Status, fremdes Repository und fehlender Marker müssen weiter vor jeder Änderung abgewiesen werden.

## Implementierungsentscheidung und Begründung

Der erzeugte Dateiname erhält die eigene Variable pr_body_file bei Zuweisung, cat-Ziel und beiden --body-file-Aufrufen. Die bestehende Identitätsfunktion und sämtliche Prüfungen bleiben erhalten. Es ändern sich vier Variablenverwendungen innerhalb der vorhandenen Workflow-YAML; keine Runtime-Helferdatei kommt hinzu.

## Geänderte Dateien

Ausschließlich .github/workflows/update-submodules.yml und dieses englisch/deutsche Change-Record-Paar. Keine Framework- oder MRTS-Gitlinks, Komponenten-Pins, Zugangsdaten, Rechte oder C/C++-Produktquellen ändern sich. Das getrennt versionierte Framework besitzt Offline-Regression und geschlossene Publisher-Strukturzulassung.

## Ausgeführte Befehle

Der offizielle Befehl new-change-record.py create erzeugt dieses Paar mit nativer Basis a54bd69c94bd34dec17aeac4f7788dd14ec395de. Der Offline-Harness der versionierten Shell besteht zwölf ursprüngliche/korrigierte Erwartungen, ohne Netzwerk, Zugangsdaten, Git-Push oder echte PR-Änderung. Die kanonische kombinierte Validierung v5 besteht 36 fokussierte Framework-Methoden und den vollständigen nativen Kandidatenbefehl make quick-check (Exit 0), mit Framework-Basis fbc096d samt getrennt geprüftem Übergabe-/Vertragsdiff. Offizielle Inventar-/Archivprüfungen und unabhängiger Staging-Auswahlnachweis mit 50 Ausführungen/60 Fällen bestehen. Die reine Entwicklungsprojektion des verschachtelten Frameworks stellt Dokumentationslinks bereit, ohne den aufgezeichneten Gitlink zu ändern. Finale Record-, Sprachpaar-, begrenzte Secrets- und Staging-Diff-Prüfungen werden vor Veröffentlichung wiederholt.

## Security-Auswirkung

Der Maintainer hat die Veröffentlichung dieser geprüften Korrektur ausdrücklich freigegeben. Authentifizierung, App-Rechte, Token-Geltung, PR-Identität, Draft-Pflicht, genauer Head, Marker und Gate-Kontrollen bleiben durchgesetzt. Bestätigt ist ein Veröffentlichungsfehler; ein Exploit oder Privilegienauswirkung ist nicht nachgewiesen. Dieser Record erhebt keinen weitergehenden Sicherheitsanspruch.

## Runtime-Evidence

Für die reine Workflow-Variablenkorrektur wird kein Connector-Hostlauf beansprucht. Die Offline-Prüfungen beobachten die ausgewählte Shell und das synthetische Edit-Ergebnis, keine echte GitHub-Veröffentlichung oder C/C++-Runtime.

## Bekannte Einschränkungen

Der aktuelle offizielle Updater führt bis zur getrennten Integration dieses PRs den alten Master-Workflow aus. Bestehende Fehlversuche und Teilveröffentlichung bleiben dokumentiert. Framework-Vertragslieferung und offizielle Pin-Übernahme sind getrennte Voraussetzungen für aktuelle Head-CI.

## Verbleibende Risiken

Nach autorisierter Master-Integration muss eine echte offizielle Aktualisierung eines vorhandenen PRs erneut laufen. Reguläre Lease-, Identitäts-, Default-Branch- und Validierungskontrollen bleiben maßgeblich; ein Offline-PASS ersetzt diesen Lauf nicht.

## Nicht ausgeführte Prüfungen mit Begründung

Aktuelle gehostete Head-CI benötigt Veröffentlichung. Ein echter offizieller Updater-Wiederholungslauf benötigt getrennt autorisierte Master-Integration. Die finale Produktionsabnahme bleibt eine gesonderte Aufgabe am endgültigen exakten Native-/Framework-Tupel.

## Finaler Diff- und Review-Status

Der Workflow-Diff entspricht dem durch den Maintainer geprüften Vier-Verwendungen-Patch. Vollständiger lokaler Kandidaten-Quick-Check und 36 fokussierte Framework-Methoden bestehen. Genau drei native Pfade sind ausgewählt; finale gepaarte Dokumentation, begrenzter Secrets-Scan und Staging-Pfadkontrolle erfolgen vor Veröffentlichung. Keine öffentlichen Pin-Änderungen, privaten Rohlogs oder Zugangsdaten sind enthalten. Gehostete aktuelle Head-CI und eine echte offizielle Veröffentlichung bleiben getrennt.

Nach dem ausdrücklich freigegebenen nativen PR #7 übernimmt dieser Branch master `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` und den offiziellen Framework `5b5f996a1d69e474e567ed52c6f7645d87bec4f1` durch einen normalen Branch-Merge. Der vollständige Kandidatenlauf `make quick-check` besteht für `82f1a422cfebd1a8f160e06b399da9978ed93d1b` mit exakt dieser Framework-Revision, einschließlich registrierter Ausführungszählung und Workflowprüfungen. Dies sind lokale Ergebnisse; gehostete Prüfungen des danach veröffentlichten Heads bleiben getrennt. Nur dieses Sprachpaar ändert sich nach diesem Lauf. Keine manuelle Pin-Änderung, History-Umschreibung, zusätzliche Befundveröffentlichung oder automatische Masterintegration ist enthalten.
