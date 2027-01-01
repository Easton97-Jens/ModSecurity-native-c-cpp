# Was der Client sieht, wenn eine Phase-4-Regel anschlägt

**Sprache:** [English](phase4-response-result.md) | Deutsch

Phase 4 prüft den Response-Body und wird an seinem Ende entschieden. Eine Regel
wie `phase:4,deny,status:403` kann den Status nur ändern, solange noch kein Teil
der Antwort gesendet wurde. **Kein Connector hält für diese Entscheidung eine
Antwort zurück.** Das Verhalten folgt auf allen vier Hosts den Pull Requests
#464–#466 von ModSecurity-nginx.

## Ergebnis nach Modus

| Stand bei der Entscheidung von Phase 4 | `safe` | `strict` | `off` (Voreinstellung) |
| --- | --- | --- | --- |
| Noch nichts gesendet | Status oder Weiterleitung der Regel | Status oder Weiterleitung der Regel | Status oder Weiterleitung der Regel |
| Die Antwort hat begonnen | Vollständige Antwort mit ursprünglichem Status; der Treffer wird protokolliert | Die Antwort wird abgebrochen | Die Antwort wird abgebrochen |

- „Abgebrochen“ heißt: HTTP/1 schließt die Verbindung. HTTP/2 und HTTP/3 setzen
  nur den betroffenen Stream zurück; die anderen Streams und spätere Anfragen
  laufen weiter.
- Bereits gesendete Bytes lassen sich nicht zurückholen. Der Client kann bei der
  Entscheidung schon den ganzen Body haben. Er erkennt trotzdem, dass die
  Antwort ungültig ist: Der letzte Chunk oder das letzte angekündigte Byte
  fehlt, der Stream wird zurückgesetzt, oder HAProxy setzt die TCP-Verbindung
  einer Antwort zurück, die mit der Verbindung endet.
- `off` schaltet die Prüfung nicht ab. Der Modus mildert die Entscheidung der
  Engine nur nicht ab.
- Sollen Daten den Client sicher nicht erreichen, eine Regel der Phasen 1 bis 3
  verwenden. Diese Phasen sind vor dem Beginn der Antwort entschieden.

## Wann die Entscheidung den Status noch ändert

Auf die erste Tabellenzeile ist kein Verlass. Sie hängt vom Host und vom Backend
ab.

| Host | Noch nichts gesendet, wenn |
| --- | --- |
| Apache | der Host die ganze Antwort auf einmal übergibt, zum Beispiel eine statische Datei oder eine kurze Backend-Antwort mit `Content-Length` |
| NGINX | ein anderer Hostfilter die Header noch nicht freigegeben hat |
| HAProxy | nie; die Header werden nach Phase 3 weitergeleitet |
| lighttpd | `server.stream-response-body` auf `0` steht, der Voreinstellung von lighttpd; der Host sammelt dann die ganze Antwort |

## Fehler

Die Safe-Ausnahme gilt nur für eine gesunde, zugeordnete Regelentscheidung nach
allen vier Phasen und dem echten Ende der Antwort. Natives Body-Limit-Reject,
Engine- und Transportfehler sowie frühere verpflichtende Ereignisfehler bleiben
in jedem Modus Fehler. Lässt sich ein optionales Safe-Ereignis nicht schreiben,
entsteht eine Warnung; natives Audit und Cleanup laufen weiterhin genau einmal.
Ein fehlendes Ereignis belegt keinen erfolgreichen Schreibvorgang.

| Ereignis | Noch nichts gesendet | Die Antwort hat begonnen |
| --- | --- | --- |
| Das Backend beendet seine Antwort zu früh | `502` | Die Antwort wird abgebrochen |
| Der Connector oder die Engine scheitert | `500` | Die Antwort wird abgebrochen |

Bei NGINX folgt eine unvollständige Backend-Antwort der nativen Reihenfolge,
siehe unten. Was die Engine prüft, bestimmen `SecResponseBodyLimit` und
`SecResponseBodyLimitAction`, siehe
[Zuständigkeit für Body-Grenzen](phase4-mode-budget.de.md).

## Einstellungen am Host

| Host | Einstellung |
| --- | --- |
| Apache | Keine |
| NGINX | Veraltete Direktive `modsecurity_phase4_streaming_only` entfernen |
| HAProxy | Keine; Phase 4 braucht keinen Mindestwert für `tune.bufsize` mehr |
| lighttpd | `server.stream-response-body` bestimmt, ob der Host die Antwort zuerst sammelt, siehe oben |

## NGINX: native Streaming-Reihenfolge

`off` erhält die native Entscheidung. Eine gesunde späte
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

Bei zusammengehörigem gepatchtem lighttpd-Core und Modul sind Antwortheader-Erzeuger und Phase 3 vor Beginn der Nutzbyteprüfung abgeschlossen. Eine Chunked-Upstream-Antwort, die der Host vollständig gesammelt hat, kann mit ihrer exakten Content-Length gesendet werden; das ändert die Transportrahmung, nicht die geprüften Nutzbytes.
