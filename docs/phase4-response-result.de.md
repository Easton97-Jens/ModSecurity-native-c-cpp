# Was der Client sieht, wenn eine Phase-4-Regel anschlägt

**Sprache:** [English](phase4-response-result.md) | Deutsch

Phase 4 prüft den Response-Body. Eine Regel wie `phase:4,deny,status:403` kann
den Status nur ändern, solange noch kein Teil der Antwort weitergeleitet wurde.
Apache, HAProxy und lighttpd verwenden diese begrenzte Rückhaltung: **Eine
Antwort bis 64 KiB (65536 Bytes) wartet, bis Phase 4 entschieden ist.**

## Apache, HAProxy und lighttpd: Ergebnis nach Größe der Antwort

| Antwort | `safe` | `strict` | `off` (Voreinstellung) |
| --- | --- | --- | --- |
| Gewöhnlicher vollständiger Body bis 64 KiB | Gesunden Regeltreffer protokollieren; Originalstatus, Header und Body ausliefern | Originalantwort zurückhalten und gesamte Verbindung schließen | Status oder Weiterleitung der Regel |
| Größer, ein Teil wurde schon weitergeleitet | Vollständige Antwort mit ursprünglichem Status; der Treffer wird protokolliert | Die Antwort wird abgebrochen | Die Antwort wird abgebrochen |

- Gezählt werden die Bytes des Bodys, egal ob das Backend eine
  `Content-Length`, Chunks oder am Ende einen Verbindungsschluss sendet.
- Held Strict schließt die physische Verbindung einschließlich benachbarter
  HTTP/2- oder HTTP/3-Streams. Nur den betroffenen Stream zurückzusetzen genügt
  nicht. Ohne gesendete Antwort enthält das Hostaktionsereignis
  `visible_http_status=0`.
- Bei einer bereits weitergeleiteten größeren Antwort verwendet der Abbruch die
  unterstützte Verbindungs-/Streamaktion des Hosts. Bereits gesendete Bytes
  lassen sich nicht zurückholen.
- Ohne `Content-Length` kann der Client schon alle Bytes des Bodys haben, wenn
  die Entscheidung fällt, denn das Ende der Antwort steht vorher nicht fest. Er
  erkennt trotzdem, dass die Antwort ungültig ist: Der letzte Chunk fehlt, der
  Stream von HTTP/2 oder HTTP/3 wird zurückgesetzt, oder HAProxy setzt die
  TCP-Verbindung einer Antwort zurück, die mit der Verbindung endet.
- Auch eine größere Antwort kann den Status der Regel erhalten, wenn der Host
  die ganze Antwort hat, bevor er das erste Byte weiterleitet. Beispiele sind
  eine statische Datei bei Apache und `server.stream-response-body = 0` bei
  lighttpd. Darauf ist kein Verlass.
- `off` schaltet die Prüfung nicht ab. Der Modus mildert die Entscheidung der
  Engine nur nicht ab.

Das Warten verzögert das erste Byte einer kleinen Antwort, bis die Antwort
vollständig ist. Es begrenzt nicht, was die Engine prüft. Das bleibt Aufgabe
von `SecResponseBodyLimit` und `SecResponseBodyLimitAction`, siehe
[Zuständigkeit für Body-Grenzen](phase4-mode-budget.de.md).

## Antworten, die nie zurückgehalten werden

Diese Antworten können lange offen bleiben und werden sofort weitergeleitet.
Für einen späten Treffer gilt die zweite Zeile der Tabelle.

- Medientypen `text/event-stream`, `application/grpc` samt Varianten und
  `multipart/x-mixed-replace`
- Zwischenantworten (`1xx`), Protokollwechsel und `CONNECT`
- lighttpd: eine Backend-Antwort, die schrittweise Auslieferung verlangt

## Fehler, während eine Antwort zurückgehalten wird

Die Safe-Ausnahme gilt nur für eine gesunde, zugeordnete Regelentscheidung nach
allen vier Phasen und echtem Engine-EOS. Natives Body-Limit-Reject, Engine- und
Transportfehler sowie frühere verpflichtende Ereignisfehler bleiben Fehler.
Optionale Safe-Ereignisfehler erzeugen eine Warnung; natives Audit und Cleanup
laufen weiterhin genau einmal. Ein fehlendes Ereignis belegt keinen
erfolgreichen Schreibvorgang.

