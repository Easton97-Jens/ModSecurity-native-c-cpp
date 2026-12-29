# Change Record: CR-20261229-loadtest-10000-qualification

**Sprache:** [English](CR-20261229-loadtest-10000-qualification.md) | Deutsch


## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261229-loadtest-10000-qualification |
| Datum (UTC) | 2026-12-29 |
| Basis-Revision | `aeff626f387fa9dc577f9f41cc4457329cdf2471` |

## Motivation und Problemstellung

Die acht Connector-TODO-Seiten enthalten alte Kandidatenangaben und inzwischen integrierte oder abgenommene Arbeiten. Die angeforderte fortlaufende Lastabnahme und ihr vollständiger Ausführungsbeweis sind veröffentlicht.

## Akzeptanzkriterien

Alle vier EN/DE-TODO-Paare auf exakte Release-Revisionen, je sechs bestandene 10000-Slot-/600-Sekunden-Profile, veröffentlichte Beleglinks und korrekten Erledigt-/Offen-Status bringen. Nicht ausgeführte Vergleichsmatrizen und kanonische Capability-Promotion offen lassen.

## Implementierungsentscheidung und Begründung

Reine Dokumentation: veraltete Wartungs-/Lastaussagen ersetzen, abgehakte Abnahmechecklisten ergänzen und die bereits belegte HAProxy-H2-Reparatur mit zwölf Fällen zu erledigter Arbeit verschieben. Offene Protokoll-/Konfigurations-/Funktionsaufgaben und Nachweisgrenzen erhalten. Keine Produkt-, Pin-, Workflow- oder Capability-Änderung.

## Geänderte Dateien

`connectors/{apache,nginx,haproxy,lighttpd}/TODO.md` und `TODO.de.md` sowie dieser EN/DE-Änderungsnachweis. Vollständige Rohbelege bleiben Release-Anhänge außerhalb des Quellbaums.

## Ausgeführte Befehle

Tatsächliche Hostlast: `/usr/bin/python3 /var/tmp/codex/modsecurity-master-01a2b82e/concurrency-10000-duration-v1/run-v2.py continuous1` — alle 24 vollständigen Profile bestanden. Unabhängige Nachzählung und Offlineprüfung mit `verify_receipts.py` bestanden. `git diff --check`, `make check-bilingual-docs`, `make check-doc-links` und `python3 ci/tools/new-change-record.py check` bestehen mit dem gepinnten Framework. Im ersten Prüfcheckout fehlen zunächst dessen Framework-Dateien; dieser Versuch bleibt als Voraussetzungsfehler erhalten. Der vervollständigte gepinnte Checkout besteht ohne Gateänderungen.

## Security-Auswirkung

Nur Korrektur des leserbezogenen Arbeitsstands; keine Änderung an Laufzeit-/Sicherheitskontrollen. Keine zusätzliche tiefgehende Sicherheitsanalyse ausgeführt. Vertrauliche Advisorys bleiben außerhalb dieser öffentlichen Dokumentationsänderung.

## Runtime-Evidence

[Release](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0); [Abnahme-JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json); [vollständiger Beweis](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz). Alle 24 Fenster bestanden: 5565209 korrekte Anfragen im Messfenster, 6061274 einschließlich Aufwärmen/Auslaufen, keine Fehler/unerwarteten 5xx/OOM/Workerwechsel. Jeder Slot schließt mindestens 15 Anfragen im Fenster ab. SHA256 des Archivs `d6df0d79616f798d7f7107123cc969f2259869da1b2c4090acf97bf4e8ae8136`.

## Bekannte Einschränkungen

Gutartige H1-GET-Last, absichtliche Backendverzögerung 10 Sekunden, gesendete/offene und Backendpopulationen separat beobachtet; vier Hosts gleichzeitig auf einem Host mit 16 CPUs. Kein entsprechender TLS-/H2-/H3-, Großbody-, Mischangriffs-, Höchstdurchsatz- oder üblicher Latenz-SLA-Nachweis. Gesamtgruppenlimits Apache6GiB, je anderem Host4GiB einschließlich Client/Backend.

## Verbleibende Risiken

Kanonische Nachweis-/Capability-Promotion, Vergleiche ohne Connector und historische 100/1000/5000-Zellen, breitere Protokoll-/Worker-/MPM-Matrizen sowie verbleibende Funktionen bleiben offen. Bestehende Leistungsgates mit 128 aktiven Transfers behalten ihren eigenen Umfang.

## Nicht ausgeführte Prüfungen mit Begründung

Für diese reine Dokumentationsfolgearbeit wurden kein neuer Produktbuild, Lastwiederholung, tiefgehende Sicherheitsanalyse oder Abhängigkeitsscan ausgeführt. Dokumentationsprüfungen bestanden; Hosted CI wird separat am aktuellen PR-Head dokumentiert.

## Finaler Diff- und Review-Status

Eigener Dokumentationsbranch ab aeff626f387fa9dc577f9f41cc4457329cdf2471. Begrenzter lokaler Diff und Dokumentationsprüfungen sind geprüft; Hosted Checks bleiben eine separate Anforderung am PR-Head. Keine Integration behauptet.
