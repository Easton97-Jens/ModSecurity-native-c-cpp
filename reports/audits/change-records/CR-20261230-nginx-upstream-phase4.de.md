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

Passender statischer Build mit NGINX 1.31.11 / libModSecurity 3.0.18 / OpenSSL 3.5.5 bestanden. 26 begrenzte H1/H2-Kontrollen und neun H3-Kontrollen mit Zertifikatsprüfung bestehen auf den tatsächlichen vier geänderten Produktdateien. Geprüft sind kleine statische/Proxy- sowie 300000-Byte-Antworten, Ausgabe vor EOS, aktiver Nachbar und Folgeanfrage derselben Verbindung ohne Retry, konfigurierte P1/P3-Fehlerseiten, natives Reject/ProcessPartial, MIME-Ausnahme und unvollständiger Upstream. Vier Framework-Regressionsmodule bestehen mit 62 Methoden; drei gezielte Quellverträge und der strenge Adoption-Prüfer bestehen. Konfigurationsgenerator und Prüfer bestehen; geändert werden nur NGINX-EN/DE-Referenzen und das vorhandene Inventar.

## Security-Auswirkung

Bewusste Kompatibilitätsänderung. Beide on/off-Formen der veralteten streaming_only-Direktive entfernen; nginx -t lehnt sie ab. Gesunde späte Regeln können gesendete Bytes nicht zurückholen. Native Body-Limit- und technische Fehler bleiben verpflichtend. Der neue Fehlerseitenwechsel aus Antwortphasen wurde zuerst im bestehenden vertraulichen Maintainerkanal gemeldet. Das Paket bleibt bis zur konkreten Veröffentlichungsfreigabe privat.

## Bekannte Einschränkungen

Keine Behauptung über NGINX-1.31.12-Äquivalenz, vollständige Upstream-Modulgleichheit, kanonische Promotion des aktuellen Heads, neue Zehnminuten-Lastabnahme, öffentliche CI, Merge oder neuen Release. Historische Release-/Lastbelege behalten ihre Identitäten. Unvollständige Upstream-Bodys erzeugen keine erfundene normale P4-Completion; Commons vorhandener strenger Abschluss kann fehlendes Phasen-EOS diagnostizieren. Die neue native Reihenfolge verändert Apache, HAProxy und lighttpd nicht.

## Verbleibende Risiken

Öffentliche CI und Review für den exakten Head fehlen noch. Historische grüne Checks qualifizieren dieses private Paket nicht. Die verbindlichen Auslieferungsgates bleiben bestehen.

## Nicht ausgeführte Prüfungen mit Begründung

Kein zusätzlicher tiefer Sicherheitsaudit, keine Erweiterung der historischen Matrix, keine fremde Hostkampagne und keine MRTS-Arbeit. Abschließende begrenzte Dokumentations-/Secrets-Prüfungen werden vor Veröffentlichung im fortgeführten privaten Review-Beleg festgehalten.

## Finaler Diff- und Review-Status

Lokaler privater Kandidat, beim Anlegen dieses Records noch nicht committed oder gepusht. Abschließende Diff-Prüfung, genaue Dateimanifeste und Quellenbelege bleiben separat erhalten. Kein öffentlicher PR oder Merge wird behauptet.

## Veröffentlichungsentscheidung

Private Maintainerprüfung. Dieser Record erlaubt keinen neuen öffentlichen Branch, keine Advisory-Veröffentlichung, keinen Merge und keinen Release. Der vorhandene öffentliche Release bleibt unverändert.

Der Maintainer hat am 2026-12-30 die Veröffentlichung dieses geprüften Pakets als getrennten Entwurfs-PR ausdrücklich freigegeben. Diese Freigabe erlaubt keinen Merge, keine Advisory-Veröffentlichung und keinen neuen Release. Zusätzliche Lastbelege werden getrennt gesammelt; spätere reine Ergebnisnachträge dürfen die geprüften Produktänderungen nicht erweitern.
