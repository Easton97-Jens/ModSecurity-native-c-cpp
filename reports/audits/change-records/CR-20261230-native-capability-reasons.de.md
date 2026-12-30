# Change Record: CR-20261230-native-capability-reasons

**Sprache:** [English](CR-20261230-native-capability-reasons.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261230-native-capability-reasons |
| Datum (UTC) | 2026-12-30 |
| Basis-Revision | `d852267554df9f16052d4ecfc582180665fbe090` |

Capability-Begründungen für lighttpd und HAProxy korrigieren.

## Motivation und Problemstellung

lighttpd-TODO 3 behauptet fälschlich response_body_mode=none als Voraussetzung und das Fehlen eines dekodierten modernen Protokoll-Entity-Hooks. Andere Einträge verwechseln Quellimplementierung und kanonische Promotion. HAProxy-TODO 7 beschreibt weiterhin einen veralteten experimentellen Antwort-Stichprobenzweig.

## Betroffene Komponenten und Sicherheitsgrenzen

Zwei native Capability-Manifeste, vier Connector-TODO-Seiten und dieses gepaarte Record. Keine Produkt-, Workflow-, Framework-/MRTS-Pin- oder Ruleset-Änderung.

## Akzeptanzkriterien

Ausgewähltes Verhalten und aktuelle Quellen abgleichen, legitime Kontrollen und Nachweisklassen erhalten, andere Hosts sowie Repository-Grenzen schützen und beide Dokumentationssprachen samt generierten Dateien aktuell halten. Keine Runtime-Promotion ohne den tatsächlich passenden aktuellen Lauf.

## Implementierungsentscheidung und Begründung

Akzeptiertes none/streaming und abgelehntes vollständiges BUFFERED für Antworten dokumentieren. Inkrementellen Request-Eingang von einer abgeschlossenen vorbeugenden P2-Entscheidung trennen. Native Request-Limits und MIME-Scope als implemented_not_asserted einordnen, ohne verified zu setzen. Fehlende protokollspezifische First-Byte-/No-Full-Buffer-Beweise negativ belassen, den vorhandenen H2-Entity-Hook aber benennen. HAProxy-Stichprobenbegründung durch native Engine-MIME-Eigentümerschaft und genaue begrenzte Nachweisklasse ersetzen.

## Geänderte Dateien

HAProxy- und lighttpd-TODO-EN/DE-Paare und ihre Quellmanifeste. Die abgeschlossene Korrektur bleibt von fehlenden kanonischen Protokollnachweisen getrennt.

## Ausgeführte Befehle

Vorhandenen unveränderten lighttpd-Namespace-Launcher mit expliziter eigener Ablage verwenden. Begrenzte MIME-/P2-/First-Byte- und Konfigurationsprüfer gegen die verifizierten bestehenden Binärdateien ausführen. Anschließend connector_capabilities.py check sowie die Dokumentationsprüfer auf den Metadatenstand anwenden. Aufrufe und tatsächliche Ergebnisse bleiben im privaten Review-Beleg.

## Runtime-Evidence

18 begrenzte Kontrollen bestehen in der unveränderten unprivilegierten User-/Mount-/PID-Namespace-Kette mit leeren Capability-Sets und NoNewPrivs. Dazu gehören zwölf ausgewählte/ausgenommene MIME- und gesunde H1-Kontrollen beider Hosts, zwei lighttpd-Modus-Ladeprüfungen, native P2-Limits bei 63/64/65 Bytes mit exaktem Backend-Zulauf und eine exakte 83040-Byte-Antwort mit 81920-Byte-Präfix vor Backend-EOS. Versionen: lighttpd 1.4.85 und libModSecurity 3.0.18. Verifizierte Binärhashes und 131 unveränderliche Quelleingaben binden bestehende qualifizierte Builds an die ausgewählten nativen Produktquellen. Das ist weder ein Neubau noch eine Umetikettierung ihrer ursprünglichen Revisionen.

## Security-Auswirkung

Nur Metadatenkorrektur. H1-Clientstatus und native HAProxy-Regelabsicht bleiben getrennte Beobachtungen; fehlende Hostaktionskorrelation wird nicht erfunden. Das bestehende aufgabenspezifische AppArmor-Profil wird nur während der genehmigten Namespace-Prozesskette geladen und danach entfernt. Globale Beschränkungen bleiben aktiv. Keine neue Scanner-/Secrets-Vorgabe im Repository.

## Bekannte Einschränkungen

Keine kanonischen Runtime-Flags, H2/H3-MIME-Aussagen oder neue Last-/Produktionsabnahme promotet. SecResponseBodyMimeTypesClear liegt außerhalb des qualifizierten MIME-Profils; frühere erfolglose Konfigurations-/Auswahlversuche bleiben privat und unqualifiziert. Breitere Last-/Recovery-TODOs bleiben offen.

## Verbleibende Risiken

Öffentliche CI und Review für den exakten Head fehlen noch. Historische grüne Checks qualifizieren dieses private Paket nicht. Die verbindlichen Auslieferungsgates bleiben bestehen.

## Nicht ausgeführte Prüfungen mit Begründung

Kein zusätzlicher tiefer Sicherheitsaudit, keine Erweiterung der historischen Matrix, keine fremde Hostkampagne und keine MRTS-Arbeit. Abschließende begrenzte Dokumentations-/Secrets-Prüfungen werden vor Veröffentlichung im fortgeführten privaten Review-Beleg festgehalten.

## Finaler Diff- und Review-Status

Lokaler privater Kandidat, beim Anlegen dieses Records noch nicht committed oder gepusht. Abschließende Diff-Prüfung, genaue Dateimanifeste und Quellenbelege bleiben separat erhalten. Kein öffentlicher PR oder Merge wird behauptet.

## Veröffentlichungsentscheidung

Private Maintainerprüfung. Dieser Record erlaubt keinen neuen öffentlichen Branch, keine Advisory-Veröffentlichung, keinen Merge und keinen Release. Der vorhandene öffentliche Release bleibt unverändert.

Der Maintainer hat am 2026-12-30 die Veröffentlichung dieses geprüften Pakets als getrennten Entwurfs-PR ausdrücklich freigegeben. Diese Freigabe erlaubt keinen Merge, keine Advisory-Veröffentlichung und keinen neuen Release. Zusätzliche Lastbelege werden getrennt gesammelt; spätere reine Ergebnisnachträge dürfen die geprüften Produktänderungen nicht erweitern.
