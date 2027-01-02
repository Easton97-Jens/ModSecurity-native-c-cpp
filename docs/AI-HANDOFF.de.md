# KI-Übergabe

**Sprache:** [English](AI-HANDOFF.md) | Deutsch

Prüfdatum: `2027-01-02` UTC. Gemeinsame Laufkennung: `release20270102-core-v3`. Tatsächlich getesteter Native-Kandidat: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`; Framework `6ffbd93728e301853f4b022a1002d1933d8c590c`; MRTS `488e75388d917615feecab91650c3278b9c78b1e`. Der aktuelle Checkout hat dieselben `common/`- und `connectors/`-Bäume. Dokumentation außerhalb dieser Bäume benennt den Lauf nicht um.

## Geprüfter Stand

Der offizielle Pin-PR #51 ist als `28b1ac0a0e0c90f5c5559b5cff482f3509dc18a9` integriert. Diese Dokumentation ergänzt die erneute Abnahme auf diesem offiziellen Master ohne Produktänderung oder weiteren Submodul-Pin.

Die getrennte Lastabnahme besteht 24/24 Profile, je 600 echte Sekunden mit 10000 ständig erneuerten Client-Slots, insgesamt 6526860 korrekte Messfenster-Anfragen. Sie behält Native `3670f849d775b8f8b73074aa295b15ba2c86966c` / Framework `f4437881f8b539a1892f92154a00518d5ae35d65` als tatsächliches Last-Tupel. Zehn Sekunden absichtliche Backendverzögerung sind in P95/P99 enthalten. Die Werte enthalten die Backendverzögerung; sie messen weder die reine Connector-Latenz noch den Maximaldurchsatz. Die historische Vergleichsmatrix bleibt 285/288 PASS / INCOMPLETE; Rückkehr zu Kaltstart-RSS/Deskriptoren bleibt separat ausgewiesen.

PASS gilt für den ausgewählten nativen HTTP/1.1-Kern und seine vollständigen Artefaktprüfungen, nicht für den gesamten erweiterten Katalog. Safe protokolliert die späte Phase-4-Regelentscheidung; erste Bytes gehen vor EOS hinaus, ohne vollständiges Zurückhalten der Antwort. Strict, weitere Protokolle, Kompression, Audit und Reload benötigen ihre jeweils eigenen Nachweise. Nicht ausgeführte Fälle bleiben nicht ausgeführt.

## Fortsetzung und Grenzen

Finale Dokumentationsprüfungen, PR-CI, autorisierte reguläre Integration und die genaue finale Master-CI vor dem bedingt freigegebenen Release prüfen. Der Release darf nur nach erfolgreichem Abschluss veröffentlicht werden. Frühere freigegebene Läufe nicht umbenennen; Produktbaumgleichheit in der finalen Quellbindung festhalten.

Advisory und Rohbelege bleiben privat. Die veröffentlichten Zusammenfassungen erlauben keine vollständige öffentliche Nachzählung der Rohdaten. v0.1.0 bleibt unverändert. Kein Capability-Manifest wird durch diese Dokumentation hochgestuft; der revisionsgebundene Bericht promotet nur tatsächlich belegte Flags in seiner wegwerfbaren Ansicht.

[Aktueller Readinessbericht](../reports/current/readiness.de.md)
