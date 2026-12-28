# Native ModSecurity-Connectoren in C/C++

**Sprache:** [English](README.md) | Deutsch

Native libModSecurity-Integrationen für **Apache, NGINX, HAProxy HTX und
gepatchtes lighttpd**, mit gemeinsamer C-first-Runtime und hostspezifischen
C/C++-Adaptern. Der Host liefert Request- und Response-Daten; libModSecurity
wertet Regeln aus; der Connector setzt eine zulässige Engine-Entscheidung
in eine Hostaktion um.

Dieses Repository enthält das native Produkt, Build-Anbindung und Betriebsanleitungen.
Die wiederverwendbare Testinfrastruktur liegt im unabhängig gepinnten
[Test-Framework](https://github.com/Easton97-Jens/ModSecurity-test-Framework).
Go- und Rust-Implementierungen sowie Envoy und Traefik gehören nicht zum Produkt.

## Inhalt

- [Aktueller Stand](#aktueller-stand-und-nachweise) und [Architektur](#produktgrenzen-und-architektur)
- [Connector auswählen](#native-integration-auswählen), [Voraussetzungen](#voraussetzungen) und [erste Prüfungen](#checkout-und-erste-prüfungen)
- [Build- und Testbefehle](#make-einstiegspunkte)
- [Konfiguration](#konfiguration-und-transaktionsphasen), [Phase 4](#phase-4-frühe-und-späte-entscheidungen) und [Protokolle](#protokolle-kompression-und-regelsicht)
- [CRS](#crs-und-ressourcenpolicy), [Abnahmeziele](#last-und-abnahmeziele) und [Testnachweise](#prüfebenen-und-auswertung)
- [CI und Scanner](#ci-codeql-und-sonar), [Betrieb](#betrieb-logs-und-upgrades) und [Fehlersuche](#fehlersuche)
- [Repository-Übersicht und Lizenz](#repository-übersicht-und-weitere-informationen)

## Aktueller Stand und Nachweise

Die Produktionsabnahme ist offen. Vorhandener Source, erfolgreicher Build und
eine einzelne bestandene Prüfung haben jeweils einen engeren Aussagebereich
als eine Release-Freigabe.
Die [Reifekriterien](docs/decisions/ADR-006-production-readiness-criteria.de.md)
beschreiben die Release-Checkliste, erklären sie aber nicht für abgeschlossen.

| Bereich | Aktuelle begrenzte Beobachtung | Verbleibende Grenze |
| --- | --- | --- |
| Common C17 | Sechs lokale Ausführungen mit dem frisch gepinnten libModSecurity-SDK 3.0.18 bestanden: drei Unit-Programme jeweils als Plain- und ASan/UBSan-Build | Common-Ergebnisse belegen weder Hostverhalten noch Lastkapazität |
| NGINX HTTP/1.1 | 54/54 Fälle mit einem privaten Lifecycle-Matrixkandidaten bestanden | Dieser Kandidat ist nicht der veröffentlichte Framework-Pin; HTTP/2, HTTP/3 und Release-Abnahme sind getrennt |
| Apache HTTP/1.1 | 54/54 Fälle mit demselben lokalen Lifecycle-Matrixkandidaten nach Korrektur des Zugriffs auf Testverzeichnisse bestanden | Dieser Kandidat ist nicht der veröffentlichte Framework-Pin; HTTP/2, CRS und Release-Abnahme sind getrennt |
| HAProxy HTX und gepatchtes lighttpd | Die nativen Produktrouten bleiben erhalten | Die aktuelle vollständige Host-, Protokoll-, CRS- und Lastabnahme benötigt weiterhin abgegrenzte Nachweise |
| Veröffentlichte CI-Integration | Die Kompatibilitätsarbeit am rein nativen Inventar läuft | Eine Ablehnung vor Testbeginn ist ein Integrationsblocker und kein ausgeführter Testnachweis |

Das kommende Framework-Quellprofil `native-cpp` ist Kompatibilitätsarbeit,
keine veröffentlichte Setup-Voraussetzung. Bis zum geprüften Pin-Handoff kann
das ausgewählte Framework-Inventar weiterhin entfernte Produktpfade ablehnen.
Aus diesen HTTP/1.1-Ergebnissen oder den Common-Programmen folgt kein Vier-Host-PASS.

Mit [Einstieg](docs/getting-started.de.md) beginnen, einen
[Connector-Guide](docs/connectors/README.de.md) wählen und ein
[Beispielpaket](examples/README.de.md) anpassen.
Vorhandene Installationen sollten vor der Übernahme älterer Optionen die
[Migration](docs/migration.de.md) lesen.

## Produktgrenzen und Architektur

Die vier Integrationen laufen als Module oder native Filter im ausgewählten
Hostprozess. Hosttransport, Transaktionsbesitz und Engine-Policy bleiben getrennt.

| Ebene | Zuständigkeit |
| --- | --- |
| Hostserver | Verbindungen, Protokoll-Framing, konfiguriertes TLS, native Request-/Response-Objekte, Worker und Reload-Lebenszyklus |
| Hostconnector | Lifecycle-Hooks, Header-/Body-Abbildung, Response-Commitment, Engine-Intervention und Cleanup |
| `common/` | Connector-neutrale Typen, Transaktions-/Phasenverträge, Parser-Helfer, Zähler, Ereignisformate und wiederverwendbare Runtime-Unterstützung |
| libModSecurity | Regelausführung, Request-/Response-Inspection, Engine-Limits, disruptive Ergebnisse und Audit-Verhalten |
| Externes Framework | Wiederverwendbare Tests, Fälle, Auswahl-Inventar, Fixtures, Provisionierung, Runner, Normalisierung und Nachweisvalidierung |

Common ersetzt kein Host-SDK und stellt keine universelle Server-ABI bereit.
Öffentliche Header und zugehörige Implementierungen müssen gemeinsam neu gebaut werden.
Ein neutraler Helfertest belegt weder Buffer-Besitz noch Shutdown eines Hostfilters.
Siehe [Architektur](docs/architecture.de.md), die
[Common-Übersicht](common/README.de.md) und den
[gemeinsamen Phasenvertrag](common/docs/transaction-phase-contract.de.md).

<a id="was-jeder-connector-kann"></a>

## Native Integration auswählen

| Host | Logisches Profil | Produktroute | Guide |
| --- | --- | --- | --- |
| Apache | `apache` | Natives HTTPD-Modul gegen die ausgewählten Host-/APXS-Eingaben | [Apache](docs/connectors/apache.de.md) / [TODO](connectors/apache/TODO.de.md) |
| NGINX | `nginx` | Natives NGINX-HTTP-Modul mit passender Source-/Konfigurationskompatibilität | [NGINX](docs/connectors/nginx.de.md) / [TODO](connectors/nginx/TODO.de.md) |
| HAProxy | `haproxy-htx` | In den passenden gepatchten Host einkompilierter HTX-Filter | [HAProxy](docs/connectors/haproxy.de.md) / [TODO](connectors/haproxy/TODO.de.md) |
| lighttpd | `lighttpd-patched` | Natives Modul zusammen mit dem gepatchten lighttpd-Core | [lighttpd](docs/connectors/lighttpd.de.md) / [TODO](connectors/lighttpd/TODO.de.md) |

Ein Distributions-HAProxy oder Stock-lighttpd ist nicht automatisch mit diesen
gepatchten Routen gleichwertig. Passende Hostquellen, Patches, Konfiguration
und Modulidentität als gemeinsam getestetes Tupel erhalten.
Auch Apache und NGINX benötigen ihre dokumentierte Modul-/Hostkompatibilität.
Die [Body-Inspection-Matrix](docs/body-inspection-review-matrix.de.md) beschreibt
Routengrenzen; der [Connector-Index](docs/connectors/README.de.md) erläutert
Hostunterschiede bei URI-Normalisierung, doppelten Headern und Protokollmetadaten.

## Voraussetzungen

Den [Build-Guide](docs/build/README.de.md) und die
[Compiler-Guides](docs/build/compilers/README.de.md) der ausgewählten Route verwenden.

Für einen separat für den eigenen Proxy gebauten Connector die Abschnitte 4–10
seiner Compiler-Anleitung verwenden. Diese manuellen Befehle benötigen weder
internen Builder noch Framework-Checkout. Sie erklären passende Hosteingaben,
Kompilierung, Installation und Bibliothekssuche zur Laufzeit. Die Python- und
Submodule-Voraussetzungen unten gelten für den repositoryverwalteten Testweg.

| Eingabe | Voraussetzung |
| --- | --- |
| Basiswerkzeuge | Git, GNU Make, POSIX-Shell und die dokumentierte native Compiler-/Linker-Toolchain |
| Python | Exakter Interpreter gemäß Versionspin-Vertrag mit geprüften gelockten Framework-Abhängigkeiten |
| Engine-SDK | Passende libModSecurity-Header und -Bibliotheken aus dem geprüften gepinnten Build |
| Apache | Ausgewählte HTTPD-/APXS- und Development-Header einschließlich APR-bezogener Build-Eingaben |
| NGINX | Ausgewählte Source-/Buildkonfiguration und optionale Protokoll-/TLS-Abhängigkeiten |
| HAProxy/lighttpd | Exakte Source- und Patchroute des beibehaltenen nativen Profils |
| Traffic-Clients | Clients mit den Protokollfunktionen des jeweiligen Tests |

Harnesses und gehostete Jobs verwenden Linux-/POSIX-Funktionen. Andere Plattformen
brauchen eine eigene Build- und Laufzeitqualifikation.
Eine installierte Bibliothek mit passendem Dateinamen belegt keine SDK-Herkunft.
Header-/Bibliotheksidentität, Compilerflags, Shared-Library-Suche und Host-ABI
müssen zum ausgewählten Build passen.
Fehlende Voraussetzungen bleiben blockierte oder fehlgeschlagene Ergebnisse.

## Checkout und erste Prüfungen

Für die repositoryverwalteten Prüfungen das native Repository klonen und seine
gepinnten Submodule initialisieren. Für einen manuellen Connector-Build reichen
stattdessen ein einfacher Clone und die gewählte Compiler-Anleitung:

~~~sh
git clone --recurse-submodules https://github.com/Easton97-Jens/ModSecurity-native-c-cpp.git
cd ModSecurity-native-c-cpp
export RUNNER_TEMP="$(mktemp -d)"
export BUILD_ROOT="$RUNNER_TEMP/build"
mkdir -p "$BUILD_ROOT"
make python-env
make check-framework
make check-active-inventory
make quick-check
~~~

Bei einem vorhandenen Checkout mit fehlenden Submodulen:

~~~sh
git submodule update --init --recursive
~~~

`RUNNER_TEMP` muss ein privates, aufrufereigenes externes Verzeichnis auswählen.
Generierte Builds, Runtime-Dateien, Caches, Logs und Nachweise außerhalb
versionierter Quellen halten. Für die verwaltete Python-Umgebung gilt das
dokumentierte `.venv`-Verhalten; `PYTHON_ENV_ROOT` kann ihren Speicher verlagern.
Vor Pfadüberschreibungen die [Variablenreferenz](docs/reference/variables.de.md) lesen.

Der Framework-Standardpfad ist `modules/ModSecurity-test-Framework`.
Die eingecheckte [Projekt-Versionslockdatei](ci/tooling/project-versions.lock.json)
und der [Versionspin-Vertrag](docs/reference/version-pins.de.md) sind maßgeblich.
Eine exakte Revision nicht durch einen beweglichen Branch oder beliebigen
Checkout ersetzen.
Ein Framework-Pin-Handoff ändert Kompatibilität, führt selbst aber keine Tests aus.
Verzeichnisverfügbarkeit und Revisionsauthentifizierung sind getrennte Prüfungen.

`check-active-inventory` lässt die Auswahl zu, ohne ihre Fälle zu starten.
`quick-check` führt seine definierten Prüfungen und zugelassenen Teilmengen aus.
Der oben beschriebene aktuelle Inventar-Integrationsblocker muss behoben sein,
bevor ein anschließender Testlauf als zugelassener nativer Produktnachweis gilt.

## Make-Einstiegspunkte

Die Befehle mit ihren dokumentierten Voraussetzungen im Repository-Hauptverzeichnis ausführen.
Das Root-[Makefile](Makefile) besitzt lokale Wrapper und delegiert wiederverwendbare
Ziele an `connector_suite/connector.mk` des gepinnten Frameworks.

| Aufgabe | Einstiegspunkt | Ergebnisgrenze |
| --- | --- | --- |
| Verwaltete Python-Umgebung vorbereiten | `make python-env` | Interpreter-/Abhängigkeitsvorbereitung |
| Framework-Verfügbarkeit prüfen | `make check-framework` | Konfiguriertes Framework-Verzeichnis ist vorhanden |
| Aktives Inventar zulassen | `make check-active-inventory` | Auswahl-/Quellprüfung ohne Fallausführung |
| Routineprüfungen ausführen | `make quick-check` / `make lint` | Die ausgewählten statischen und funktionalen Prüfungen |
| Zugelassene Standardsuite ausführen | `make test` | Tatsächlich ausgeführte Fälle mit realen Voraussetzungen |
| Gepinnte Runtime-Komponenten vorbereiten | `make prepare-runtime-components` | Build-/Cache-Eingaben und Aufruf-Snapshot |
| Apache oder NGINX bauen | `make build-apache` / `make build-nginx` | Ausgewählte native Buildstufe |
| Gepatchte Integrationen bauen | `make build-haproxy` / `make build-lighttpd` | Ausgewählte HTX- oder lighttpd-Buildroute |
| Eigenständige Konfigurationsdiagnose | `ON_DEMAND_TESTS=1 make check-config-apache` / `ON_DEMAND_TESTS=1 make check-config-nginx` | Explizite Spezialprüfung zum Laden der Konfiguration |
| Common-Unit-Programme ausführen | `make test-common-unit` | Plain- und ASan/UBSan-Prüfungen von Common |
| Common-Nebenläufigkeit untersuchen | `make test-common-runtime-concurrency` | Common-Durchsatzbeobachtungen und ThreadSanitizer-Prüfungen |
| Dokumentation prüfen | `make check-bilingual-docs` / `make check-doc-links` | Konsistenz der Paare und Links |

Ein Zielname übersteuert weder Pin, Profil, Quellprüfungen noch Voraussetzungen.
Spezialkampagnen brauchen ihren dokumentierten ausdrücklichen Auftrag und Opt-in.
`ON_DEMAND_TESTS=1` ist kein normaler Standard und macht aus einer nicht
unterstützten Route, einem übersprungenen Fall oder fehlendem Nachweis keinen PASS.

## Konfiguration und Transaktionsphasen

Zuerst die Hostintegration auswählen, anschließend Engine-Regeln getrennt konfigurieren.
Hostdirektiven binden Inspection an den Traffic; `Sec*`-Direktiven bestimmen die
Engine-Policy. Gemeinsame Metadaten machen Hostkonfigurationssyntax nicht austauschbar.

| Phase | Engine-Eingabe | Interventionsgrenze |
| --- | --- | --- |
| P1 | Request-Header nach Verbindungs-/URI-Voraussetzungen | Eine zulässige Entscheidung kann die Anfrage vor späteren Schritten stoppen |
| P2 | Request-Body und Body-Ende | Backend-Weiterleitung hängt von der ausgewählten Request-Hold-Route ab |
| P3 | Response-Header | Status und Header sind nur änderbar, solange der Host dies erlaubt |
| P4 | Response-Body und End-of-Stream | Frühe Entscheidungen und bereits begonnene Responses benötigen unterschiedliche Behandlung |

Ein kleiner Ausgangspunkt für die Engine-Policy:

~~~apache
SecRuleEngine On
SecRequestBodyAccess On
SecResponseBodyAccess On
SecResponseBodyMimeType text/plain text/html
~~~

Das ist weder eine vollständige Hostkonfiguration noch eine CRS-Installation.
Eine NGINX-Location kann ihre registrierten Direktiven beispielsweise so verwenden:

~~~nginx
modsecurity on;
modsecurity_rules_file /absolute/rules/main.conf;
modsecurity_phase4_mode safe;
modsecurity_use_error_log on;
modsecurity_phase4_log /absolute/private-log/phase4.jsonl;
~~~

Beispielpfade ersetzen und dokumentierte Eigentümer-/Dateirechte vorbereiten.
Für Modulladen, Listener und Upstreams den vollständigen
[Konfigurationsguide](docs/configuration.de.md) und passende
[Beispiele](examples/README.de.md) verwenden.

Inspection-Limits gehören zu libModSecurity: `SecRequestBodyLimit`,
`SecRequestBodyNoFilesLimit`, `SecRequestBodyLimitAction`,
`SecResponseBodyLimit` und `SecResponseBodyLimitAction`.
Nicht gesetzte Direktiven behalten die native Engine-Semantik.
Connector-Modi bestimmen weder Inspection-Präfix noch Body-Limit oder die Wahl
zwischen Reject und ProcessPartial.
Host-Request-Limits, Arbeitsbuffer, Dateibereiche, Metadatengrenzen und Timeouts
bleiben getrennte Ressourcenkontrollen.

## Phase 4: frühe und späte Entscheidungen

Ein Deny oder Redirect kann die Response nur vor dem Commitment ersetzen.
Der gemeinsame Vertrag hält gewöhnliche endliche Responses bis 64 KiB für die
P4-Entscheidung zurück; dieses Hold ist kein Engine-Inspection-Limit.
Streaming-Responses und hostspezifische Ausnahmen brauchen ihre dokumentierte Route.

| Modus | Zulässige Entscheidung vor Commitment | Zulässige späte Regelentscheidung nach Commitment |
| --- | --- | --- |
| `safe` | Nativen Status/Redirect anwenden | Bereits begonnene Response erhalten und späten Treffer protokollieren |
| `strict` | Nativen Status/Redirect anwenden | Unterstützte Abbruchaktion des ausgewählten Hosts verwenden |
| `off` | Native Interventionsbehandlung anwenden | Nativen Interventions-/Fehlerpfad einschließlich seines Abbruchverhaltens erhalten |

`off` schaltet weder Regeln noch Response-Inspection ab.
`safe` entschuldigt keine Engine-Fehler, ungültigen Eingaben oder nativen Reject-Ergebnisse.
Ein tatsächlicher Fehler bleibt von einem gesunden späten Regeltreffer getrennt.
Bereits übertragene Bytes lassen sich nicht zurückholen; nach Commitment darf
der Connector keine zweite HTTP-Response erfinden.
Protokollspezifischer Stream-Abbruch braucht weiterhin Live-Nachweise am jeweiligen Host.

HAProxys dokumentiertes Hold kleiner Responses benötigt `tune.bufsize` von
mindestens `81920`. Request-Isolation bis P2 braucht zusätzlich
`option http-buffer-request` und `request-body-mode buffered` am Filter.
Eine Buffereinstellung belegt keine allgemeine Body-Größen- oder Nebenläufigkeitszusage.
Siehe [P4-Response-Ergebnisse](docs/phase4-response-result.de.md),
[Limit-Zuständigkeit](docs/phase4-mode-budget.de.md) und [Migration](docs/migration.de.md).
Entfernte Connector-Body-Limit-Optionen werden nicht still als Aliase akzeptiert.
`all` ist ein Beispiellayout und kein vierter Phase-4-Modus.

## Protokolle, Kompression und Regelsicht

HTTP/1.1, klares HTTP/2, TLS-HTTP/2 und HTTP/3 sind getrennte Testdimensionen.
Eine Host-Protokollfunktion oder ein Buildflag belegt kein Connector-Laufzeitverhalten.

| Host | Grenze der Protokollqualifikation |
| --- | --- |
| Apache | HTTP/1.1 und HTTP/2 am ausgewählten Build qualifizieren; hier wird keine native veröffentlichte HTTP/3-Route behauptet |
| NGINX | Jede aktivierte HTTP/1.1-, HTTP/2- und QUIC-/HTTP/3-Route getrennt qualifizieren |
| HAProxy HTX | Gepatchten Host und jedes aktivierte Protokoll einschließlich eines optionalen QUIC-Builds qualifizieren |
| Gepatchtes lighttpd | HTTP/1.1 und HTTP/2 mit ausgewählten Build-/TLS-Optionen qualifizieren; keine native HTTP/3-Behauptung |

Die aktuellen Apache- und NGINX-H1-Beobachtungen decken andere Protokolle nicht ab.
TLS-Terminierung an einem vorgeschalteten Proxy belegt nicht, dass der
nachgelagerte Connector denselben Transport oder dieselbe EOS-Semantik beobachtet.
Siehe [Protokollparität](docs/protocol-parity.de.md).

Ein bereits komprimierter Backend-Body wird für Regeln nicht automatisch dekodiert.
Wo der Guide es verlangt, Backend-`Accept-Encoding` entfernen und den Host
erst nach Inspection komprimieren lassen. Filterreihenfolge ist besonders bei
HAProxy HTX wichtig.
Streaming, Upgrades, gRPC/SSE und ungewöhnliche Response-Enden brauchen eigene Fälle.

## CRS und Ressourcenpolicy

Das gepinnte OWASP Core Rule Set über die ausgewählte Framework-Vorbereitung
und die dokumentierte Setup-/Include-Reihenfolge laden.
CRS-Quellidentität, Paranoia Level, Anomalieschwellen, Ausnahmen sowie Engine-
Body-/MIME-Policy mit dem Lauf festhalten.
Ein einzelner SQL-Injection-Blockfall ist keine vollständige CRS-Qualifikation.

Das aktuelle With-CRS/no-MRTS-CI-Profil wählt Apache und gepatchtes lighttpd aus.
Es qualifiziert NGINX oder HAProxy HTX nicht für dieses CRS-Gate.
Siehe den [begrenzten CRS-Profilvertrag](docs/reference/with-crs-no-mrts-profile-contract.de.md).
MRTS-Auswahl ist eine getrennte Abhängigkeits-/Testdimension und kein weiterer Connector.

<a id="last-und-abnahmeziele"></a>

## Offene Last- und Abnahmeziele

Das sind Ziele für künftige aufgezeichnete Abnahmen, keine gemessenen PASS-Ergebnisse.

| Profil | Ziel für dauerhaften Durchsatz | P95-Latenz | P99-Latenz | Gleichzeitige Requests | RAM-Budget |
| --- | --- | --- | --- | --- | --- |
| Ohne CRS | Mindestens 1.000 Requests/s | Höchstens 50 ms | Höchstens 100 ms | 128 | 1 GiB |
| CRS Paranoia Level 1 | Mindestens 300 Requests/s | Höchstens 100 ms | Höchstens 250 ms | 128 | 2 GiB |

Jedes logische Profil benötigt zusätzlich eine zehnminütige Funktions-/Soak-
Kampagne bei 100 Requests/s. Diese Kampagne ist von den Durchsatzzielen oben getrennt.
Bis zu 10.000-fache Parallelität ist eine mögliche Erkundungsobergrenze, keine
gemessene unterstützte Kapazität und keine Standard-Lastkonfiguration.
Vor Protokollvergleichen festlegen, ob Verbindungen, Streams oder Requests
gezählt werden.

Referenzmaschine, Host-/Backend-Baseline, Payload-Mix, Clientplatzierung,
Warm-up, TLS-/Protokolloptionen und Grenze der Speicherbilanz im Testplan festlegen.
Abgeschlossenen Durchsatz, Fehler-/Timeout-Zahlen, Latenzverteilungen,
Prozessneustarts, verbleibenden Speicher und Descriptor-Cleanup ausweisen.
Wiederholungen dürfen fehlgeschlagene Operationen nicht verdecken.
Die Ziele zusammen mit der Release-Checkliste aus ADR-006 und einem geprüften,
reproduzierbaren Abnahmeplan anwenden.

## Prüfebenen und Auswertung

| Ebene | Aussage eines erfolgreichen Ergebnisses |
| --- | --- |
| Build/Link | Ausgewähltes Source-/Abhängigkeitstupel kompiliert und linkt |
| Konfiguration | Host akzeptiert ausgewähltes Modul, Direktiven und Regeln |
| Common-Units/Sanitizer | Ausgeübte neutrale Wert-, Lebensdauer- und Phasenverträge |
| Funktionsfall | Beobachtete Aktion, Status, Body- und Logverhalten dieses Falls |
| Live-Host-/Protokollmatrix | Ausgeführte Kombinationen mit tatsächlichem Transport- und Cleanup-Nachweis |
| Aufgezeichnete Nachweisvalidierung | Passende Identitäten, Fälle, Artefakte und normalisierte Ergebnisse eines Laufs |
| Last/Soak | Gemessene Arbeitslast, Ressourcennutzung und Stabilität in der benannten Umgebung |

Die normale Auswahl hat eine Kerngrenze von 100 Fällen; die tatsächliche
Fallzahl dem gepinnten Inventar und seiner Zulassungsausgabe entnehmen.
Archivierte/On-Demand-Fälle haben eine getrennte Zählung und erweitern die
automatische Host-E2E-Abdeckung nicht.
Blockierte, abgelaufene, übersprungene oder nicht ausgeführte Fälle behalten diesen Status.

Für lokale Common-Programme diese SDK-Pfade durch den geprüften Prefix ersetzen:

~~~sh
export MODSECURITY_INCLUDE_DIR="/absolute/pinned-sdk/include"
export MODSECURITY_LIB_DIR="/absolute/pinned-sdk/lib"
make test-common-unit OUTPUT_ROOT="$RUNNER_TEMP"
make test-common-runtime-concurrency OUTPUT_ROOT="$RUNNER_TEMP"
~~~

Der Nebenläufigkeitsrunner unterstützt seine dokumentierten Benchmark-/TSan-Modi.
Sein Durchsatz misst den Common-Harness und keine Webserver- oder CRS-Arbeitslast.
[Tests und Nachweise](docs/testing-and-evidence.de.md) erläutert Belege, Run-IDs,
Capability-Deklarationen und historische [Berichte](reports/README.de.md).

## CI, CodeQL und Sonar

| CI-Oberfläche | Umfang |
| --- | --- |
| Native Hostjobs | Ihre ausgewählten Build-, Konfigurations- und Laufzeitfälle |
| Common-Nebenläufigkeitsworkflow | Common-Units, Benchmark-Beobachtungen und Sanitizer-Prüfungen |
| CodeQL | GitHub Actions und begrenzter C/C++-Buildumfang; nicht jede Connector-Übersetzungseinheit |
| Workflow-Lint | Geprüfte Workflow-Parser/-Sicherheitswerkzeuge und ihre Vertrags-Fixtures |
| Secret-/Abhängigkeitsscans | Deklarierter Revisionsbereich oder Abhängigkeitssnapshot |
| Scorecard | Repository-/Workflow-Konfigurationssignale, die abgegrenzt bewertet werden müssen |
| SonarQube | Automatic Analysis des nativen Projekts und manuelle Gate-Prüfung für genau diesen Commit |

Das native Projekt verwendet SonarQube Cloud Automatic Analysis. Der manuelle
Sonar-Workflow ist auf `master` beschränkt: Er prüft Checkout und Projektbindung,
wartet bis zu zehn Minuten auf eine Analyse genau dieses Commits und prüft deren
Quality Gate anhand der Analyse-ID über die öffentliche API. Fehlende Analyse,
API-Fehler, Zeitlimits und fehlgeschlagene Bedingungen lassen den Workflow
fehlschlagen. Die Helferlogik dieser Prüfung steht im Workflow-YAML.
Kein Scannerergebnis zertifiziert das gesamte Hostverhalten oder Produktionsreife.

Action-/Werkzeugidentitäten stehen im [Security-Tool-Lock](ci/tooling/security-tools.lock.yml);
Interpreter und normale Framework-/MRTS-Auswahl stehen im Projekt-Lock.
Workflow-Berechtigungen, Exact-Head-Prüfungen und unabhängige Sicherheitsgates
bleiben Teil ihrer eigenen Verträge.
Siehe [CI-Sicherheitswerkzeuge](docs/security/ci-security-tooling.de.md).

## Betrieb, Logs und Upgrades

Worker mit dokumentierten Nicht-Root-Identitäten und minimalen Rechten betreiben.
Regeldateien, Modulbinaries und Konfiguration unter kontrolliertem Besitz halten.
Vor der Freigabe eines Hosts Listener, Upstreams, TLS-Policy, Timeouts und
temporären Speicher prüfen.
[Betrieb und Sicherheit](docs/operations-and-security.de.md) enthält den vollständigen Guide.

Phase-4-JSONL-Ereignisse, allgemeines Hostfehlerlog und Engine-Audit-Ausgabe
haben unterschiedliche Zwecke und Datenschutzeigenschaften.
Unterstütztes Logziel ausdrücklich wählen und tatsächliches Routing prüfen.
Abgeschaltete Fehlerlog-Weiterleitung schaltet weder automatisch Audit-Logging
noch Regeln ab.
Sichere private Logverzeichnisse vorbereiten und über das unterstützte
Descriptor-/Reopen-Verhalten des Hosts rotieren.
Audit-Policy kann sensible Daten erfassen; Ereignisse ohne Payload machen
beliebige Audit-Ausgabe nicht zur Veröffentlichung geeignet.

Response-Status, Engine-Fehler, späte Entscheidungen, Queue/Backpressure,
Worker-Speicher, offene Descriptors und Cleanup überwachen.
Clientabbruch, Upstream-Ausfall und Reload unter aktiven Requests prüfen,
bevor eine Konfiguration als betrieblich abgenommen gilt.

Gepinnten Host, SDK, Patches und Modul als geprüftes Tupel aktualisieren.
Consumer bei Änderungen an Common-Headern oder SDK-Interfaces neu bauen.
Konfiguration validieren, betroffene Funktions-/Protokolltests wiederholen
und ein getestetes Rollback-Tupel erhalten.
Einen alten Erfolgsbeleg nicht für einen neuen Build oder Abhängigkeitspin wiederverwenden.

## Fehlersuche

| Symptom | Erste Prüfungen |
| --- | --- |
| Framework fehlt oder passt nicht | Submodulinitialisierung, Projekt-Lock und vertrauenswürdiger `FRAMEWORK_ROOT` |
| `ACTIVE_INVENTORY_REJECTED` vor Testbeginn | Kompatibilität des ausgewählten Frameworks/Produkts und ausstehender nativer Inventar-Handoff |
| Compiler, Header oder Bibliothek fehlt | Exakter SDK-Prefix, Host-Buildvoraussetzungen sowie Linker-/Laufzeitsuche |
| HAProxy-/lighttpd-Modul lädt nicht | Zusammenpassender gepatchter Host, Modul und Buildoptionen |
| Strict-Modus wird abgelehnt | Unterstützter Late-Action-Vertrag des ausgewählten Profils |
| Regel inspiziert keinen Body | Engine-Zugriff, MIME-/Limit-Policy, dekodierte Body-Sicht und tatsächlicher Phasenabschluss |
| Unerwarteter P4-Status | Ob Header/Body vor der Entscheidung bereits committed waren |
| Eigenes/allgemeines Log fehlt | Zielauswahl, Eigentümer, Rechte und Transaktionskorrelation |
| Ausgabepfad wird abgelehnt | Vorhandenes vertrauenswürdiges externes Aufrufverzeichnis und dokumentierte Pfadvariablen |
| Test blockiert oder unvollständig | Tatsächlichen Status erhalten und Voraussetzung vor erneutem Lauf beheben |

Bereinigte Diagnosen mit Revisions-, Profil- und Fallidentitäten verwenden.
Cookies, Autorisierungswerte, Bodies und Schlüssel vor dem Teilen entfernen.
Mögliche Schwachstellen gemäß [SECURITY.de.md](SECURITY.de.md) melden.

## Repository-Übersicht und weitere Informationen

| Pfad | Zweck |
| --- | --- |
| `common/` | Gemeinsame C-first-Interfaces, Runtime-Unterstützung und aktuelle lokale Common-Programme |
| `connectors/` | Vier native Hostintegrationen, Build-Anbindung, Herkunft und hostspezifische Anleitungen |
| `docs/` | Architektur, Konfiguration, Migration, Betrieb und Abnahmeverträge |
| `examples/` | An ausgewählten Host und Regeln anzupassende Konfigurationen |
| `ci/` und `.github/workflows/` | Produkt-Bootstrap, Pin-Metadaten und CI-Steuerung |
| `modules/ModSecurity-test-Framework/` | Unabhängig versionierte wiederverwendbare Testabhängigkeit |
| `licenses/` | Herkunft von Drittquellen und aufbewahrte Hinweise |
| `reports/` | Revisions-/laufbezogene Zusammenfassungen und historische Aufzeichnungen |

[Dokumentationsindex](docs/README.de.md),
[Variablenreferenz](docs/reference/variables.de.md), [Glossar](docs/reference/glossary.de.md)
und die hostspezifischen Guides/TODO-Listen oben führen weiter.
Ältere Berichte und Routenbeschreibungen behalten ihren ursprünglichen Umfang;
sie aktivieren keine entfernten Implementierungen.

Projekteigene Inhalte verwenden die [Apache License, Version 2.0](LICENSE).
Für Dateien Dritter gelten deren jeweilige Bedingungen und Upstream-Hinweise.
[Herkunft](PROVENANCE.de.md), [Drittquellenhinweise](licenses/README.de.md)
sowie `ORIGIN.md`/Source-Maps der Connectoren nennen die Quellen.
Englische und deutsche Dokumentation werden gemeinsam gepflegt.
