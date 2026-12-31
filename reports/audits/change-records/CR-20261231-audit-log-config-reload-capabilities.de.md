# Change Record: CR-20261231-audit-log-config-reload-capabilities

**Sprache:** [English](CR-20261231-audit-log-config-reload-capabilities.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261231-audit-log-config-reload-capabilities |
| Datum (UTC) | 2026-12-31 |
| Basis-Revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation und Problemstellung

Die TODO-Listen aller vier Connectoren verlangen Capability-Flags für das
Audit-Log und für einen Reload. `capabilities.json` hatte dafür keine Namen.

## Akzeptanzkriterien

- Alle vier Manifeste deklarieren `audit_log` und `config_reload`.
- Die Manifest-Prüfung des Frameworks akzeptiert beide Namen.
- Kein Flag beansprucht `verified`.

## Implementierungsentscheidung und Begründung

Beide Flags stehen auf `implemented_not_asserted`: Das Verhalten wurde in einem
lokalen Live-Test beobachtet, aber kein kanonischer Lauf deckt es ab. Die
Framework-Änderung und das Submodul-Update sind getrennte Lieferungen und
kommen zuerst.

## Geänderte Dateien

`capabilities.json`, `TODO.md` und `TODO.de.md` von Apache, NGINX, HAProxy und
lighttpd sowie dieser gepaarte Record. Kein Produktcode, kein Gitlink, kein Pin.

## Ausgeführte Befehle

| Befehl | Ergebnis |
| --- | --- |
| `connector_capabilities.py check` des geänderten Frameworks | Exit 0, 4 Connectoren, 62 Capabilities |
| `new-change-record.py check` | Exit 0 |
| `git diff --check` | Exit 0 |

## Security-Auswirkung

Keine. Nur Metadaten und Dokumentation.

## Runtime-Evidence

Lokale Live-Tests am 31.12.2026 mit libModSecurity 3.0.18, je ein Host auf
Loopback. Sie sind keine kanonische Evidence und haben keine Run-ID.

| Host | Audit-Eintrag mit Regel-ID 1100001 nach einem `403` | Ein Reload mit 4 Workern | Wiederholte Reloads |
| --- | --- | --- | --- |
| Apache 2.4.72, Regeln auf Serverebene | vorhanden | 0 fehlgeschlagene Anfragen, 3 von 3 Läufen | 60 Reloads, 0 von 75819 Anfragen fehlgeschlagen |
| NGINX 1.31.11 | vorhanden | 0 fehlgeschlagene Anfragen | 20 Reloads, 0 von 166828 Anfragen fehlgeschlagen |
| HAProxy 3.2.28 | vorhanden | 0 fehlgeschlagene Anfragen | 20 Reloads, 0 von 29308 Anfragen fehlgeschlagen |
| lighttpd 1.4.85 mit den Connector-Patches | vorhanden | 0 fehlgeschlagene Anfragen | 20 Reloads, 0 von 56853 Anfragen fehlgeschlagen |

## Bekannte Einschränkungen

Das Apache-Ergebnis gilt nur für Regeln auf Serverebene. Über andere Konfigurationsebenen trifft es keine Aussage.
Der Reload-Fall hat für keinen Connector einen kanonischen Executor.

## Verbleibende Risiken

Die Manifest-Prüfung schlägt fehl, solange der Framework-Pin beide Namen nicht
kennt. Das Submodul-Update muss vor dieser Änderung gemergt sein.

## Nicht ausgeführte Prüfungen mit Begründung

Kein kanonischer No-CRS-Lauf und kein CRS-Lauf: Diese Änderung stuft keine
Capability hoch.

## Finaler Diff- und Review-Status

Der Autor hat den finalen Diff geprüft. Unabhängiges Review und CI stehen aus.
