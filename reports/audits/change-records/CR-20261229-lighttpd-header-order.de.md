# Änderungsnachweis: CR-20261229-lighttpd-header-order

**Sprache:** [English](CR-20261229-lighttpd-header-order.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261229-lighttpd-header-order |
| Datum (UTC) | 2026-12-29 |
| Basis-Revision | `bda2b260c19c79ca8f7efb6235feed98148c8b8d` |

## Motivation und Problemstellung

Die Hostabnahme reproduzierte eine Phase-3-Erfassung vor Abschluss der Antwortheader-Erzeuger, sowohl bei einer leeren lokalen Antwort als auch bei einer Proxy-Antwort. Die erste nur lokale Reihenfolgekorrektur scheiterte am Proxy-Gegenbeispiel und bleibt als Fehlversuch erhalten.

## Akzeptanzkriterien

Alle normalen Antwortheader-Erzeuger und Phase 3 vor jedem Entity-Body-Callback ausführen. Präventives P2, vollständig gehaltene Safe-/Strict-/Off-Entscheidungen, native Fehler, Bytezähler und Cleanup erhalten.

## Implementierungsentscheidung und Begründung

Vor Abschluss des Response-Start-Dispatchs bleiben ungerahmte Nutzbytes in der bestehenden Queue. Das vorhandene Inspektionsflag unterscheidet deaktiviert, auf Header wartend und bereit, ohne das Request-Layout zu ändern. Danach Queue genau einmal prüfen und normale geliehene Bereiche weiterverarbeiten. Keine geliehenen Zeiger behalten und keine neue Größenpolicy einführen.

## Geänderte Dateien

Versionsgebundener lighttpd-Core-Patch, gepaarte Antwortpolicy, Root-README und lighttpd-TODO-Status sowie dieses Record-Paar. Finale Dokumentation korrigiert überholte UID-/Lastblocker ohne Änderung des freigegebenen Produktpatches. Framework-Fixtures und Prüfer sind separat. Keine manuelle Pin- oder MRTS-Änderung.

## Ausgeführte Befehle

Frischer zusammengehöriger lighttpd-1.4.85-Core-/Modul-Build bestanden. Leeres lokales und Proxy-Header-Gegenbeispiel blockieren jetzt mit echten korrelierten Phase-3-Ereignissen. Vollständiger gepflegter H1-Lifecycle, P2-Upstream-Sperren, H2-Safe-/Strict-Verbindungszeugen und 44 gezielte Regressionen bestehen. Der finale zusammengehörige Kandidat besteht sechs 600-Sekunden-Profile (Safe/Strict/Off, ohne CRS und mit CRS PL1), 363600 Anfragen ohne falsche Entscheidungen oder unerwartete 5xx. Vier native Worker erreichen in jedem Profil mindestens 100 RPS; die beobachtete Parallelität beträgt höchstens 77. Getrennte 30-Sekunden-Gates mit 128 aktiven Transfers verwenden 32 native Worker: ohne CRS 8070.04 RPS, P95 22.4184 ms, P99 42.049 ms und 66662400 Spitzenbytes; CRS PL1 2613.72 RPS, P95 86.0619 ms, P99 141.957 ms und 654602240 Spitzenbytes. Beide bestehen ihre 1/2-GiB-Grenzen ohne OOM oder verbleibende cgroup-Prozesse. H1-Kontrollen über TLS 1.3 mit Zertifikatsprüfung und H2-Safe-/Strict-Verbindungszeugen bestehen ebenfalls. Vollständiger Quick Check mit 66 Ausführungen / 100 Fällen, begrenzte Secret-Scans und Framework-Lint bestanden.

## Security-Auswirkung

Vor öffentlicher Lieferung vertraulich gemeldet. Die frühere Erfassung konnte einen von einem vorherigen Response-Start-Erzeuger ergänzten Header auslassen. Der Maintainer hat öffentliche Lieferung und reguläre Integration nach grüner CI ausdrücklich freigegeben; keine Advisory-Veröffentlichung ist beantragt.

## Runtime-Evidence

Tatsächliche private Patch- und Binäridentitäten je Lauf erhalten. Historische Master-Läufe und Fehlversuche werden nicht umetikettiert. Der finale Kandidat hat eigene sechs Zehnminutenprofile und zwei Leistungsnachweise mit 128 Transfers. Request-Grenzen bleiben eine Entscheidung des Engine-Administrators; 16 echte 32-KiB-bis-2-MiB-Kontrollen mit fester Länge/Chunked und Allow/Deny bestehen unter einer expliziten nativen 8-MiB-Request-Grenze. Keine beobachtete 10000-Parallelität behauptet.

## Bekannte Einschränkungen

Nachweise gelten für konfigurierte native H1-/H2-Profile. lighttpd bietet kein HTTP/3. Keine Abnahme von Kompressionsreihenfolgen oder beliebigen weiteren Antwortfiltern.

## Verbleibende Risiken

Zusammengehöriger gepatchter Core und Module bleiben Pflicht. Weitere bodyverändernde Module benötigen eigene Filterreihenfolgen-Nachweise.

## Nicht ausgeführte Prüfungen mit Begründung

Private Hostbelege ersetzen weder CI des aktuellen Heads noch offizielle Abhängigkeitsübernahme. Native-PR #15 dokumentiert diese Delivery-Ergebnisse; der Release verlangt zusätzlich finale Master- und Artefaktprüfung.

## Finaler Diff- und Review-Status

Ein unveränderter freigegebener Produktpatch und gepaarte Dokumentation. Native-PR #15 veröffentlicht die Korrektur; finale Dokumentation aktualisiert die beiden README-/TODO-Paare. Vor regulärer Integration exakten Diff und Prüfungen des aktuellen Heads prüfen.

## Veröffentlichungsentscheidung

Nach vertraulichem Review hat der Maintainer Veröffentlichung von Native b960f096 und Framework a96d0c2e, reguläre Integration nach grüner CI, offizielle Pinübernahme und Release nach Endprüfung freigegeben. Die Advisory bleibt unveröffentlicht.
