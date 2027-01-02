# Connector-Readiness

**Sprache:** [English](readiness.md) | Deutsch

<!-- readiness-evidence revision=9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97 common-tree=a6127cc881a4c2be31bd96405d436cb3b7840a10 connectors-tree=cc918fe98ef5c7ba9ee1325cd68553d801e63726 status=current -->

Prüfdatum: `2027-01-02` UTC. Gemeinsame Laufkennung: `release20270102-core-v3`. Tatsächlich getesteter Native-Kandidat: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`; Framework `6ffbd93728e301853f4b022a1002d1933d8c590c`; MRTS `488e75388d917615feecab91650c3278b9c78b1e`. Der aktuelle Checkout hat dieselben `common/`- und `connectors/`-Bäume. Dokumentation außerhalb dieser Bäume benennt den Lauf nicht um.

Der erweiterte Katalog liegt außerhalb dieses Kernlaufs; für ihn wird kein Ergebnis behauptet. Die Statusformen `NOT EXECUTED` und `NOT_EXECUTED` bezeichnen nicht ausgeführte Fälle; sie zählen nicht als PASS.

| Connector | Integration | Ausgewählter Kernlauf | Geltungsbereich |
| --- | --- | --- | --- |
| apache | `native-httpd-module` | PASS | 0 NOT_EXECUTED; 0 NOT_APPLICABLE |
| nginx | `native-nginx-http-module` | PASS | 2 NOT_EXECUTED; 41 NOT_APPLICABLE |
| haproxy | `native-htx-filter` | PASS | 134 NOT_EXECUTED; 3 NOT_APPLICABLE |
| lighttpd | `patched-native-lighttpd` | PASS | 136 NOT_EXECUTED; 3 NOT_APPLICABLE |

PASS gilt für den ausgewählten nativen HTTP/1.1-Kern und seine vollständigen Artefaktprüfungen, nicht für den gesamten erweiterten Katalog. Safe protokolliert die späte Phase-4-Regelentscheidung; erste Bytes gehen vor EOS hinaus, ohne vollständiges Zurückhalten der Antwort. Strict, weitere Protokolle, Kompression, Audit und Reload benötigen ihre jeweils eigenen Nachweise. Nicht ausgeführte Fälle bleiben nicht ausgeführt.

Die getrennte Lastabnahme besteht 24/24 Profile, je 600 echte Sekunden mit 10000 ständig erneuerten Client-Slots, insgesamt 6526860 korrekte Messfenster-Anfragen. Sie behält Native `3670f849d775b8f8b73074aa295b15ba2c86966c` / Framework `f4437881f8b539a1892f92154a00518d5ae35d65` als tatsächliches Last-Tupel. Zehn Sekunden absichtliche Backendverzögerung sind in P95/P99 enthalten. Die Werte enthalten die Backendverzögerung; sie messen weder die reine Connector-Latenz noch den Maximaldurchsatz. Die historische Vergleichsmatrix bleibt 285/288 PASS / INCOMPLETE; Rückkehr zu Kaltstart-RSS/Deskriptoren bleibt separat ausgewiesen.

## Bewusst nicht erhobene Claims

Keine vollständige Protokoll-Lastabnahme, kein PASS des erweiterten Katalogs und keine pauschale Produktions- oder Sicherheitszertifizierung.

Advisory und Rohbelege bleiben privat. Die veröffentlichten Zusammenfassungen erlauben keine vollständige öffentliche Nachzählung der Rohdaten. v0.1.0 bleibt unverändert. Kein Capability-Manifest wird durch diese Dokumentation hochgestuft; der revisionsgebundene Bericht promotet nur tatsächlich belegte Flags in seiner wegwerfbaren Ansicht.

[Kernabschluss](core-completion.de.md) · [Lastzusammenfassung](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.de.md) · [SOURCE-LOCK.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SOURCE-LOCK.json) · [FUNCTIONAL-CONTROLS.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/FUNCTIONAL-CONTROLS.json)
