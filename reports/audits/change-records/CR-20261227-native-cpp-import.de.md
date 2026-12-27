# Native C/C++-Quellübernahme und Verkleinerung der Wartung

**Sprache:** [English](CR-20261227-native-cpp-import.md) | Deutsch

## Ziel und Umfang

Das eigenständige öffentliche Repository `ModSecurity-native-c-cpp` auf `master`
aus den nativen Produktquellen erstellen; Lizenzierung und Herkunft beibehalten.
Apache, NGINX, HAProxy HTX und gepatchtes lighttpd sind die vier Integrationen.
Wiederverwendbare Tests bleiben im externen Framework-Repository.

Die Übernahme enthält Parent `2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60` sowie
PR #618, lokal als `6009ea94e83b162ec34981eea488bb4d562c354e` integriert.
Alle 163 übernommenen C/C++-Quell-/Header-Gitblobs stimmen mit diesem Kandidaten
überein. Bestehende Lizenz- und Upstream-Hinweise bleiben erhalten; die gepaarten
Herkunftsdokumente verlinken die frühere Historie.

## Änderungen

- Unbenutzten Go-Selektor, Go-Tool-Lock, Go-Updater und sechs Dokumentations-
  Template-Dateien entfernen. Security-Tool-Provisionierung und Wartungspfade
  entsprechend vereinfachen. Release-Tool-Prüfsummen und unabhängige
  Sicherheitsworkflows beibehalten.
- Das gemeinsame Versionslock-Schema für externe Framework-Kompatibilität
  erhalten; Python ist die einzige generierte Infrastruktur-Toolchain-Sicht.
- Produktcode in C/C++ halten; Build-/Dokumentationsinfrastruktur und deren
  ausdrückliche Ausnahme aus der Produktsprachstatistik beschreiben.
- Aufgezeichneten Framework-Gitlink `0cfd1963e859ff87f77a71a4abb4535464927abe` erhalten.
- Verifizierte native Sonar-Projektbindung in `sonar-project.properties` und
  einen manuell ausgelösten Quality-Gate-Workflow ausschließlich für `master`
  ergänzen. Keine separaten Sonar-Helfer oder repositoryeigenen
  Secrets-before-read-Regeln vorhalten.
- LF-Checkouts verwenden und ursprüngliche ausführbare Git-Modi erhalten.

## Prüfung und Grenzen

Der vollständige Export mit 643 Quelldateien bestand den deterministischen
Secrets-Scanner. Der normalisierte Export und neue Herkunfts-/Sonar-Dateien
bestanden erneut. Später geänderte Dateien werden jeweils gesondert geprüft.
Scanner-Rohdaten bleiben vertraulich.

Drei unveränderte Common-Testprogramme bestanden als optimierte C17-Builds
und erneut mit ASan/UBSan: sechs Ausführungen. Diese Tests sind an die
ursprünglichen Common-Quellen auf master gebunden, die im nativen Import
unverändert sind. Sie belegen weder Apache-/NGINX-Logging noch das Verhalten
vollständiger Hosts. Der Quell-/Header-Blobvergleich ergab 163 Übereinstimmungen
und keine Abweichung zum lokalen Integrationskandidaten.

Vier Host-Builds werden im eigenen Aufgabenordner qualifiziert. Runtime-,
CRS-, Durchsatz-, Latenz-, Speicher- und zehnminütige Stabilitätsabnahme bleiben
bis zu tatsächlich aufgezeichneten Ergebnissen offen. Produktionsreife wird
nicht behauptet.

Sonar-Projekt `Easton97-Jens_ModSecurity-native-c-cpp` wurde über den
konfigurierten Lesezugriff verifiziert. Es wird kein Quality-Gate-Ergebnis für
den aktuellen Quellstand behauptet. Der Workflow benötigt das Repository-Secret
`SONAR_TOKEN` und analysiert native Quellen mit automatischer C/C++-Konfiguration
und installierten Systemheadern; sein Ergebnis ersetzt keine nativen Builds
oder Host-Abnahme.

## Auslieferungsstand

Das öffentliche Repository ist angelegt. Quellveröffentlichung und abschließende
CI-Rückprüfung stehen aus. Die ursprünglichen PRs bleiben offen, bis ihre
übernommenen Änderungen und Prüfungen im eigenständigen Repository nachvollziehbar
sind. MRTS ist unverändert.
