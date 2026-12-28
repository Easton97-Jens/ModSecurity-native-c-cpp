# Change Record: CR-20261228-standalone-native-builds

**Sprache:** [English](CR-20261228-standalone-native-builds.md) | Deutsch


## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261228-standalone-native-builds |
| Datum (UTC) | 2026-12-28 |
| Basis-Revision | `86335dddfd08bd606110170c80a3d2a7ef9815f7` |

## Motivation und Problemstellung

Die einzelnen Connectoranleitungen vermischten manuelle Installation mit internen Komponenten-Buildern. Ein Connector ließ sich damit nicht zuverlässig allein mit nativen Werkzeugen für den ausgewählten Proxy nachbauen.

## Akzeptanzkriterien

Den vom Eigentümer gewünschten README-Aufbau in beiden Sprachen umsetzen: Statusübersicht/Vergleich/Hostdetails/nächste Schritte, Hostauswahl, Schnellstart, Befehle, Body/P4, Repository-Übersicht, Ergebnisse/Sicherheit/Herkunft und Dokumentation. Aussagen an die vier nativen Profile binden und den veralteten ausstehenden Framework-Handoff-Text berichtigen.

Unabhängige Build-/Installationswege für Apache, NGINX, HAProxy und lighttpd, passende Host-/SDK-Eingaben und die Bibliotheksauflösung zur Laufzeit dokumentieren. Manuelle Kompilierung und Konfigurationsladen einschließlich NGINX-Modul-only-Laden belegen. EN/DE-Shellparität, reproduzierbaren Generator und den getrennten optionalen Framework-Testweg erhalten.

## Implementierungsentscheidung und Begründung

Der wiederholte HAProxy-Versionsbefehl steht in HAPROXY_VERSION_COMMAND. Das behebt die Duplikationsmeldung des Generators, ohne einen gerenderten Befehl oder eine Guide-Ausgabe zu verändern.

Apache verwendet Autotools und passendes APXS. NGINX beschreibt ein vollständiges Host-/Modulpaar und den reinen Modulbuild mit passender Quelle, Distributionspatches und Configure-Features. HAProxy kopiert und patcht die ausgewählte Quelle und verwendet deren natives Makefile. lighttpd baut den passenden gepatchten Core und kompiliert/linkt den Connector direkt mit cc. Header-, Linker- und Laufzeit-Loader-Pfade sind explizit. Optionale Repositorytests folgen in Abschnitt 12 und wählen das öffentliche native Repository/master.

## Geänderte Dateien

