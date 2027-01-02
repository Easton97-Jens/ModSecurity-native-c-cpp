# HAProxy-Connector: Stand und offene Arbeit

**Sprache:** [English](TODO.md) | Deutsch

Status: nativer HAProxy-HTX-Filter, mit HTTP/1.1, HTTP/2 und HTTP/3 getestet

Die [README-Tabelle](../../README.de.md#was-jeder-connector-kann) vergleicht
alle vier Connectoren. Diese Seite beschreibt jede offene Aufgabe für HAProxy:
warum sie wichtig ist, wie weit sie ist, was zu tun ist und wann sie fertig
ist.

<!-- release-retest-metrics -->
## Erneute Abnahme (2027-01-01 UTC)

**Aktueller Lastnachweis:** Alle sechs Profile dieses Connectors bestehen die unabhängige Nachzählung: `safe`, `strict`, `off`, jeweils ohne CRS und mit CRS PL1; je 600 echte Sekunden mit 10000 ständig erneuerten Client-Slots. Insgesamt 1596991 korrekte Messfenster-Anfragen, keine Anfragefehler, unerwarteten 5xx, OOM oder Workerwechsel. Geprüfte Grenze der gesamten Testgruppe einschließlich Client, Backend und Belegauswertung: 4 GiB, höchster Peak 1.972 GiB. Das ist keine Mindestanforderung des Connectors.

**Quellbindung und Umfang:** Die Lastmessungen behalten Native `3670f849d775b8f8b73074aa295b15ba2c86966c` und Framework `f4437881f8b539a1892f92154a00518d5ae35d65` als tatsächlich getestetes Tupel. Die Zuordnung zum Release-Produktcode steht in [SOURCE-LOCK.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SOURCE-LOCK.json). Die aktuelle ausgewählte Kernabnahme und ihre tatsächliche Laufkennung stehen im [gemeinsamen Readinessbericht](../../reports/current/readiness.de.md); die Schritte unten beschreiben deren Abschlussbedingungen.

**Einordnung:** H1-GET mit eindeutigen kleinen Antworten, zehn Sekunden absichtlicher Backendverzögerung und fortlaufend erneuerten Slots. P95/P99 enthalten diese Verzögerung und sind keine reine Connector-Latenz. Offene Backend-Anfragen werden getrennt von den Slots beobachtet. Frühere erfolglose oder abgebrochene Versuche bleiben unqualifiziert; ihre Bewertung wird nicht ersetzt. Rohbelege bleiben privat.

**Ressourcenerholung:** Nach 60 Sekunden Ruhe ist die kombinierte Kaltstartbedingung in 0/6 Profilen beobachtet: Deskriptoren 6/6, RSS-Summe 0/6. RSS-Summen können geteilte Seiten mehrfach zählen. Diese Werte sind von den bestandenen 600-Sekunden-Profilen getrennt; die ursprüngliche weitergehende Erholungsbedingung und die historische Vergleichsmatrix werden nicht pauschal erledigt markiert.

[Geprüfte Lastzusammenfassung](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.de.md), [Einzelwerte JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.csv) und [Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SHA256SUMS) gehören zur Abnahme von `v0.2.0`. v0.1.0 bleibt als historischer Release unverändert.

<a id="aktueller-wartungsstand-2026-12-30-utc"></a>
## Historische Abnahme von v0.1.0 (2026-12-30 UTC)

Abgenommener Release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. Der abschließend integrierte Produktstand ist geprüft; alte Kandidatenangaben zu `07c5dbe` und offenen Framework-Folgepatches sind überholt. Die Standardauswahl bleibt 66 Ausführungen / 100 Fälle; Capability-Flags werden durch diese Dokumentationsaktualisierung nicht hochgestuft.

Dieser Connector besteht sechs zusätzliche volle 600-Sekunden-Profile mit jeweils 10000 fortlaufenden Client-Slots: Safe/Strict/Off ohne und mit CRS PL1, insgesamt 1496326 korrekte Anfragen innerhalb der Messfenster. Keine Anfragefehler, unerwarteten 5xx, OOM oder Workerwechsel. Offene Backend-Anfragen werden getrennt von den Slots ausgewiesen. RAM der ganzen Testgruppe einschließlich Client/Backend: geprüftes Limit 4 GiB, höchster Peak 1.972 GiB. Das ist keine Mindestanforderung des Connectors.

[Abnahmebericht](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.de.md), [Einzelwerte](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [vollständiger Lasttest-Beweis](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) und [Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) sind veröffentlicht. Das Paket enthält Originalprüfer, sämtliche synthetischen Einzelprotokolle und Messreihen sowie `verify_receipts.py` zur Offlineprüfung. Die früheren Referenz-Dauerläufe und getrennten Leistungsgates mit 128 aktiven Transfers bleiben eigene Nachweise.

Der veröffentlichte 10000-Slot-Lauf verwendet H1-GET mit kleinen eindeutigen Antworten und einer absichtlichen Backendverzögerung von zehn Sekunden. Die zusätzliche H1/H2c-Vergleichsmatrix wurde inzwischen ausgeführt; ihr tatsächlicher Umfang, verbleibende nicht qualifizierte Zellen, Ressourcenerholung und Veröffentlichung stehen im Lasttestabschnitt unten. Kanonische Promotion und übrige Funktionsaufgaben bleiben getrennt.


## Aufgabenübersicht

| Nr. | Aufgabe | Priorität |
| --- | --- | --- |
| 1 | [Nachweislauf für HAProxy aufzeichnen](#1-nachweislauf-für-haproxy-aufzeichnen) | Hoch |
| 2 | [Regeln direkt in der HAProxy-Konfiguration erlauben](#2-regeln-direkt-in-der-haproxy-konfiguration-erlauben) | Mittel |
| 3 | [Den Live-Test in das Framework übernehmen](#3-den-live-test-in-das-framework-übernehmen) | Mittel |
| 5 | [Lasttests durchführen](#5-lasttests-durchführen) | Mittel |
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
| Antwortgrößen | Antworten von 0 Byte bis 16 MB, gemessen mit dem früheren Zurückhalten; für das heutige Verhalten wiederholen |
| Anfrage-Bodys | `Content-Length` und Chunked, langsame Clients, Bodys über dem Limit, fehlerhafte Chunks und beide Header zugleich |
| Kompression durch den Host | 40 Prüfungen. Phase 4 sieht den unkomprimierten Text, wenn der Filter vor `filter compression` steht. |
| OWASP CRS 4.30.0 | 24 Prüfungen: normale Anfragen gehen durch, Angriffe werden gesperrt |
| Betrieb | 8 Prüfungen: Audit-Log, Reload unter Last ohne fehlgeschlagene Anfrage, Ablehnung einer fehlerhaften Regeldatei |
| Abgebrochene Clients | 400 an verschiedenen Stellen geschlossene Verbindungen: Der Host läuft weiter und gibt seine Deskriptoren frei |

Code und Build:

- [x] Die 5 fehlschlagenden HAProxy-Testmodule beweisen wieder ihren Vertrag. Sie
  wurden im [Framework-Pull-Request 9](https://github.com/Easton97-Jens/ModSecurity-native-test-framework/pull/9) repariert.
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

## Aufgaben im Einzelnen

### 1. Nachweislauf für HAProxy aufzeichnen

**Warum:** Der Nachweis muss das tatsächliche native Hostprofil, die ausgewählten Fälle, Quellrevisionen und den Lauf nennen. Ein gültiger Fehlerbericht ist keine bestandene Hostabnahme.

**Abschlussstatus:** Der [aktuelle Readinessbericht](../../reports/current/readiness.de.md) ist die gemeinsame Statusquelle für den ausgewählten Kern aller vier Connectoren. Er nennt die tatsächlich geprüfte Revision und Laufkennung. Ein Stempel `status=none` oder `status=stale` ist keine aktuelle Runtime-Promotion. So hängt der Status nicht von vier getrennt gepflegten Kopien derselben Ergebniszahlen ab.

**Profil und Ablauf:** Ausgewählt ist `native-htx-filter`. Voraussetzung sind saubere gepinnte Quellen, die verwalteten Build-Voraussetzungen und ausdrücklich gewählter externer Testspeicher (`TEST_STORAGE_ROOT`, Build-/Cache-/Runtime-/Nachweiswurzeln).

1. `ON_DEMAND_TESTS=1 NO_CRS_RUN_ID=<run-id> make full-lifecycle-haproxy-htx` ausführen. Fehlende Voraussetzungen und Exit-Code 77 zählen nicht als bestanden.
2. `NO_CRS_RUN_ID=<run-id> make evidence-check-haproxy` für denselben Lauf ausführen. Die vollständigen Artefakte unter `EVIDENCE_ROOT` aufbewahren. Ein erfolgreicher Validator allein macht fehlgeschlagene oder blockierte Fälle nicht zu PASS.
3. Für alle vier Connectoren dieselbe ausdrückliche Laufkennung verwenden und `make check-four-native-core-completion` bestehen.
4. `make capabilities-all-connectors-evidence` mit `CAPABILITY_REPORT_RUN_ID=<run-id>` und `CAPABILITY_REPORT_EVIDENCE_ROOT` erzeugen. Nur tatsächlich im Lauf belegte `capabilities_verified` dürfen in dieser wegwerfbaren Berichtssicht hochgestuft werden. Der eingecheckte Capability-Katalog bleibt unverändert.

**Kompatibilitätsroute:** `make no-crs-baseline-haproxy` bleibt eine Kompatibilitäts-/Smoke-Route und ersetzt den ausgewählten Full-Lifecycle-Lauf nicht. `NOT EXECUTED` und `NOT_EXECUTED` bedeuten nicht ausgeführt und zählen niemals als PASS.

**Historische Versuche:** Der generische Kompatibilitätsversuch `canonical-master038-v1` war keine ausgewählte native Hostabnahme. Der zuvor dokumentierte native Lauf `native-master038-h1-v1` (Native `038077dc24774dbd3a331b83dddde1b851c18609`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`): 34 PASS, 132 NOT_EXECUTED und zwei NOT_APPLICABLE. Frühere Fehler und Teilberichte bleiben erhalten; ein neuer Lauf überschreibt ihre Bewertung nicht. `NOT_EXECUTED` bedeutet nicht ausgeführt, `implemented_not_asserted` Implementierung ohne passende Laufzeitbehauptung. Keiner dieser Status zählt als PASS.

**Dateien:** [`capabilities.json`](capabilities.json); Framework: `connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`, `connector_suite/modsecurity_connector_ci/evidence/collectors/connector_capabilities.py`.

**Erledigt, wenn:** Die ausgewählten nativen H1-Pflichten und die vollständige Artefaktprüfung desselben Laufs bestehen, der gemeinsame Kernabschluss besteht und jedes hochgestufte Berichtsflag diesen Lauf nennt. Erweiterte Katalogfälle, weitere Protokolle, Audit und Reload benötigen eigene Nachweise. Rohbelege bleiben privat; veröffentlichte Zusammenfassungen nennen ihren tatsächlichen Umfang.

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

**Stand:** Teilweise übernommen: Gepflegte Late-Response-H1/H2- und der native Request-Spool-Runner mit 37 Kontrollen sind vorhanden. Gepflegte Routen für alle vier nativen Hosts sind vorhanden; das vollständige historische Live-Skript bleibt separat zu übernehmen.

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

**Erneute 600-Sekunden-Abnahme (2027-01-01):** Die sechs aktuellen 10000-Slot-Profile sind unabhängig bestanden (1596991 korrekte Messfenster-Anfragen). Ihre [Einzelwerte](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json) gehören zu einem eigenen Quellen-Tupel und ersetzen die ältere 288-Zellen-Vergleichsmatrix nicht. Die kombinierte Kaltstartbedingung ist nach 60 Sekunden in 0/6 Profilen beobachtet; Deskriptoren 6/6, RSS-Summe 0/6. Die weitergehende Aufgabe bleibt offen, soweit ihre Bedingungen nicht belegt sind.

**Warum:** Die veröffentlichten sechs H1-Dauerprofile mit 10000 fortlaufenden Slots bleiben ein eigener Nachweis. Die jetzt ausgeführte Vergleichsmatrix misst andere Protokolle, Antwortgrößen und Hostanordnungen.

**Historischer Vergleich:** Alle 36 geplanten Vergleichszellen dieses Connectors wurden ausgeführt: 36 PASS, 0 nicht qualifiziert. 2294573 korrekte Messfenster-Belege der bestandenen Zellen wurden unabhängig nachgezählt. Gesamtmatrix: 285/288 PASS, drei nicht qualifizierte Zellen. Die Rohversuche bleiben erhalten. Die ursprüngliche Bedingung zur Rückkehr von Speicher und Deskriptoren auf den Ausgangswert ist noch nicht vollständig belegt; die Aufgabe bleibt offen. Der geprüfte Vergleichsbericht und die bereinigten Originalbelege sind ausdrücklich als INCOMPLETE veröffentlicht.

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
`implemented_not_asserted`. Noch deckt kein kanonischer Lauf einen der
beiden Fälle ab, deshalb darf keines der Flags `verified` werden.

**Schritte:**

- [x] Zwei Flags in das Schema und die Katalogprüfung des Frameworks aufnehmen,
  zum Beispiel `audit_log` und `config_reload`.
- [x] Je Flag einen Testfall ergänzen: einen Audit-Eintrag mit der Regel-ID und
  einen Reload unter Last ohne fehlgeschlagene Anfrage.
- [x] Das Framework-Submodul über den Workflow `Update submodules`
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
