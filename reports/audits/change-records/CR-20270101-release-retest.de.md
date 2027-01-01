# Änderungsnachweis: CR-20270101-release-retest

**Sprache:** [English](CR-20270101-release-retest.md) | Deutsch

## Identität

| Field | Value |
| --- | --- |
| Change-ID | CR-20270101-release-retest |
| Datum (UTC) | 2027-01-01 |
| Basis-Revision | `23cefe04bb322f897a6f59560592b4bf9c3acfb7` |

## Motivation und Problemstellung

Nach Reparaturen, Entfernungen und der offiziellen Pin-Integration waren Nachweislauf und Lasttests erneut zu bewerten. Alte Release- und Teilberichte waren keine Abnahme des heutigen Quellenstands.

## Akzeptanzkriterien

Alle vier Connectoren: sechs unabhängig geprüfte Profile mit je 600 echten Sekunden und 10000 ständig erneuerten Client-Slots; Safe/Strict/Off ohne und mit CRS PL1. Aktueller gemeinsamer kanonischer H1-Kern und vollständige Artefaktprüfung; wahrheitsgemäße TODOs und begrenzte, zweisprachige öffentliche Zusammenfassungen. Ein neuer Release setzt bestandene finale Master- und CI-Prüfungen voraus.

## Implementierungsentscheidung und Begründung

Nur Dokumentation und Nachweiszuordnung ändern sich. Alle acht TODO-Seiten verwenden den gemeinsamen Readinessbericht für den Kernstatus, dokumentieren die gepflegten Make-Ziele und trennen aktuelle Lastdaten von historischen Versuchen. Die TODO-Änderungen werden vor der kanonischen Quellenfixierung abgeschlossen. Nachfolgende Readiness-/Kernberichte ändern `common/` und `connectors/` nicht mehr.

## Geänderte Dateien

- `connectors/apache/TODO.de.md`
- `connectors/apache/TODO.md`
- `connectors/haproxy/TODO.de.md`
- `connectors/haproxy/TODO.md`
- `connectors/lighttpd/TODO.de.md`
- `connectors/lighttpd/TODO.md`
- `connectors/nginx/TODO.de.md`
- `connectors/nginx/TODO.md`
- `reports/audits/change-records/CR-20270101-release-retest.de.md`
- `reports/audits/change-records/CR-20270101-release-retest.md`

## Ausgeführte Befehle

`make check-bilingual-docs` und `make check-doc-links` bestanden bereits für die vorläufigen acht Methodenänderungen auf Linux. `ci/tools/new-change-record.py create --name release-retest --base-revision 23cefe04bb322f897a6f59560592b4bf9c3acfb7` erstellte dieses Paar. Die Common-Tests und `make quick-check` des eingefrorenen Last-Tupels bestanden. Finale Kandidatenprüfungen und CI werden vor Integration gesondert abgeschlossen; vorläufige Prüfungen werden nicht als finale umbenannt.

## Security-Auswirkung

Keine Änderung an Produktcode, Regeln, Prüfkriterien, Berechtigungen oder Geheimnissen. Dies ist keine neue tiefe Sicherheitsprüfung und keine allgemeine Sicherheitszertifizierung. Advisory und Rohbelege bleiben privat; nur explizit ausgewählte Zusammenfassungen, Quellbindung und Prüfsummen werden veröffentlicht.

## Runtime-Evidence

24/24 aktuelle Dauerprofile bestehen mit insgesamt 6526860 korrekten Messfenster-Anfragen, ohne Anfragefehler, unerwartete 5xx, OOM oder Workerwechsel. Tatsächliches Last-Tupel: Native `3670f849d775b8f8b73074aa295b15ba2c86966c`, Framework `f4437881f8b539a1892f92154a00518d5ae35d65`. Fünf frühere erfolglose/abgebrochene Versuche bleiben unqualifiziert, einschließlich drei OOM des damaligen Beleglesers. Dessen private Streaming-Korrektur erhält die Auswahlregeln; kein Produktfehler wurde daraus abgeleitet. Sieben getrennte Berichte enthalten zusätzlich 82 bestandene logische Funktionskontrollen mit ihrem jeweiligen Quellen-Tupel.

Der frische gemeinsame kanonische Lauf dieses fertigen TODO-Kandidaten steht noch aus. Der aktuelle Readiness-Stempel bleibt `status=none`; es wird noch keine aktuelle Kern-Promotion behauptet.

## Bekannte Einschränkungen

Der Lasttest verwendet H1-GET, kleine eindeutige Antworten und zehn Sekunden absichtliche Backendverzögerung. P95/P99 enthalten diese Verzögerung; es wird weder reine Connector-Latenz noch Maximaldurchsatz behauptet. Client-Slots und offene Backend-Anfragen werden getrennt beobachtet. RSS-Summen können geteilte Seiten mehrfach zählen. Die kombinierte Rückkehr zu Kaltstart-RSS/Deskriptoren nach 60 Sekunden bleibt separat ausgewiesen. Die historische Vergleichsmatrix bleibt 285/288 PASS und INCOMPLETE.

## Verbleibende Risiken

Keine pauschale Produktionsfreigabe beliebiger Host-/Modul-/TLS-/Regel-Konfigurationen. Erweiterte Kataloge und vollständige H2/H3-Lastabnahme sind nicht durch diese H1-Profile abgedeckt. lighttpd erfordert den passenden gepatchten Core und das Modul mit Hook-ABI 3. Bereits gesendete Antwortbytes sind bei einer späten Phase-4-Entscheidung nicht zurückholbar.

## Nicht ausgeführte Prüfungen mit Begründung

Keine neue tiefe Sicherheitsprüfung entsprechend der Benutzervorgabe. Keine Wiederholung der gesamten historischen 288-Zellen-Vergleichsmatrix und keine stillschweigende Erledigung ihrer drei unqualifizierten Zellen. Keine vollständige H2/H3-Lastabnahme. Finale aktuelle PR-/Master-CI und Veröffentlichung stehen bis zu ihrem tatsächlichen Abschluss aus.

## Finaler Diff- und Review-Status

Aufgabeneigener Dokumentationsstand auf Basis des regulär integrierten Pin-PR #48. Framework- und MRTS-Pins bleiben unverändert. Kein Master-Direktpush, Force-Push oder Gate-Bypass. Finale Diff-/Sprachprüfung, Geheimnisscan und konkrete PR-/Merge-Fakten werden vor Auslieferung aktualisiert; dieser Nachweis erfindet keine künftige Freigabe.
