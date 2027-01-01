# Nativer lighttpd-Connector

**Sprache:** [English](README.md) | Deutsch

Die verbleibende Integration baut das C-Modul
[`module/mod_msconnector.c`](module/mod_msconnector.c) mit dem passenden
gepatchten lighttpd-Core. Der Patch stellt ausgeliehene Request- und
HTTP/1.1-Identity-Response-Entity-Hooks bereit. Das Modul bildet Hostdaten
über [`src/lighttpd_modsecurity_mapper.c`](src/lighttpd_modsecurity_mapper.c)
und Common Runtime auf libModSecurity ab.

`make -C connectors/lighttpd build-lighttpd-patched-host` benötigt einen
externen `BUILD_ROOT` und die gewählten lighttpd/libModSecurity-Build-Eingaben.
`check-lighttpd-patched-host` prüft das bereitgestellte Binary, das passende
Modul und das Laden der Konfiguration. Build oder Konfigurationsprüfung sind
noch kein P1–P4-Laufzeitnachweis. Der native Runtime-Smoke ist ein getrennt
freigegebener Hosttest; vor Verhaltensannahmen den
[lighttpd-Guide](../../docs/connectors/lighttpd.de.md) und die
[Capability-Deklaration](capabilities.json) lesen.

Das Modul ist repository-eigen. Die Hostherkunft steht in
[ORIGIN](ORIGIN.de.md) und im [Versionsvertrag](lighttpd-version.contract).

## Phase-4-Ergebnis je Antworttyp

Der Connector hält keine Antwort zurück. Header und Body gehen an den Client, wie
der Host sie liefert, und Phase 4 wird am Ende des Bodys entschieden. Ist
bis dahin nichts gesendet, erhält der Client in jedem Modus Status oder
Weiterleitung der Regel. Sonst hat die Antwort schon begonnen.
Safe liefert dann die Originalantwort und protokolliert den Treffer. Off und
Strict brechen die Antwort ab: HTTP/1 schließt die Verbindung, HTTP/2
setzt nur den betroffenen Stream zurück. Natives Reject und Verarbeitungsfehler
werden in jedem Modus durchgesetzt. Tabelle und Fehlerfälle stehen in
[Was der Client sieht, wenn eine Phase-4-Regel anschlägt](../../docs/phase4-response-result.de.md).

Bei lighttpd gilt:

- Bei `server.stream-response-body = 0`, der Voreinstellung von lighttpd, sammelt
  der Host zuerst die ganze Antwort. Eine Phase-4-Regel setzt dann noch den
  Status.
- Bei `1` oder `2` beginnt die Antwort, bevor Phase 4 entschieden ist. Bei `2`
  puffert das Modul eine geprüfte Antwort wie bei `1`, außer das Backend
  verlangt schrittweise Auslieferung.
- lighttpd bietet HTTP/1.1 und mit `mod_h2` auch HTTP/2. HTTP/3 gibt es dort
  nicht.

## Redirect-Regeln

Eine Regel mit `redirect:` antwortet mit Redirectstatus und `Location`-Header,
solange kein Teil der Antwort gesendet wurde. Ein späterer Phase-4-Treffer folgt
den oben beschriebenen Modi. Ein Ziel mit einem
Zeilenumbruch wird abgelehnt; der
Client erhält dann `400` ohne `Location`-Header.
