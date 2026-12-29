# Nativer HAProxy-Connector

**Sprache:** [English](README.md) | Deutsch

Der verbleibende HAProxy-Connector ist der C-HTX-Filter unter
[`htx-overlay/`](htx-overlay/). Das Overlay kopiert Filter,
[`src/`](src/)-Binding und Mapper, Common-Quellen und den Makefile-Patch in
einen versionsgeprüften HAProxy-Quellbaum. Es erzeugt ein HAProxy-Binary
mit einkompiliertem Filter und keinen eigenständigen Dienst.

Hostquelle sowie libModSecurity-Header und -Bibliothek müssen über die
dokumentierten Build-Eingaben gewählt werden. Der Einstieg ist
`make -C connectors/haproxy build-htx-overlay`, mit `BUILD_ROOT`
außerhalb des Checkouts und `HAPROXY_HTX_SOURCE_DIR` auf der geprüften
Hostquelle. `build-modsecurity-binding` baut zuvor das C-Binding.
`check-htx-overlay` prüft den Overlay-Vertrag, aber kein Traffic-Verhalten.
Für Laufzeit- und Capability-Aussagen sind aktuelle Artefakte nötig; siehe
[HAProxy-Guide](../../docs/connectors/haproxy.de.md) und
[Capability-Deklaration](capabilities.json).

Upstream-HAProxy-Quellen werden hier nicht vendort. Herkunft und Version
stehen in [ORIGIN](ORIGIN.de.md) und
[`htx-overlay/version-contract.json`](htx-overlay/version-contract.json).

## Phase-4-Ergebnis je Antworttyp

Eine gewöhnliche Antwort bis 64 KiB wartet auf die erfolgreiche Phase-4-
Entscheidung am echten Bodyende. Bei einem gesunden Regeltreffer protokolliert
Safe und liefert die Originalantwort. Strict hält das Original zurück und
schließt die gesamte Clientverbindung einschließlich benachbarter HTTP/2- oder
HTTP/3-Streams. Off setzt nativen Status oder Redirect um. Natives Reject und
Verarbeitungsfehler bleiben in jedem Modus verbindliche Fehler. Größere und
ausgenommene Streaming-Antworten behalten die dokumentierte späte Behandlung.
Tabelle, Ausnahmen und Fehlerstatus stehen in
[Was der Client sieht, wenn eine Phase-4-Regel anschlägt](../../docs/phase4-response-result.de.md).

Bei HAProxy gilt:

- `tune.bufsize` auf mindestens `81920` setzen. Die zurückgehaltene Antwort
  wartet samt ihren Headern in diesem Puffer. Bei einem kleineren Wert warnt
  HAProxy beim Start und gibt jede Antwort frei, die nicht hineinpasst.
- Damit das Backend eine Anfrage erst nach der Entscheidung von Phase 2
  erhält, `option http-buffer-request` im Proxy und `request-body-mode
  buffered` am Filter setzen. Die Beispielkonfigurationen tun das. Vollständige
  Requests, die in HTX passen, behalten den Speicherpfad. Daten, die für neue
  Bytes aus HTX entnommen werden müssen, werden schrittweise geprüft und in
  einer privaten, sofort entlinkten temporären Datei gehalten. Header und Body erreichen das Backend
  erst nach P2-Allow; erlaubte Bytes werden geordnet durch den begrenzten
  HTX-Puffer wiedergegeben. `tune.bufsize` begrenzt nicht die Request-Bodygröße:
  Sein Überschreiten allein erzeugt weder `503` noch ein ersatzweises `413`.
  Native `SecRequestBodyLimit`, `SecRequestBodyNoFilesLimit` und
  Reject/ProcessPartial bestimmen weiterhin die WAF-Policy. Im echten
  Dienstbetrieb sind ein beschreibbares vertrauenswürdiges `TMPDIR`
  (standardmäßig `/tmp`), Speicherplatz und Dateideskriptoren bereitzustellen.
  Speicher-, I/O- und Timeoutfehler bleiben harte Fehler. Im Modus streamed
  kann die Weiterleitung vor der P2-Entscheidung beginnen.
- `filter modsecurity-htx` im Frontend und vor `filter compression`
  deklarieren. Die Filter laufen in dieser Reihenfolge, und hinter dem
  Kompressionsfilter sähen die Regeln nur komprimierte Bytes. HAProxy startet
  nicht, wenn die Reihenfolge innerhalb eines Proxys falsch ist.
- `haproxy -c` lädt auch die Regeldatei und nennt Datei und Zeile eines
  Fehlers.
- HTTP/2 braucht keine weitere Build-Option. Für HTTP/3 das Overlay mit
  `HAPROXY_HTX_QUIC=1` bauen; das braucht die QUIC-API von OpenSSL 3.5 oder
  neuer.
