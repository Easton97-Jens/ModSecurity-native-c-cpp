# Änderungsnachweis: CR-20261229-native-todo-phase4-observations

**Sprache:** [English](CR-20261229-native-todo-phase4-observations.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261229-native-todo-phase4-observations |
| Datum (UTC) | 2026-12-29 |
| Basis-Revision | `07c5dbeebc490176530cf6f9dde325ed1bd1cf21` |

## Motivation und Problemstellung

Die TODO-Prüfung reproduzierte einen fehlenden strukturierten gesunden
Phase-4-Snapshot in der nativen HTX-H2-Kampagne. Native Verarbeitung und
harmlose Regelprotokollierung liefen, aber kein vollständiger Common-P4-Beleg entstand.

## Akzeptanzkriterien

Die echte native RuleMessage-Liste und inspizierte Bodylänge nach gesundem
vollständigem Allow-Lebenszyklus verwenden. Frühere Phasen und nolog-Treffer
ausschließen. Unvollständige, nicht unterstützte oder übergroße Beobachtungen
dürfen keinen Abschluss behaupten. Sinkfehler, Erstursache, echtes EOS und
bisherige Policy-/Cleanupregeln behalten.

## Implementierungsentscheidung und Begründung

Die Grenze geloggter Meldungen unmittelbar vor nativem P4 erfassen. Ein begrenzter
Snapshot kopiert erst nach stabilen Zählern und vollständiger Common-FSM nur
danach hinzugefügte native IDs. Der tatsächliche native Getter liefert die
gespeicherte Bodylänge. Geordnete rule_match-Datensätze und genau einen Abschluss
unter dem bisherigen Sinklock ausgeben. Fehlende optionale APIs und inkonsistente
oder übergroße Listen ergeben observation_incomplete. Keine Hostaktion ableiten.

Bei leerer nativer Trefferliste laufen stream-eigene Snapshotvorbereitung und
reine Common-JSON-Formatierung vor dem gemeinsamen Dateimutex. Physisches
Schreiben und Flush, Sticky-Fehlerzulassung und zusammenhängende Mehrregelgruppen
bleiben gesperrt. Der gesperrte Pfad prüft den Sinkzustand direkt; er darf keinen
Helper aufrufen, der denselben Mutex erneut sperrt. Ein konkurrierender früherer
IO-Fehler hat Vorrang vor einem späteren lokalen Vorbereitungsfehler.

Gesunde P2-Einträge verwenden denselben Vorbereitungspfad mit lokalem Fehler.
Native Getter und reine Formatierung laufen außerhalb des gemeinsamen Mutex;
Zuordnung, Serialisierung, physisches Schreiben/Flush und Sticky-Zulassung
bleiben verpflichtend. Ein konkurrierender Sinkfehler hat Vorrang vor einem
späteren lokalen Vorbereitungsfehler. Disruptive und technische Events behalten
ihren bisherigen gesperrten Formatierungspfad.

## Geänderte Dateien

HAProxy-Binding-C/Header und HTX-Filter; acht gepaarte Connector-TODO-Dokumente;
dieses Änderungsnachweispaar. Framework-Fixtures und Belege bleiben eine separate
Änderung. Framework-/MRTS-Pins, Workflows und Capability-Flags bleiben gleich.

## Ausgeführte Befehle

Den quellgebundenen Framework-Build `prepare-haproxy-h2-test-build.py`, die
gezielte Kampagne `haproxy_h2_acceptance.py` und ausdrückliche On-Demand-
Unittestmodule für native P4-Snapshots, physische Events und Hostcaller ausführen.

Der frische quellgebundene HTX-Build bestand. Sechs echte Engine-Snapshotmethoden
bestanden, einschließlich früherer Phasen/nolog, MIME-Ausschluss, ProcessPartial,
nativem Deny, ungültigem Zustand, fehlender API und fehlerhaften Getterbeobachtungen.
Kontrollierte Writertests bestanden mit Sanitizern, physischen Sinkfehlern,
parallelen Gruppen und Auslassungsmutationen. Zwei gezielte H2-Fälle bestanden;
die Bundleerstellung wies schmutzige Quellen korrekt ab. Finale Commitpaar-H2-
Belege und betroffene HAProxy-Last-/Stabilitätsqualifikation bleiben erforderlich.

## Security-Auswirkung

Dieser zusätzliche private Folgepatch ist vom bereits freigegebenen v14-Paket
getrennt. Er bleibt bis zur Maintainerprüfung und Freigabe unveröffentlicht.
Geloggte RuleMessages zählen nicht sämtliche stillen Regeltreffer auf.

## Runtime-Evidence

TODO-Seiten unterscheiden historische v14-Belege von diesem neuen unqualifizierten
Beobachtungskandidaten. Quellidentitäten, Fehlversuche und finale Belege bleiben
getrennt erhalten; die ursprüngliche Advisory bleibt privat.

## Bekannte Einschränkungen

Keine Produktionsreife, beobachtete Parallelität 10000 oder abgeschlossene
lighttpd-Qualifikation wird behauptet. Die optionale Snapshotgrenze begrenzt
Loggingarbeit, ohne native Inspektions- oder Lieferlimits zu verändern.

## Verbleibende Risiken

Neue Beobachtungsschreibvorgänge benötigen aktuelle HAProxy-Durchsatz- und
Stabilitätsbelege; frühere v14-Ergebnisse qualifizieren diese Produktquellen nicht.

## Nicht ausgeführte Prüfungen mit Begründung

Finale saubere Commitpaar-H2-Belege folgen privaten Commits. Gehostete CI und
Masterübernahme benötigen Veröffentlichungs-/Integrationsfreigabe. lighttpd
bleibt wegen fehlender Non-root-UID-Zuordnung auf dem freigegebenen Host blockiert.

Das erste committete Snapshotpaar bestand zwölf vollständige H2-Fälle und den
Standard-Quick-Check. Mit optionalem Common-Sink scheiterte sein erster No-CRS-
Leistungslauf mit sechzehn Threads an P95 (66,21 ms; Limit 50 ms), trotz 3448 RPS
ohne falsche Antworten oder OOM. Acht Threads waren schlechter (81,63/123,13 ms
P95/P99). Beide Fehler bleiben erhalten. Das folgende lokale Sperrzeitexperiment
blockierte zuerst an einer rekursiven Sperrprüfung; es wurde vor Veröffentlichung
gestoppt und korrigiert. Sieben korrigierte Writer-/Sanitizer-/Mutationsmethoden
bestanden. Danach liefen quellgebundene Prüfungen auf d9d0fb0 / f938ae3:
Zwölf H2-Fälle und sauberes Bundle, acht gepflegte Held-Response-Fälle,
37 Request-Spool-Fälle und sechs H3-Kontrollen bestanden. CRS-Leistung bestand.
No-CRS blieb an P95 rot (61,828 ms; Limit 50), trotz 3763 RPS, 112976 korrekten
Transfers und vollständigen P4-Beobachtungen ohne Verlust. Acht Writer-/Sanitizer-/
Mutationsmethoden bestanden nach zusätzlicher Verlagerung der gesunden
P2-Vorbereitung vor den Lock. Das anschließende saubere Laufzeitpaar bf7ceca /
25cb3b6 bestand frische H2- und produktive QUIC-Builds, alle zwölf H2-Fälle samt
sauberem Bundle, acht Held-Response-, 37 Request-Spool- und sechs H3-Kontrollen.
Mit tatsächlichem Common-Sink bestanden No-CRS mit acht und CRS PL1 mit sechzehn
Threads beide Dreißigsekunden-Leistungsgates bei 128 aktiven Transfers.
Die Gegenkonfigurationen No-CRS16 und CRS8 bleiben als Fehlversuche erhalten.

Alle sechs anschließenden zehnminütigen HAProxy-Profile bestanden bei mindestens
100 RPS: 363600 Anfragen ohne unerwartete Antwort-/Übertragungsfehler, OOM oder
Worker-Verlust. Tatsächlich maximal 41 gleichzeitige Anfragen im Dauerlauf;
10000 bleibt eine erlaubte Obergrenze, kein Messwert. Ein separater Standard-
Quick-Check bestand 66 Ausführungen / 100 Fälle mit zusätzlicher uncommitteter
Framework-Fixture-/Checkerwartung. Er ist kein sauberer25cb3b6-Quick-Check-Beleg.
Laufzeitbelege bleiben an die exakten drei Implementierungsblobs bei bf7ceca
gebunden; spätere Dokumentationsänderungen benennen alte Läufe nicht um.

## Finaler Diff- und Review-Status

Die frühere native Umsetzung und API-Semantik wurden unabhängig gelesen. Der
spätere P2-Vorbereitungsdelta hat gezielte Writer-, Sanitizer-, Mutations- und
quellgebundene Laufzeitbelege; eine unabhängige Prüfung dieses späteren Deltas
wird nicht behauptet. Weitere Framework-Writer-/Extraktorkontrollen werden vor
Lieferung separat geprüft. Keine Merge- oder Veröffentlichungsfreigabe ist eingeschlossen.

## Veröffentlichungsentscheidung

Nach vertraulicher Prüfung des konkreten 13-Dateien-Native- und 25-Dateien-
Framework-Pakets gab der Maintainer am2026-12-29 die Veröffentlichung als
getrennte PRs ausdrücklich frei. Die Advisory bleibt privat. Aktuelle offizielle
Pins werden über den bereits integrierten Updater-PR übernommen; keine manuelle
Pinänderung. Diese Lieferfreigabe erlaubt weder Folgepatch-Merge noch Produktionsrelease.
