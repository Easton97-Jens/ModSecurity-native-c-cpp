# Change Record: CR-20270101-nginx-upstream-1-0-6

**Sprache:** [English](CR-20270101-nginx-upstream-1-0-6.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20270101-nginx-upstream-1-0-6 |
| Datum (UTC) | 2027-01-01 |
| Basis-Revision | `062f3fa6e9edc58129c1a9d92dbe7aef7f25688d` |

## Motivation und Problemstellung

ModSecurity-nginx v1.0.6 vom 21.12.2026 behebt zwei veröffentlichte Sicherheitsmeldungen, GHSA-9mwg-4g8r-7jrf und GHSA-9f3j-c4wv-h6jg. Dem NGINX-Connector fehlten beide Korrekturen.

## Akzeptanzkriterien

Die Upstream-Tests zu beiden Meldungen bestehen mit dem Connector. Kein Upstream-Test, der vorher bestand, schlägt danach fehl.

## Implementierungsentscheidung und Begründung

Eine vom Connector beendete Anfrage wird anhand der Anfrage statt der Policy wiedererkannt, weil die nächste von NGINX ausgeführte Location andere oder keine Regeln haben kann. Sie wird in einer benannten Location, in den Locations, zu denen diese führt, und in einem `post_action`-Durchlauf mit demselben Status beendet. Ein `error_page` auf eine URI behält die konfigurierte Seite und verliert den Request-Body.

Antwortdaten nach dem Ende der Antwort werden verworfen.

Eine Anfrage ohne Body gilt nicht mehr als unvollständig gelesen, wenn sie aus einer Location ohne Prüfung kommt.

## Geänderte Dateien

- `ci/tools/test-nginx-upstream-v105.py`
- `connectors/nginx/ORIGIN.de.md`
- `connectors/nginx/ORIGIN.md`
- `connectors/nginx/README.de.md`
- `connectors/nginx/README.md`
- `connectors/nginx/SOURCE_MAP.json`
- `connectors/nginx/src/ngx_http_modsecurity_access.c`
- `connectors/nginx/src/ngx_http_modsecurity_body_filter.c`
- `connectors/nginx/src/ngx_http_modsecurity_common.h`
- `connectors/nginx/src/ngx_http_modsecurity_header_filter.c`
- `connectors/nginx/src/ngx_http_modsecurity_module.c`

## Ausgeführte Befehle

- Build von NGINX 1.31.11 mit dem Connector und libModSecurity 3.0.19, Warnungen als Fehler: bestanden.
- 66 Upstream-Testdateien mit 1227 Tests, vor und nach der Änderung: 85 Fehlschläge entfallen, kein neuer Fehlschlag. 124 Fehlschläge bestanden schon vor der Änderung.
- `python3 ci/tools/test-nginx-upstream-v105.py`: bestanden.

## Security-Auswirkung

Die Änderung schließt beide Meldungen im Connector. Eine benannte Location, die eine eigene Seite zu einem WAF-Block liefert, braucht jetzt ein eigenes `modsecurity off`, sonst sendet NGINX seine eigene Seite.

## Runtime-Evidence

Es wurde keine Runtime-Evidence erhoben oder beansprucht.

## Bekannte Einschränkungen

Die 124 verbleibenden Unterschiede zur Upstream-Suite bestanden schon vorher. Die meisten der geprüften Fälle kommen von der strengeren Behandlung unvollständiger Anfragen, etwa ohne Host-Header. Nicht alle wurden analysiert.

## Verbleibende Risiken

Konfigurationen, die eine Seite aus einer benannten Location ohne `modsecurity off` liefern, ändern ihre sichtbare Antwort.

## Nicht ausgeführte Prüfungen mit Begründung

Die geschützten Hostläufe übernimmt die CI.

## Finaler Diff- und Review-Status

Der Autor hat den vollständigen Diff geprüft. Owner-Review und CI-Ergebnis stehen im Pull Request.
