# NGINX-Connector: Stand und offene Arbeit

**Sprache:** [English](TODO.md) | Deutsch

Status: natives NGINX-Modul, mit HTTP/1.1, HTTP/2 und HTTP/3 getestet

Die [README-Tabelle](../../README.de.md#was-jeder-connector-kann) vergleicht
alle vier Connectoren. Diese Seite beschreibt jede offene Aufgabe für NGINX:
warum sie wichtig ist, wie weit sie ist, was zu tun ist und wann sie fertig
ist.

## Aktueller Wartungsstand (2026-12-29 UTC)

Abgenommener Release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. Der abschließend integrierte Produktstand ist geprüft; alte Kandidatenangaben zu `07c5dbe` und offenen Framework-Folgepatches sind überholt. Die Standardauswahl bleibt 66 Ausführungen / 100 Fälle; Capability-Flags werden durch diese Dokumentationsaktualisierung nicht hochgestuft.

Dieser Connector besteht sechs zusätzliche volle 600-Sekunden-Profile mit jeweils 10000 fortlaufenden Client-Slots: Safe/Strict/Off ohne und mit CRS PL1, insgesamt 1415249 korrekte Anfragen innerhalb der Messfenster. Keine Anfragefehler, unerwarteten 5xx, OOM oder Workerwechsel. Offene Backend-Anfragen werden getrennt von den Slots ausgewiesen. RAM der ganzen Testgruppe einschließlich Client/Backend: geprüftes Limit 4 GiB, höchster Peak 2.959 GiB. Das ist keine Mindestanforderung des Connectors.

[Abnahmebericht](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.de.md), [Einzelwerte](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [vollständiger Lasttest-Beweis](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) und [Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) sind veröffentlicht. Das Paket enthält Originalprüfer, sämtliche synthetischen Einzelprotokolle und Messreihen sowie `verify_receipts.py` zur Offlineprüfung. Die früheren Referenz-Dauerläufe und getrennten Leistungsgates mit 128 aktiven Transfers bleiben eigene Nachweise.

Die neue Last ist H1-GET mit kleinen eindeutigen Antworten und absichtlicher Backendverzögerung von 10 Sekunden. Sie belegt keinen entsprechenden TLS-/H2-/H3-, Großbody-, Höchstdurchsatz- oder Niedriglatenz-SLA-Lauf. Vergleiche ohne Connector, H2-/H3-Last und kanonische Protokollpromotion, Zellen mit 100/1000/5000 Verbindungen und mehreren Antwortgrößen, andere Worker-Anordnungen sowie Audit-/Reload-Flags bleiben offen.


## Übersicht der offenen Arbeit

| Nr. | Aufgabe | Priorität |
| --- | --- | --- |
| 1 | [Nachweislauf für NGINX aufzeichnen](#1-nachweislauf-für-nginx-aufzeichnen) | Hoch |
| 2 | [Tests für HTTP/2, HTTP/3 und den Live-Betrieb in das Framework bringen](#2-tests-für-http2-http3-und-den-live-betrieb-in-das-framework-bringen) | Hoch |
| 3 | [Lasttests durchführen](#3-lasttests-durchführen) | Mittel |
| 4 | [Fehlschlagende NGINX-Testmodule reparieren oder entfernen](#4-fehlschlagende-nginx-testmodule-reparieren-oder-entfernen) | Mittel |
| 5 | [Capability-Flags für Audit-Log und Reload ergänzen](#5-capability-flags-für-audit-log-und-reload-ergänzen) | Niedrig |

## Erledigt

### Abgeschlossene Release- und Lastabnahme

- [x] Integrierten Release-Produktstand `aeff626f387fa9dc577f9f41cc4457329cdf2471` abnehmen.
- [x] Safe/Strict/Off ohne und mit CRS PL1 je 600 Sekunden mit 10000 fortlaufenden Slots prüfen.
- [x] 1415249 Anfragen dieses Connectors im Messfenster korrekt abschließen; null Fehler, unerwartete 5xx, OOM oder Workerwechsel.
- [x] Originalprüfer, Einzelprotokolle, Messreihen, Ergebnisse und Prüfsummen als Release-Anhänge veröffentlichen.
- [x] Offlineprüfung des vollständigen Beweispakets bestehen.


Die folgende Tabelle beschreibt historische Prüfungen vom 25.12.2026. Sie ist keine erneute Abnahme des heutigen Kandidaten; maßgeblich sind der aktuelle Wartungsstand und die verlinkten, revisionsbezogenen Nachweise.

Am 25.12.2026 mit laufendem NGINX 1.31.11 und libModSecurity 3.0.18 getestet.
Alle genannten Prüfungen sind bestanden.

| Bereich | Was geprüft wurde |
| --- | --- |
| Phasen 1 bis 4 | 221 Prüfungen in jedem der Modi `safe`, `strict` und `off`: erlauben, mit `403` sperren und umleiten |
| Protokolle | HTTP/1.1 und HTTP/2, jeweils mit und ohne TLS, sowie HTTP/3 (268 Prüfungen mit HTTP/3) |
| Antwortgrößen | Antworten von 0 Byte bis 16 MB; bis 64 KiB sieht der Client immer die Entscheidung, darüber gilt der gewählte Modus |
| Anfrage-Bodys | `Content-Length` und Chunked, langsame Clients, Bodys über dem Limit, fehlerhafte Chunks und beide Header zugleich |
| Kompression durch den Host | 63 Prüfungen. Phase 4 sieht den unkomprimierten Text, auch wenn der gzip-Filter die Antwort komprimiert. |
| OWASP CRS 4.30.0 | 24 Prüfungen: normale Anfragen gehen durch, Angriffe werden gesperrt |
| Betrieb | 8 Prüfungen: Audit-Log, Reload unter Last ohne fehlgeschlagene Anfrage, Ablehnung einer fehlerhaften Regeldatei |
| Abgebrochene Clients | 400 an verschiedenen Stellen geschlossene Verbindungen: Der Host läuft weiter und gibt seine Deskriptoren frei |

Code und Build:

- [x] Das dynamische Modul ist der [unterstützte
  Build](../../docs/build/compilers/nginx.de.md). `config` behält einen
  statischen Zweig für die Body-Puffer-Testhilfe.
- [x] Lizenz des übernommenen Codes: Apache-2.0, je Datei in
  [ORIGIN.de.md](ORIGIN.de.md) und `SOURCE_MAP.json` festgehalten. Jede weitere
  Übernahme prüfen.
- [x] Die Reihenfolge der Filter steht unter
  [Filterreihenfolge](README.de.md#filter-reihenfolge).

## Offene Aufgaben im Einzelnen

### 1. Nachweislauf für NGINX aufzeichnen

**Warum:** Die lokalen Live-Tests sind bestanden, lassen sich aber aus dem
Repository heraus nicht nachprüfen. Erst ein aufgezeichneter Lauf darf ein Flag
auf `verified` heben.

**Stand:** `make no-crs-baseline-nginx` und `make evidence-check-nginx` sind
für die aktuelle Revision **NOT EXECUTED** (nicht ausgeführt). Deshalb steht in
`capabilities.json` der Wert `implemented_not_asserted`.

**Schritte:**

- [ ] Host und libModSecurity 3.0.18 aus den festgelegten Quellen bauen, in
  einem sauberen Checkout der geprüften Revision.
- [ ] `make no-crs-baseline-nginx` ausführen. Exit-Code 77 bedeutet, dass eine
  Voraussetzung fehlt; er zählt nicht als bestanden.
- [ ] `make evidence-check-nginx` mit derselben Lauf-ID ausführen.
- [ ] Die Artefakte unter `EVIDENCE_ROOT` aufbewahren und die Lauf-ID im Change
  Record nennen.
- [ ] Nur die Flags auf `verified` setzen, deren Testfall in diesem Lauf
  bestanden wurde.

**Dateien:** [`capabilities.json`](capabilities.json); Framework:
`connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`

**Erledigt, wenn:** Beide Befehle enden für dieselbe Revision mit Exit-Code 0,
und jedes Flag mit `verified` nennt den Lauf.

### 2. Tests für HTTP/2, HTTP/3 und den Live-Betrieb in das Framework bringen

**Warum:** Das Verhalten wurde nur mit einem lokalen Skript getestet. Fünf
Protokoll-Flags müssen auf `not_implemented` bleiben, obwohl der Connector
diese Fälle beherrscht.

**Stand:** Teilweise übernommen: Gepflegte Held-H1/H2- und Transportabbruchrouten sind vorhanden. Vollständige kanonische H2/H3-Protokollbelege und die Promotion aller fünf Flags sind weiterhin erforderlich.

**Schritte:**

- [ ] Einen NGINX-Runner für HTTP/2 mit und ohne TLS ergänzen.
- [ ] HTTP/3 in den Runner aufnehmen. Dafür braucht es einen Client mit HTTP/3
  und OpenSSL 3.5 oder neuer.
- [ ] Erlaubte, gesperrte und abgebrochene Streams auf einer Verbindung
  ausführen und jedes Ergebnis vergleichen.
- [ ] Die übrigen Prüfungen des lokalen Skripts in gemeinsame
  Framework-Testfälle überführen, in `safe`, `strict` und `off`.
- [ ] Die Flags `http2_multiplexing`, `http2_stream_reset`,
  `http3_multiplexing`, `http3_stream_reset` und
  `protocol_transaction_isolation` aktualisieren.

**Dateien:** [`capabilities.json`](capabilities.json); Framework:
`tests/cases/no-crs-baseline/catalog.json`,
`connector_suite/modsecurity_connector_ci/runtime/lifecycle/run-protocol-acceptance.py`

**Erledigt, wenn:** Die Testfälle bestehen in einem Framework-Lauf mit NGINX,
und die fünf Flags stehen nicht mehr auf `not_implemented`.

### 3. Lasttests durchführen

**Warum:** Das dokumentierte H1-Referenzprofil mit 10000 Slots ist abgenommen. Vergleichskosten anderer Protokolle, Konfigurationen und Antwortgrößen benötigen weiterhin eigene Messungen.

**Stand:** Die angeforderten sechs H1-Dauerprofile mit 10000 fortlaufenden Slots und die Veröffentlichung ihrer vollständigen Belege sind erledigt (1415249 korrekte Anfragen in den Messfenstern). Die früheren 128-Transfer-Leistungsgates bleiben separat. Die nachfolgenden historischen Vergleichszellen sind weiterhin offen; 10000 Slots ersetzen diese anders konfigurierten Messungen nicht.

**Schritte:**

- [ ] Einen Lastgenerator wählen, der HTTP/1.1 und HTTP/2 kann, und seine
  Version festhalten.
- [ ] Drei Aufbauten messen: ohne Connector, mit wenigen Regeln und mit dem
  OWASP CRS.
- [ ] 100, 1000 und 5000 parallele Verbindungen mit kleinen und mit 64 KiB
  großen Antworten messen. Eine zurückgehaltene Antwort braucht bis zu 64 KiB
  Speicher, 1000 davon also etwa 64 MiB.
- [ ] Mit einem Worker und mit einem Worker je CPU messen. Regeln laufen in der
  Ereignisschleife; eine langsame Regel bremst daher alle Verbindungen dieses
  Workers.
- [ ] Anfragen pro Sekunde, Latenz (50 %, 95 %, 99 %), Speicher, offene
  Deskriptoren und falsche Entscheidungen festhalten.

**Dateien:** Ergebnisse: [Betrieb und
Sicherheit](../../docs/operations-and-security.de.md)

**Erledigt, wenn:** Keine Anfrage bekommt eine falsche Entscheidung, Speicher
und Deskriptoren gehen nach der Last auf den Ausgangswert zurück, und die
Zahlen sind dokumentiert.

### 4. Fehlschlagende NGINX-Testmodule reparieren oder entfernen

**Warum:** NGINX hat die meisten Testmodule. Einige erwarten einen älteren
Quelltext, andere brauchen die geschützte CI-Umgebung.

**Stand:** Die priorisierten Module für Upstream-Sicherheit und technische P3-Quellen bestanden ihre ausgewählten Quell-/Kompilationsprüfungen. Dies qualifiziert nicht jedes aufbewahrte historische NGINX-Modul.

**Schritte:**

- [ ] Jedes Modul nach Ursache einordnen: Produkt entfernt, Quelltext geändert
  oder besondere Umgebung nötig.
- [ ] Mit `test_nginx_upstream_security_contract` und
  `test_nginx_p3_technical_source` beginnen, weil sie sicherheitsrelevanten
  Quellcode prüfen.
- [ ] Tests für vorhandenen Code an das heutige Verhalten anpassen, ohne sie
  abzuschwächen.
- [ ] Einen Test nur löschen, wenn sein Produkt nicht mehr existiert, und den
  Grund im Pull Request nennen.
- [ ] Module, die eine besondere Umgebung brauchen, mit einer klaren Meldung
  überspringen lassen.

**Dateien:** Framework:
`connector_suite/modsecurity_connector_tests/test_*nginx*.py`

**Erledigt, wenn:** Jedes NGINX-Modul besteht oder wird mit Begründung
übersprungen.

### 5. Capability-Flags für Audit-Log und Reload ergänzen

**Warum:** Beides funktioniert im Live-Test. `capabilities.json` kann das aber
nicht ausdrücken, weil es dafür kein Flag gibt.

**Stand:** Nicht begonnen. Die Liste der erlaubten Flags gehört dem Framework;
deshalb kommt die Framework-Änderung zuerst.

**Schritte:**

- [ ] Zwei Flags in das Schema und die Katalogprüfung des Frameworks aufnehmen,
  zum Beispiel `audit_log` und `config_reload`.
- [ ] Je Flag einen Testfall ergänzen: einen Audit-Eintrag mit der Regel-ID und
  einen Reload unter Last ohne fehlgeschlagene Anfrage.
- [ ] Das Framework-Submodul über den Workflow `Update submodules`
  aktualisieren.
- [ ] Beide Flags in der `capabilities.json` aller vier Connectoren eintragen.

**Dateien:** [`capabilities.json`](capabilities.json); Framework:
`tests/schemas/no-crs-baseline/capability-manifest.schema.json`,
`tests/cases/no-crs-baseline/catalog.json`,
`ci/checks/catalog/no_crs_baseline.py`

**Erledigt, wenn:** Die Manifest-Prüfung akzeptiert beide Flags, und alle vier
Connectoren deklarieren sie.

## Nicht geplant

Diese Punkte sind bekannte Grenzen und keine offenen Aufgaben. Die letzte
Spalte nennt das Flag in `capabilities.json`.

| Punkt | Grund | Flag |
| --- | --- | --- |
| Regeln von einer URL laden | Aus Sicherheitsgründen abgeschaltet: Eine geänderte entfernte Datei würde die Regeln ungeprüft ändern. | `config_remote_rules` |
| Eine eigene Aktion `drop` | Der Connector hat keine eigene Aktion, die die Verbindung ohne Antwort schließt. | `drop` |
| Eine vom Backend komprimierte Antwort entpacken | Regeln sehen nur die komprimierten Bytes. Stattdessen `Accept-Encoding` aus der Anfrage an das Backend entfernen. | `response_body_decompression` |
| HTTP/2 oder HTTP/3 zum Backend | Nicht gebaut und nicht getestet. Der Connector prüft die Client-Seite. | `http2_upstream`, `http3_upstream` |
