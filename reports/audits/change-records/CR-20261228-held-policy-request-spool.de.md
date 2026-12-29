# Change Record: CR-20261228-held-policy-request-spool

**Sprache:** [English](CR-20261228-held-policy-request-spool.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261228-held-policy-request-spool |
| Datum (UTC) | 2026-12-28 |
| Basis-Revision | `6651531cfd3d54b08e1a4f6a2f227c980a973a11` |

## Motivation und Problemstellung

Der Eigentümer verlangt bei einer gesunden vollständigen kleinen gehaltenen
P4-Antwort das unveränderte Original in Safe und den Schluss der gesamten
Verbindung in Strict. HAProxy soll Requests bis P2 vom Backend fernhalten,
ohne den HTX-Puffer zur Gesamtgrenze für Request-Bodys zu machen.

## Akzeptanzkriterien

Native Limits, Reject/ProcessPartial, erste Fehlerursache, echtes EOS sowie
genau einmaliges Audit und Cleanup erhalten. Held Safe/Strict/Off und harte
native Fehlerkontrollen auf passenden Builds einschließlich multiplexter
Nachbarstreams prüfen, soweit der Host diese unterstützt. Ausgewählte
zehnminütige Stabilitäts- und getrennte Leistungsgates ausführen; blockierte
Profile getrennt berichten.

## Implementierungsentscheidung und Begründung

Die Hosts wählen die gehaltene Regelaktion nach erfolgreichem P4-Abschluss.
NGINX verschiebt native Header-/Statusänderungen bis zu dieser Entscheidung
und erkennt einen unabhängig belegten Nachbarabbruch, ohne Responsephasen zu
erfinden. Gemeinsame Hostaktionsereignisse erhalten den explizit validierten
Transportstatus null. HAProxy hält für neuen Platz aus HTX entnommene Requestdaten
in einer sofort entlinkten privaten Datei und gibt begrenzte Chunks erst nach
P2-Allow aus. Vollständige in HTX passende Requests behalten den Speicherpfad.

## Geänderte Dateien

Gemeinsame Held-/Eventverträge, Eventruntime und Unittest; Apache-Outputfilter;
NGINX-Bodyfilter, Logging und nativer Dispatcher; lighttpd-Modul; HAProxy-Filter,
Makefile-Overlay und Kontextprüfer; gepaarte READMEs, P4-/Body-Limit- und
HAProxy-Guides; dieses Change-Record-Paar. Frameworktests und generiertes
Inventar/Archiv gehören in eine getrennte Änderung. Framework- und MRTS-Pins
bleiben unverändert.

## Ausgeführte Befehle

Gezielte kompilierte Regressionen bestanden mit Compilerwarnungen als Fehlern.
Die Transport-null-Kontrolle scheiterte vor dem Fix in zwölf Unterfällen; vier
Held-Dispatcher-Unterfälle scheiterten vor dessen Korrektur. Die vorhandenen
manuellen Buildwege kompilierten alle vier Connectoren. Aktuelle Wireprüfungen
für Apache, NGINX und HAProxy bestanden. Finale Validierungs- und
Abnahmeergebnisse ersetzen vor Lieferung diese laufende Statusangabe.

## Security-Auswirkung

Privater Reviewkandidat. Nach globaler Vertraulichkeitsregel erfordert die
Veröffentlichung die konkrete Maintainerfreigabe. Natives Reject, Engine-/
Transportfehler, frühere verpflichtende Sinkfehler und Ressourcenfehler bleiben
harte Fehler. Compilerwarnungen, Isolation, Branch-Gates und Sonar werden nicht
abgeschwächt. Spool-Deskriptoren sind close-on-exec und sofort entlinkt; es wird
kein neues WAF-Bodygrößenbudget eingeführt.

## Runtime-Evidence

Laufbezogene Manifeste binden die vierzehn nativen Quellen, passende
Host-Binaries/Module und die gewählte Frameworkbasis. Apache hat vierzehn
aktuelle H1/H2-/Native-Reject-Kontrollen, NGINX zwanzig H1/H2/H3-/Native-Reject-
Kontrollen und HAProxy sechsundfünfzig Kapazitäts-, Grenz-, Cleanup-, P4- und
H3-Kontrollen. Dies sind Kontrollzahlen, keine Zahl unabhängiger HTTP-Testfälle.
Das finale NGINX-Dispatchermodul hat einen eigenen wiederholten Wirelauf.
Alle neun zehnminütigen No-CRS-Profile bestanden mit zusammen 545.400
qualifizierten Anfragen; sechs CRS-NGINX-/HAProxy-Profile bestanden ebenfalls.
Die ersten drei Apache-CRS-Läufe hatten keine Anfragefehler, unerwarteten 5xx,
Abstürze oder OOMs, verfehlten aber die unveränderte maximale Monitorlücke von
zwei Sekunden (2,38–2,74 Sekunden). Die Fehlernachweise bleiben erhalten;
die isolierte Wiederholung der drei Profile bestand alle unveränderten Gates.
Achtzehn qualifizierte zehnminütige Profile decken damit 1.090.800 Anfragen ohne
Anfragefehler, unerwartete 5xx, Hostabstürze, OOMs oder fehlende zugeordnete
Regelprotokolle ab. Die höchste gemessene Parallelität ist 128, nicht 10.000.
Der gemeinsame CRS-Lauf mit neun Profilen hatte Tail-Latenzen bis 4,82 Sekunden;
das ist Stabilitätsnachweis und kein Bestehen der getrennten Latenz-/
Leistungsgates. Diese getrennten Dreißig-Sekunden-Gates bestanden mit 128 aktiven
Transfers und ohne Transferfehler:

| Host | Profil | RPS | P95 ms | P99 ms |
| --- | --- | --- | --- | --- |
| Apache | Ohne CRS | 7314,14 | 28,95 | 49,87 |
| NGINX | Ohne CRS, acht Worker | 6078,06 | 37,05 | 69,62 |
| HAProxy | Ohne CRS | 6635,69 | 34,85 | 55,56 |
| Apache | CRS PL1 | 2835,23 | 84,71 | 128,11 |
| NGINX | CRS PL1, sechzehn Worker | 2730,62 | 82,78 | 127,60 |
| HAProxy | CRS PL1 | 2984,24 | 68,45 | 97,96 |

Engine On, Safe-P4-Originalkontrollen und vereinbarte 1-GiB-/2-GiB-Hostlimits
bleiben erhalten. Der frühere NGINX-No-CRS-Lauf mit sechzehn Workern bleibt
FAIL bei P95 60,85/P99 110,00 ms. Für die Wiederholung mit acht Workern wurde
weder ein Grenzwert noch eine Logging-Anforderung geändert. Die höchste
NGINX-Cgroup-Belegung mit acht Workern war 1.012.686.848 Byte einschließlich
zugerechnetem Dateicache, unter dem 1-GiB-Limit. Dies sind konfigurierte
H1-Messungen, keine allgemeinen Deployment- oder H2/H3-Lastzusagen. Apache
standalone verwendet sechzehn Prozesse und 256 Workerslots; HAProxys getrennt
erfasster statischer Apache-Backendhost verwendet acht Prozesse und 256 Slots.
Der finale Kandidaten-Quick-Check besteht mit ausdrücklich ausgewähltem
privatem Framework-Delta und der kanonischen Auswahl von sechsundsechzig
Ausführungen/einhundert Fällen. Alle bisherigen fünfzig Ausführungen/sechzig
Fälle bleiben erhalten; sechzehn neue Zeugenmethoden ergänzen vierzig Fälle
am unveränderten harten Hundert-Fälle-Limit. Alle drei Common-Tests bestehen normal sowie mit gemeinsamem
ASan/UBSan-Build. Die finale gezielte Auswahl besteht mit allen siebenundachtzig
Methoden und Warnungen als Fehlern. Veröffentlichte Head-CI bleibt ein eigenes Gate.

## Bekannte Einschränkungen

Der erforderliche nicht privilegierte lighttpd-User-/Mount-/PID-Namespace kann
auf dem einzigen freigegebenen Host derzeit seine UID-Abbildung nicht schreiben.
Der frische Modulbuild ist keine vollständige Lebenszyklusabnahme. Ältere
Messungen behalten ihre ursprüngliche Quellbindung und werden diesem Kandidaten
nicht als neue Ergebnisse zugeordnet.

## Verbleibende Risiken

Vier-Host-Releaseabnahme, finale Quell-CI sowie getrennte Frameworklieferung und
Pin-Aktualisierung stehen aus. Temporärspeicher und Hostressourcen müssen pro
Deployment bereitstehen; eine geprüfte Requestgröße ist kein allgemeiner
Höchstwert.

## Nicht ausgeführte Prüfungen mit Begründung

Die blockierten lighttpd-Tests werden nicht durch einen Host-root-Aufruf
ersetzt. Kein weiterer Host, keine OS-/Paketmatrix, Toolchaininstallation oder
MRTS-Änderung ist freigegeben. Aktuelle Leistungsmessung und finale CI bleiben
eigene Gates.

## Finaler Diff- und Review-Status

Die unabhängige Review erfasste alle vierzehn nativen Quellpfade. Die zwei
bestätigten Event-/Headerprobleme wurden korrigiert und geprüft; kein weiterer
belastbarer HIGH-/CRITICAL-Deltabefund wurde gemeldet. Laufzeitabnahme und
Veröffentlichungsfreigabe sind davon unabhängig. Dieses Record behauptet
keinen Produktionsrelease.
