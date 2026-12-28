# Change Record: CR-20261228-native-sonar-automatic-gate

**Sprache:** [English](CR-20261228-native-sonar-automatic-gate.md) | Deutsch


## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261228-native-sonar-automatic-gate |
| Datum (UTC) | 2026-12-28 |
| Basis-Revision | `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` |

## Motivation und Problemstellung

Der native Master-Dispatch 52267597270 wird wegen des Konflikts zwischen CI-Scan und aktivierter SonarQube Cloud Automatic Analysis verworfen. Der Maintainer wählt ausdrücklich deren Erhalt mit Quality-Gate-Prüfung für genau den ausgewählten Commit.

## Akzeptanzkriterien

Manuellen master-Dispatch, exakte Checkout-/Projektprüfung und reine GitHub-Leserechte erhalten. Die angefragte Revision in der Master-Analyseliste des nativen Projekts finden, deren Gate anhand der Analyse-ID abfragen und vorhandene OK-Bedingungen verlangen. Fehlende, fremde, fehlerhafte, abgelehnte oder abgelaufene Ergebnisse schlagen fehl. Helfer ausschließlich im Workflow-YAML halten; Produktquellen, Pins, Projekteigenschaften und aktives Inventar erhalten.

## Implementierungsentscheidung und Begründung

Öffentliche Projekt-API ohne Zugangsdaten lesen. Automatic Analysis erhalten und höchstens 600 Sekunden nach der ausgewählten Revision suchen. Redirects verwerfen und die gelieferte Analyse-ID prüfen. Exaktes Gate-Ergebnis verlangen. Der getrennte Framework-Patch lässt genau diese geschlossene Workflow-Identität zusätzlich zu und erhält den bisherigen Scanner-Vertrag.

## Geänderte Dateien

.github/workflows/sonarqube.yml, README.md, README.de.md und dieses Change-Record-Paar. Keine Indexänderung.

## Ausgeführte Befehle

Der private Kandidat verwendet Native-Basis a54bd69c94bd34dec17aeac4f7788dd14ec395de und Framework-Basis 7014c18a4180ed95f6451ce1f0856a998fc0d589 mit dem getrennt geprüften Vertragspatch. root ist der native Kandidat, frame dessen ausgewähltes Framework und PYTHON/PYTHON_BASE der geprüfte vorhandene Interpreter.

| Tatsächlicher Befehlspayload | Exit | Ergebnis |
| --- | --- | --- |
| `new-change-record.py create --name native-sonar-automatic-gate --date 2026-12-28 --base-revision a54bd69c94bd34dec17aeac4f7788dd14ec395de` | 0 | Offizielle Sprachpaar-Vorlagen mit explizitem CONNECTOR_ROOT, TEST_ROOT und Framework-PYTHONPATH |
| `ON_DEMAND_TESTS=1 python -B -m unittest modsecurity_connector_tests.test_native_automatic_sonar_gate modsecurity_connector_tests.test_ci_security_workflows.NativeCppSonarContractTests -v` | 0 | Sieben Methoden; 17 API-Szenarien, zwölf geschlossene Mutationen und vier bisherige Methoden |
| `make --no-print-directory quick-check PYTHON="$PYTHON" PYTHON_BASE="$PYTHON_BASE" FRAMEWORK_ROOT="$frame"` | 0 | Vollständiger Kandidaten-Quick-Check v4; Links, Sprachpaare, Workflow-Prüfungen und ausgewählte Kontrollen |
| Unverändert extrahierter Inline-Helfer unter Node 22.16.0 mit GITHUB_SHA=a54bd69c94bd34dec17aeac4f7788dd14ec395de | 0 | Tatsächliche öffentliche Analyse ce8ee2e4-958f-4217-b19f-28d91977bd03; Gate OK, fünf tatsächliche OK-Bedingungen |

