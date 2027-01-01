# Change Record: CR-20270101-native-nginx-root-broker-caller

**Sprache:** [English](CR-20270101-native-nginx-root-broker-caller.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20270101-native-nginx-root-broker-caller |
| Datum (UTC) | 2027-01-01 |
| Basis-Revision | `577aad258e75544ec2a445e318ee2e60bfa216ef` |

## Motivation und Problemstellung

Der geschützte NGINX-Root-Workflow startete nicht. Sein Caller pinnte einen Commit des abgelösten Repositorys, und die Bedingungen verglichen mit dessen altem Namen.

## Akzeptanzkriterien

Der Caller pinnt einen geprüften Connector-Commit und den Framework-Commit, den dieser Connector-Commit auswählt. Der generierte Caller entspricht der Framework-Quelle, und die Framework-Prüfungen für Workflows und Pins bestehen.

## Implementierungsentscheidung und Begründung

Root-Job und Broker-Programm gehören jetzt dem Framework (Framework-Pull-Request 15). Framework-Pull-Request 18 pinnt die Caller-Quelle auf Connector `1651a59a82f08d76aafc8e818828b052dab2485c` und Framework `dcc62efb5015d3d38032e925068a5f6e6445b3a2`. Diese Änderung wählt die Framework-Revision `b87b82590c211a27fc6f63ca81d3256a8d1db0ef` aus und projiziert diesen Caller. Das automatische Submodul-Update hält bei einem geänderten geschützten Vertrag an, deshalb ist diese Änderung von Hand erstellt und geprüft.

`update-workflow-tools.py` braucht seine Ausnahme für das abgelöste Repository nicht mehr, weil kein Workflow mehr darauf verweist.

## Geänderte Dateien

- `modules/ModSecurity-test-Framework` und alle Framework-Pins in `.github/workflows` und `ci/tooling/project-versions.lock.json`
- `.github/workflows/run-protected-nginx-root-broker.yml`, aus der Framework-Quelle generiert
- `ci/tools/sync-framework-component-versions.py`: Digest der geprüften Caller-Quelle
- `ci/tools/update-workflow-tools.py`: Ausnahme für das abgelöste Repository entfernt
- `docs/security/trusted-nginx-root-broker.de.md`, `docs/security/protected-exact-head-host-gate.de.md` und ihre englischen Gegenstücke

## Ausgeführte Befehle

- `ci/tools/sync-framework-component-versions.py --check`: kein Unterschied.
- Framework-Testmodule für Caller-Projektion, Evidenzprüfung des Callers und Root-Workflow: bestanden.
- Framework-Testmodul `test_ci_security_workflows`: dieselben Fehler wie ohne diese Änderung, kein neuer.

## Security-Auswirkung

Der Workflow kann wieder starten und führt dann einen festen Broker als Root auf einem gehosteten Runner aus. Er akzeptiert nur einen manuellen Start auf dem geschützten `master`, hat Lesezugriff auf das Repository und erhält keine Secrets. Aller Code, den Root erreicht, ist auf vollständige Commit-IDs gepinnt.

## Runtime-Evidence

Alle Schritte des Workflows bestanden lokal mit echtem NGINX-Master als Root, ohne CRS und mit CRS. Gehostete Evidence wurde weder erhoben noch beansprucht.

## Bekannte Einschränkungen

Eine neue Broker-Version braucht wieder zwei Schritte: zuerst einen Commit auf `master`, der sie auswählt, dann einen Caller, der diesen Commit pinnt.

## Verbleibende Risiken

Der gehostete Runner nutzt Ubuntu 26.04, die lokalen Läufe nutzten Ubuntu 24.04.

## Nicht ausgeführte Prüfungen mit Begründung

Der gehostete Workflow startet nur von `master`, deshalb läuft er nach dem Merge.

## Finaler Diff- und Review-Status

Der Autor hat den vollständigen Diff geprüft. Das CI-Ergebnis steht im Pull Request.
