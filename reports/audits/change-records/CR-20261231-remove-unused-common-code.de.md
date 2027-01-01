# Change Record: CR-20261231-remove-unused-common-code

**Sprache:** [English](CR-20261231-remove-unused-common-code.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261231-remove-unused-common-code |
| Datum (UTC) | 2026-12-31 |
| Basis-Revision | `1651a59a82f08d76aafc8e818828b052dab2485c` |

## Motivation und Problemstellung

`common/` darf nur aktiven Code enthalten, den die Connectoren benutzen. Rund 88 Funktionen, mehrere Header und alle C++-Hüllen wurden nur von Tests aufgerufen.

## Akzeptanzkriterien

Kein Connector ruft eine entfernte Funktion auf, alle gemeinsamen Quellen und die Baulisten der Connectoren übersetzen und linken ohne sie, und das Verhalten der Connectoren ändert sich nicht.

## Implementierungsentscheidung und Begründung

Jede Funktion wurde auf Aufrufer in den vier Connectoren, der gemeinsamen Runtime und der Profilregistrierung geprüft. Funktionen, die nur Tests aufrufen, sind samt Deklarationen und dadurch unbenutzten Hilfsfunktionen gelöscht. Dateien ohne verbleibenden Inhalt sind gelöscht und aus den Baulisten von Apache, NGINX und HAProxy entfernt. `capabilities.h`, `origin.h` und `adapter_metadata.h` bleiben, weil die Metadaten der Connectoren ihre Typen benutzen.

Eine Ersatzschnittstelle gibt es nicht. Wer diese undokumentierten Hilfsfunktionen außerhalb benutzt, muss das Benötigte kopieren.

## Geänderte Dateien

- `common/src`, `common/include/msconnector`: unbenutzte Funktionen entfernt; `limits.c`, `adapter_metadata.c`, `origin.c`, `redaction.c`, `transaction.c`, `crs.c`, `capabilities.c`, `phase_release.h`, `crs.h`, `logging.h`, `redaction.h`, `transaction.h` und die sieben `.hpp`-Dateien gelöscht
- `common/tests`: Tests benutzen die verbleibenden Funktionen; `phase_release_test.c` gelöscht
- Baulisten: `connectors/apache/build/apxs-wrapper.in`, `connectors/haproxy/Makefile`, `connectors/haproxy/htx-overlay/build-overlay.sh`, `connectors/haproxy/htx-overlay/haproxy-makefile.patch`, `connectors/nginx/config`
- `connectors/haproxy/src/haproxy_modsecurity_binding.h`: unbenutztes CRS-Feld entfernt
- `connectors/profile_registry.c`, `connectors/profile_registry.h`: Listenfunktion ohne Aufrufer entfernt
- `common/README.md`, `common/README.de.md`

## Ausgeführte Befehle

- Übersetzung von `common/src`, `common/runtime` und der Profilregistrierung mit `-Wall -Wextra -Werror`: keine Warnung.
- Link-Prüfung aller Connector-Objekte: kein offenes gemeinsames Symbol.
- `common/tests/run-unit-tests.sh`, normal und mit AddressSanitizer und UndefinedBehaviorSanitizer: bestanden.
- 160 Framework-Testmodule mit Framework-Pull-Request 12: gleiche Ergebnisse wie vor der Änderung (126 bestehen, 34 schlagen vorher und nachher fehl).

## Security-Auswirkung

Schwärzung, Grenzen, Header-Validierung und Ereignisverarbeitung des aktiven Codes sind unverändert. Die entfernten Prüfungen hatten in keinem Connector einen Aufrufer, es geht also kein Schutz verloren.

## Runtime-Evidence

Es wurde keine Runtime-Evidence erhoben oder beansprucht.

## Bekannte Einschränkungen

Dreizehn Funktionen in `common/runtime`, die nur Tests aufrufen, bleiben vorerst. Sie werden zusammen mit der geplanten Aufteilung der gemeinsamen Runtime behandelt.

## Verbleibende Risiken

Code außerhalb dieses Repositorys, der die entfernten Header benutzt, übersetzt nicht mehr. Ein solcher Nutzer ist nicht bekannt.

## Nicht ausgeführte Prüfungen mit Begründung

Lokal wurde kein Host gestartet; die CI des Pull Requests führt die Host-Tests aus. Das lighttpd-Modul ließ sich lokal nicht übersetzen, weil seine Host-Header fehlen.

## Finaler Diff- und Review-Status

Der Autor hat den vollständigen Diff geprüft. Owner-Review und CI-Ergebnis stehen im Pull Request.