Der README-Aufbau folgt der [Vorlage des Eigentümers](https://github.com/Easton97-Jens/ModSecurity-Connectors/blob/main/README.md), gelesen als Blob 5ff39d1b51116c5e95336de95099fdb84b140edc, mit deutscher Fassung 4983e7e09ac96779e46fc4b210b44f4f75f963fb. Die Inhalte sind für die aktuellen Verträge dieses Repositories neu formuliert. Messwerte der Vorlage, entfernte Integrationen und private Folgepatch-Details werden nicht übernommen. Frühere Navigationsanker bleiben erhalten. Der Branch hat vor dieser Änderung master86335dd regulär zusammengeführt; seine Automatic-Analysis- und commitgenauen Gate-Aussagen bleiben erhalten.

scripts/generate_compiler_guides.py; README.md/README.de.md; docs/build/README.md/docs/build/README.de.md; generierte EN/DE-Paare von docs/build/compilers/README und apache/nginx/haproxy/lighttpd; dieses Change-Record-Paar. Insgesamt siebzehn Pfade. Keine Änderungen an C/C++-Produkt, Framework-/MRTS-Pin, Abhängigkeit, Workflow oder Deploymenteinstellung.

## Ausgeführte Befehle

Die kanonische CLI new-change-record.py create erzeugte beide Vorlagen auf Basis 78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1 mit explizitem offiziellem Framework 5b5f996a1d69e474e567ed52c6f7645d87bec4f1. generate_compiler_guides.py renderte alle 14 Ausgaben. Ein nur lesender Vergleich mit erneutem Rendern besteht; alle 69 Shellblöcke je Sprache sind exakt gleich und bestehen sh -n. Abschnitte 4–10 enthalten keinen ausführbaren internen Builderaufruf. Aus den tatsächlichen Anleitungen entnommene Befehle kompilierten alle vier Connectoren. Konfigurationsladen von Apache/HAProxy/NGINX bestand. Ergänzend bestanden lighttpd -tt sowie NGINX make modules und -t im passenden Host. git diff --check bestand. Finale Sprachpaar-, Repositorypfad- und Dokumentationslinkprüfungen bestanden mit dem offiziellen Framework 5b5f996a1d69e474e567ed52c6f7645d87bec4f1. Die kanonische Change-Record-Strukturprüfung bestand. Alle siebzehn vorgesehenen Dateien bestanden den begrenzten Gitleaks-Scan ohne Fund; die genaue Dateiauswahl und Generatorsyntax bestanden ebenfalls. Die Staging-Pfadprüfung erfolgt unmittelbar vor dem Commit.

## Security-Auswirkung

Nach dem regulären Master-Merge bestand der README-Folgestand die offiziellen Sprachpaar-, Repositorypfad-, Dokumentationslink- und Change-Record-Strukturprüfungen mit dem passenden Framework-Pin. Alle vier README-Shellblöcke je Sprache sind identisch und bestehen sh -n; alle vierzehn generierten Compiler-Guides entsprechen weiterhin exakt ihrem Generator. Diese Folgeprüfungen validieren Dokumentation, keine weitere native Laufzeitausführung.

Nur Dokumentation und ihr Generator. Keine Änderung an Befundentscheidungen, Quellausschlüssen, Compilerwarnungen, Hostisolation, Berechtigungen, Diensten oder Quality Gates. Die Anleitungen verlangen passende ABI und Bibliotheksprüfung und empfehlen niemals, nginx -V-Ausgabe als Shellcode auszuwerten. Vorhandene geprüfte Toolchains und SDKs wurden verwendet; kein Paket wurde installiert und kein gemeinsamer Hostcache überschrieben.

## Runtime-Evidence

Diese Ergebnisse belegen ausschließlich Kompilierung, Linken und Konfigurationsladen. Dieses Record beansprucht keinen laufenden Hostdienst und keinen Connectorverkehr. Der umfassendere Connector-Abnahmeauftrag behält seine getrennten Quell-/Profil-/Laufnachweise.

## Bekannte Einschränkungen

Der ursprüngliche manuelle Build-Nachweis verwendete Quellbasis 78d9f2bf, das geprüfte libModSecurity-3.0.18-SDK und vorhandene ausgewählte Apache-/NGINX-/HAProxy-/lighttpd-Quellen auf dem isolierten Linux-Testhost. Der reine README-Folgestand auf dem regulär zusammengeführten master86335dd wiederholte diese Builds nicht; Generator und alle vierzehn Guide-Ausgaben bleiben unverändert. Engine-Downloads/-Neubuilds und Paketinstallation wurden nicht wiederholt. HOME-Beispielverzeichnisse wurden durch eigene externe Aufgabenverzeichnisse ersetzt; Apache make install in den gemeinsamen gecachten Host wurde bewusst ausgelassen und stattdessen das neue externe Modul per Konfiguration geladen. NGINX-Beispiel und Modul-only-Nachweis verwenden die dokumentierten grundlegenden Hostfeatures, keine H2/H3-Abnahme.

## Verbleibende Risiken

Distributionspatches, Host-Buildoptionen und SDK-/Loaderpfade variieren. Jedes Deployment muss gegen seinen ausgewählten passenden Host neu bauen und den Konfigurationstest in der tatsächlichen Dienstumgebung wiederholen. Erfolgreicher Build oder Modulladen ist keine Produktionsfreigabe.

## Nicht ausgeführte Prüfungen mit Begründung

Der ursprünglich veröffentlichte Head 48d9a13 hat seine sechzehn PR-Workflows erfolgreich abgeschlossen. Diese Nachweise bleiben an diesen Head gebunden; der neue README-Folgestand benötigt frische lokale Dokumentationsprüfungen und nach Veröffentlichung aktuelle Head-CI. OS-/Paketmatrizen, vollständige Engine-Neubuilds und neue Verkehrs-/Last-/Stabilitätsläufe liegen außerhalb dieser reinen Dokumentationsvalidierung; die finale Produktabnahme bleibt getrennt.

## Finaler Diff- und Review-Status

Manuelle native Wege, Eigentümerschaft generierter Ausgaben, sprachgleiche Befehle und beobachtete Compile-/Konfigurationsgrenzen sind geprüft. Das Sprachpaar bleibt im selben PR wie Generator und Anleitungen. Aktuelle Head-CI, Mergefreigabe und Produktionsfreigabe werden aus diesen lokalen Ergebnissen nicht abgeleitet.
