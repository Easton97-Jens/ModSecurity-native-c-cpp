# Change Record: CR-20261231-apache-log-file-locking

**Sprache:** [English](CR-20261231-apache-log-file-locking.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261231-apache-log-file-locking |
| Datum (UTC) | 2026-12-31 |
| Basis-Revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation und Problemstellung

Apache führt Regelsätze auf Worker-Threads zusammen. libModSecurity hält seine
offenen Logdateien in einer prozessweiten Tabelle ohne Sperre. Parallele
Anfragen konnten diese Tabelle beschädigen und einen Worker-Prozess beenden.

## Akzeptanzkriterien

- Kein Worker-Prozess endet bei parallelen Anfragen mit Regeln je Location.
- Jede gesperrte Anfrage hat ihren Audit-Eintrag.
- Das Verhalten von Regeln, Phasen und Direktiven ändert sich nicht.

## Implementierungsentscheidung und Begründung

Eine Lese-Schreib-Sperre im Apache-Connector. Zusammenführen und Freigeben eines
Regelsatzes nehmen sie exklusiv. Der Log-Hook nimmt sie geteilt, damit Anfragen
weiter parallel protokollieren. Die Sperre braucht weder Auf- noch Abbau und gilt
daher auch für die Pool-Freigabe am Prozessende.

## Geänderte Dateien

`connectors/apache/src/msc_config.c`, `msc_config.h`, `mod_security3.c`, zwei
Begründungen in `SOURCE_MAP.json` und dieser gepaarte Record.

## Ausgeführte Befehle

| Befehl | Ergebnis |
| --- | --- |
| `check-apache-rules-set-cleanup.sh` | Exit 0 |
| `check-apache-c-standards.sh` | Exit 0 für C17 und C23 |
| `check-apache-common-adoption.py` | Exit 0 |
| `pytest modsecurity_connector_tests/test_apache*.py` | 330 bestanden, 8 fehlgeschlagen, 44 Fehler; die Basis hat in dieser Umgebung dieselben |
| `git diff --check` | Exit 0 |

## Security-Auswirkung

Verbessert die Verfügbarkeit bei parallelen Anfragen. Standardwerte, Validierung
und protokollierte Inhalte ändern sich nicht.

## Runtime-Evidence

Lokale Lasttests mit Apache 2.4.72 und libModSecurity 3.0.18, 12 Clients, zwei
Locations mit eigenem Audit-Log. Sie sind keine kanonische Evidence.

| Build | Anfragen | Fehlgeschlagene Anfragen | Beendete Worker-Prozesse | Gesperrte Anfragen / Audit-Einträge |
| --- | --- | --- | --- | --- |
| Basis, zwei Konfigurationen | 148631 | 22 | 39 | 74303 / 74260 |
| Diese Änderung, drei Läufe, zwei davon mit je 20 Reloads | 160941 | 0 | 0 | 80471 / 80471 |

## Bekannte Einschränkungen

Das Zusammenführen läuft je Prozess nacheinander. Das Debug-Log wird außerhalb der
Sperre geschrieben. Ein eigenes Debug-Log zusammen mit einem Audit-Log, dessen
Engine auf einer anderen Ebene eingeschaltet wird, wurde nicht getestet.

## Verbleibende Risiken

Die Tabelle selbst bleibt in libModSecurity ohne Sperre. Andere Hosts führen nicht
je Anfrage zusammen und bleiben unverändert.

## Nicht ausgeführte Prüfungen mit Begründung

Lokal wurde kein kanonischer No-CRS- oder CRS-Lauf gestartet. Es kam kein
automatischer Regressionstest dazu, weil die Tests dem Framework gehören.

## Finaler Diff- und Review-Status

Der Autor hat den finalen Diff geprüft. Unabhängiges Review und CI stehen aus.
