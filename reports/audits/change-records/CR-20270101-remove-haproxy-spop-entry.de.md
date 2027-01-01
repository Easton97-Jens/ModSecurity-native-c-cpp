# Change Record: CR-20270101-remove-haproxy-spop-entry

**Sprache:** [English](CR-20270101-remove-haproxy-spop-entry.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20270101-remove-haproxy-spop-entry |
| Datum (UTC) | 2027-01-01 |
| Basis-Revision | `577aad258e75544ec2a445e318ee2e60bfa216ef` |

## Motivation und Problemstellung

Das HAProxy-Binding enthielt noch Einzelaufrufe des früheren SPOP-Agenten. Der Agent wurde schon früher entfernt, und der HTX-Filter ruft sie nie auf.

## Akzeptanzkriterien

Der HTX-Filter verhält sich wie bisher. Das Binding übersetzt ohne die Einzelaufrufe, und seine Tests bestehen über die HTX-Transaktionsaufrufe.

## Implementierungsentscheidung und Begründung

Die Einzelaufrufe, ihre Typen für Anfrage und Ergebnis und die nur von ihnen benutzten Hilfsfunktionen sind gelöscht. Die Transaktionsaufrufe des HTX-Filters sind unverändert.

Eine Ersatzschnittstelle gibt es nicht, weil kein Host die alte benutzt hat.

## Geänderte Dateien

- `connectors/haproxy/src/haproxy_modsecurity_binding.c`
- `connectors/haproxy/src/haproxy_modsecurity_binding.h`

## Ausgeführte Befehle

- Nativer Selbsttest des Bindings mit libModSecurity 3.0.18, einschließlich der CRS-Probe mit einer kleinen Regel: bestanden.
- 40 Module des Frameworks für HAProxy und native Verträge: kein neuer Fehlschlag.
- Build von HAProxy mit dem Overlay: bestanden.

## Security-Auswirkung

Es geht kein Schutz verloren. Body-Grenzen, Endpunktprüfung und Fail-Closed-Verhalten bleiben in den Transaktionsaufrufen, die HAProxy ausführt.

## Runtime-Evidence

Es wurde keine Runtime-Evidence erhoben oder beansprucht.

## Bekannte Einschränkungen

Keine.

## Verbleibende Risiken

Code außerhalb dieses Repositorys, der diese Funktionen benutzt, übersetzt nicht mehr. Ein solcher Nutzer ist nicht bekannt.

## Nicht ausgeführte Prüfungen mit Begründung

Das vollständige CRS war lokal nicht verfügbar; die CI führt die Host-Tests aus.

## Finaler Diff- und Review-Status

Der Autor hat den vollständigen Diff geprüft. Owner-Review und CI-Ergebnis stehen im Pull Request.
