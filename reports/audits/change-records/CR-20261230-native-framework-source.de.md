# Change Record: CR-20261230-native-framework-source

**Sprache:** [English](CR-20261230-native-framework-source.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261230-native-framework-source |
| Datum (UTC) | 2026-12-30 |
| Basis-Revision | c24c6ee39e6e61bad37dcf92298d2b30c0774508 |

## Motivation und Problemstellung

Der Eigentümer hat eine eigene native Framework-Wartungslinie ausgewählt. Das native Repository löst noch das ursprüngliche Framework auf; der offizielle Updater kann deshalb den getrennt geprüften nativen master noch nicht auswählen.

## Betroffene Komponenten und Sicherheitsgrenzen

Parent-eigene Quellkonfiguration, vorhandene unveränderliche Aufrufer-Projektoren/-Prüfer und Updater-Metadaten. Framework-/MRTS-Quellen und aktueller Gitlink bleiben getrennt und unverändert. Kein geändertes Connector-Produktverhalten.

## Akzeptanzkriterien

Neue exakte Repository-URL binden; aktuellen Gitlink und Revisionspins in diesem PR erhalten. Ein späteres offizielles Update erzeugt neue Repository-/SHA-Aufrufer über die vorhandene feste Pfad-/Anzahlregistrierung. Historische Projektionen bleiben reproduzierbar. Unbekannte Repositories, doppelte Konfiguration und falsche SHAs bleiben Fehler. Kein Kandidaten-Python zur Kandidatenvalidierung ausführen.

## Untersuchte Alternativen

Ein alleiniger URL-Wechsel ließe zukünftige entfernte Aufrufer auf das alte Repository zeigen. Manuelle Pins in diesem abhängigen PR würden den offiziellen Updater umgehen. Getrennte Konfigurationsänderung, danach regulärer erzeugter Pin-PR.

## Implementierungsentscheidung und Begründung

Bisherigen Submodulpfad und exakten Pin erhalten. Die neue öffentliche Wartungslinie konfigurieren und die zwei ausdrücklich benannten Namensräume erkennen. Nur ein echter Revisionswechsel wählt das konfigurierte Repository für erzeugte Aufrufer; No-op-Prüfungen erhalten die aktuellen Aufrufer. Der Kandidatenprüfer normalisiert ausschließlich den neuen exakten einfachen unveränderlichen Aufruferalias für die Kompatibilität zum älteren vertrauenswürdigen Parser. Committeter Parser und unveränderliche Quellzugriffe bleiben erhalten.

## Geänderte Dateien und Tests

Submodul-/Updater-Konfiguration, drei vorhandene Updater-/Projektor-/Prüfwerkzeuge, vier ausgegebene Architekturbezeichnungen, README-Paar, fokussierter Regressionstest, sein nur lesender CI-Workflow und dieser zweisprachige Änderungsnachweis. Kein Framework-Gitlink oder zugehöriger Revisionspin wird bearbeitet.

## Ausgeführte Befehle

`git diff --check` besteht. `python3 -I ci/tools/test-native-framework-source-adoption.py` besteht mit vier Fällen; `python3 -I ci/tools/test-reviewed-nginx-transition.py` mit drei historischen Fällen. Synchronisierer-`--check` für den aktuellen Pin und `--validate` für den neuen Kandidaten bestehen. Der unabhängige Kandidatenprüfer besteht für Framework `447c30be2f1371f5efd098aa299985142881ab1e`, aktuellen Parent-Pin `24a03c0ab1c7810ddeb93ff5536490212698f5c9` und unverändertes MRTS `488e75388d917615feecab91650c3278b9c78b1e`.

Der erste Synchronisierer-Versuch wies eine private Testeingabe außerhalb des temporären Runner-Verzeichnisses ab. Beide unveränderlichen Eingaben dort zu extrahieren korrigierte den Testaufbau ohne Prüferänderung. Der erste zweisprachige Dokumentationscheck fand fehlende Pflichtüberschriften, die korrigiert wurden. Der wiederholte `make check-bilingual-docs check-doc-links` besteht. Der vollständige Standardlauf `make quick-check` besteht mit Exit 0 nach 527,897 Sekunden. Sein optionaler Prüfschritt für installierte Workflow-actionlint meldet das Werkzeug als im Host-PATH nicht verfügbar; GitHub CI muss diese getrennte Lint-Prüfung liefern.

## Security-Auswirkung

Geplante Quellidentitätsmigration auf das geprüfte Repository des Eigentümers. Vorhandene Pfad-/Anzahl-/SHA-Grenzen und die vertrauenswürdige Parserzuständigkeit bleiben wirksam; kein neuer Befund oder Produktfix wird behauptet.

## Runtime-Evidence

READMEs verlinken die neue aktive Testquelle. Historische vorgelagerte PR- und Laufzeitverweise behalten ihre tatsächlichen Identitäten. Keine neue Host-/Runtime-Abnahme durch diese Infrastrukturänderung.

## Nicht ausgeführte Prüfungen mit Begründung

Aktuelle Kandidaten-CI und offizielles Pinupdate nach Integration sind noch nicht ausgeführt.

## Bekannte Einschränkungen

Bis zum getrennten offiziellen Update bleibt Revision 24a03c0ab1c7810ddeb93ff5536490212698f5c9 gewählt. Neuer Framework-master und künftige Kandidaten benötigen eigene exakte SHA-Prüfungen. Keine automatische Parent-Integration freigegeben.

## Verbleibende Risiken

Die Migration wird für entfernte Aufrufer erst durch einen getrennt geprüften offiziellen Pin-PR aktiv. Bestehende Lücken in der Laufzeitabnahme bleiben offen; Infrastrukturprüfungen schließen sie nicht.

## Finaler Diff- und Review-Status

Lokaler Kandidat in Prüfung. Parent-Gitlink unverändert; MRTS nur lesend; privater NGINX-Folgepatch ausgeschlossen.
