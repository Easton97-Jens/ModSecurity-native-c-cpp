# Change Record: CR-20261231-apache-debug-log-locking

**Sprache:** [English](CR-20261231-apache-debug-log-locking.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261231-apache-debug-log-locking |
| Datum (UTC) | 2026-12-31 |
| Basis-Revision | `304789ce5dda5bedae45e58aa2f4b57bca510923` |

## Motivation und Problemstellung

Die Sperre um die Logdatei-Tabelle von libModSecurity deckte das Zusammenführen,
die Freigabe und das Audit-Log ab. Die Bibliothek liest diese Tabelle aber auch
für jeden Debug-Log-Eintrag, in jeder Phase. Mit aktivem Debug-Log konnte ein
Worker-Prozess bei parallelen Anfragen weiterhin enden.

## Akzeptanzkriterien

- Kein Worker-Prozess endet bei parallelen Anfragen mit aktivem Debug-Log.
- Jede gesperrte Anfrage hat ihren Audit-Eintrag.
- Das Verhalten von Regeln, Phasen und Direktiven ändert sich nicht.

## Implementierungsentscheidung und Begründung

Ein neuer Header hält die geteilte Sperre um jeden nativen Aufruf, der ein Log
schreiben kann. Sie gilt nur, solange die Bibliothek läuft, nie während Apache auf
einen Client wartet. Der Header leitet die einfachen Funktionsnamen um, damit
keine Aufrufstelle die Sperre auslassen kann. Der gesperrte Log-Hook entfällt.

Wo die C-Bibliothek es anbietet, geht ein wartendes Zusammenführen vor neuen
Lesern. So hält ein steter Strom von Anfragen es nicht auf.

## Geänderte Dateien

`connectors/apache/src/msc_native_log.h` (neu), `msc_config.c`, `msc_config.h`,
`mod_security3.c`, `msc_filters.c`, `SOURCE_MAP.json` und dieser gepaarte Record.

## Ausgeführte Befehle

| Befehl | Ergebnis |
| --- | --- |
| `check-apache-rules-set-cleanup.sh` | Exit 0 |
| `check-apache-c-standards.sh` | Exit 0 für C17 und C23 |
| `check-apache-common-adoption.py` | Exit 0 |
| `pytest` für die Apache-, Native-, Phase-4- und Event-Module | 611 bestanden, 48 fehlgeschlagen, 44 Fehler; die Basis hat in dieser Umgebung dieselben |
| `git diff --check` | Exit 0 |

## Security-Auswirkung

Verbessert die Verfügbarkeit bei parallelen Anfragen. Standardwerte, Validierung
und protokollierte Inhalte ändern sich nicht.

## Runtime-Evidence

Lokale Lasttests mit Apache 2.4.72 und libModSecurity 3.0.18, zwei parallele Läufe
von je 35 Sekunden mit aktivem Debug-Log. Sie sind keine kanonische Evidence.

| Build | Anfragen | Fehlgeschlagene Anfragen | Beendete Worker-Prozesse | Gesperrte Anfragen / Audit-Einträge |
| --- | --- | --- | --- | --- |
| Basis | 151464 | 18 | 12 | 75722 / 75720 |
| Diese Änderung | 172015 | 0 | 0 | 86008 / 86008 |

Diese Änderung lief mit einem Reload je Lauf. Helgrind meldete für die Basis
Konflikte an der Tabelle und für die Aufrufe mit der Sperre keine.

## Bekannte Einschränkungen

Ein Zusammenführen wartet, bis die laufenden nativen Aufrufe enden. In einem
ausgelasteten lokalen Test mit 1500 zusätzlichen Regeln und Regeln je Location war
der Durchsatz etwa 25 Prozent niedriger. Mit dem kleinen Regelsatz gab es keinen
messbaren Unterschied.

## Verbleibende Risiken

Die Tabelle selbst bleibt in libModSecurity ohne Sperre. Andere Hosts führen nicht
je Anfrage zusammen und bleiben unverändert.

## Nicht ausgeführte Prüfungen mit Begründung

Lokal wurde kein kanonischer No-CRS- oder CRS-Lauf gestartet. Der automatische
Regressionstest gehört ins Framework und folgt dort als eigener Pull Request.

## Finaler Diff- und Review-Status

Der Autor hat den finalen Diff geprüft. Unabhängiges Review und CI stehen aus.
