# Change Record: CR-20261230-nginx-upstream-phase4

**Sprache:** [English](CR-20261230-nginx-upstream-phase4.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261230-nginx-upstream-phase4 |
| Datum (UTC) | 2026-12-30 |
| Basis-Revision | `d852267554df9f16052d4ecfc582180665fbe090` |

Native NGINX-Reihenfolge für Phase 4 und Fehlerseiten-Kontextübergabe.

## Motivation und Problemstellung

Der Eigentümer wählt das Verhalten der Upstream-PRs #464–#466: keine zusätzliche 64-KiB-Rückhaltung, nativer Off-Pfad, Protokollierung gesunder später Regeln in Safe und Strict-Abbruch nur des betroffenen H2/H3-Streams. Bisherige Rückhaltung, physischer Held-Strict-Abbruch und ersatzweises EOS nach Content-Length widersprechen dieser Auswahl. Ein reproduzierter error_page-Kontextwechsel nach Antwortphasen lieferte zudem 400 statt der konfigurierten 403.

## Betroffene Komponenten und Sicherheitsgrenzen

Native NGINX-Header-/Body-Reihenfolge, Anfragekontext und gepaarte Dokumentation. Framework-Fixtures bleiben eine eigene Änderung; Framework-/MRTS-Pins bleiben unverändert.

## Akzeptanzkriterien

Ausgewähltes Verhalten und aktuelle Quellen abgleichen, legitime Kontrollen und Nachweisklassen erhalten, andere Hosts sowie Repository-Grenzen schützen und beide Dokumentationssprachen samt generierten Dateien aktuell halten. Keine Runtime-Promotion ohne den tatsächlich passenden aktuellen Lauf.

## Implementierungsentscheidung und Begründung

NGINX-Hold-Speicher, Header-Freigabepfade und modsecurity_phase4_streaming_only entfernen. Native Endpuffer definieren EOS. Vor Headerfreigabe bleiben nativer Status/Redirect samt Finalisierung und native Reject-/Engine-Fehler erhalten. Eine gültige späte Off-Intervention ist kein ungültiges Engine-Ergebnis. Nach Filterfehler nicht weiter upstream cachen. Die vorhandene genaue Ziel-/Status-/Request-Eigentumsprüfung für Fehlerseiten um gesunde P3/P4-Ursprünge erweitern; technische Fehler und fremde Subrequests weiter ablehnen. Streambezogene Hostaktionen getrennt benennen. Ein Abbruch setzt visible_http_status=0, weil gepufferte Header den tatsächlich empfangenen Clientstatus nicht beweisen.

## Geänderte Dateien

README-Paar, NGINX-README-Paar, phase4-response-result-Paar, protocol-parity-Paar, capabilities.json, generiertes NGINX-configuration-reference-Paar und vorhandenes Inventar. Ergänzt sind SOURCE_MAP.json mit eingefrorenen Verhaltensreferenzen und das NGINX-TODO-Paar. Historische Ergebnisse behalten ihre Revisionen.

## Ausgeführte Befehle

Vorhandene quellgebundene NGINX-configure/make-Einstiege, tatsächliche C-unittest-Fixtures, check-nginx-common-adoption.py, generate-connector-config-reference.py samt Prüfer und update-test-archive.py samt Check verwenden, soweit für den Scope zutreffend. Hostprüfer nutzen den vorhandenen Execution-Context-/Namespace-Preflight und eigene Loopback-Dienste. Vollständige Aufrufe, unveränderliche Quellen-/Binärdigests und Fehlläufe bleiben in privaten Laufbelegen. Die Liste beschreibt ausgeführte Operationen, nicht die Anwendung jedes Tools auf jeden Scope.

## Runtime-Evidence

Reiner Ergebnisnachtrag: Alle sechs neuen H1-Profile mit jeweils 600 Sekunden und 10000 erneuerten Slots bestehen, Safe/Strict/Off ohne und mit CRS 4.30.0 PL1. Unabhängig nachgezählt: 2095707 korrekte Messfenster-Antworten, 2247925 mit Anlauf/Ablauf; keine Anfragefehler, unerwarteten 5xx, OOM oder Workerwechsel. Allow-/P1-/P4-/CRS-Vor-/Nachkontrollen bestehen, eigene Testgruppen sind entfernt. Höchster Peak für Proxy, Client und Backend zusammen: 4014780416 Bytes unter der 4-GiB-Grenze. Acht Worker ohne, sechzehn mit CRS; kleine eindeutige Bodys und absichtliche zehnsekündige Backendverzögerung, keine Latenz-SLA oder TLS-/H2-/H3-Lastabnahme. [Öffentlicher vollständiger Beweis, EN/DE-Berichte, Prüfer und SHA-256-Prüfsummen](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/23#issuecomment-8227577076).

Tatsächliche Laufbasen bleiben Native `d852267554df9f16052d4ecfc582180665fbe090` und Framework `447c30be2f1371f5efd098aa299985142881ab1e` mit geprüften Kandidatenänderungen. Die Quellenbindung umfasst 154 Native-Common-/NGINX- und 1742 Framework-Dateien einschließlich tatsächlicher Git-Linkziele auf die öffentlichen Heads `61362a4f4a2ad17c9aeb489979cc136664a59bbc` und `cfd3ba982dabe02cd67b6a6a11b76538c1ebcccf`. Der Lauf wird nicht als sauberer öffentlicher Commit umetikettiert. Vollständige Bytevergleiche stammen vom gebundenen Lastprüfer; der Offlineprüfer zählt erhaltene Ergebnisse nach, keine unabhängig aufgezeichneten Pakete. Drei absichtlich im Speicher verfälschte Gegenkontrollen wurden abgelehnt. Frühere Fehlversuche und Abbrüche behalten ihren tatsächlichen Status.

Passender statischer Build mit NGINX 1.31.11 / libModSecurity 3.0.18 / OpenSSL 3.5.5 bestanden. 26 begrenzte H1/H2-Kontrollen und neun H3-Kontrollen mit Zertifikatsprüfung bestehen auf den tatsächlichen vier geänderten Produktdateien. Geprüft sind kleine statische/Proxy- sowie 300000-Byte-Antworten, Ausgabe vor EOS, aktiver Nachbar und Folgeanfrage derselben Verbindung ohne Retry, konfigurierte P1/P3-Fehlerseiten, natives Reject/ProcessPartial, MIME-Ausnahme und unvollständiger Upstream. Vier Framework-Regressionsmodule bestehen mit 62 Methoden; drei gezielte Quellverträge und der strenge Adoption-Prüfer bestehen. Konfigurationsgenerator und Prüfer bestehen; geändert werden nur NGINX-EN/DE-Referenzen und das vorhandene Inventar.

## Security-Auswirkung

Bewusste Kompatibilitätsänderung. Beide on/off-Formen der veralteten streaming_only-Direktive entfernen; nginx -t lehnt sie ab. Gesunde späte Regeln können gesendete Bytes nicht zurückholen. Native Body-Limit- und technische Fehler bleiben verpflichtend. Der neue Fehlerseitenwechsel aus Antwortphasen wurde zuerst im bestehenden vertraulichen Maintainerkanal gemeldet. Das Paket bleibt bis zur konkreten Veröffentlichungsfreigabe privat.

## Bekannte Einschränkungen

Keine Behauptung über NGINX-1.31.12-Äquivalenz, vollständige Upstream-Modulgleichheit, kanonische Promotion des aktuellen Heads, finale grüne Native-CI, Native-Merge oder neuen Release. Die sechs neuen Kandidaten-Lastprofile gelten nur im oben genannten Umfang als bestanden. Historische Release-/Lastbelege behalten ihre Identitäten. Unvollständige Upstream-Bodys erzeugen keine erfundene normale P4-Completion; Commons vorhandener strenger Abschluss kann fehlendes Phasen-EOS diagnostizieren. Die neue native Reihenfolge verändert Apache, HAProxy und lighttpd nicht.

## Verbleibende Risiken

Native-PR #23 ist öffentlich; die erste CI verwendet noch den alten Framework-Pin und muss nach offizieller Übernahme erneut laufen. Framework-PR #3 wurde getrennt freigegeben und per Squash als `6bd0af99f06f2b133ed86ecbc6ad03f65bf2691e` mit demselben Baum wie der geprüfte Framework-Head integriert. Native-Pins, finale aktuelle Head-CI und kanonischer Folgelauf bleiben eigene Gates. Historische grüne Checks ersetzen sie nicht.

## Nicht ausgeführte Prüfungen mit Begründung

Kein zusätzlicher tiefer Sicherheitsaudit, keine Erweiterung der historischen Matrix, keine fremde Hostkampagne und keine MRTS-Arbeit. Abschließende begrenzte Dokumentations-/Secrets-Prüfungen werden vor Veröffentlichung im fortgeführten privaten Review-Beleg festgehalten.

## Finaler Diff- und Review-Status

Das geprüfte Native-Paket mit 21 Dateien ist als Entwurfs-PR #23 am Head `61362a4f4a2ad17c9aeb489979cc136664a59bbc` veröffentlicht. Dieser Nachtrag ändert nur sechs Dokumentationsdateien; die vier geprüften C-/Headerdateien bleiben unverändert. Abschließende Diff-Prüfung, genaue Manifeste und ursprüngliche Laufbelege bleiben verfügbar. Kein Native-Merge wird behauptet.

## Veröffentlichungsentscheidung

Private Maintainerprüfung. Dieser Record erlaubt keinen neuen öffentlichen Branch, keine Advisory-Veröffentlichung, keinen Merge und keinen Release. Der vorhandene öffentliche Release bleibt unverändert.

Der Maintainer hat am 2026-12-30 die Veröffentlichung dieses geprüften Pakets als getrennten Entwurfs-PR ausdrücklich freigegeben. Diese Freigabe erlaubt keinen Merge, keine Advisory-Veröffentlichung und keinen neuen Release. Zusätzliche Lastbelege werden getrennt gesammelt; spätere reine Ergebnisnachträge dürfen die geprüften Produktänderungen nicht erweitern.
