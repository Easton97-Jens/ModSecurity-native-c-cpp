# Abschluss des ausgewählten nativen Kerns

**Sprache:** [English](core-completion.md) | Deutsch

<!-- readiness-evidence revision=9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97 common-tree=a6127cc881a4c2be31bd96405d436cb3b7840a10 connectors-tree=cc918fe98ef5c7ba9ee1325cd68553d801e63726 status=current -->

Prüfdatum: `2027-01-02` UTC. Gemeinsame Laufkennung: `release20270102-core-v3`. Tatsächlich getesteter Native-Kandidat: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`; Framework `6ffbd93728e301853f4b022a1002d1933d8c590c`; MRTS `488e75388d917615feecab91650c3278b9c78b1e`. Der aktuelle Checkout hat dieselben `common/`- und `connectors/`-Bäume. Dokumentation außerhalb dieser Bäume benennt den Lauf nicht um.

Gemeinsame Run-ID: `release20270102-core-v3`

| Connector | P1 allow | P1 deny | P2 deny | P3 deny | P4 rule | Safe late | First byte before EOS | No full response buffer |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Apache | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| NGINX | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| HAProxy | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| lighttpd | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |

## Tatsächliche Katalogzahlen

| Connector | PASS | FAIL | BLOCKED | NOT_EXECUTED | NOT_APPLICABLE |
| --- | ---: | ---: | ---: | ---: | ---: |
| apache | 21 | 0 | 0 | 0 | 0 |
| nginx | 128 | 0 | 0 | 2 | 41 |
| haproxy | 34 | 0 | 0 | 134 | 3 |
| lighttpd | 32 | 0 | 0 | 136 | 3 |

Alle vier normalen `full-lifecycle-*`-Ziele und `evidence-check-*`-Validatoren dieses Laufs bestehen jeweils mit exit `0`. Die finalisierten Bundles wurden bytegleich in die gemeinsame Nachweiswurzel kopiert; anschließend bestanden die unveränderten Ziele `make check-four-native-core-completion` und `make capabilities-all-connectors-evidence`. Der Sammelaufruf `full-lifecycle-all-connectors` wurde nicht zusätzlich ausgeführt: Seine vier Hostprofile liefen einzeln mit derselben Run-ID und eigenem Ausführungskontext. Der laufbezogene Capability-Bericht ersetzt keine eingecheckten Manifest-Status.

PASS gilt für den ausgewählten nativen HTTP/1.1-Kern und seine vollständigen Artefaktprüfungen, nicht für den gesamten erweiterten Katalog. Safe protokolliert die späte Phase-4-Regelentscheidung; erste Bytes gehen vor EOS hinaus, ohne vollständiges Zurückhalten der Antwort. Strict, weitere Protokolle, Kompression, Audit und Reload benötigen ihre jeweils eigenen Nachweise. Nicht ausgeführte Fälle bleiben nicht ausgeführt.

Advisory und Rohbelege bleiben privat. Die veröffentlichten Zusammenfassungen erlauben keine vollständige öffentliche Nachzählung der Rohdaten. v0.1.0 bleibt unverändert. Kein Capability-Manifest wird durch diese Dokumentation hochgestuft; der revisionsgebundene Bericht promotet nur tatsächlich belegte Flags in seiner wegwerfbaren Ansicht.

SHA256 des privaten gemeinsamen Prüfbelegs: `50427c2a9ea534e394f645866754c173f0843da9396a74de781e7ccc3bf4df60`.

[Gemeinsamer Status](readiness.de.md)
