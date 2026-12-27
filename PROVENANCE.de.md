# Herkunft der Quellen

**Sprache:** [English](PROVENANCE.md) | Deutsch

Dieses eigenständige Repository beginnt mit dem nativen C/C++-Quellbaum von
`master` aus [ModSecurity-conector](https://github.com/Easton97-Jens/ModSecurity-conector/tree/2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60),
Revision `2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60`.
Zusätzlich sind die Apache-/NGINX-Logging-Änderungen und der Vorschlag zur
Produktionsabnahme aus [PR #618](https://github.com/Easton97-Jens/ModSecurity-conector/pull/618)
mit Head `761ee6b8163a668e39fd99ae6b7aaebff549985a` übernommen.

Bestehende Copyright-, SPDX- und Upstream-Hinweise sowie die
[Apache-2.0-Lizenz](LICENSE) bleiben erhalten. Die neue Git-Historie dokumentiert
die Quellübernahme; die frühere Historie bleibt im Ursprungsrepository zugänglich.

Zum Produkt gehören Apache, NGINX, HAProxy HTX, gepatchtes lighttpd und die gemeinsame
C/C++-Runtime. Eingestellte Produkte in Go/Rust sowie Envoy und Traefik sind
ausgeschlossen. Unbenutzte Go-Tool-Provisionierung und das reine Dokumentations-
Template für neue Connectoren sind entfernt. Python- und Shell-Dateien dienen
Build, CI, Wartung oder Dokumentation. Die Sprachstatistik nimmt diese Infrastruktur
aus und beschreibt das native Produkt.

Das Test-Framework bleibt ein unabhängig versioniertes externes Repository.
Sein aufgezeichneter Gitlink bleibt `0cfd1963e859ff87f77a71a4abb4535464927abe`.
Getrennte lokale Framework-Kandidaten und ihre Testergebnisse ändern diese
Abhängigkeit nicht stillschweigend und bescheinigen keine Produktionsreife.
