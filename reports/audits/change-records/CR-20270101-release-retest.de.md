# Änderungsnachweis: CR-20270101-release-retest

**Sprache:** [English](CR-20270101-release-retest.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20270101-release-retest |
| Datum (UTC) | 2027-01-02 |
| Basis-Revision | `28b1ac0a0e0c90f5c5559b5cff482f3509dc18a9` |

## Motivation und Problemstellung

Nach Reparaturen, Entfernungen und der offiziellen Pin-Integration waren Nachweislauf und Lasttests erneut zu bewerten. Alte Release- und Teilberichte waren keine Abnahme des heutigen Quellenstands.

## Akzeptanzkriterien

Alle vier Connectoren: sechs unabhängig geprüfte Profile mit je 600 echten Sekunden und 10000 ständig erneuerten Client-Slots; Safe/Strict/Off ohne und mit CRS PL1. Aktueller gemeinsamer kanonischer H1-Kern und vollständige Artefaktprüfung; wahrheitsgemäße TODOs und begrenzte, zweisprachige öffentliche Zusammenfassungen. Ein neuer Release setzt bestandene finale Master- und CI-Prüfungen voraus.

## Implementierungsentscheidung und Begründung

Nur Dokumentation und Nachweiszuordnung ändern sich. Alle acht TODO-Seiten verwenden den gemeinsamen Readinessbericht für den Kernstatus, dokumentieren die gepflegten Make-Ziele und trennen aktuelle Lastdaten von historischen Versuchen. Die TODO-Änderungen werden vor der kanonischen Quellenfixierung abgeschlossen. Nachfolgende Readiness-/Kernberichte ändern `common/` und `connectors/` nicht mehr.

Der erste CI-Lauf verlangte zusätzlich die lesbare Statusform `NOT EXECUTED`. Die Readinessberichte nennen jetzt beide gültigen Schreibweisen `NOT EXECUTED` und `NOT_EXECUTED` und ordnen sie ausdrücklich nicht ausgeführten Fällen zu. Die bestehende Prüfregel, die Auswahl, die Ergebnisse und die Produktquellen bleiben unverändert.

## Geänderte Dateien

- `README.de.md`
- `README.md`
- `connectors/apache/TODO.de.md`
- `connectors/apache/TODO.md`
- `connectors/haproxy/TODO.de.md`
- `connectors/haproxy/TODO.md`
- `connectors/lighttpd/TODO.de.md`
- `connectors/lighttpd/TODO.md`
- `connectors/nginx/TODO.de.md`
- `connectors/nginx/TODO.md`
- `docs/AI-HANDOFF.de.md`
- `docs/AI-HANDOFF.md`
- `reports/audits/change-records/CR-20270101-release-retest.de.md`
- `reports/audits/change-records/CR-20270101-release-retest.md`
- `reports/current/core-completion.de.md`
- `reports/current/core-completion.md`
- `reports/current/readiness.de.md`
- `reports/current/readiness.md`

## Ausgeführte Befehle

Der 18-Dateien-Kandidat bestand auf Linux `git diff --check`, `ci/tools/new-change-record.py check`, `make check-bilingual-docs check-doc-links`, `ci/tools/check-readiness-evidence.py`, `make check-no-crs-doc-consistency`, `make check-remaining-connectors-claim-policy` und den vollständig redigierten Scan des Dokumentationspakets mit Gitleaks 8.30.1, jeweils mit Exit 0. Nach Aktualisierung dieses Nachweises wird dasselbe vollständige Prüfpaket vor dem Commit erneut angewendet. Die vier normalen `full-lifecycle-*`-Ziele, ihre vollständigen `evidence-check-*`-Validatoren und beide gemeinsamen Gates sind im Runtime-Evidence-Abschnitt dem tatsächlichen Lauf zugeordnet. Common-Tests einschließlich ASan/UBSan und `make quick-check` des unveränderten Produktcodes bestanden ebenfalls.

## Security-Auswirkung

Keine Änderung an Produktcode, Regeln, Prüfkriterien, Berechtigungen oder Geheimnissen. Dies ist keine neue tiefe Sicherheitsprüfung und keine allgemeine Sicherheitszertifizierung. Advisory und Rohbelege bleiben privat; nur explizit ausgewählte Zusammenfassungen, Quellbindung und Prüfsummen werden veröffentlicht.

## Runtime-Evidence

24/24 aktuelle Dauerprofile bestehen mit insgesamt 6526860 korrekten Messfenster-Anfragen, ohne Anfragefehler, unerwartete 5xx, OOM oder Workerwechsel. Tatsächliches Last-Tupel: Native `3670f849d775b8f8b73074aa295b15ba2c86966c`, Framework `f4437881f8b539a1892f92154a00518d5ae35d65`. Fünf frühere erfolglose/abgebrochene Versuche bleiben unqualifiziert, einschließlich drei OOM des damaligen Beleglesers. Dessen private Streaming-Korrektur erhält die Auswahlregeln; kein Produktfehler wurde daraus abgeleitet. Sieben getrennte Berichte enthalten zusätzlich 82 bestandene logische Funktionskontrollen mit ihrem jeweiligen Quellen-Tupel.

Der frische gemeinsame Lauf `release20270102-core-v3` besteht die vier ausgewählten nativen H1-Profile, jede vollständige Artefaktprüfung desselben Laufs, `make check-four-native-core-completion` und `make capabilities-all-connectors-evidence`. Getesteter Native-Kandidat: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`. Nicht ausgeführte erweiterte Fälle bleiben nicht ausgeführt.

## Bekannte Einschränkungen

Der Lasttest verwendet H1-GET, kleine eindeutige Antworten und zehn Sekunden absichtliche Backendverzögerung. P95/P99 enthalten diese Verzögerung; es wird weder reine Connector-Latenz noch Maximaldurchsatz behauptet. Client-Slots und offene Backend-Anfragen werden getrennt beobachtet. RSS-Summen können geteilte Seiten mehrfach zählen. Die kombinierte Rückkehr zu Kaltstart-RSS/Deskriptoren nach 60 Sekunden bleibt separat ausgewiesen. Die historische Vergleichsmatrix bleibt 285/288 PASS und INCOMPLETE.

## Verbleibende Risiken

Keine pauschale Produktionsfreigabe beliebiger Host-/Modul-/TLS-/Regel-Konfigurationen. Erweiterte Kataloge und vollständige H2/H3-Lastabnahme sind nicht durch diese H1-Profile abgedeckt. lighttpd erfordert den passenden gepatchten Core und das Modul mit Hook-ABI 3. Bereits gesendete Antwortbytes sind bei einer späten Phase-4-Entscheidung nicht zurückholbar.

## Nicht ausgeführte Prüfungen mit Begründung

Keine neue tiefe Sicherheitsprüfung entsprechend der Benutzervorgabe. Keine Wiederholung der gesamten historischen 288-Zellen-Vergleichsmatrix und keine stillschweigende Erledigung ihrer drei unqualifizierten Zellen. Keine vollständige H2/H3-Lastabnahme. PR-/Master-CI einschließlich des exakten Sonar-Master-Gates wird separat für den jeweiligen GitHub-Commit nachgewiesen; dieser Nachweis behauptet keinen künftigen Ausgang.

## Finaler Diff- und Review-Status

18 aufgabeneigene EN/DE-Dokumentationsdateien auf Basis des separat geprüften offiziellen Pin-Masters; keine Änderung an Produktcode oder Framework-/MRTS-Pins. Die acht TODO-Dateien wurden vor dem gemeinsamen Kernlauf eingefroren. Nachfolgende Readiness-, Kern-, README-, Übergabe- und Nachweisänderungen liegen außerhalb von `common/` und `connectors/`. Finale CI-, Merge- und Release-Fakten bleiben revisionsgebunden auf GitHub und in der veröffentlichten Quellbindung nachprüfbar. Kein Master-Direktpush, Force-Push oder Gate-Bypass.
