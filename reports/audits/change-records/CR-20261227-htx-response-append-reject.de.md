# Privates Follow-up für HTX-Response-Append-Reject

**Sprache:** [English](CR-20261227-htx-response-append-reject.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261227-htx-response-append-reject |
| Datum (UTC) | 2026-12-27 |
| Basis-Revision | bd8f79e8fe5cdceb44654b3f4eac6ece2f6f1ae8 |
| Aufgezeichnete Code-Revision | 8fc33cdefd7c1fd887740d1730b2543465a316cb |
| Status | PRIVATE / UNPUBLISHED |

Die aufgezeichnete Code-Revision existiert nur in lokaler privater Historie.
Der aktuelle Kandidat enthält außerdem die unten beschriebene Änderung der
Runtime-Smoke-Recipe. Die Maintainerfreigabe zur Veröffentlichung steht aus.

## Motivation und Problemstellung

Die private native HTX-Abnahme zeigte, dass ein erfolgreicher Response-Body-Append
bereits eine native Reject-Entscheidung tragen konnte. Der Adapter hielt diese
Entscheidung bis EOS zurück und ließ den betroffenen HTX-Abschnitt weiterlaufen.
Der anschließende terminale Abbruch belegte die erforderliche Durchsetzung des
Response-Limits nicht.

Die Korrektur wendet die bestehende Postcommit-Fehleraktion an der Append-Grenze
an und erhält ihre transaktionsgebundene native Diagnose. Dieser Record ist
vertraulich; Quelldiskussion und Nachweise bleiben im privaten Review.

## Akzeptanzkriterien

- Die betroffene bereits committed Response vor Weitergabe eines Abschnitts mit
  validiertem nativem Response-Body-Limit-Reject stoppen.
- Precommit-Behandlung gehaltener Antworten, Request-Verhalten, ProcessPartial,
  MIME-Auswahl und gewöhnliche Safe-Regelsemantik erhalten.
- Native Limitursache erhalten und für die frühe Postcommit-Aktion dieselbe
  native Fehlerdiagnose wie im bestehenden EOS-Pfad verwenden.
- Bestehenden Framework-Wireprüfer unverändert lassen.
- Die fünf P4-Kontrollen über die bestehende native HTX-Runtime-Smoke-Recipe
  ausführen, ohne das automatische aktive Inventar zu erweitern.
- Privaten Review erhalten und diese Ergebnisse von kanonischer Promotion,
  gehosteter CI und Releasefreigabe trennen.

## Implementierungsentscheidung und Begründung

Der Response-Append-Helfer prüft die zurückgegebene native Entscheidung nach
einem erfolgreichen Binding-Aufruf. Ein typisierter Body-Limit-Reject auf einer
bereits committed Response erreicht den bestehenden Postcommit-Abbruchpfad,
bevor der Callback die Weitergabe erlaubt. Die Prüfung bleibt auf diesen
Response-Pfad begrenzt; gehaltene Antworten behalten ihre Precommit-Grenze.

Der frühe native Reject verwendet dieselbe transaktionsgebundene native
Fehlerstufe wie der bestehende EOS-Fehlerpfad. Seine Common-Entscheidung bleibt
eine Body-Limit-Beobachtung vor EOS. Dieser Entscheidungsrecord erfindet kein
unbeobachtetes Wire-Ergebnis.

Die bestehende native HTX-Runtime-Smoke-Recipe in `connectors/haproxy/Makefile`
setzt jetzt `HAPROXY_HTX_P4_MODE_PROBES=1`. Damit gehören die fünf vorhandenen
P4-Kontrollen zu dieser expliziten Recipe. Framework-Prüfer und Erwartungen
bleiben unverändert.

## Geänderte Dateien

Produkt- und Record-Umfang:

- `connectors/haproxy/htx-overlay/haproxy_modsecurity_htx_filter.c`.
- `connectors/haproxy/Makefile`.
- `reports/audits/change-records/CR-20261227-htx-response-append-reject.md`
  und sein deutsches Gegenstück.
- `reports/audits/change-records/README.md` und `README.de.md`.

Der private Regressionserzeuger im Arbeitsbereich ist
`evidence/test_htx_response_append_reject.py`. Er extrahiert Produktions-C-Funktionen
und kompiliert eine Callback-Fixture mit kontrollierten Binding- und Hostgrenzen.
Er ist keine Ergänzung des Produkt- oder Framework-Inventars.

## Ausgeführte Befehle

Die folgenden Ergebnisse wurden vom Hauptagenten gemeldet. Unbekannte
Befehlsargumente und private Rohlogs werden hier nicht rekonstruiert.

| Gemeldete Prüfung | Ergebnis | Umfang |
| --- | --- | --- |
| Kompilierte Callback-Regressionen | 7 PASS | Vor dem Fix scheiterte genau die Reject-Regression |
| Nativer Overlay-Build | PASS | SDK 3.0.18 und HAProxy 3.2.28 |
| Framework-HTX-Helpertests | 39 PASS | Bestehende Helpervalidierung |
| Private Wire-v3-P4-Kontrollen | Alle 5 PASS | Echter nativer H1-Host; Framework-Prüfer unverändert |
| Bestehende native Basisfälle | Alle 9 PASS | Dieselbe private Abnahmekampagne |

Die Callback-Fixture prüft sofortigen Abbruch und Weitergabeerlaubnis. Der
getrennte Wire-Lauf liefert die Clientbeobachtung. Die neuen Record- und
Indexänderungen benötigen noch ihren eigenen Scan und Dokumentationsprüfungen
durch den Hauptagenten.

## Security-Auswirkung

Die bereits committed Response beachtet den nativen Reject vor Freigabe des
betroffenen Abschnitts. Typisierte native Ursache und bestehende Postcommit-Aktion
bleiben derselben Transaktion zugeordnet. Die Korrektur macht aus gewöhnlichen
Safe-Regelabstufungen, MIME-Ausnahmen oder ProcessPartial keine allgemeinen
Auslieferungslimits.

Die mögliche Sicherheitsrelevanz hält Änderung und Review vertraulich.
Dieser Record autorisiert weder öffentlichen Branch noch Pull Request,
Kommentar, Artefakt oder Release. Veröffentlichung benötigt eine getrennte
Maintainerentscheidung.

## Runtime-Evidence

Der Hauptagent meldet folgende private Wire-v3-Beobachtungen:

| P4-Kontrolle | Empfangene Entity-Bytes | Terminales Ergebnis |
| --- | --- | --- |
| Native Reject, Limit 70.032, vollständige Fixture 70.044 | 70.017 | Unvollständig; transaktionsgebundene Postcommit-Fehleraktion verifiziert |
| Strict | 70.017 | Unvollständig; erwartete Abbruchaktion verifiziert |
| Off | 70.017 | Unvollständig; erwartete Abbruchaktion verifiziert |
| Höheres Limit | 70.044 | Vollständig |
| MIME ausgenommen | 70.044 | Vollständig |

Der Reject-Follow-up blieb gesund. Alle fünf Kontrollen bestanden den bestehenden
Framework-Wireprüfer, zusätzlich zu den neun bestehenden Basisfällen. Die
privaten Quellrecords erhalten Artefaktkorrelation und tatsächliche Beobachtungen;
dieses Dokument enthält weder Rohpayload noch private Serveradresse oder
Schlüsselmaterial.

## Bekannte Einschränkungen

Die aufgezeichnete Runtime-Evidenz betrifft den nativen HAProxy-HTX-H1-Pfad auf
dem benannten SDK-/Hostbuild. Sie qualifiziert nicht jedes Protokoll, die
anderen drei Hostfamilien, CRS, Durchsatz oder längeres Ressourcenverhalten.

Die kompilierte Callback-Fixture verwendet kontrollierte Binding- und
Hostprimitive. Sie zertifiziert das native SDK nicht unabhängig und ersetzt
den echten Wire-Lauf nicht. Kanonische Promotion wurde nicht durchgeführt.
Gehostete CI und Releasefreigabe bleiben offen.

## Verbleibende Risiken

Der finale Review muss den vollständigen privaten Kandidaten einschließlich
Recipe und Dokumentation an seine geprüfte Quellidentität binden. Die obige
Code-Revision ist kein öffentlicher Releasebezeichner.

Breitere Runtime- und Ressourcenqualifikation bleibt getrennt. Vertrauliche
Behandlung gilt weiter, bis die zuständigen Maintainer Veröffentlichung erlauben.

## Nicht ausgeführte Prüfungen mit Begründung

- Gehostete CI, öffentliche Lieferung und Releasefreigabe werden durch diese
  privaten lokalen Ergebnisse nicht belegt.
- Kanonische Capability-Promotion wurde weder angefordert noch durchgeführt.
- Vier-Host-, CRS-, H2/H3- sowie Last-/Stabilitätsabnahme liegen außerhalb dieses
  begrenzten HTX-Korrekturrecords.
- Die neu geschriebenen Sprachpaare und Indizes warten auf Secrets-, Schema-,
  Link- und finale Diffprüfung durch den Hauptagenten.

## Finaler Diff- und Review-Status

Der Kandidat erhält den unveränderten Framework-Wirevertrag und die gemeldeten
erfolgreichen Callback-, Build-, Helper- und nativen Wire-Ergebnisse. Die native
Recipe enthält die bestehenden P4-Probes. Dieses Record-Paar und seine
Indexreferenzen sind ausschließlich lokal für privaten Review vorbereitet.
Hauptagentenprüfung und getrennte Maintainerfreigabe zur Veröffentlichung
stehen weiterhin aus.
