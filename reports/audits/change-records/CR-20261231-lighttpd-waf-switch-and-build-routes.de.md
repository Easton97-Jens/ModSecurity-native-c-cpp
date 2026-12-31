# Change Record: CR-20261231-lighttpd-waf-switch-and-build-routes

**Sprache:** [English](CR-20261231-lighttpd-waf-switch-and-build-routes.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261231-lighttpd-waf-switch-and-build-routes |
| Datum (UTC) | 2026-12-31 |
| Basis-Revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation und Problemstellung

Eine Prüfung von master `0624429` ergab: lighttpd prüft nichts und protokolliert nichts, wenn `msconnector.enabled = "enable"` gesetzt ist, in der Runtime-Datei aber `enabled=on` fehlt. Genau diese Konfiguration erzeugte die generierte lighttpd-Build-Anleitung.

`make build-lighttpd` baute das Stock-Modul, das nicht kompilierte, obwohl die Dokumentation den Befehl für den gepatchten Host nennt. `make build-haproxy` rief den Overlay-Build ohne HAProxy-Quelle auf. An beidem scheiterte der geplante No-CRS-Lauf 52735468882.

README und Readiness-Bericht wirkten zudem widersprüchlich, und Sicherheitslinks zeigten auf das frühere Repository.

## Akzeptanzkriterien

- lighttpd meldet beim Start und mit `-tt`, dass nichts geprüft wird, wenn der Runtime-Schalter aus ist.
- Stock-Modul und gepatchtes Modul kompilieren.
- `make build-haproxy` und `make build-lighttpd` verwenden die Build-Stufen des gepinnten Frameworks.
- Die Konfiguration der Build-Anleitung sperrt ihre Testregel.
- Sicherheitslinks nennen dieses Repository.

## Implementierungsentscheidung und Begründung

Der Runtime-Standard bleibt `off`, und ein ausdrückliches `enabled=off` bleibt gültig; der Start wird deshalb nicht verweigert. Eine Startwarnung macht den Zustand sichtbar, ohne bestehende Konfigurationen zu brechen.

`response_body_aborted` steht nicht mehr im nur gepatchten Teil von `handler_ctx`, weil gemeinsamer Code das Feld liest. Auf einem Stock-Host bleibt es 0.

Das Root-Makefile überschreibt `build-lighttpd` und `build-haproxy` nicht mehr. Beide erreichen jetzt die Framework-Stufe, die die Quellen bereitstellt und den gepatchten lighttpd-Host wählt.

Die Readiness-Tabelle behält `NOT EXECUTED`, weil kein kanonischer Lauf vorliegt. Beide Dokumente sagen jetzt, dass Lastabnahme und kanonischer Kern getrennt sind.

## Geänderte Dateien

`connectors/lighttpd/module/mod_msconnector.c`, `Makefile`, `scripts/generate_compiler_guides.py`, `.github/ISSUE_TEMPLATE/config.yml` sowie diese Paare: `README.md`, `SECURITY.md`, `docs/build/compilers/lighttpd.md` (generiert), `docs/connectors/lighttpd.md`, `reports/current/readiness.md` und dieser Nachweis, jeweils mit `.de.md`-Begleiter.

## Ausgeführte Befehle

- `sh connectors/lighttpd/build/build_module.sh` mit lighttpd 1.4.85: im Stock-Modus Exit 1 vor und Exit 0 nach der Änderung; im gepatchten Modus Exit 0.
- Loopback-Anfrage an `/blocked` auf dem gepatchten Host: 404 und die Warnung ohne `enabled=on` sowie mit `enabled=off`; 403 ohne Warnung mit `enabled=on`.
- `lighttpd -tt` ohne `enabled=on`: gibt die Warnung aus, Exit 0.
- `make check-bilingual-docs`, `make check-doc-links`, `make check-connector-config-reference`, `make check-lighttpd-common-adoption`, `make check-remaining-connectors-host-integration`, `make check-remaining-connectors-build-wiring`: Exit 0.
- `python3 ci/tools/check-readiness-evidence.py`: Exit 0.
- `make build-haproxy` und `make build-lighttpd` mit erlaubten Runtime-Builds und Downloads: Exit 0.
- No-CRS-Workflow-Lauf 52939778203 auf Commit `ea8a56cc`: Apache, HAProxy und lighttpd bestanden; NGINX war blockiert, Exit 77.
- `make runtime-smoke-nginx` lokal als root: blockiert, Exit 77, mit der unter den bekannten Einschränkungen zitierten Docroot-Meldung.

## Security-Auswirkung

Ein lighttpd-Host, dessen WAF per Konfiguration aus ist, meldet das jetzt. Standardwerte und Regelverarbeitung ändern sich nicht. Hosts, die bereits ohne `enabled=on` laufen, bleiben ungeprüft, bis der Betreiber es setzt.

## Runtime-Evidence

Es wurde keine kanonische Runtime-Evidence erhoben oder beansprucht. Eine lokale Loopback-Prüfung mit lighttpd 1.4.85 und libModSecurity 3.0.18 ist oben aufgeführt.

## Bekannte Einschränkungen

Die Warnung verhindert den Start nicht, und `lighttpd -tt` endet weiterhin mit 0. NGINX bleibt im No-CRS-Workflow blockiert, wie auf master. Das gepinnte Framework schaltet in `run-no-crs-baseline.sh` die NGINX-Docroot-Projektion ein, übergibt aber keinen Pfad (`NGINX docroot projection requires an explicit safe parent and fresh root`). Der Harness verlangt außerdem Root-Rechte, die dieser Job nicht bereitstellt. Beides erfordert eine Änderung im Framework.

## Verbleibende Risiken

Automatisierung, die sich darauf verließ, dass `make build-lighttpd` das Stock-Modul baut, muss `make -C connectors/lighttpd build-lighttpd-connector` aufrufen.

## Nicht ausgeführte Prüfungen mit Begründung

`make lint` und `make quick-check` liefen lokal nicht vollständig; die Checks des Pull Requests decken sie ab. Der No-CRS-Workflow wurde nach dem letzten Commit nicht wiederholt, weil dieser nur diesen Nachweis ändert.

## Finaler Diff- und Review-Status

Der Diff enthält nur die oben genannten Dateien. Framework-Gitlink und Revisions-Pins ändern sich nicht.
