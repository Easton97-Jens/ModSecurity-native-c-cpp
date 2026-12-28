# Change Record: CR-20261228-native-readme-anchors

**Sprache:** [English](CR-20261228-native-readme-anchors.md) | Deutsch


## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261228-native-readme-anchors |
| Datum (UTC) | 2026-12-28 |
| Basis-Revision | `b1c5bee4a0a6be686738d364fe2e6e6b2ca13906` |

## Motivation und Problemstellung

Der offizielle Updater-Lauf 52256477387 besteht die Common-Projektion, aber sein Kandidaten-Quick-Check verwirft nach den erweiterten README-Abschnittsnamen 17 Markdown-Sprungziele. Sechzehn Verweise nutzen die früheren Connector-Fähigkeiten-Anker; der deutsche Inhaltsverzeichnis-Link hängt außerdem von mehrdeutiger Überschriftennormalisierung mit wiederholtem Bindestrich ab.

## Akzeptanzkriterien

Beide früheren Fähigkeiten-Anker an den aktuellen Abschnitten zur nativen Integration erhalten. Den deutschen Inhaltsverzeichnis-Link zu den Abnahmezielen mit einem expliziten stabilen Ziel versehen. Technische Inhalte, aktuelle Überschriften, C/C++-Quellen, Abhängigkeitspins, CI-Regeln und Prüfer unverändert lassen. Die 17 Fehler reproduzieren und den kanonischen Kandidaten-Linkcheck bestehen; weitere Prüfungen getrennt erfassen.

## Implementierungsentscheidung und Begründung

Explizite HTML-Anker-Aliasse ergänzen, statt sechzehn Aufrufer zu ändern. Der Inhaltsverzeichnis-Eintrag nutzt den expliziten deutschen Anker last-und-abnahmeziele; der Überschriftentext bleibt unverändert. Damit bleiben alte Fähigkeiten-Links gültig und die Interpunktionsnormalisierung von Überschriftenslugs ist für den Inhaltsverzeichnis-Link nicht mehr erforderlich. Der Prüfer bleibt unverändert.

## Geänderte Dateien

README.md, README.de.md und dieser Change Record mit seinem englischen Gegenstück. Keine Indexänderung.

## Ausgeführte Befehle

Der private Linux-Kandidat verwendet Parent-Basis b1c5bee4a0a6be686738d364fe2e6e6b2ca13906 und exakt Framework 7014c18a4180ed95f6451ce1f0856a998fc0d589. Der Framework-Kandidatencheckout dient nur dem Testaufbau; es entsteht kein Parent-Gitlink-Commit. base bezeichnet den Taskroot, root den Parent-Kandidaten und frame das ausgewählte Framework. Die folgenden nativen Befehlspayloads nutzen diese Aliasse.

| Exakter Befehl | Beobachtetes Ergebnis |
| --- | --- |
| `"$base/venv/bin/python" -B "$root/ci/tools/new-change-record.py" create --name native-readme-anchors --date 2026-12-28 --base-revision b1c5bee4a0a6be686738d364fe2e6e6b2ca13906` | 0; offizielle Sprachpaar-Gerüste erzeugt |
| `CONNECTOR_ROOT="$root" "$base/venv/bin/python" -B "$frame/ci/checks/documentation/check-doc-links.py"` | 1 vor dem Fix mit exakt 17 Ankerfehlern; 0 nach dem README-Fix |
| `"$PYTHON" -B "$root/ci/tools/new-change-record.py" check` | 0; ausschließlich Record-Struktur |
| `make --no-print-directory quick-check PYTHON="$PYTHON" PYTHON_BASE="$PYTHON_BASE" FRAMEWORK_ROOT="$frame"` | 0; vollständiger Kandidaten-Quick-Check einschließlich Links und EN/DE-Prüfung |

Eine getrennte Windows-Vorprüfung ohne initialisiertes Submodul meldete zusätzlich fehlende Framework-Ziele. Sie bleibt als Aufbaufehler erhalten und ist nicht das kanonische Kandidatenergebnis. Alle 314 versionierten Parent-Markdown-Eingaben bestanden zuvor den deterministischen Secrets-Scanner. Der vollständige native Kandidaten-Quick-Check endet ebenfalls mit 0, einschließlich kanonischer Links, EN/DE-Dokumentation, ausgewählter Inventar-/Common-/Pfadkontrollen, Shell-/Python-Syntax und Workflow-Prüfungen. Native NGINX-/HAProxy-C17-Hostkompilierungen bleiben in dieser Lint-Umgebung ausdrücklich optional/BLOCKED; sie zählen nicht als ausgeführter Runtime-Nachweis.

## Security-Auswirkung

Ausschließlich Dokumentationsnavigation. Laufzeit, Authentifizierung, Autorisierung, Isolation, Redaktion, Abhängigkeitspins, Workflows, Compilerflags, Scannerregeln und Quality Gates ändern sich nicht. Keine Befunde oder privaten Rohbelege enthalten.

## Runtime-Evidence

Für diese reine Dokumentationskorrektur wurde keine Runtime-Evidence erhoben oder beansprucht. Linkvalidierung qualifiziert weder Connectorverhalten noch Last oder Stabilität.

## Bekannte Einschränkungen

Vollständiger gehosteter Updater und offizieller Abhängigkeitshandoff müssen laufen, sobald die Dokumentation auf master verfügbar ist. Gewöhnliche Checks verwenden weiterhin den alten Framework-Pin. Kein grünes gehostetes Ergebnis und keine abgeschlossene Übernahme werden behauptet.

## Verbleibende Risiken

Spätere unabhängige Updater-Stufen können weiterhin scheitern. Das fokussierte Dokumentationsergebnis belegt kein Produktionsrelease.

## Nicht ausgeführte Prüfungen mit Begründung

Vollständige gehostete Kandidatenvalidierung und native CI nach Übernahme warten auf Integration und offiziellen Updater. Native Runtime-Tests wurden für HTML-Anker nicht wiederholt, da Produktquellen und Runtime-Konfiguration unverändert sind. Der erfasste Kandidaten-Quick-Check ist erfolgreich abgeschlossen; gehostete Ergebnisse des aktuellen Heads bleiben getrennt.

## Finaler Diff- und Review-Status

Der vorgesehene Review umfasst beide READMEs und dieses Record-Paar. Vorhandener Abschnittstext, technische Tabellen und Codebeispiele bleiben unverändert. Vollständiger Kandidaten-Quick-Check und seine EN/DE-/Linkstufen bestehen. Vor Veröffentlichung sind finale Record-Prüfung und Review der exakten Diffpfade erforderlich. Aktuelle gehostete Head-CI und offizieller Handoff bleiben getrennt.