Beide Record-Verträge und Framework-Links/96 Sprachpaare bestehen. Optionale NGINX-/HAProxy-C17-Hostkompilierung bleibt im Lint-Kontext BLOCKED. Frühe Kontext-, Klassenauswahl-, Source-Digest-, Windows-Archivmodus- und abgeleitete Archivaufbaufehler bleiben erhalten. Offizielle Metadatenwerkzeuge und unabhängiger Vergleich belegen genau einen vorhandenen Quellhash, drei archivierte Spezialistendefinitionen mehr und unveränderte Standardauswahl 50/60. Kein Guard wurde deaktiviert.

## Security-Auswirkung

Der Helfer liest feste öffentliche HTTPS-Endpunkte ohne Token. Keine Schwellen, Befundentscheidungen, Projekteinstellungen, Standardauswahl, Pins oder Runtime-Schutzmaßnahmen ändern sich. Checkout-Identität, saubere Quellen, Projektbindung und unveränderliche Checkout-Action bleiben über den getrennt geprüften Framework-Vertrag geschlossen. API-Fehler und fehlende Gate-Daten bleiben Fehler.

## Runtime-Evidence

Keine Connector-Runtime-, Last- oder Stabilitätsabnahme wird beansprucht. Der Live-Test belegt den öffentlichen API-Helfer für die genannte bereits analysierte Master-Revision; er ist kein gehosteter Lauf des neuen Workflows.

## Bekannte Einschränkungen

Die öffentliche Projekt-API muss lesbar bleiben und eine Analyse der ausgewählten Master-Revision enthalten. Bei geänderten Voraussetzungen schlägt die begrenzte Prüfung fehl. Der erforderliche Framework-Vertrag und offizielle Parent-Pin wurden durch den freigegebenen nativen PR #7 übernommen.

## Verbleibende Risiken

Öffentlicher aktueller Master und Pins bleiben durch den vorbereiteten Branch unverändert. Gehostete aktuelle Head-CI und ein Master-Dispatch nach Übernahme bleiben erforderlich. Gesonderte Updater-Authentifizierung und Host-Namespace-Voraussetzungen liegen außerhalb dieses Quellpatches.

## Nicht ausgeführte Prüfungen mit Begründung

Gehostete Prüfungen des erneuerten nativen PR-Heads und ein Master-Dispatch nach gesondert freizugebender Übernahme des nativen Workflows bleiben erforderlich. Framework-Vertrag und offizieller Pin-Handoff sind übernommen. Produkt-C/C++ und Hostkonfiguration ändern sich nicht; für diese Steuerungsänderung wurde keine zusätzliche Runtime-Kampagne ausgeführt oder beansprucht.

## Finaler Diff- und Review-Status

Die fünf beabsichtigten Pfade und Quelländerungen sind geprüft. Whitespace-Prüfungen und vollständiger lokaler Kandidaten-Quick-Check bestehen. Finale Staging-Pfad- und Sprachpaarprüfungen erfolgen vor Veröffentlichung; gehostete aktuelle Head-Ergebnisse bleiben getrennt. Keine öffentlichen Pin-Änderungen, privaten Rohlogs, Zugangsdaten oder Befunddetails werden aufgenommen.

Nach dem ausdrücklich freigegebenen nativen PR #7 übernimmt dieser Branch master `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` und den offiziellen Framework `5b5f996a1d69e474e567ed52c6f7645d87bec4f1` durch einen normalen Branch-Merge. Der vollständige Kandidatenlauf `make quick-check` besteht für `c3d9fccca8102ff42ad82b3ee23283d5a23aa507` mit exakt dieser Framework-Revision, einschließlich registrierter Ausführungszählung und Workflowprüfungen. Dies sind lokale Ergebnisse; gehostete Prüfungen des danach veröffentlichten Heads bleiben getrennt. Nur dieses Sprachpaar ändert sich nach diesem Lauf. Keine manuelle Pin-Änderung, History-Umschreibung, zusätzliche Befundveröffentlichung oder automatische Masterintegration ist enthalten.
