# Change Record: CR-20261229-native-evidence-load-comparison

**Sprache:** [English](CR-20261229-native-evidence-load-comparison.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261229-native-evidence-load-comparison |
| Datum (UTC) | 2026-12-29 |
| Basis-Revision | `9d3735800a0b4bb8289d46dacd67d5bd06f70407` |

## Motivation und Problemstellung

Der Eigentümer hat die Nachweislauf- und Lasttest-TODOs aller vier nativen Connectoren ausgewählt. Die alten Nachweisanleitungen nannten generische Kompatibilitätsrouten und schlugen Änderungen am auf Quellenverträge beschränkten Capability-Katalog vor. Diese Routen liefern die ausgewählte native H1-Abnahme nicht. Die bereits veröffentlichten Stabilitätsnachweise mit 10000 Slots ersetzen die historische Vergleichsmatrix nicht.

## Akzeptanzkriterien

Die gepflegten nativen H1-Routen und ihre Artefaktvalidatoren mit derselben Lauf-ID für alle vier Connectoren ausführen. Fehlerhafte oder blockierte Versuche erhalten. Die angeforderten Vergleichszellen nach Protokoll/Regeln/Parallelität/Antwortgröße/Workern ausführen und erhalten, ihre Einzelbelege prüfen, die beobachtete Ressourcenerholung dokumentieren und alle vier TODO-Sprachpaare anhand tatsächlicher Ergebnisse aktualisieren. Quellbasierte Capability-Deklarationen unverändert lassen; nur vollständig validierte Laufnachweise dürfen die getrennte Berichtssicht hochstufen.

## Implementierungsentscheidung und Begründung

Nur Dokumentation. Gepflegte native Ziele, explizite Laufidentitäten und Speicher-/Profilvoraussetzungen ersetzen veraltete generische Anleitungen. Ausgeführte Fehler, gültige Teilberichte und bestandene Profile bleiben getrennt. Die Vergleichsmessungen sind beendet (285/288 PASS); native Nachweis- und Erholungsbedingungen bleiben teilweise offen. Quellbasierte Capability-Kataloge bleiben unverändert.

## Geänderte Dateien

`connectors/{apache,nginx,haproxy,lighttpd}/TODO.md` und `TODO.de.md` sowie dieses EN/DE-Change-Record-Paar. Keine Änderung an Produkt, Pins, Workflows, Capability-Manifesten oder Framework.

## Ausgeführte Befehle

Alle vier Kompatibilitätsziele `make no-crs-baseline-<connector>` und die passenden `make evidence-check-<connector>` wurden tatsächlich mit `NO_CRS_RUN_ID=canonical-master038-v1` ausgeführt. Diese Sequenz ist unvollständig; drei Validatoren akzeptieren gültige Fehler-/Blockerberichte und belegen keinen Host-PASS. Anschließend wurden alle vier gepflegten nativen Ziele ausgeführt. Apache besteht 21/21 ausgewählte Fälle und die vollständige Artefaktprüfung. lighttpds Ziel und Prüfer enden mit Exit 0 und gültigem Teilbericht: 32 PASS, 136 NOT_EXECUTED, null FAIL/BLOCKED. Der ältere HAProxy-Parserfehler bleibt erhalten; der frische Masterlauf validiert 34 PASS/132 NOT_EXECUTED/zwei NOT_APPLICABLE ohne FAIL/BLOCKED; NGINX endet vor kanonischer Finalisierung mit Exit 2. Nicht vollständig belegte Fälle werden nicht hochgestuft. Der Vergleich mit 288 Zellen ist beendet: 285 PASS, drei nicht qualifiziert; acht kurze Aufbaukontrollen bleiben separat. Die vier bestehenden Linux-Dokumentationschecks (Diff, Sprachpaare, Links/Pfade und Change-Record-Vertrag) wurden für den Zehn-Dateien-Entwurf ausgeführt; die exakten Dateihashes und vollständigen Prüfergebnisse bleiben im privaten Prüfmanifest erhalten.

## Security-Auswirkung

Keine Änderung an Produkt oder Laufzeitkontrollen. Bestehende Validierung, Quellenautorität, Isolation, Antwortbyteprüfungen und Ressourcengrenzen bleiben wirksam. Keine zusätzliche tiefgehende Sicherheitsanalyse. Vertrauliche Advisorys bleiben außerhalb dieser öffentlichen Dokumentationsänderung.

## Runtime-Evidence

Native-Quelle `038077dc24774dbd3a331b83dddde1b851c18609`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. Die generischen Versuche bleiben unvollständig; native Ergebnisse behalten die obigen Unterscheidungen. Der getrennte Framework-Testparser-Fix liegt in [PR #342](https://github.com/Easton97-Jens/ModSecurity-test-Framework/pull/342), Head `07de1ba8e0b6a4598be895c82a043e1f886359bd`: 40 gezielte Methoden und alle gehosteten Checks bestehen; Die freigegebene Integration ist als `24a03c0ab1c7810ddeb93ff5536490212698f5c9` abgeschlossen; Native #18 ist regulär als `9d3735800a0b4bb8289d46dacd67d5bd06f70407` integriert; sein frischer HAProxy-Lauf samt Artefaktprüfung ist als Teilnachweis erfolgreich. Die Vergleichssammlung verwendet unveränderte eingefrorene Quellen. Die bereits veröffentlichten [v0.1.0-Nachweise](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0) behalten ihren ursprünglichen Umfang und ihre Prüfsummen.

## Bekannte Einschränkungen

Der Vergleich verwendet gutartige statische Last, H1/H2c, 100/1000/5000 Clientverbindungen und Bodys mit 1024/65536 Byte. Er belegt keinen TLS/H3-, Mischangriffs-, Höchstdurchsatz- oder Latenz-SLA-Lauf. Kurze Aufbaukontrollen sind keine Abnahme. Frühere Clientversionen und erfolglose Verbindungspopulationsmessungen bleiben getrennt; kein Fehler wird auf PASS umgestuft.

## Verbleibende Risiken

Die Messmatrix ist vollständig ausgeführt, aber nicht vollständig bestanden. Offene native Nachweise, Einordnung der drei nicht qualifizierten Zellen, Bewertung der Ressourcenerholung und abschließende TODO-Erledigung stehen aus. Das geprüfte Vergleichspaket ist nach Maintainerfreigabe veröffentlicht. Kanonische Nachweise weiterer Protokolle, Audit/Reload und Funktionsrückstand bleiben getrennte Arbeit.

## Nicht ausgeführte Prüfungen mit Begründung

Die gehostete CI für diesen Dokumentations-PR steht zum Vorbereitungszeitpunkt noch aus; die Integration ist erst nach allen erfolgreichen erforderlichen Checks freigegeben. Die reinen Dokumentationsänderungen benötigen keinen breiten erneuten Standardlauf oder zusätzlichen tiefen Sicherheitsscan. Die bereits integrierten Framework-/Pin-PRs und ihre aktuellen Nachweise bleiben separate Lieferung.

## Finaler Diff- und Review-Status

Dokumentationsaufgabe auf Basis `9d3735800a0b4bb8289d46dacd67d5bd06f70407`. Der Maintainer hat Veröffentlichung und reguläre Integration nach grüner CI freigegeben. Anleitungskorrekturen und tatsächliche Vergleichsergebnisse sind eingearbeitet; offene Abnahmebedingungen bleiben ausdrücklich offen. Sechs zusätzliche Release-Dateien sind veröffentlicht und anhand ihrer GitHub-SHA-256-Prüfsummen geprüft; die 14 bisherigen Dateien und der Release-Tag bleiben unverändert.

## Ergebnisfortschreibung 2026-12-30 UTC

Alle 288 geplanten Zellen wurden ausgeführt: Apache 108/108, NGINX 70/72, HAProxy 36/36 und lighttpd 71/72 PASS. Insgesamt 17340982 Messfenster-Belege sind unabhängig nachgezählt. Drei Zellen bleiben nicht qualifiziert, die ursprünglichen Fehler bleiben erhalten. Die vollständige Rückkehr von Speicher und Deskriptoren auf den Ausgangswert ist nicht belegt; das geprüfte Paket ist veröffentlicht, die endgültige TODO-Erledigung steht weiter aus.

Framework #342 ist als `24a03c0ab1c7810ddeb93ff5536490212698f5c9` integriert. Der offizielle Updater 52681851141 besteht; Native-Pin-PR #18 ist bei Head `f63db5806741346f8fddac37b27408576deab66d` vollständig grün/vorgesehen übersprungen und wurde anschließend regulär integriert. Frischer Master-Teilbericht: 34 PASS, 132 NOT_EXECUTED, zwei NOT_APPLICABLE; null FAIL/BLOCKED, keine vollständige Produktionsfreigabe.

Alle 20 nativen Master-Checks (18 erfolgreich, zwei vorgesehen übersprungen) und das exakte Sonar-Quality-Gate 52689515529 bestehen für `9d3735800a0b4bb8289d46dacd67d5bd06f70407`. Der geprüfte Vergleichsbericht und die bereinigten Belege sind nach ausdrücklicher Maintainerfreigabe veröffentlicht; keine vollständige neue Produktionsfreigabe.

## Veröffentlichtes Vergleichspaket

[Report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.de.md) · [JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.json) · [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.csv) · [Evidence](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE-EVIDENCE.tar.gz) · [SHA-256](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-COMPARISON-288).

Der erste gehostete HAProxy-Strukturcheck erforderte die ausgeschriebene Statusform `NOT EXECUTED`. Die TODO erklärt jetzt ihre Gleichbedeutung mit dem kanonischen Wert `NOT_EXECUTED`; kein Fall wird hochgestuft und kein Workflow geändert. Die deutschen Wartungszusammenfassungen stimmen nun mit dem ausgeführten Vergleich ihrer englischen Begleiter überein.

Der anschließende No-CRS-Dokumentationscheck erforderte zusätzlich explizite historische Kompatibilitätsziele und Grenzen für quellbasierte/nicht ausgeführte Status. Diese sind als Historie und Definitionen dokumentiert, ohne veraltete Anweisungen wiederherzustellen oder Ergebnisse zu ändern.
