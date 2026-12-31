# lighttpd-Connector: Stand und offene Arbeit

**Sprache:** [English](TODO.md) | Deutsch

Status: natives lighttpd-Modul für einen gepatchten Host, mit HTTP/1.1 und HTTP/2 getestet

Die [README-Tabelle](../../README.de.md#was-jeder-connector-kann) vergleicht
alle vier Connectoren. Diese Seite beschreibt jede offene Aufgabe für lighttpd:
warum sie wichtig ist, wie weit sie ist, was zu tun ist und wann sie fertig
ist.

## Aktueller Wartungsstand (2026-12-30 UTC)

Abgenommener Release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. Der abschließend integrierte Produktstand ist geprüft; alte Kandidatenangaben zu `07c5dbe` und offenen Framework-Folgepatches sind überholt. Die Standardauswahl bleibt 66 Ausführungen / 100 Fälle; Capability-Flags werden durch diese Dokumentationsaktualisierung nicht hochgestuft.

Das erforderliche UID-Mapping ohne Host-Root ist über das eigene Isolationsprofil verfügbar; der gepflegte Namespace-Launcher prüft weiterhin leere Capabilities und NoNewPrivs. Kein Host-Root-Fallback wurde verwendet. Zusammengehöriger lighttpd 1.4.85-Core und Modul bestehen vollständigen H1-Lifecycle, sechs präventive P2-Kontrollen, physische H2-Safe-/Strict- und TLS 1.3-H1/H2-Zeugen mit Zertifikatsprüfung sowie 16 Request-Body-Allow-/Deny-Kontrollen bis 2 MiB unter explizitem nativem 8 MiB-Limit.

Dieser Connector besteht sechs zusätzliche volle 600-Sekunden-Profile mit jeweils 10000 fortlaufenden Client-Slots: Safe/Strict/Off ohne und mit CRS PL1, insgesamt 1460121 korrekte Anfragen innerhalb der Messfenster. Keine Anfragefehler, unerwarteten 5xx, OOM oder Workerwechsel. Offene Backend-Anfragen werden getrennt von den Slots ausgewiesen. RAM der ganzen Testgruppe einschließlich Client/Backend: geprüftes Limit 4 GiB, höchster Peak 1.953 GiB. Das ist keine Mindestanforderung des Connectors.

[Abnahmebericht](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.de.md), [Einzelwerte](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [vollständiger Lasttest-Beweis](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) und [Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) sind veröffentlicht. Das Paket enthält Originalprüfer, sämtliche synthetischen Einzelprotokolle und Messreihen sowie `verify_receipts.py` zur Offlineprüfung. Die früheren Referenz-Dauerläufe und getrennten Leistungsgates mit 128 aktiven Transfers bleiben eigene Nachweise.

Der veröffentlichte 10000-Slot-Lauf verwendet H1-GET mit kleinen eindeutigen Antworten und einer absichtlichen Backendverzögerung von zehn Sekunden. Die zusätzliche H1/H2c-Vergleichsmatrix wurde inzwischen ausgeführt; ihr tatsächlicher Umfang, verbleibende nicht qualifizierte Zellen, Ressourcenerholung und Veröffentlichung stehen im Lasttestabschnitt unten. Kanonische Promotion und übrige Funktionsaufgaben bleiben getrennt.


## Übersicht der offenen Arbeit

| Nr. | Aufgabe | Priorität |
| --- | --- | --- |
| 1 | [Nachweislauf für lighttpd aufzeichnen](#1-nachweislauf-für-lighttpd-aufzeichnen) | Hoch |
| 2 | [Den Live-Test in das Framework übernehmen](#2-den-live-test-in-das-framework-übernehmen) | Mittel |
| 3 | [Veraltete Capability-Einträge korrigieren](#3-veraltete-capability-einträge-korrigieren) | Mittel |
| 4 | [Lasttests durchführen](#4-lasttests-durchführen) | Mittel |
| 5 | [Fehlschlagende lighttpd-Testmodule reparieren oder entfernen](#5-fehlschlagende-lighttpd-testmodule-reparieren-oder-entfernen) | Mittel |
| 6 | [Capability-Flags für Audit-Log und Reload ergänzen](#6-capability-flags-für-audit-log-und-reload-ergänzen) | Niedrig |

## Erledigt

### Abgeschlossene Release- und Lastabnahme

- [x] Integrierten Release-Produktstand `aeff626f387fa9dc577f9f41cc4457329cdf2471` abnehmen.
- [x] Safe/Strict/Off ohne und mit CRS PL1 je 600 Sekunden mit 10000 fortlaufenden Slots prüfen.
- [x] 1460121 Anfragen dieses Connectors im Messfenster korrekt abschließen; null Fehler, unerwartete 5xx, OOM oder Workerwechsel.
- [x] Originalprüfer, Einzelprotokolle, Messreihen, Ergebnisse und Prüfsummen als Release-Anhänge veröffentlichen.
- [x] Offlineprüfung des vollständigen Beweispakets bestehen.


Die folgende Tabelle beschreibt historische Prüfungen vom 25.12.2026. Sie ist keine erneute Abnahme des heutigen Kandidaten; maßgeblich sind der aktuelle Wartungsstand und die verlinkten, revisionsbezogenen Nachweise.

Am 25.12.2026 mit laufendem lighttpd 1.4.85 samt Connector-Patches und
libModSecurity 3.0.18 getestet. Alle genannten Prüfungen sind bestanden.
Ausnahme: Größere Backend-Antworten bleiben unkomprimiert, wie die Tabelle
erklärt.

| Bereich | Was geprüft wurde |
| --- | --- |
| Phasen 1 bis 4 | 227 Prüfungen in jedem der Modi `safe`, `strict` und `off`: erlauben, mit `403` sperren und umleiten |
| Protokolle | HTTP/1.1 und HTTP/2, jeweils mit und ohne TLS |
| Antwortgrößen | Antworten von 0 Byte bis 16 MB; bis 64 KiB sieht der Client immer die Entscheidung, darüber gilt der gewählte Modus |
| Anfrage-Bodys | `Content-Length` und Chunked, langsame Clients, Bodys über dem Limit, fehlerhafte Chunks und beide Header zugleich |
| Kompression durch den Host | Inhalt und Entscheidungen stimmen. lighttpd komprimiert nur eine Antwort, die schon vollständig vorliegt. Eine Backend-Antwort über 64 KiB kann daher unkomprimiert beim Client ankommen. |
| OWASP CRS 4.30.0 | 24 Prüfungen: normale Anfragen gehen durch, Angriffe werden gesperrt |
| Betrieb | 7 Prüfungen: Audit-Log, Reload unter Last ohne fehlgeschlagene Anfrage, Ablehnung einer fehlerhaften Regeldatei |
| Abgebrochene Clients | 400 an verschiedenen Stellen geschlossene Verbindungen: Der Host läuft weiter und gibt seine Deskriptoren frei |

Code und Build:

- [x] Der gepatchte Host und das native Modul werden zusammen gebaut und auf
  passende Versionen geprüft.
- [x] Der Build kann `mod_openssl` für HTTP/2 über TLS enthalten
  (`LIGHTTPD_PATCHED_OPENSSL=1`).

## Offene Aufgaben im Einzelnen

### 1. Nachweislauf für lighttpd aufzeichnen

**Warum:** Ein kanonischer Laufzeitnachweis muss das tatsächliche native Hostprofil, ausgewählte Fälle, Quellrevisionen und den Lauf nennen. Ein gültiger Fehlerbericht ist keine bestandene Hostabnahme.

**Stand:** Das gepflegte native H1-Ziel und der Artefaktprüfer desselben Laufs `native-master038-h1-v1` enden jeweils mit Exit 0 in einer eigenen unprivilegierten Laufzeit mit unverändertem Namespace-Launcher. Der kanonische Gesamtstatus bleibt NOT_EXECUTED: 32 PASS, 136 NOT_EXECUTED, null FAIL/BLOCKED. Das ist ein validierter Teilbericht, keine 168-Fälle-Abnahme. Nur seine tatsächlich belegte Teilmenge darf in die offizielle gemeinsame Nachweissicht eingehen. Native-Quelle `038077dc24774dbd3a331b83dddde1b851c18609`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`.

**Kompatibilitätshistorie und Nachweisgrenze:** `make no-crs-baseline-lighttpd` wurde mit `NO_CRS_RUN_ID=canonical-master038-v1` ausgeführt; dieser generische Kompatibilitätsversuch ist keine ausgewählte native Hostabnahme. `NOT_EXECUTED` (NOT EXECUTED, nicht ausgeführt) bedeutet, dass eine Anforderung in der dokumentierten Auswahl nicht ausgeführt wurde. Der Quellstatus `implemented_not_asserted` bedeutet Implementierung ohne passende Laufzeitbehauptung. Keiner dieser Status zählt als PASS; nur dokumentierte verifizierte Fälle dürfen Laufzeitaussagen stützen.

**Schritte:**

- [x] Den tatsächlichen generischen Versuch und seinen Fehler/Blocker aufbewahren, statt ihn als nicht ausgeführt oder bestanden auszugeben.
- [x] Gepinnten nativen Build und Profilvoraussetzungen in sauberen Quellen und explizit gewähltem externen Testspeicher (`TEST_STORAGE_ROOT`, Build-/Cache-/Runtime-/Nachweiswurzeln) abschließen.
- [x] `ON_DEMAND_TESTS=1 NO_CRS_RUN_ID=native-master038-h1-v1 make full-lifecycle-lighttpd-patched` ausführen. Fehlende Voraussetzungen und Exit-Code 77 zählen nicht als bestanden. Beobachteter gültiger Teilbericht; kein PASS des vollständigen Katalogs.
- [x] `NO_CRS_RUN_ID=native-master038-h1-v1 make evidence-check-lighttpd` ausführen und die vollständigen Artefakte unter `EVIDENCE_ROOT` aufbewahren. Ein erfolgreicher Validator allein macht fehlgeschlagene/blockierte Fälle nicht zu PASS.
- [ ] Nach Validierung aller vier passenden Läufe `make capabilities-all-connectors-evidence` mit explizitem `CAPABILITY_REPORT_RUN_ID` und `CAPABILITY_REPORT_EVIDENCE_ROOT` erzeugen. Nur die tatsächlich im Lauf belegten `capabilities_verified` in dieser wegwerfbaren Berichtssicht hochstufen.

**Dateien:** [`capabilities.json`](capabilities.json); Framework: `connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`, `connector_suite/modsecurity_connector_ci/evidence/collectors/connector_capabilities.py`.

**Erledigt, wenn:** Die ausgewählten nativen H1-Pflichten für die genannte Revision bestehen, die vollständige Artefaktprüfung desselben Laufs besteht und jedes hochgestufte Berichtsflag diesen Lauf nennt. Der eingecheckte Capability-Katalog bleibt auf den Quellenvertrag beschränkt; weitere Protokolle, Audit und Reload benötigen eigene Nachweise.

### 2. Den Live-Test in das Framework übernehmen

**Warum:** Die 227 Prüfungen je Modus liefen mit einem lokalen Skript, das
nicht zum Repository gehört. Eine spätere Änderung kann dieses Verhalten
brechen, ohne dass ein Test fehlschlägt.

**Stand:** Der gemeinsame Held-Runner unterstützt derzeit die anderen drei Hosts. lighttpd-Integration und echte Ausführung benötigen weiterhin die vertrauenswürdige Namespace-Voraussetzung ohne Host-Root auf dem freigegebenen Host.

**Schritte:**

- [ ] Die Prüfungen in Framework-Testfälle überführen, die alle vier
  Connectoren gemeinsam nutzen.
- [ ] Unterschiede der Hosts als Daten ausdrücken, zum Beispiel dass Apache
  kein HTTP/3 hat.
- [ ] Einen Runner ergänzen, der lighttpd mit einem Test-Backend in `safe`,
  `strict` und `off` startet.
- [ ] Ein Verhalten absichtlich brechen und prüfen, dass der Test dann
  fehlschlägt.

**Dateien:** Framework: `tests/cases/`,
`connector_suite/modsecurity_connector_ci/runtime/lifecycle/`

**Erledigt, wenn:** Ein Framework-Befehl wiederholt die Prüfungen, und sein
Ergebnis bleibt als Artefakt erhalten.

### 3. Veraltete Capability-Einträge korrigieren

**Stand:** Begründungen und Quellzustände korrigiert. `response_body_buffered` und `request_body_streaming` bleiben für die nicht implementierten vollständigen BUFFERED-/Streaming-Phasenverträge negativ. Native Request-Limits und MIME-Scope sind `implemented_not_asserted`; das bedeutet keine kanonische Runtime-Freigabe. Die beiden modernen Protokollnachweise bleiben `not_implemented`, jetzt mit zutreffender Begründung: Der H2-Entity-Hook existiert, die dedizierten H2-Barrierenachweise fehlen.

**Geprüft:** Passender lighttpd-1.4.85-Core und Modul, libModSecurity 3.0.18, unveränderte unprivilegierte Namespace-Kette. Konfigurationsprüfung akzeptiert `none`/`streaming` und lehnt `buffered` ab. H1 prüft ausgewählte/ausgenommene Medientypen samt gesunden Kontrollen, native P2-Limits bei 63/64/65 Bytes und exakten Backend-Zulauf sowie 81920 Bytes vor Backend-EOS. Die 83040-Byte-Antwort bleibt exakt. Zusammen mit den HAProxy-MIME-Kontrollen bestehen 18 begrenzte Konfigurations-/Funktionskontrollen; kein neuer kanonischer H2/H3-Nachweis und keine Bewertung aller Engine-MIME-Direktiven.

**Schritte:**

- [x] Alle sechs genannten Einträge mit aktuellen Quellen und ihrem tatsächlichen Vertrag abgleichen.
- [x] Geänderte positive Quellklassifikationen am laufenden H1-Host kontrollieren; nicht implementierte BUFFERED- und Protokollnachweise weiter negativ ausweisen.
- [x] Inkrementellen Byte-Eingang, abgeschlossene P2-Entscheidung, begrenzte Rückhaltung und kanonische Protokollbeweise getrennt formulieren.

**Dateien:** [`capabilities.json`](capabilities.json), [`module/mod_msconnector.c`](module/mod_msconnector.c).

**Erledigt:** Die veralteten Aussagen sind entfernt. Fehlende kanonische Nachweise bleiben ausdrücklich offen; kein Flag wird auf `verified` gesetzt.


### 4. Lasttests durchführen

**Warum:** Die veröffentlichten sechs H1-Dauerprofile mit 10000 fortlaufenden Slots bleiben ein eigener Nachweis. Die jetzt ausgeführte Vergleichsmatrix misst andere Protokolle, Antwortgrößen und Hostanordnungen.

**Stand:** Alle 72 geplanten Vergleichszellen dieses Connectors wurden ausgeführt: 71 PASS, 1 nicht qualifiziert. 4065236 korrekte Messfenster-Belege der bestandenen Zellen wurden unabhängig nachgezählt. Gesamtmatrix: 285/288 PASS, drei nicht qualifizierte Zellen. Die Rohversuche bleiben erhalten. Die ursprüngliche Bedingung zur Rückkehr von Speicher und Deskriptoren auf den Ausgangswert ist noch nicht vollständig belegt; die Aufgabe bleibt offen. Der geprüfte Vergleichsbericht und die bereinigten Originalbelege sind ausdrücklich als INCOMPLETE veröffentlicht.

**Veröffentlichter Vergleich:** [Deutscher Bericht](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.de.md), [JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.csv), [Originalbelege und Offlineprüfung](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE-EVIDENCE.tar.gz) und [SHA-256-Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-COMPARISON-288). Das Archiv erhält nicht erfolgreiche Zellen und frühere Versuche; die übrigen Abnahmebedingungen bleiben offen.

**Ausgeführte Messung:** NativeComparison/1.3 mit libcurl 8.18.0 und nghttp2 1.68.0; H1 und H2c ohne Multiplexing, ein fortlaufender Slot je eigener TCP-Verbindung. Ohne geladenen/aktiven Connector, wenige Regeln und CRS PL1; jeweils 100/1000/5000 Verbindungen, 1024/65536 Antwortbytes und `server.max-worker=0/16` (ein Prozess/16 Worker). Jede Zelle misst 30 Sekunden nach Abschluss der ersten Anfrage jedes Slots und fünf Sekunden Aufwärmen. Socket-Minimum/-Maximum werden getrennt aufgezeichnet; der erreichte Peak und das Messfenster-Maximum müssen der Zielpopulation entsprechen. Alle Antwortbytes, Status und Protokoll werden geprüft, Vor-/Nachkontrollen prüfen Allow und Deny. Keine RPS-Untergrenze oder Latenz-SLA ist festgelegt.

**Schritte:**

- [x] H1/H2c-Lastgenerator, Version, Quellen-/Binär-Hashes sowie positive und absichtlich fehlerhafte Gegenkontrollen festhalten.
- [x] Alle drei Regelaufbauten, drei Verbindungspopulationen, beide Antwortgrößen und die genannte Hostanordnung ausführen; erfolglose Zellen erhalten.
- [x] RPS, P50/P95/P99 für tatsächlich qualifizierte Messfenster sowie Clientfehler, TCP-Population, Ressourcen und zehnsekündige Nachlast-Beobachtung aufzeichnen. Ohne qualifizierten Abschluss keine erfundenen Quantile.
- [x] Einzelbelege der bestandenen Messfenster unabhängig offline prüfen. Kurze Aufbaukontrollen bleiben unqualifiziert.
- [ ] Nicht qualifizierte Zellen abschließend einordnen und gegebenenfalls getrennte Folgeläufe ausführen; die ursprüngliche Matrix unverändert behalten.
- [ ] Die beobachteten Speicher-/FD-Nachlastwerte gegen die ursprüngliche Erholungsbedingung abschließen. Zehn Sekunden Leerlauf beweisen keine allgemeine Rückkehr zum Kaltstartwert.
- [x] Den geprüften Vergleichsbericht samt bereinigten Originalbelegen nach Maintainerfreigabe veröffentlichen und verlinken.

**Ressourcen:** Maximales beobachtetes RAM der gesamten Testgruppe 2.386 GiB, einschließlich Client und gegebenenfalls Backend. Kein OOM-Kill. Apache prefork hat eine eigene 24-GiB-Grenze, sonst 12 GiB; Swap ist gesperrt. Prozess-RSS-Summen können geteilte Seiten mehrfach zählen. HAProxy ohne Filter verwendet denselben nativen Build, lighttpd ohne Modul denselben gepatchten Core; dies ist kein Vergleich mit unveränderten Stock-Binaries.

**Dateien:** Revisionsgebundene Berichte und Rohbelege werden getrennt von den [veröffentlichten 10000-Slot-Nachweisen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0) gehalten. Diese älteren sechs Profile bestehen unverändert mit 1460121 korrekten Messfenster-Anfragen für diesen Connector.

**Erledigt, wenn:** Keine Anfrage bekommt eine falsche Entscheidung, Speicher und Deskriptoren gehen nach der Last auf den Ausgangswert zurück, und die Zahlen sind dokumentiert. Die ausgeführte Matrix allein schließt diese Bedingung nicht.


### 5. Fehlschlagende lighttpd-Testmodule reparieren oder entfernen

**Warum:** Die meisten dieser Module testen den eigenen Prozess für ein
ungepatchtes lighttpd, den es nicht mehr gibt.

**Stand:** Das aktuelle i10-Adapterfehlermodul prüft native Caller. Seine aktuellen Held-Helfer werden extrahiert, und alle neun kontrollierten Methoden bestehen einschließlich negativer Mutationen. Das qualifiziert weder den Live-Host noch jedes übrige historische Modul.

**Schritte:**

- [ ] Jedes Modul nach Ursache einordnen: Produkt entfernt, Quelltext geändert
  oder besondere Umgebung nötig.
- [ ] Die Module für den ungepatchten Host löschen, zum Beispiel
  `test_lighttpd_i12_stock_capture`.
- [ ] `test_lighttpd_i10_adapter_errors` aufteilen: Vier seiner Tests lesen den
  entfernten Prozess, die übrigen gelten weiter.
- [ ] Tests für vorhandenen Code an das heutige Verhalten anpassen, ohne sie
  abzuschwächen.
- [ ] Einen Test nur löschen, wenn sein Produkt nicht mehr existiert, und den
  Grund im Pull Request nennen.
- [ ] Module, die eine besondere Umgebung brauchen, mit einer klaren Meldung
  überspringen lassen.

**Dateien:** Framework:
`connector_suite/modsecurity_connector_tests/test_*lighttpd*.py`

**Erledigt, wenn:** Jedes lighttpd-Modul besteht oder wird mit Begründung
übersprungen.

### 6. Capability-Flags für Audit-Log und Reload ergänzen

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
| HTTP/3 zum Client | lighttpd selbst hat kein HTTP/3. Der Connector kann es nicht ergänzen. | `http3_downstream` und die übrigen `http3_*`-Flags |
| Regeln von einer URL laden | Aus Sicherheitsgründen abgeschaltet: Eine geänderte entfernte Datei würde die Regeln ungeprüft ändern. | `config_remote_rules` |
| Eine eigene Aktion `drop` | Der Connector hat keine eigene Aktion, die die Verbindung ohne Antwort schließt. | `drop` |
| Eine vom Backend komprimierte Antwort entpacken | Regeln sehen nur die komprimierten Bytes. Stattdessen `Accept-Encoding` aus der Anfrage an das Backend entfernen. | `response_body_decompression` |
| HTTP/2 oder HTTP/3 zum Backend | Nicht gebaut und nicht getestet. Der Connector prüft die Client-Seite. | `http2_upstream`, `http3_upstream` |
| Ein ungepatchtes lighttpd | Der Host hat keinen Hook für Anfrage- und Antwort-Bodys. Der Connector braucht seinen eigenen Patch. | keins |

Die Bezeichnungen `link_verified`, `minimal_runtime_smoke` und
`partial_runtime_path` in `metadata.c` beschreiben den Build. Sie sind kein
Ergebnis eines kanonischen Laufs.
