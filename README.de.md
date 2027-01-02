# Native ModSecurity-Connectoren in C/C++

**Sprache:** [English](README.md) | Deutsch

Native C/C++-Integrationen für **Apache, NGINX, HAProxy HTX und gepatchtes
lighttpd**. Der Host liefert die HTTP-Daten, libModSecurity wertet Regeln aus,
und der Connector setzt die zulässige Entscheidung im Host um.

Dieses eigenständige Repository führt die native Arbeit aus
[ModSecurity-conector](https://github.com/Easton97-Jens/ModSecurity-conector) fort.
Es enthält Produktquellen, gemeinsame Runtime, Beispiele und Build-Anleitungen.
Die wiederverwendbaren Tests liegen im unabhängig gepinnten
[nativen Test-Framework](https://github.com/Easton97-Jens/ModSecurity-native-test-framework).
Der bisherige Submodulpfad bleibt kompatibel. Der offizielle Submodul-Updater
wählt die Revision; die geänderte Repository-URL ändert weder den Pin noch die
Laufzeitabnahme weiterer Profile.

**Neu im Projekt?** Mit [Erste Schritte](docs/getting-started.de.md) und den
[Beispielen](examples/README.de.md) beginnen. **Bestehende Installation aktualisieren?**
Vor der Wiederverwendung alter Einstellungen [Migration](docs/migration.de.md) lesen.

<a id="aktueller-stand-und-nachweise"></a>

## Connector-Status

Prüfdatum: `2027-01-02` UTC. Gemeinsame Laufkennung: `release20270102-core-v3`. Tatsächlich getesteter Native-Kandidat: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`; Framework `6ffbd93728e301853f4b022a1002d1933d8c590c`; MRTS `488e75388d917615feecab91650c3278b9c78b1e`. Der aktuelle Checkout hat dieselben `common/`- und `connectors/`-Bäume. Dokumentation außerhalb dieser Bäume benennt den Lauf nicht um.

Alle vier nativen Integrationen bestehen den aktuellen ausgewählten H1-Kern und dessen vollständige Artefaktprüfung. Der [Readinessbericht](reports/current/readiness.de.md) trennt diese Abnahme vom erweiterten Katalog und nennt die aktuelle Quellbindung. Die weitergehenden Deployment-Kriterien in [ADR-006](docs/decisions/ADR-006-production-readiness-criteria.de.md) bleiben separat; diese abgegrenzten Läufe behaupten keine vollständige Erfüllung von R1 bis R8.

Die getrennte Lastabnahme besteht 24/24 Profile, je 600 echte Sekunden mit 10000 ständig erneuerten Client-Slots, insgesamt 6526860 korrekte Messfenster-Anfragen. Sie behält Native `3670f849d775b8f8b73074aa295b15ba2c86966c` / Framework `f4437881f8b539a1892f92154a00518d5ae35d65` als tatsächliches Last-Tupel. Zehn Sekunden absichtliche Backendverzögerung sind in P95/P99 enthalten. Die Werte enthalten die Backendverzögerung; sie messen weder die reine Connector-Latenz noch den Maximaldurchsatz. Die historische Vergleichsmatrix bleibt 285/288 PASS / INCOMPLETE; Rückkehr zu Kaltstart-RSS/Deskriptoren bleibt separat ausgewiesen.

Die sieben zusätzlichen Funktionsberichte umfassen 82 logische Kontrollen: begrenzte H1/H2- und NGINX-/HAProxy-H3-Kontrollen, lighttpd-H2c sowie 37 HAProxy-Request-Spool-Kontrollen mit erlaubten Bodys bis zu den tatsächlich geprüften 2 MiB bei `tune.bufsize=65536`. Das ist keine universelle Request-Body-Grenze oder vollständige H2/H3-Lastabnahme. Frühere TLS- und Leistungsläufe bleiben an ihre historischen Tupel gebunden.

Advisory und Rohbelege bleiben privat. Die veröffentlichten Zusammenfassungen erlauben keine vollständige öffentliche Nachzählung der Rohdaten. v0.1.0 bleibt unverändert. Kein Capability-Manifest wird durch diese Dokumentation hochgestuft; der revisionsgebundene Bericht promotet nur tatsächlich belegte Flags in seiner wegwerfbaren Ansicht.

[Abnahmezusammenfassung](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/QUALIFICATION.de.md) · [Lastzusammenfassung](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.de.md) · [SOURCE-LOCK.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SOURCE-LOCK.json) · [SHA256SUMS](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SHA256SUMS)

**Auf dieser Seite:** [Übersicht](#status-overview) · [Vergleich](#status-comparison) ·
[Apache](#status-apache) · [NGINX](#status-nginx) · [HAProxy](#status-haproxy) ·
[lighttpd](#status-lighttpd) · [Wie es weitergeht](#status-next)

### Übersicht <a id="status-overview"></a>

| Profil | Native Integration | Vorhandener Weg | Abgenommener Umfang / Deployment-Prüfung |
| --- | --- | --- | --- |
| `apache` | HTTPD-Modul | Request-/Response-Phasen über die Apache-Filterkette | Aktueller ausgewählter H1-Kern und sechs Dauerprofile; Ziel-ABI/TLS-Konfiguration prüfen |
| `nginx` | NGINX-HTTP-Modul | Request-/Response-Phasen mit passendem Host-/Modulbuild | Aktueller ausgewählter H1-Kern und sechs Dauerprofile; Ziel-ABI/TLS-Konfiguration prüfen |
| `haproxy-htx` | In HAProxy einkompilierter Filter | Native HTX-Phasen und Late-Response-Behandlung | Aktueller ausgewählter H1-Kern, sechs Dauerprofile und begrenzte Request-Spool-/H2/H3-Kontrollen |
| `lighttpd-patched` | Modul mit gepatchtem Core | Native Stream-Hooks und gemeinsame Runtime | Aktueller ausgewählter H1-Kern, sechs Dauerprofile und begrenzte H2c-Kontrollen; passender gepatchter Core/Modul |

<a id="was-jeder-connector-kann"></a>

### Vergleich <a id="status-comparison"></a>

Dies ist ein Vertrags-/Buildvergleich, keine Tabelle neuer Benchmark-Ergebnisse.
Der [Phase-4-Ergebnisvertrag](docs/phase4-response-result.de.md) beschreibt das
Ergebnis für eine noch nicht begonnene und für eine begonnene Antwort. Native
Engine-Fehler haben eigene Behandlungspfade.

| Verhalten oder Voraussetzung | Apache | NGINX | HAProxy HTX | Gepatchtes lighttpd |
| --- | --- | --- | --- | --- |
| Request-Header, Phase 1 | Nativer Block/Redirect | Nativer Block/Redirect | Nativer Block/Redirect | Nativer Block/Redirect |
| Request-Body, Phase 2 | Nativer Block/Redirect | Nativer Block/Redirect | Nativer Block/Redirect | Nativer Block/Redirect |
| Response-Header, Phase 3 | Nativer Block/Redirect | Nativer Block/Redirect | Nativer Block/Redirect | Nativer Block/Redirect |
| Antwort noch nicht begonnen, Phase 4 in jedem Modus | Nativer Status/Redirect | Nativer Status/Redirect | Kommt nicht vor; Header gehen nach P3 hinaus | Nativer Status/Redirect |
| Bereits begonnene Antwort, gesunde späte Regel in Safe | Loggen; Original läuft weiter | Loggen; Original läuft weiter | Loggen; Original läuft weiter | Loggen; Original läuft weiter |
| Bereits begonnene Antwort, späte Regel in Strict oder Off | Host-/Stream-Abbruch | Host-/Stream-Abbruch | Host-/Stream-Abbruch | Host-/Stream-Abbruch |
| HTTP/1.1 | Nativer Pfad | Nativer Pfad | Nativer Pfad | Nativer Pfad |
| HTTP/2 | `mod_http2` | `--with-http_v2_module` | Passender Hostbuild | `mod_h2` |
| HTTP/3 | Kein nativer Hostpfad | `--with-http_v3_module` und QUIC-TLS | QUIC-fähiger Hostbuild | Kein nativer Hostpfad |
| Separater WAF-Dienst | Nicht erforderlich | Nicht erforderlich | Nicht erforderlich | Nicht erforderlich |

Kein Connector hält eine Antwort für Phase 4 zurück. Ein später Abbruch kann
bereits gesendete Bytes nicht zurückholen; er schließt eine HTTP/1-Verbindung und
setzt nur den betroffenen HTTP/2- oder HTTP/3-Stream zurück. Native Reject-Ergebnisse und echte Verarbeitungsfehler
werden getrennt vom Loggen gesunder Safe-Regeltreffer durchgesetzt. Requestgröße
und Parallelität gehören zur gewählten Konfiguration und zum gemessenen Lauf;
ein allgemeiner Höchstwert wird hier nicht behauptet.

### Apache <a id="status-apache"></a>

`apache` lädt ein natives Modul in HTTPD.

- **Integration:** Request-Input- und Response-Output-Filter liefern die Phasen
  1–4 an libModSecurity und setzen zulässige Deny-/Redirect-Entscheidungen um.
- **Build:** Autotools und das APXS der Ziel-HTTPD-Installation mit passenden
  APR-Eingaben und libModSecurity-Headern/-Bibliotheken verwenden.
- **Phase 4:** Die Antwort wird nicht zurückgehalten; es gilt die Regelung oben.
- **Hostkontrollen:** HTTPD-Request-/Headergrenzen, Filterreihenfolge und
  `mod_http2` gehören zur Deployment-Konfiguration. HTTPD bietet hier keinen nativen H3-Pfad.
- **Abnahme:** Tatsächliches Modul, Worker-Identität, TLS-/Protokolloptionen und
  Regelkonfiguration vor dem Deployment gemeinsam prüfen.

[Guide](docs/connectors/apache.de.md) · [Manueller Build](docs/build/compilers/apache.de.md) ·
[Beispiele](examples/apache/README.de.md) · [Offene Aufgaben](connectors/apache/TODO.de.md)

### NGINX <a id="status-nginx"></a>

`nginx` lädt ein natives HTTP-Modul in einen kompatiblen NGINX-Build.

- **Integration:** Native Request-/Response-Hooks liefern die Phasen 1–4;
  Request-Mapping, Bodypuffer und Output-Commit folgen der NGINX-Eigentümerschaft.
- **Build:** Quellversion, Distributionspatches, Configure-Features und Modul-ABI
  abstimmen. Der manuelle Guide erklärt vollständigen Build und `make modules`.
- **Phase 4:** Die Antwort wird nicht zurückgehalten; es gilt die Regelung oben;
  `modsecurity_phase4_streaming_only` entfällt; die native Streaming-Reihenfolge gilt in jedem Modus.
- **Hostkontrollen:** `client_max_body_size` ist eine NGINX-Requestgrenze. H2 und
  H3 brauchen eigene Build-/TLS-Features und getrennte Verkehrsprüfungen.
- **Abnahme:** Modulladen, echten Worker-Zugriff und jedes ausgewählte Protokoll
  bestätigen; ein erfolgreiches `nginx -t` belegt Konfigurationsladen.

[Guide](docs/connectors/nginx.de.md) · [Manueller Build](docs/build/compilers/nginx.de.md) ·
[Beispiele](examples/nginx/README.de.md) · [Offene Aufgaben](connectors/nginx/TODO.de.md)

### HAProxy <a id="status-haproxy"></a>

`haproxy-htx` wird in den passenden HAProxy-Host einkompiliert.

- **Integration:** Der HTX-Filter führt libModSecurity im Prozess aus und liefert
  Request-Header/-Body sowie Response-Header/-Body an die native Transaktion.
- **Build:** Versionspassendes Source-Overlay anwenden und ein separates
  Hostbinary linken. Ein vorhandenes Distributionsbinary lädt diesen Filter nicht als `.so`.
- **Phase 4:** Die Antwort wird nicht zurückgehalten; es gilt die Regelung oben.
- **Hostkontrollen:** Request-Isolation bis Phase 2 benötigt
  `option http-buffer-request` und `request-body-mode buffered`. Kanalkapazität
  und Request-Body-Policy sind getrennte Konfigurationsfragen.
- **Abnahme:** Aufgezeichnete große Requests, H2/H3 und Lastkontrollen bestehen
  für das ausgewählte Tupel. Andere Deployments brauchen passenden QUIC-Build/Client und eigene Prüfungen.

[Guide](docs/connectors/haproxy.de.md) · [Manueller Build](docs/build/compilers/haproxy.de.md) ·
[Beispiele](examples/haproxy/README.de.md) · [Offene Aufgaben](connectors/haproxy/TODO.de.md)

### lighttpd <a id="status-lighttpd"></a>

`lighttpd-patched` kombiniert `mod_msconnector` mit dem passenden gepatchten lighttpd-Core.

- **Integration:** Die Core-Stream-Hooks liefern Request-/Response-Daten an das
  native Modul und die gemeinsame Runtime im Hostprozess.
- **Build:** Gepatchten Core und Modul als kompatibles Paar bauen; der manuelle
  Guide nennt direkte Compiler-/Linker- und Runtime-Loader-Eingaben.
- **Phase 4:** Die Antwort wird nicht zurückgehalten; es gilt die Regelung oben.
  `server.stream-response-body` bestimmt, ob der Host sie zuerst sammelt.
- **Hostkontrollen:** Requestgrenzen bleiben lighttpd-Konfiguration. HTTP/2 braucht
  `mod_h2`; TLS braucht das ausgewählte TLS-Modul/-Build. Kein nativer H3-Pfad wird behauptet.
- **Abnahme:** Freigegebene Non-root-Isolation, vollständiges H1/H2/TLS, sechs
  Dauerprofile und beide Leistungsgates bestehen mit passendem Core/Modul. Konfigurationsladen allein ist nicht gleichwertig.

[Guide](docs/connectors/lighttpd.de.md) · [Manueller Build](docs/build/compilers/lighttpd.de.md) ·
[Beispiele](examples/lighttpd/README.de.md) · [Offene Aufgaben](connectors/lighttpd/TODO.de.md)

### Wie es weitergeht <a id="status-next"></a>

| Ziel | Aktueller Stand |
| --- | --- |
| Natives C/C++-Produkt und kompatibler Framework-Pin | Integriert; Auswahl über die Versionslockdatei |
| Einzelne Connectoren ohne internen Builder bauen | In den vier manuellen Compiler-Guides dokumentiert |
| Aktuelle Master-CI und commitgenaues Automatic-Analysis-Gate | Ausgewählte Revision prüfen; der Release verlangt beide Gates für seinen exakten Master |
| Ausgewählte Vier-Host-Funktions-/Protokoll-/CRS-Abnahme | Aktueller ausgewählter H1-Kern und 24 CRS-/No-CRS-Dauerprofile bestanden; begrenzte Protokollkontrollen bleiben getrennt |
| Aktuelle Last mit 10000 Slots und 600 Sekunden | 24/24 Profile bestanden; Latenz einschließlich Verzögerung, Leistungsvergleich und Kaltstart-Ressourcenrückkehr behalten ihren eigenen Umfang |
| Produktivdeployment | Tatsächliche ABI-, TLS- und Regelkonfiguration prüfen; diese abgegrenzten Ergebnisse behaupten keine vollständige ADR-006-Erfüllung |

<a id="native-integration-auswählen"></a>

## Host und Profil wählen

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

## Schnellstart

### Einen Connector für den eigenen Proxy bauen

Ein einfacher Clone und die gewählte [Compiler-Anleitung](docs/build/compilers/README.de.md)
reichen für den manuellen Buildweg. Abschnitte 4–10 erklären passende Host-/SDK-Eingaben,
Kompilierung, Installation und Bibliothekssuche zur Laufzeit. Den Connector vor
Start oder Reload kompilieren. Der interne Builder und das Test-Framework werden
für diesen Buildweg nicht benötigt; zusätzliche Werkzeugvoraussetzungen stehen im jeweiligen Guide.

~~~sh
git clone https://github.com/Easton97-Jens/ModSecurity-native-c-cpp.git
cd ModSecurity-native-c-cpp
~~~

### Voraussetzungen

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
| Python für repositoryverwaltete Tests | Exakter Interpreter gemäß Versionspin-Vertrag mit geprüften gelockten Framework-Abhängigkeiten |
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

<a id="checkout-und-erste-prüfungen"></a>

### Repositoryverwaltete Prüfungen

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
Der native Quellprofil-Handoff ist integriert. Jeder Lauf muss weiterhin seine
aktuelle Auswahl und Quellidentitäten zulassen; ein Fehler vor Teststart ist kein Laufzeitnachweis.

<a id="make-einstiegspunkte"></a>

## Befehle nach Aufgabe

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

<a id="konfiguration-und-transaktionsphasen"></a>

## Body-Inspection und Phase 4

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

Kein Connector hält eine Response für Phase 4 zurück. Vor der Headerfreigabe gilt in allen Modi die native Entscheidung; danach protokolliert Safe gesunde P4-Regeln, Off/Strict brechen HTTP/1 ab oder resetten nur den betroffenen H2/H3-Stream. Bereits gelieferte Bytes bleiben beim Client. Die [NGINX-Migration](connectors/nginx/README.de.md#phase-4-ergebnis-je-antworttyp) beschreibt die Änderung gegenüber den bisherigen nativen Revisionen.

### Phase 4: frühe und späte Entscheidungen

Ein Deny oder Redirect kann die Response nur vor dem Commitment ersetzen.
Phase 4 wird am Ende des Bodys entschieden, also meist nach diesem Zeitpunkt. Bei
HAProxy immer, weil die Header nach Phase 3 weitergeleitet werden.

| Modus | Response noch nicht begonnen | Regelentscheidung nach Commitment |
| --- | --- | --- |
| `safe` | Nativer Status oder Redirect | Bereits begonnene Response erhalten und späten Treffer protokollieren |
| `strict` | Nativer Status oder Redirect | Unterstützte Abbruchaktion des ausgewählten Hosts verwenden |
| `off` | Nativer Status oder Redirect | Response wie bei `strict` abbrechen |

`off` schaltet weder Regeln noch Response-Inspection ab.
`safe` entschuldigt keine Engine-Fehler, ungültigen Eingaben oder nativen Reject-Ergebnisse.
Ein tatsächlicher Fehler bleibt von einem gesunden späten Regeltreffer getrennt.
Bereits übertragene Bytes lassen sich nicht zurückholen; nach Commitment darf
der Connector keine zweite HTTP-Response erfinden.
Protokollspezifischer Stream-Abbruch braucht weiterhin Live-Nachweise am jeweiligen Host.

Bei HAProxy braucht die Request-Isolation bis P2
`option http-buffer-request` und `request-body-mode buffered` am Filter.
Eine Buffereinstellung belegt keine allgemeine Body-Größen- oder Nebenläufigkeitszusage.
Siehe [P4-Response-Ergebnisse](docs/phase4-response-result.de.md),
[Limit-Zuständigkeit](docs/phase4-mode-budget.de.md) und [Migration](docs/migration.de.md).
Entfernte Connector-Body-Limit-Optionen werden nicht still als Aliase akzeptiert.
`all` ist ein Beispiellayout und kein vierter Phase-4-Modus.

### Protokolle, Kompression und Regelsicht

HTTP/1.1, klares HTTP/2, TLS-HTTP/2 und HTTP/3 sind getrennte Testdimensionen.
Eine Host-Protokollfunktion oder ein Buildflag belegt kein Connector-Laufzeitverhalten.

| Host | Grenze der Protokollqualifikation |
| --- | --- |
| Apache | HTTP/1.1 und HTTP/2 am ausgewählten Build qualifizieren; hier wird keine native veröffentlichte HTTP/3-Route behauptet |
| NGINX | Jede aktivierte HTTP/1.1-, HTTP/2- und QUIC-/HTTP/3-Route getrennt qualifizieren |
| HAProxy HTX | Gepatchten Host und jedes aktivierte Protokoll einschließlich eines optionalen QUIC-Builds qualifizieren |
| Gepatchtes lighttpd | HTTP/1.1 und HTTP/2 mit ausgewählten Build-/TLS-Optionen qualifizieren; keine native HTTP/3-Behauptung |

Jedes Protokollergebnis bleibt an seinen Hostbuild, seine Konfiguration und seinen Lauf gebunden.
TLS-Terminierung an einem vorgeschalteten Proxy belegt nicht, dass der
nachgelagerte Connector denselben Transport oder dieselbe EOS-Semantik beobachtet.
Siehe [Protokollparität](docs/protocol-parity.de.md).

Ein bereits komprimierter Backend-Body wird für Regeln nicht automatisch dekodiert.
Wo der Guide es verlangt, Backend-`Accept-Encoding` entfernen und den Host
erst nach Inspection komprimieren lassen. Filterreihenfolge ist besonders bei
HAProxy HTX wichtig.
Streaming, Upgrades, gRPC/SSE und ungewöhnliche Response-Enden brauchen eigene Fälle.

### CRS und Ressourcenpolicy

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

<a id="repository-übersicht-und-weitere-informationen"></a>

## Repository-Übersicht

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

### Produktgrenzen und Architektur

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

## Ergebnisse, Sicherheit und Herkunft

### Prüfebenen und Auswertung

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

### Offene Last- und Abnahmeziele

Dies sind die Abnahmegrenzen. Die ausgewählten Referenzprofile bestehen sie gemäß den obigen Nachweisen; andere Konfigurationen brauchen eigene Messungen.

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

### CI, CodeQL und Sonar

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

### Betrieb, Logs und Upgrades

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

### Fehlersuche

| Symptom | Erste Prüfungen |
| --- | --- |
| Framework fehlt oder passt nicht | Submodulinitialisierung, Projekt-Lock und vertrauenswürdiger `FRAMEWORK_ROOT` |
| `ACTIVE_INVENTORY_REJECTED` vor Testbeginn | Ausgewähltes Quellprofil, exakter Framework-Pin und geprüfte Quellbindungen |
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

### Lizenz

Projekteigene Inhalte verwenden die [Apache License, Version 2.0](LICENSE).
Für Dateien Dritter gelten deren jeweilige Bedingungen und Upstream-Hinweise.
[Herkunft](PROVENANCE.de.md), [Drittquellenhinweise](licenses/README.de.md)
sowie `ORIGIN.md`/Source-Maps der Connectoren nennen die Quellen.
Englische und deutsche Dokumentation werden gemeinsam gepflegt.

## Dokumentation

Der [Dokumentationsindex](docs/README.de.md) verbindet Architektur, Konfiguration,
Migration, Betrieb und Tests. Für einen eigenen Build die
[Compiler-Guides](docs/build/compilers/README.de.md) verwenden; für das Einordnen
von Ergebnissen [Prüfebenen und Nachweise](docs/testing-and-evidence.de.md).
Die [Variablenreferenz](docs/reference/variables.de.md) und der
[Versionspin-Vertrag](docs/reference/version-pins.de.md) erklären die ausgewählten Eingaben.
Englische und deutsche Fassungen werden gemeinsam gepflegt. Generierte Referenzen
werden über ihre Quellen und Generatoren aktualisiert.
