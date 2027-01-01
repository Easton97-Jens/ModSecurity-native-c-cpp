# KI-Übergabe

**Sprache:** [English](AI-HANDOFF.md) | Deutsch

## Stand und Ziel

Stand **2026-12-25 UTC** (Claude Code). Ziel: Alle vier nativen Connectoren,
Apache, NGINX, HAProxy (HTX) und lighttpd, funktionieren und antworten gleich,
soweit die Server es zulassen. Die Dokumentation sagt, was jeder kann.

- Gemergt: die Korrekturen der C-Prüfung (Parent #595, Framework #314) und die
  Löschung der eingestellten Connectoren (Parent #602, Framework #316, #318).
- Gemergt: das gemeinsame Verhalten in Phase 4, HTTP/2 und HTTP/3, dieselbe
  Sicht der Regeln auf eine Anfrage und die Tabellen in der
  [README](../README.de.md) (Parent #607).
- Gemergt: Apache hält den Request-Body zurück, bis Phase 2 entschieden ist
  (Parent #613).
- In dieser Änderung: Der ungenutzte Response-Companion ist entfernt. HAProxy
  prüft alles im eigenen Prozess.
- Archiv: Der Branch `master_archiv_20261224` in beiden Repositories enthält
  jede gelöschte Datei.

Vor dem Weiterarbeiten aktuellen Head, CI- und Sonar-Stand neu lesen. Am
24.12.2026 hat die Eigentümerseite erlaubt, die Pull Requests dieser Aufgabe in
beiden Repositories zu mergen, sobald CI und Sonar grün sind.

## Relevante Komponenten und erledigte Arbeit

- Apache: `connectors/apache/src/msc_filters.c` prüft die Antwort und
  `msc_request_hold.c` hält den Request-Body zurück;
  `msc_apache_mapper.c` übergibt den Pfad und die annehmende Adresse.
- NGINX: `ngx_http_modsecurity_body_filter.c` und
  `ngx_http_modsecurity_header_filter.c`.
- HAProxy: `htx-overlay/haproxy_modsecurity_htx_filter.c`.
- lighttpd: der Core-Patch mit Stream-Hook-Schnittstelle 3 und
  `module/mod_msconnector.c`.

Was der Client sieht, steht in
[phase4-response-result.de.md](phase4-response-result.de.md), die Protokolle in
[protocol-parity.de.md](protocol-parity.de.md) und die Sicht der Regeln in
[connectors/README.de.md](connectors/README.de.md#was-die-regeln-sehen). Die
Ergebnisse stehen in
[CR-20261225-connector-parity](../reports/audits/change-records/CR-20261225-connector-parity.de.md).

## Entscheidungen, verworfene Ansätze und offene Arbeiten

- Entscheidung der Eigentümerseite vom 31.12.2026: Kein Connector hält eine
  Antwort für Phase 4 zurück. Alle Hosts folgen den Pull Requests #464–#466 von
  ModSecurity-nginx; das größere JSONL-Ereignisprotokoll bleibt vorerst. Das
  ersetzt die Entscheidung vom 24.12.2026, bis 64 KiB zurückzuhalten. HTTP/2 und
  HTTP/3 sind gewünscht, wo der Server sie anbietet.
- Der Ausgabefilter von Apache bleibt vor `mod_headers`. Hinter `mod_deflate`
  würde Phase 4 komprimierte Bodys prüfen.
- Fünf Protokoll-Flags von NGINX bleiben `not_implemented`, obwohl der Live-Test
  erfolgreich war. Ein positiver Wert verlangt einen Runner im Framework.
- Die Branches `ModSecurity-conectoren`, `master2`, `rust` und
  `codex/rust-migration-20261222` nicht ändern.
- Von der Eigentümerseite für spätere Pull Requests freigegeben, jeweils mit
  Nachweis, dass nichts die Dateien braucht: `connectors/_template`, die
  Go-Werkzeugdateien, ungenutzte Common-Quellen und eine kürzere
  `.gitleaksignore`. Seit dem 2026-12-25 auch die veralteten Produktangaben in
  `.codex/context/`; die Regeln in diesen Dateien bleiben unverändert.

## Start-, Build- und Testbefehle aus dem Repository

Aktuelle `AGENTS.md`, die verlinkten Richtlinien, das Root-`Makefile` und das
gepinnte Framework verwenden. Relevante Prüfungen: `make quick-check`,
`common/tests/run-unit-tests.sh`, `make check-bilingual-docs`,
`make check-doc-links`, `ci/tools/new-change-record.py check` mit dem
Framework im `PYTHONPATH` und `git diff --check`.

## Nächste Schritte

1. Die freigegebenen Löschungen liefern, zuerst die Verweise im Framework.
2. Die Zweige für den früheren Connector aus den Framework-Tests entfernen.
3. Den optionalen HTTP/2-Abnahmelauf für HAProxy im Framework reparieren.
4. Die kanonischen Nachweisläufe für alle vier Server ausführen.
