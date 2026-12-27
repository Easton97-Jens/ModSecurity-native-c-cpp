# Native C/C++-Quellübernahme und Verkleinerung der Wartung

**Sprache:** [English](CR-20261227-native-cpp-import.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261227-native-cpp-import |
| Datum (UTC) | 2026-12-27 |
| Basis-Revision | 6009ea94e83b162ec34981eea488bb4d562c354e |

Der gemeldete native GitHub-Quellstand auf `master` ist `40db68ea`.
Diese Quellidentität ist kein aktueller C/C++-, Sonar- oder Lasttest-PASS.

## Motivation und Problemstellung

Das eigenständige öffentliche Produkt `ModSecurity-native-c-cpp` aus nativen
Quellen erstellen und Lizenzierung/Herkunft erhalten. Apache, NGINX, HAProxy HTX
und gepatchtes lighttpd sind die vier Integrationen. Wiederverwendbare Tests
bleiben im unabhängig versionierten externen Framework.

Die Übernahme enthält Parent `2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60` sowie
PR #618, lokal als obige Basisrevision integriert. Der Quell-/Header-Vergleich
meldete 163 passende C/C++-Gitblobs und keine Abweichung.
Die gepaarten Herkunftsdokumente erhalten frühere Historie und Hinweise.

## Akzeptanzkriterien

- Native Quell-/Header-Blobs und geltende Upstream-Lizenzen erhalten.
- Vier native Produktrouten beibehalten; ungenutzte Go-Wartung und sechs
  Dokumentations-Template-Dateien entfernen.
- Gemeinsame Lock-Schema-Kompatibilität ohne Go-Produkttoolchain oder
  Abschwächung unabhängiger Sicherheitsgates erhalten.
- Native Sonar-Projektbindung und manuellen Master-Workflow bereitstellen.
- Englische/deutsche Produktanleitungen gleichwertig halten und Nachweise
  von offener Produktions-, Protokoll-, CRS- und Lastabnahme trennen.
- Tatsächliche Fehler und fehlende Qualifikation erhalten, statt sie durch
  Build-, Scanner- oder Dokumentationserfolg zu ersetzen.

## Implementierungsentscheidung und Begründung

Die Übernahme erhält das native Produkt und entfernt ungenutzten Go-Selektor,
Tool-Lock und Updater sowie die Dokumentation unter `connectors/_template`.
Security-Tool-Bereitstellung und Wartungspfade werden vereinfacht; Prüfsummen
von Release-Assets und unabhängige Sicherheitsworkflows bleiben bestehen.

Das gemeinsame Projektversionsschema bleibt für externe Framework-Kompatibilität.
Python ist die generierte Infrastruktur-Toolchain-Sicht dieses Produkts.
Build-, CI- und Dokumentationsinfrastruktur werden von Produktsprachstatistiken
getrennt. Der aufgezeichnete Framework-Gitlink bleibt im dokumentierten
Importstand `0cfd1963e859ff87f77a71a4abb4535464927abe`.

Das native Sonar-Projekt wird durch `sonar-project.properties` und
`.github/workflows/sonarqube.yml` gebunden. Der Workflow wird manuell auf
`master` ausgelöst und wartet auf sein Quality Gate; dieser Record behauptet
keinen erfolgreichen Scan des aktuellen Quellstands. Es werden weder
repositoryeigene Secrets-before-read-Regeln noch eine separate Sonar-Helferschicht ergänzt.

LF-Checkout-Regeln und ausführbare Git-Modi bleiben erhalten. Das README-Paar
ergänzt Architektur, geprüfte Make-Einstiege, Konfiguration, P4-Semantik,
Protokoll-/CRS-Grenzen, Betrieb und Fehlersuche.

Der anschließende lokale CI-Bootstrap setzt und exportiert
`CONNECTOR_TEST_SOURCE_PROFILE=native-cpp` im nativen Produkt-Makefile als Standard.
Neunzehn Workflowdateien erhalten das feste native Quellprofil im Kontext ihrer
direkten oder Composite-Inventareinstiege. Vorhandene Workflow-Umgebungen bleiben
erhalten. Bei CodeQL erhält nur `bounded-c-cpp` diese Jobumgebung;
der unabhängige Actions-Analysejob bleibt unverändert.

Nur die drei gewöhnlichen Updater-Workflows und ihr Produkt-Repository-
Klassifizierer werden auf `Easton97-Jens/ModSecurity-native-c-cpp` portiert.
Master-, Non-Fork-, Default-Branch-, Exact-Origin- und Publishergrenzen bleiben
erhalten. Geschützte Broker-/Receiverdateien, bestehende SHA-Werte,
Framework-Gitlinks und MRTS-Pins bleiben durch diesen Bootstrap unverändert.

Die Sonar-YAML wird ebenfalls geändert: `permissions: {}` auf Workflowebene
ersetzt dortiges `contents: read`; der Analysejob erhält ausdrücklich
`contents: read`. Die effektiven Rechte des Analysejobs bleiben gleich;
der Workflow formuliert jetzt Default-Deny mit der erforderlichen Jobfreigabe.
Das gehört zum lokalen Kandidaten und ist kein gehostetes Quality-Gate-Ergebnis.

Der Klassifizierer erhält ausschließlich das bestehende vollständige
historische Broker-Tupel:
`Easton97-Jens/ModSecurity-conector/.github/workflows/nginx-root-broker.yml@8ae707d72f1a8acb25d239e55e28a73cbc7522b1`.
Jeder andere alte Parent-Pfad oder SHA wird abgewiesen. Diese Referenz ist von
gewöhnlicher Action-Klassifikation und Action-Ersetzungsmustern ausgeschlossen;
der Updater kann sie nicht als normal aktualisierbaren Action-Pin behandeln.

## Geänderte Dateien

Der aufgezeichnete Import-/Wartungsumfang enthält diese wesentlichen
Dateigruppen und benannten Pfade; dies ist kein neu rekonstruierter Git-Diff:

- `common/`, `connectors/`, `licenses/` und `LICENSE`: native Quellen und erhaltene Hinweise.
- `PROVENANCE.md` / `PROVENANCE.de.md`: Quellzuordnung und Historie.
- `.gitattributes`: Checkout- und Sprachklassifizierungsmetadaten.
- `.go-version`, `ci/tooling/go-tools.lock.json` und `scripts/update-go-version.py`: entfernte ungenutzte Eingaben.
- `connectors/_template`: sechs entfernte Dokumentationsdateien.
- `ci/tools/ensure-security-tools.py`, `ci/lib/maintenance_changes.py`,
  `ci/tools/update-workflow-tools.py` und `scripts/version_updater_common.py`:
  vereinfachte Wartung des nativen Produkts.
- `sonar-project.properties` und `.github/workflows/sonarqube.yml`:
  natives Projekt und Workflow.
- `README.md` / `README.de.md` sowie betroffene gepaarte Anleitungen für
  Einstieg, Migration, Versionspins und CI-Sicherheit.
- `reports/audits/change-records/CR-20261227-native-cpp-import.md` /
  `reports/audits/change-records/CR-20261227-native-cpp-import.de.md`:
  diese Schemareparatur.

Der frühere Vergleich meldete netto 243 entfernte Python-Quellzeilen in sechs
geänderten/entfernten Infrastrukturdateien. Ergänzte Dokumentation und
Workflows werden getrennt bilanziert.

Der aktuelle lokale CI-Bootstrap betrifft genau diese 24 geänderten Dateien:

~~~text
Makefile
.github/workflows/lint.yml
.github/workflows/quick-framework-check.yml
.github/workflows/test-apache.yml
.github/workflows/test-nginx.yml
.github/workflows/test-haproxy.yml
.github/workflows/test-lighttpd.yml
.github/workflows/test-common.yml
.github/workflows/ci-findings-regressions.yml
.github/workflows/ci-security-codeql.yml
.github/workflows/ci-security-workflow-lint.yml
.github/workflows/sonarqube.yml
.github/workflows/test-nginx-exact-head.yml
.github/workflows/test-full-smoke-sequential.yml
.github/workflows/test-connectors-with-crs-no-mrts.yml
.github/workflows/reusable-five-connectors-profile.yml
.github/workflows/protocol-contract.yml
.github/workflows/verified-report-governance.yml
.github/workflows/update-python-version.yml
.github/workflows/update-submodules.yml
.github/workflows/update-workflow-tools.yml
ci/tools/update-workflow-tools.py
reports/audits/change-records/CR-20261227-native-cpp-import.md
reports/audits/change-records/CR-20261227-native-cpp-import.de.md
~~~

Keine zusätzliche `all-connectors-no-crs`-Workflowdatei gehört zu diesem Diff.

## Ausgeführte Befehle

Der frühere Record enthält vom Maintainer gemeldete Prüfergebnisse, nicht
jede ursprüngliche Befehlszeile. Unbekannte Aufrufe werden hier nicht rekonstruiert.

| Gemeldete Prüfung | Tatsächlich gemeldetes Ergebnis | Umfang |
| --- | --- | --- |
| Initialer deterministischer Secrets-Scan | Sauber für den Export mit 643 Dateien | Initialer Export; Rohdaten bleiben vertraulich |
| Normalisierter Export und Herkunfts-/Sonar-Nachscans | Sauber | Geprüfte Eingaben; spätere Änderungen brauchen eigene Scans |
| Quell-/Header-Gitblobvergleich | 163 Übereinstimmungen, keine Abweichung | Import gegenüber benannter lokaler Integration |
| Frühere Common-Unit-Läufe | Sechs Ausführungen bestanden | Drei Programme als optimierte C17- und ASan/UBSan-Builds |
| Frühere native Common-Läufe mit SDK 3.0.18 | Sechs Ausführungen bestanden | Damals gemeldetes natives Quell-/SDK-Tupel |
| Früherer lokaler HTTP/1.1-Lifecycle-Kandidat | Apache 54/54 und NGINX 54/54 bestanden | Lokaler Framework-Kandidat, getrennt von veröffentlichter Abhängigkeit |
| Lokaler Linkreview der erweiterten READMEs | Je Sprache 44 gültige lokale Links | Geprüftes README-Paar |
| Sonar-Projektprüfung über Lesezugriff | Projektbindung verifiziert | Nur Projektidentität; kein aktueller Quality-Gate-PASS |
| Offizielles Framework-`lint_workflows.py` | PASS | Einschließlich vorhandener `$`/`-`-Kompatibilitätsbehandlung |
| Gepinntes Zizmor auf Original-YAML, offline | PASS, Exit 0 | Keine neue Suppression |
| Zentrale Lock-Abdeckung | PASS | Lokaler CI-Bootstrap-Kandidat |
| Updater- und Broker-Referenzregressionen | 3 positive und 6 negative Prüfungen bestanden | Native Updater-Identität und exakt erhaltenes Legacy-Broker-Tupel |
| Native Quellprofilregressionen | 18 Tests bestanden | Fokussiertes geschlossenes Profil; keine gehostete CI- oder Hostqualifikation |
| Main-Secrets-Prüfungen nach LF-Normalisierung | Alle 24 Kandidatendateien sauber | Geprüfter Kandidat vor dieser Record-Aktualisierung; Rohdaten bleiben vertraulich |
| Spätere lokale Protokoll-/Lifecycle-Läufe | Apache 144/144 und NGINX 189/189 bestanden | C/C++-Basis `6009` mit sauberem Framework `8b72`; Protokollumfang unten |

Das sind vom Maintainer gemeldete lokale Kandidatenprüfungen. Sie belegen weder
gehosteten CI-Erfolg noch den vorgeschriebenen Framework-Pin-Handoff oder
Produktionsabnahme. Die direkte rohe Actionlint-Probe eignete sich nicht für die
vorhandene `$`/`-`-Syntax; ihre versuchsweisen Änderungen wurden rückgängig gemacht.
Das akzeptierte Workflow-Ergebnis beruht auf dem offiziellen Framework-Linter
und der Offline-Prüfung der Original-YAML. Das aktualisierte Record-Paar
benötigt weiterhin einen eigenen Scan und Review durch den Hauptagenten.

## Security-Auswirkung

Lizenzen, Quellherkunft, Prüfsummen-Zulassung und unabhängige Sicherheitsgates
bleiben erhalten. Die Änderung ist keine behauptete Sicherheitsbehebung.
Der Sonar-Workflow benötigt seine konfigurierte Authentifizierungsvoraussetzung;
dieser Record enthält weder Credential-Werte noch Scanner-Rohbefunde.

Öffentliche Quellübernahme oder kleinerer Wartungsumfang zertifizieren keine
Laufzeitsicherheit. Mögliche Sicherheitsbefunde unterliegen weiterhin
vertraulicher Meldung.

Der native Quellprofilwert ist ein geschlossener, nicht geheimer Vertragsselektor.
Effektive Berechtigungen und Trigger-/Branch-Grenzen bleiben erhalten. Der
Sonar-Workflow verschiebt `contents: read` in seinen Job unter
`permissions: {}` auf Workflowebene; die kanonische Repository-Identität der
gewöhnlichen Updater ändert sich. Das historische Broker-Tupel bleibt
unveränderlich und ist keine allgemeine Ausnahme für fremde Actions.

## Runtime-Evidence

Historische Beobachtungen bleiben ohne Erweiterung ihres Aussagebereichs erhalten:

- Drei unveränderte Common-Programme bestanden optimierte C17-Plain- und
  ASan/UBSan-Ausführung, insgesamt sechs Läufe. Ihre Quellen entsprechen dem
  übernommenen Common-Code.
- Ein später gemeldeter nativer Quelllauf mit frisch gepinntem SDK 3.0.18
  bestand ebenfalls alle sechs Common-Ausführungen.
- Apache und NGINX bestanden jeweils 54/54 HTTP/1.1-Lifecycle-Fälle mit dem
  lokalen Framework-Kandidaten. Frühere Fehlversuche bleiben aufgezeichnet.
- Spätere lokale Läufe auf C/C++-Basis `6009` mit sauberem Framework `8b72`
  bestanden Apache 144/144 Fälle über H1/H2c/H2 und NGINX 189/189 über H1/H2c/H2/H3.

Diese Beobachtungen sind keine neue Abnahme des GitHub-Quellstands `40db68ea`.
Sie definieren kein neues Qualifikationstupel für den aktuellen GitHub-Master.
Common-Programme belegen weder vollständiges Hostlogging noch Traffic-Verhalten.
Die benannten Protokollläufe decken nur ihre angegebene Zwei-Host-Matrix ab.
Sie belegen keine Vier-Host-, CRS-, Durchsatz-, Latenz-, Speicher- oder
zehnminütige Stabilitätsabnahme.

## Bekannte Einschränkungen

Initiale CI auf veröffentlichtem Quellstand
`361d99ae92ff0447a30449c60d6dc0e390128bcf` zeigte Inventar-Inkompatibilität für
eingestellte Pfade. Die lokalen nativen Profilregressionen bestehen inzwischen;
die Framework-/MRTS-Pins des Produkts bleiben jedoch unverändert.
Veröffentlichte Produkt-Pin-Nutzung und gehosteter CI-Erfolg werden nicht behauptet.

Der verwandte breitere Framework-Lauf bleibt **FAIL**: 155 Tests, 8 Failures,
15 Errors und 2 Skips. Fokussierter Erfolg ersetzt dieses Ergebnis nicht.
Aktuelles C/C++-CodeQL, natives Sonar-Quality-Gate und Lastabnahme bleiben offen.

Der lokale Kandidat bestand die oben genannten Workflow-, Lock-Abdeckungs-,
fokussierten Profil- und Updater-/Broker-Referenzprüfungen. Die Sonar-Rechteverteilung
formuliert jetzt Default-Deny auf Workflowebene bei gleicher effektiver
Job-Lesefreigabe. Endgültiger veröffentlichter Framework-Handoff, gehostete CI
und Produktionsabnahme bleiben offen.

## Verbleibende Risiken

Weitere Host-/Protokoll-/CRS- und Ressourcenqualifikation ist erforderlich.
Repository-Identitäts- und Quellprofil-Handoffs müssen exakte Herkunft,
Revision, Non-Fork- und Privileggrenzen erhalten.
Historische Ergebnisse ersetzen keine Prüfung eines späteren Quell-/Pin-Tupels.
MRTS bleibt unverändert; getrennte Nachverfolgbarkeit und Schließung
ursprünglicher PRs werden durch diesen Record nicht belegt.

## Nicht ausgeführte Prüfungen mit Begründung

- Gehostete CI, Veröffentlichung und vorgeschriebener Framework-/MRTS-Pin-Handoff
  stehen aus; lokale Prüfungen ersetzen diese Schritte nicht.
- Aktuelle Produktabnahmen für C/C++-CodeQL und natives Sonar-Quality-Gate werden
  durch die gemeldeten Konfigurations- und Offline-Lintergebnisse nicht belegt.
- Vollständige Vier-Host-CRS- und Ressourcen-/Lastabnahme bleibt offen; die
  benannten Zwei-Host-Protokollläufe sind getrennte Nachweise auf ihrem Quelltupel.
- Die aktualisierten Records benötigen nach dem Schreiben neue Secrets-Scans,
  Bilingual-/Schemaprüfungen sowie finalen Link-/Diffreview durch den Hauptagenten.

## Finaler Diff- und Review-Status

Die englischen/deutschen Records verwenden jetzt die Pflichtüberschriften
des nativen Repositorys und identische verpflichtende Identitätswerte.
Bestehende Beobachtungen und Fehler bleiben mit tatsächlichem Umfang erhalten.
Der Bootstrap mit 24 Dateien ist ein lokal geprüfter Kandidat mit unveränderten
Framework-/MRTS-Pins. Seine gemeldeten erfolgreichen Prüfungen und der breitere
Framework-Fehllauf bleiben beide erhalten. Vor weiterer Nutzung muss der
Hauptagent das aktualisierte Record-Paar scannen und prüfen. Veröffentlichung,
endgültiger Handoff, gehostete CI und Produktionsabnahme bleiben offen.
