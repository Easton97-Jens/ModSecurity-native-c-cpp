# Change Record: CR-20270101-phase4-without-response-hold

**Sprache:** [English](CR-20270101-phase4-without-response-hold.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20270101-phase4-without-response-hold |
| Datum (UTC) | 2027-01-01 |
| Basis-Revision | `062f3fa6e9edc58129c1a9d92dbe7aef7f25688d` |

## Motivation und Problemstellung

Apache, HAProxy und lighttpd hielten eine Antwort bis 64 KiB zurück, bis Phase 4 entschieden war, NGINX nicht mehr. Am 31.12.2026 hat der Eigentümer entschieden, dass alle Connectoren den Pull Requests #464–#466 von ModSecurity-nginx folgen.

## Akzeptanzkriterien

Kein Connector hält eine Antwort zurück. Vor dem Beginn der Antwort verwendet jeder Modus Status oder Weiterleitung der Regel. Danach protokolliert Safe und liefert aus; Off und Strict schließen die HTTP/1-Verbindung oder setzen nur den betroffenen HTTP/2- oder HTTP/3-Stream zurück. Engine-Fehler und natives Reject werden in jedem Modus durchgesetzt.

## Implementierungsentscheidung und Begründung

Das Zurückhalten und der gemeinsame Header `response_hold.h` sind aus allen drei Hosts gelöscht. Apache und lighttpd behalten die frühe Entscheidung, wenn der Host selbst eine vollständige Antwort auf einmal liefert. HAProxy leitet die Header nach Phase 3 weiter, seine Phase-4-Entscheidung kommt also immer spät; die Fähigkeit `phase4_pre_commit_deny` steht dort deshalb auf `not_implemented`.

Das größere JSONL-Ereignisprotokoll bleibt vorerst. HAProxy braucht für Phase 4 keinen Mindestwert für `tune.bufsize` mehr.

## Geänderte Dateien

- `connectors/apache/src`, `connectors/haproxy/htx-overlay`, `connectors/lighttpd/module` und der Core-Patch von lighttpd
- `common/runtime/msconnector_runtime_events.c`, `common/tests/common_contract_test.c`; `common/include/msconnector/response_hold.h` gelöscht
- `capabilities.json` der drei Hosts, ihre README-, TODO- und Beispieldateien
- `README`, `docs/` und die erzeugten Konfigurationsreferenzen, Englisch und Deutsch

## Ausgeführte Befehle

- Nativer Late-Response-Runner des Frameworks mit Apache 2.4.58 und HAProxy: je 9 von 9 Kontrollen, für Safe, Strict und Off über HTTP/1.1 und HTTP/2, einschließlich eines weiterlaufenden Nachbarstreams.
- lighttpd über HTTP/1.1 mit `server.stream-response-body` 0 und 1: Ergebnisse wie dokumentiert.
- `common/tests/run-unit-tests.sh`: bestanden.
- 40 Lint-Ziele mit der passenden Framework-Revision: bestanden.

## Security-Auswirkung

Eine Phase-4-Regel kann eine kleine Antwort bei HAProxy nicht mehr vom Client fernhalten, bei Apache und lighttpd nur, wenn der Host sie auf einmal liefert. Verlässlich blockieren die Phasen 1 bis 3. Das ist das beabsichtigte Verhalten wie bei ModSecurity-nginx. Fehler bleiben in jedem Modus fail-closed.

## Runtime-Evidence

Die lokalen Läufe oben sind gezielte Kontrollen, keine kanonische Evidence.

## Bekannte Einschränkungen

Das Ereignisprotokoll der Connectoren ist noch nicht in jedem Feld gleich.

## Verbleibende Risiken

Installationen, die bei kleinen Antworten auf einen 403 aus Phase 4 gesetzt haben, sehen stattdessen eine begonnene oder abgebrochene Antwort.

## Nicht ausgeführte Prüfungen mit Begründung

HTTP/3 lief lokal nicht. NGINX ist unverändert und wurde nicht erneut ausgeführt.

## Finaler Diff- und Review-Status

Der Autor hat den vollständigen Diff geprüft. Owner-Review und CI-Ergebnis stehen im Pull Request.
