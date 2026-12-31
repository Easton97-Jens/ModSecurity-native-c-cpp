# HAProxy-Connector: Stand und offene Arbeit

**Sprache:** [English](TODO.md) | Deutsch

Status: nativer HAProxy-HTX-Filter, mit HTTP/1.1, HTTP/2 und HTTP/3 getestet

Die [README-Tabelle](../../README.de.md#was-jeder-connector-kann) vergleicht
alle vier Connectoren. Diese Seite beschreibt jede offene Aufgabe für HAProxy:
warum sie wichtig ist, wie weit sie ist, was zu tun ist und wann sie fertig
ist.

## Aktueller Wartungsstand (2026-12-30 UTC)

Abgenommener Release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. Der abschließend integrierte Produktstand ist geprüft; alte Kandidatenangaben zu `07c5dbe` und offenen Framework-Folgepatches sind überholt. Die Standardauswahl bleibt 66 Ausführungen / 100 Fälle; Capability-Flags werden durch diese Dokumentationsaktualisierung nicht hochgestuft.

Dieser Connector besteht sechs zusätzliche volle 600-Sekunden-Profile mit jeweils 10000 fortlaufenden Client-Slots: Safe/Strict/Off ohne und mit CRS PL1, insgesamt 1496326 korrekte Anfragen innerhalb der Messfenster. Keine Anfragefehler, unerwarteten 5xx, OOM oder Workerwechsel. Offene Backend-Anfragen werden getrennt von den Slots ausgewiesen. RAM der ganzen Testgruppe einschließlich Client/Backend: geprüftes Limit 4 GiB, höchster Peak 1.972 GiB. Das ist keine Mindestanforderung des Connectors.

[Abnahmebericht](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.de.md), [Einzelwerte](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [vollständiger Lasttest-Beweis](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) und [Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) sind veröffentlicht. Das Paket enthält Originalprüfer, sämtliche synthetischen Einzelprotokolle und Messreihen sowie `verify_receipts.py` zur Offlineprüfung. Die früheren Referenz-Dauerläufe und getrennten Leistungsgates mit 128 aktiven Transfers bleiben eigene Nachweise.

Der veröffentlichte 10000-Slot-Lauf verwendet H1-GET mit kleinen eindeutigen Antworten und einer absichtlichen Backendverzögerung von zehn Sekunden. Die zusätzliche H1/H2c-Vergleichsmatrix wurde inzwischen ausgeführt; ihr tatsächlicher Umfang, verbleibende nicht qualifizierte Zellen, Ressourcenerholung und Veröffentlichung stehen im Lasttestabschnitt unten. Kanonische Promotion und übrige Funktionsaufgaben bleiben getrennt.


## Übersicht der offenen Arbeit

| Nr. | Aufgabe | Priorität |
| --- | --- | --- |
| 1 | [Nachweislauf für HAProxy aufzeichnen](#1-nachweislauf-für-haproxy-aufzeichnen) | Hoch |
| 2 | [Regeln direkt in der HAProxy-Konfiguration erlauben](#2-regeln-direkt-in-der-haproxy-konfiguration-erlauben) | Mittel |
| 3 | [Den Live-Test in das Framework übernehmen](#3-den-live-test-in-das-framework-übernehmen) | Mittel |
| 5 | [Lasttests durchführen](#5-lasttests-durchführen) | Mittel |
| 6 | [Fehlschlagende HAProxy-Testmodule reparieren oder entfernen](#6-fehlschlagende-haproxy-testmodule-reparieren-oder-entfernen) | Mittel |
| 7 | [Eine veraltete Capability-Begründung korrigieren](#7-eine-veraltete-capability-begründung-korrigieren) | Niedrig |
| 8 | [Capability-Flags für Audit-Log und Reload ergänzen](#8-capability-flags-für-audit-log-und-reload-ergänzen) | Niedrig |

## Erledigt

### Abgeschlossene Release- und Lastabnahme

- [x] Integrierten Release-Produktstand `aeff626f387fa9dc577f9f41cc4457329cdf2471` abnehmen.
- [x] Safe/Strict/Off ohne und mit CRS PL1 je 600 Sekunden mit 10000 fortlaufenden Slots prüfen.
- [x] 1496326 Anfragen dieses Connectors im Messfenster korrekt abschließen; null Fehler, unerwartete 5xx, OOM oder Workerwechsel.
- [x] Originalprüfer, Einzelprotokolle, Messreihen, Ergebnisse und Prüfsummen als Release-Anhänge veröffentlichen.
- [x] Offlineprüfung des vollständigen Beweispakets bestehen.


Die folgende Tabelle beschreibt historische Prüfungen vom 25.12.2026. Sie ist keine erneute Abnahme des heutigen Kandidaten; maßgeblich sind der aktuelle Wartungsstand und die verlinkten, revisionsbezogenen Nachweise.

Am 25.12.2026 mit laufendem HAProxy 3.2.28 samt HTX-Overlay und libModSecurity
3.0.18 getestet. Alle genannten Prüfungen sind bestanden.

| Bereich | Was geprüft wurde |
| --- | --- |
| Phasen 1 bis 4 | 171 Prüfungen in jedem der Modi `safe`, `strict` und `off`: erlauben, mit `403` sperren und umleiten |
| Protokolle | HTTP/1.1 und HTTP/2, jeweils mit und ohne TLS, sowie HTTP/3 (216 Prüfungen mit HTTP/3) |
| Antwortgrößen | Antworten von 0 Byte bis 16 MB; bis 64 KiB sieht der Client immer die Entscheidung, darüber gilt der gewählte Modus |
| Anfrage-Bodys | `Content-Length` und Chunked, langsame Clients, Bodys über dem Limit, fehlerhafte Chunks und beide Header zugleich |
| Kompression durch den Host | 40 Prüfungen. Phase 4 sieht den unkomprimierten Text, wenn der Filter vor `filter compression` steht. |
| OWASP CRS 4.30.0 | 24 Prüfungen: normale Anfragen gehen durch, Angriffe werden gesperrt |
| Betrieb | 8 Prüfungen: Audit-Log, Reload unter Last ohne fehlgeschlagene Anfrage, Ablehnung einer fehlerhaften Regeldatei |
| Abgebrochene Clients | 400 an verschiedenen Stellen geschlossene Verbindungen: Der Host läuft weiter und gibt seine Deskriptoren frei |

Code und Build:

- [x] Das versionsgeprüfte HTX-Overlay und das libModSecurity-Binding sind der
  einzige Produktpfad im Host.
- [x] `haproxy -c` lädt die Regeldatei und meldet eine fehlerhafte Regel.

### 4. Den HTTP/2-Abnahmelauf auf Anforderung reparieren

**Warum:** Dieser Framework-Lauf prüft HTTP/2 Frame für Frame. Seine früheren Start- und Beobachtungsfehler sind behoben; der gepflegte Lauf ist aufgezeichnet.

**Stand:** Erledigt. Die gepflegte native H2-Abnahme besteht alle zwölf Fälle samt sauberem, quellgebundenem Bundle; die integrierte P4-Folgearbeit und ihre Laufzeitnachweise stehen im [Änderungsnachweis](../../reports/audits/change-records/CR-20261229-native-todo-phase4-observations.de.md). Das ist kein 10000-Slot-H2-Lastnachweis.

**Schritte:**

- [x] `load_json` und `read_text` in ein gemeinsames Framework-Modul
  verschieben.
- [x] Das Build-Skript `prepare-haproxy-h2-test-build.py` an das heutige
  Overlay anpassen.
- [x] Alle Szenarien ausführen, auch Multiplexing und einen Stream-Reset.

**Dateien:** Framework:
`connector_suite/adapters/haproxy/harness/haproxy_h2_acceptance.py`,
`ci/provisioning/prepare-haproxy-h2-test-build.py`

**Erledigt, wenn:** Der Lauf endet mit dem heutigen Overlay-Build mit Exit-Code
0.

## Offene Aufgaben im Einzelnen

### 1. Nachweislauf für HAProxy aufzeichnen

**Warum:** Ein kanonischer Laufzeitnachweis muss das tatsächliche native Hostprofil, ausgewählte Fälle, Quellrevisionen und den Lauf nennen. Ein gültiger Fehlerbericht ist keine bestandene Hostabnahme.

**Nachweisstatus:** `NOT_EXECUTED` (NOT EXECUTED, nicht ausgeführt) bezeichnet Anforderungen, die der ausgewählte Lauf nicht ausgeführt hat. Diese Fälle zählen nicht als PASS.

**Stand:** Framework-Parserkorrektur #342 und offizieller Pin-PR #18 sind regulär integriert. Der frische exakte Masterlauf `native-pin18-master-h1-v1` und `evidence-check-haproxy` enden jeweils mit Exit 0: gültiger Teilbericht mit 34 PASS, 132 NOT_EXECUTED, zwei NOT_APPLICABLE, null FAIL/BLOCKED, `source_failure=false`. Sein Gesamtstatus bleibt NOT_EXECUTED und `production_ready=false`; keine vollständige 168-Fälle-Abnahme. Native `9d3735800a0b4bb8289d46dacd67d5bd06f70407`, Framework `24a03c0ab1c7810ddeb93ff5536490212698f5c9`, beide Quellen sauber. Der vorherige Parserfehler und der separat erfolgreiche Kandidatenlauf bleiben mit ihren ursprünglichen Identitäten erhalten. 20 Capability-Namen sind tatsächlich verifiziert; die gemeinsame Berichtspromotion bleibt offen.

**Kompatibilitätshistorie und Nachweisgrenze:** `make no-crs-baseline-haproxy` wurde mit `NO_CRS_RUN_ID=canonical-master038-v1` ausgeführt; dieser generische Kompatibilitätsversuch ist keine ausgewählte native Hostabnahme. `NOT_EXECUTED` (NOT EXECUTED, nicht ausgeführt) bedeutet, dass eine Anforderung in der dokumentierten Auswahl nicht ausgeführt wurde. Der Quellstatus `implemented_not_asserted` bedeutet Implementierung ohne passende Laufzeitbehauptung. Keiner dieser Status zählt als PASS; nur dokumentierte verifizierte Fälle dürfen Laufzeitaussagen stützen.

**Schritte:**

- [x] Den tatsächlichen generischen Versuch und seinen Fehler/Blocker aufbewahren, statt ihn als nicht ausgeführt oder bestanden auszugeben.
- [x] Gepinnten nativen Build und Profilvoraussetzungen in sauberen Quellen und explizit gewähltem externen Testspeicher (`TEST_STORAGE_ROOT`, Build-/Cache-/Runtime-/Nachweiswurzeln) abschließen.
- [x] `ON_DEMAND_TESTS=1 NO_CRS_RUN_ID=native-pin18-master-h1-v1 make full-lifecycle-haproxy-htx` ausführen. Fehlende Voraussetzungen und Exit-Code 77 zählen nicht als bestanden. Der frühere Fehler bleibt erhalten; der neue Zielaufruf validiert ausschließlich den oben genannten Teilumfang.
- [x] `NO_CRS_RUN_ID=native-pin18-master-h1-v1 make evidence-check-haproxy` ausführen und die vollständigen Artefakte unter `EVIDENCE_ROOT` aufbewahren. Ein erfolgreicher Validator allein macht fehlgeschlagene/blockierte Fälle nicht zu PASS.
- [x] Den begrenzten HAProxy-Parser-Folgepunkt integrieren und den frischen nativen Teilnachweis samt vollständiger Artefaktprüfung bestehen. Nicht ausgeführte Katalogfälle bleiben nicht ausgeführt.
- [ ] Nach Validierung aller vier passenden Läufe `make capabilities-all-connectors-evidence` mit explizitem `CAPABILITY_REPORT_RUN_ID` und `CAPABILITY_REPORT_EVIDENCE_ROOT` erzeugen. Nur die tatsächlich im Lauf belegten `capabilities_verified` in dieser wegwerfbaren Berichtssicht hochstufen.

**Dateien:** [`capabilities.json`](capabilities.json); Framework: `connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`, `connector_suite/modsecurity_connector_ci/evidence/collectors/connector_capabilities.py`.

**Erledigt, wenn:** Die ausgewählten nativen H1-Pflichten für die genannte Revision bestehen, die vollständige Artefaktprüfung desselben Laufs besteht und jedes hochgestufte Berichtsflag diesen Lauf nennt. Der eingecheckte Capability-Katalog bleibt auf den Quellenvertrag beschränkt; weitere Protokolle, Audit und Reload benötigen eigene Nachweise.

### 2. Regeln direkt in der HAProxy-Konfiguration erlauben

**Warum:** Apache und NGINX nehmen eine Regel direkt in der Serverkonfiguration
an. HAProxy liest nur die Datei aus `rules-file`; selbst eine einzelne
Zusatzregel braucht deshalb eine Datei.

**Stand:** Nicht begonnen. Das Binding kann Regeltext schon laden; dem Filter
fehlt die Option dafür. Das Flag `config_inline_rules` steht auf
`not_implemented`.

**Schritte:**

- [ ] Eine Option wie `rules '<Regel>'` für die Filterzeile ergänzen und
  mehrfach erlauben.
- [ ] Die Reihenfolge festlegen und dokumentieren, wenn `rules-file` und
  `rules` zusammen gesetzt sind.
- [ ] Eine fehlerhafte Regel bei `haproxy -c` mit Datei und Zeile der
  Konfiguration melden.
- [ ] Anführungszeichen, Komma und `%` in einer Regel testen, weil HAProxy
  einige Zeichen besonders behandelt.
- [ ] Die [Beispielkonfiguration](../../examples/README.de.md) und das Flag
  aktualisieren.

**Dateien:**
[`htx-overlay/haproxy_modsecurity_htx_filter.c`](htx-overlay/haproxy_modsecurity_htx_filter.c),
[`src/haproxy_modsecurity_binding.c`](src/haproxy_modsecurity_binding.c)

**Erledigt, wenn:** Eine Regel in der Filterzeile sperrt im Live-Test eine
Anfrage, und eine fehlerhafte Regel stoppt `haproxy -c`.

### 3. Den Live-Test in das Framework übernehmen

**Warum:** Die 171 Prüfungen je Modus liefen mit einem lokalen Skript, das
nicht zum Repository gehört. Eine spätere Änderung kann dieses Verhalten
brechen, ohne dass ein Test fehlschlägt.

**Stand:** Teilweise übernommen: Gepflegte Held-H1/H2- und der native Request-Spool-Runner mit 37 Kontrollen sind vorhanden. Gepflegte Routen für alle vier nativen Hosts sind vorhanden; das vollständige historische Live-Skript bleibt separat zu übernehmen.

**Schritte:**

- [ ] Die Prüfungen in Framework-Testfälle überführen, die alle vier
  Connectoren gemeinsam nutzen.
- [ ] Unterschiede der Hosts als Daten ausdrücken, zum Beispiel dass Apache
  kein HTTP/3 hat.
- [ ] Einen Runner ergänzen, der HAProxy mit einem Test-Backend in `safe`,
  `strict` und `off` startet.
- [ ] Ein Verhalten absichtlich brechen und prüfen, dass der Test dann
  fehlschlägt.

**Dateien:** Framework: `tests/cases/`,
`connector_suite/modsecurity_connector_ci/runtime/lifecycle/`

**Erledigt, wenn:** Ein Framework-Befehl wiederholt die Prüfungen, und sein
Ergebnis bleibt als Artefakt erhalten.


### 5. Lasttests durchführen

**Warum:** Die veröffentlichten sechs H1-Dauerprofile mit 10000 fortlaufenden Slots bleiben ein eigener Nachweis. Die jetzt ausgeführte Vergleichsmatrix misst andere Protokolle, Antwortgrößen und Hostanordnungen.

**Stand:** Alle 36 geplanten Vergleichszellen dieses Connectors wurden ausgeführt: 36 PASS, 0 nicht qualifiziert. 2294573 korrekte Messfenster-Belege der bestandenen Zellen wurden unabhängig nachgezählt. Gesamtmatrix: 285/288 PASS, drei nicht qualifizierte Zellen. Die Rohversuche bleiben erhalten. Die ursprüngliche Bedingung zur Rückkehr von Speicher und Deskriptoren auf den Ausgangswert ist noch nicht vollständig belegt; die Aufgabe bleibt offen. Der geprüfte Vergleichsbericht und die bereinigten Originalbelege sind ausdrücklich als INCOMPLETE veröffentlicht.

**Veröffentlichter Vergleich:** [Deutscher Bericht](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.de.md), [JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.csv), [Originalbelege und Offlineprüfung](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE-EVIDENCE.tar.gz) und [SHA-256-Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-COMPARISON-288). Das Archiv erhält nicht erfolgreiche Zellen und frühere Versuche; die übrigen Abnahmebedingungen bleiben offen.

**Ausgeführte Messung:** NativeComparison/1.3 mit libcurl 8.18.0 und nghttp2 1.68.0; H1 und H2c ohne Multiplexing, ein fortlaufender Slot je eigener TCP-Verbindung. Ohne geladenen/aktiven Connector, wenige Regeln und CRS PL1; jeweils 100/1000/5000 Verbindungen, 1024/65536 Antwortbytes und 16 Threads, `tune.bufsize 81920`. Jede Zelle misst 30 Sekunden nach Abschluss der ersten Anfrage jedes Slots und fünf Sekunden Aufwärmen. Socket-Minimum/-Maximum werden getrennt aufgezeichnet; der erreichte Peak und das Messfenster-Maximum müssen der Zielpopulation entsprechen. Alle Antwortbytes, Status und Protokoll werden geprüft, Vor-/Nachkontrollen prüfen Allow und Deny. Keine RPS-Untergrenze oder Latenz-SLA ist festgelegt.

**Schritte:**

- [x] H1/H2c-Lastgenerator, Version, Quellen-/Binär-Hashes sowie positive und absichtlich fehlerhafte Gegenkontrollen festhalten.
- [x] Alle drei Regelaufbauten, drei Verbindungspopulationen, beide Antwortgrößen und die genannte Hostanordnung ausführen; erfolglose Zellen erhalten.
- [x] RPS, P50/P95/P99 für tatsächlich qualifizierte Messfenster sowie Clientfehler, TCP-Population, Ressourcen und zehnsekündige Nachlast-Beobachtung aufzeichnen. Ohne qualifizierten Abschluss keine erfundenen Quantile.
- [x] Einzelbelege der bestandenen Messfenster unabhängig offline prüfen. Kurze Aufbaukontrollen bleiben unqualifiziert.
- [ ] Nicht qualifizierte Zellen abschließend einordnen und gegebenenfalls getrennte Folgeläufe ausführen; die ursprüngliche Matrix unverändert behalten.
- [ ] Die beobachteten Speicher-/FD-Nachlastwerte gegen die ursprüngliche Erholungsbedingung abschließen. Zehn Sekunden Leerlauf beweisen keine allgemeine Rückkehr zum Kaltstartwert.
- [x] Den geprüften Vergleichsbericht samt bereinigten Originalbelegen nach Maintainerfreigabe veröffentlichen und verlinken.

**Ressourcen:** Maximales beobachtetes RAM der gesamten Testgruppe 1.488 GiB, einschließlich Client und gegebenenfalls Backend. Kein OOM-Kill. Apache prefork hat eine eigene 24-GiB-Grenze, sonst 12 GiB; Swap ist gesperrt. Prozess-RSS-Summen können geteilte Seiten mehrfach zählen. HAProxy ohne Filter verwendet denselben nativen Build, lighttpd ohne Modul denselben gepatchten Core; dies ist kein Vergleich mit unveränderten Stock-Binaries.

**Dateien:** Revisionsgebundene Berichte und Rohbelege werden getrennt von den [veröffentlichten 10000-Slot-Nachweisen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0) gehalten. Diese älteren sechs Profile bestehen unverändert mit 1496326 korrekten Messfenster-Anfragen für diesen Connector.

**Erledigt, wenn:** Keine Anfrage bekommt eine falsche Entscheidung, Speicher und Deskriptoren gehen nach der Last auf den Ausgangswert zurück, und die Zahlen sind dokumentiert. Die ausgeführte Matrix allein schließt diese Bedingung nicht.


### 6. Fehlschlagende HAProxy-Testmodule reparieren oder entfernen

**Warum:** Viele dieser Module testen den externen SPOP-Agenten, den es nicht
mehr gibt. Sie verdecken die Fehlschläge, auf die es ankommt.

**Stand:** Native H2-Observer-/Reader-Verträge sind korrigiert; das P4-Modul behält alle elf nativen Methoden und entfernt die ausgemusterten SPOP-/Companion-Zweige. Für andere historische Module fehlt noch eine ausdrückliche Zuordnung.

**Schritte:**

- [ ] Jedes Modul nach Ursache einordnen: Produkt entfernt, Quelltext geändert
  oder besondere Umgebung nötig.
- [ ] Die SPOP-Module löschen, zum Beispiel `test_haproxy_spop_h1_dispatch`,
  zusammen mit ihren Testdaten.
- [ ] Tests für vorhandenen Code an das heutige Verhalten anpassen, ohne sie
  abzuschwächen.
- [ ] Einen Test nur löschen, wenn sein Produkt nicht mehr existiert, und den
  Grund im Pull Request nennen.
- [ ] Module, die eine besondere Umgebung brauchen, mit einer klaren Meldung
  überspringen lassen.

**Dateien:** Framework:
`connector_suite/modsecurity_connector_tests/test_*haproxy*.py`

**Erledigt, wenn:** Jedes HAProxy-Modul besteht oder wird mit Begründung
übersprungen.

### 7. Eine veraltete Capability-Begründung korrigieren

**Stand:** Erledigt. Die Begründung zum experimentellen Antwort-Stichprobenzweig entfällt. `content_type_scope` ist entsprechend der nativen Implementierung `implemented_not_asserted`, nicht `verified`.

**Geprüft:** Native HTX-Integration mit libModSecurity 3.0.18 über die unveränderte unprivilegierte Testumgebung: je ein ausgewählter Typ `text/plain` bzw. `application/octet-stream`, ein nicht ausgewählter `application/x-msconnector-unlisted` und eine gesunde Kontrolle. Alle sechs H1-Kontrollen bestehen. Native Regelabsicht und tatsächlich sichtbarer Clientstatus werden getrennt geprüft; daraus folgt kein kanonischer Hostaktions-/H2-/H3-Nachweis. `SecResponseBodyMimeTypesClear` gehört nicht zu diesem qualifizierten Profil.

**Schritte:**

- [x] `SecResponseBodyMimeType` mit ausgewählten und nicht ausgewählten Inhaltstypen sowie gesunden Antworten testen.
- [x] Zustand und Begründung für den aktuellen nativen Filter korrigieren, ohne Runtime-Promotion zu behaupten.

**Dateien:** [`capabilities.json`](capabilities.json).

**Erledigt:** Zustand und Begründung beschreiben den heutigen Filter und die begrenzte Nachweisklasse.


### 8. Capability-Flags für Audit-Log und Reload ergänzen

**Warum:** Beides funktioniert im Live-Test. `capabilities.json` kann das aber
nicht ausdrücken, weil es dafür kein Flag gibt.

**Stand:** Beide Flags stehen im Schema und in der Katalogprüfung des
Frameworks, mit je einem Testfall. Alle vier Connectoren deklarieren sie als
`implemented_not_asserted`. Offen ist das Submodul-Update. Es muss vor dieser
Deklaration gemergt sein. Noch deckt kein kanonischer Lauf einen der beiden
Fälle ab, deshalb darf keines der Flags `verified` werden.

**Schritte:**

- [x] Zwei Flags in das Schema und die Katalogprüfung des Frameworks aufnehmen,
  zum Beispiel `audit_log` und `config_reload`.
- [x] Je Flag einen Testfall ergänzen: einen Audit-Eintrag mit der Regel-ID und
  einen Reload unter Last ohne fehlgeschlagene Anfrage.
- [ ] Das Framework-Submodul über den Workflow `Update submodules`
  aktualisieren.
- [x] Beide Flags in der `capabilities.json` aller vier Connectoren eintragen.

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
