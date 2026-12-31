# Change Record: CR-20261231-remove-unused-apache-paths

**Sprache:** [English](CR-20261231-remove-unused-apache-paths.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261231-remove-unused-apache-paths |
| Datum (UTC) | 2026-12-31 |
| Basis-Revision | `0bd9d67ec496973b30b3bbf3d90270bcbc344f6e` |

## Motivation und Problemstellung

Framework-Tests verlangten drei Teile Code, die das Produkt nie ausführt. Mit Framework-Pull-Request 6 tun sie das nicht mehr, der Code kann also entfallen.

## Akzeptanzkriterien

Der Apache-Connector kompiliert ohne neue Warnungen, der aktive Request-Pfad ist unverändert, und die Framework-Prüfungen bestehen mit der Framework-Revision, die Pull Request 6 enthält.

## Implementierungsentscheidung und Begründung

`hook_request_early` gab nur `DECLINED` zurück; seine übrigen Zweige führten zu `#error`. Der vollständige Request- und Response-Mapper in `msc_apache_mapper.c` hatte keinen Aufrufer; die Hilfsfunktionen für Ziel und Socket, die das Modul benutzt, bleiben. Request- und Response-Header zählt jetzt eine Funktion, `msc_apache_header_metrics`, statt zweier Kopien mit denselben Limits.

Framework-Pull-Request 6 und das Submodul-Update (Pull Request 32) sind gemergt. Den Framework-Pin ändert diese Änderung nicht selbst.

## Geänderte Dateien

- `connectors/apache/src/mod_security3.c`, `mod_security3.h`, `msc_filters.c`, `msc_filters.h`, `msc_apache_mapper.c`, `msc_apache_mapper.h`
- `scripts/generate_connector_guides.py` ist gelöscht; es hatte keinen Aufrufer und schrieb in Verzeichnisse, die es nicht gibt.

## Ausgeführte Befehle

- Übersetzung aller Apache-Quellen mit `-Wall -Wextra`: keine Warnung.
- `make -i quick-check` mit der gepinnten Framework-Revision `6ec0a94`: keine fehlgeschlagene Prüfung.
- On-Demand-Testmodule des Frameworks, die die geänderten Bereiche lesen, vor dem Submodul-Update mit dem Branch von Framework-Pull-Request 6: Abgesehen von den übersprungenen Tests für den entfernten Code schlugen nur vier Workflow-Tests neu fehl, die die Framework-Revisions-Pins aus diesem Update brauchten.

## Security-Auswirkung

Header-Limits, Verbindungsbehandlung und Fail-Closed-Verhalten des aktiven Pfads sind unverändert.

## Runtime-Evidence

Es wurde keine Runtime-Evidence erhoben oder beansprucht.

## Bekannte Einschränkungen

Es ist keine Einschränkung bekannt.

## Verbleibende Risiken

Es ist kein weiteres Risiko bekannt.

## Nicht ausgeführte Prüfungen mit Begründung

Lokal wurde kein Host gestartet; die CI des Pull Requests führt die Apache-Host-Tests aus.

## Finaler Diff- und Review-Status

Der Autor hat den vollständigen Diff geprüft. Das Review durch den Owner und das CI-Ergebnis stehen im Pull Request.