| Ereignis | Status für den Client |
| --- | --- |
| Das Backend beendet seine Antwort zu früh | `502` |
| Der Connector oder die Engine scheitert | `500` |

Wurde das erste Byte schon weitergeleitet, wird die Antwort in beiden Fällen
abgebrochen.

## Einstellungen am Host

| Host | Einstellung |
| --- | --- |
| Apache | Keine |
| NGINX | Native Reihenfolge in jedem Modus; veraltete Direktive `modsecurity_phase4_streaming_only` entfernen |
| HAProxy | `tune.bufsize` auf mindestens `81920` setzen. Die zurückgehaltene Antwort wartet in diesem Puffer. Bei einem kleineren Wert startet HAProxy mit einer Warnung und gibt jede Antwort frei, die nicht hineinpasst |
| lighttpd | Keine; das Warten gilt bei jedem Wert von `server.stream-response-body` |

## NGINX: native Streaming-Reihenfolge

NGINX folgt dem P4-Verhalten der Upstream-PRs #464–#466 und hält keine 64 KiB
zusätzlich zurück. `off` erhält die native Entscheidung. Eine gesunde späte
P4-Regel wird in `safe` nur protokolliert; `strict` und `off` beenden HTTP/1
oder resetten nur den betroffenen H2/H3-Stream. Andere Streams und Folgeanfragen
derselben Verbindung funktionieren weiter. Vor der Headerfreigabe verwenden
alle Modi den nativen Status/Redirect. Natives Reject sowie Engine- und
Transportfehler werden weiterhin durchgesetzt.

Dieselben Direktivennamen bedeuten damit nicht mehr die Rückhaltung früherer
nativer Revisionen. Bodybytes, manchmal der vollständige Proxybody, können
vor EOS und Abbruch bereits beim Client sein. Eine kleine statische Antwort
kann ohne HTTP-Status enden. Bei unvollständigem Upstream können Status 200
und ein Teilbody sichtbar bleiben, statt einer vom Connector erzeugten 502.
Das folgt aus der nativen Reihenfolge, nicht aus einer Safe-Ausnahme.
Siehe [NGINX-Migration](../connectors/nginx/README.de.md#phase-4-ergebnis-je-antworttyp).

Der aktuelle Kandidat besteht 26 H1/H2-Kontrollen und neun H3-Kontrollen mit
Zertifikatsprüfung. Auch sechs neue H1-Lastprofile bestehen: Safe/Strict/Off
ohne und mit CRS PL1, jeweils 600 Sekunden mit 10000 erneuerten Client-Slots;
2095707 korrekte Messfenster-Antworten und keine Anfragefehler. [Vollständiger
Beweis, EN/DE-Berichte und Offlineprüfer](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/23#issuecomment-8227577076)
erhalten die tatsächlichen Laufbasen und binden die Kandidatenquellen an die
öffentlichen PR-Heads. Kleine eindeutige GET-Bodys und absichtliche zehnsekündige
Backendverzögerung bestimmen den Lastumfang; keine H2/H3-Lastabnahme,
Latenz-SLA, kanonische Promotion oder sauberer Masterlauf. Die älteren
v0.1.0-Belege qualifizieren diesen geänderten Pfad nicht. Siehe das [aktuelle
NGINX-TODO](../connectors/nginx/TODO.de.md#3-lasttests-durchführen).

## Protokolle

| Protokoll zum Client | Apache | NGINX | HAProxy | lighttpd |
| --- | --- | --- | --- | --- |
| HTTP/1.1 | Ja | Ja | Ja | Ja |
| HTTP/2 | Ja | Ja | Ja | Ja |
| HTTP/3 | Bietet der Host nicht an | Ja | Ja, mit QUIC-Build | Bietet der Host nicht an |

Die Build-Voraussetzungen stehen in der README des jeweiligen Connectors:
[Apache](../connectors/apache/README.de.md),
[NGINX](../connectors/nginx/README.de.md),
[HAProxy](../connectors/haproxy/README.de.md),
[lighttpd](../connectors/lighttpd/README.de.md).

Bei zusammengehörigem gepatchtem lighttpd-Core und Modul sind Antwortheader-Erzeuger und Phase 3 vor Beginn der Nutzbyteprüfung abgeschlossen. Eine vollständig gehaltene Chunked-Upstream-Antwort kann mit ihrer exakten Content-Length gesendet werden; das ändert die Transportrahmung, nicht die geprüften Nutzbytes.
