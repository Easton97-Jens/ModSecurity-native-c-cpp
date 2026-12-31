# Change Record: CR-20261231-remove-dead-code

**Sprache:** [English](CR-20261231-remove-dead-code.md) | Deutsch

## Identität

| Feld | Wert |
| --- | --- |
| Change-ID | CR-20261231-remove-dead-code |
| Datum (UTC) | 2026-12-31 |
| Basis-Revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation und Problemstellung

Der Owner hat darum gebeten, veralteten Code zu suchen und danach zu entfernen. Funktionen, abgeschaltete Präprozessorblöcke und Dokumentationsgeneratoren ohne Aufrufer machen die Connectoren schwerer lesbar und prüfbar.

## Akzeptanzkriterien

Entfernt wird nur Code ohne Aufrufer. Alle vier Connectoren kompilieren ohne neue Warnungen, die Common-Unit-Tests bestehen, die erzeugten Compiler-Anleitungen bleiben bytegleich, und jede Framework-Prüfung liefert dasselbe Ergebnis wie auf der Basisrevision. Standardverhalten, Direktiven und Logformate bleiben unverändert.

## Implementierungsentscheidung und Begründung

Eine Funktion gilt als tot, wenn weder das Produkt noch dessen Tests noch das gepinnte Framework sie nennen und der Linker sie mit `--gc-sections` verwirft. `msconnector_runtime_config_snapshot_get` bleibt, weil Pull Request 26 sie verwendet. `msconnector_non_crypto_hash_bytes` und `msconnector_non_crypto_hash_string` bleiben, weil `check-common-security-contract` die `non_crypto`-Namen verlangt.

`common/src/transaction.c` ruft jetzt `msconnector_decision_init` auf, statt eine eigene identische Kopie zu führen. Die Apache-Zweige für httpd 2.2 sind entfernt: Das Modul bindet `ap_expr.h` ein, das es erst seit 2.4 gibt, sie konnten also nie kompilieren. Der Ersatzname, den HAProxy an libModSecurity übergibt, nennt nicht mehr SPOA; der HTX-Filter setzt immer einen eigenen Namen, zur Laufzeit ist das also nicht sichtbar.

Code, den Framework-Tests noch lesen, bleibt hier unberührt. Dafür ist zuerst eine Änderung im Framework nötig.

## Geänderte Dateien

- `common/`: 17 unbenutzte Funktionen mit ihren Prototypen, die unbenutzten Makros `MSCONNECTOR_OPTION_*` und der unbenutzte Header `intervention.hpp`.
- `connectors/apache/src/`: zwei `#if 0`-Blöcke, Zweige für httpd 2.2, `send_error_bucket` und `pass_error_bucket`, zwei unbenutzte Makros.
- `connectors/nginx/src/`: drei `#if 0`-Blöcke, `ngx_http_modsecurity_map_response`, ein unbenutztes Versionsmakro.
- `connectors/haproxy/src/`: `haproxy_modsecurity_transaction_process_response_body`, der Ersatzname.
- `connectors/profile_registry.*`: `msconnector_profile_registry_find_route`.
- `scripts/generate_compiler_guides.py`: 17 unerreichbare Funktionen und die nur von ihnen benutzten Konstanten. `scripts/generate_current_documentation.py` ist gelöscht; es hatte keinen Aufrufer und schrieb in Verzeichnisse, die es nicht mehr gibt.
- `examples/lighttpd/patched/*/msconnector-runtime.conf` und ADR-006 (Englisch und Deutsch): Dort steht jetzt, dass das lighttpd-Modul `use_error_log` nicht verwendet; die Beispiele sagen dasselbe für `late_intervention_timeout`.

## Ausgeführte Befehle

Jeder Befehl lief auf der Basisrevision und mit dieser Änderung, mit Python 3.15.3, GCC 13 und libModSecurity 3.0.18.

- `make -i quick-check`: in beiden Läufen keine fehlgeschlagene Prüfung. Der erste Lauf mit dieser Änderung scheiterte in `check-common-security-contract`, weil die beiden `non_crypto`-Hashfunktionen fehlten; sie sind wieder da, und die Prüfung besteht.
- `sh common/tests/run-unit-tests.sh` (plain, ASan und UBSan): auf beiden bestanden.
- Übersetzung der Quellen von Apache, HAProxy und Common mit `-Wall -Wextra` (Common zusätzlich mit `-Wconversion -Werror`): auf beiden keine Warnung.
- Dynamisches NGINX-Modul (`auto/configure --add-dynamic-module`, `make modules`): baut auf beiden ohne Warnung.
- `scripts/generate_compiler_guides.py`: Die erzeugten Anleitungen sind auf beiden mit den eingecheckten identisch.
- On-Demand-Testmodule des Frameworks, die Common, Apache, NGINX, HAProxy oder den Anleitungsgenerator lesen (`ON_DEMAND_TESTS=1`, 178 Module, rund 1.800 Testergebnisse): auf beiden dieselben Ergebnisse. Rund 240 Ergebnisse schlagen in dieser Umgebung auch auf der Basisrevision fehl; diese Änderung fügt keines hinzu.
- `git diff --check`: bestanden.

## Security-Auswirkung

Keine Validierung, kein Limit, kein Standardwert und kein Logfeld ändert sich. Es wird kein aktiver Codepfad entfernt. Die Korrektur der Dokumentation ist für Betreiber wichtig: Auf lighttpd haben `use_error_log` und `late_intervention_timeout` keine Wirkung.

## Runtime-Evidence

Es wurde keine Runtime-Evidence erhoben oder beansprucht.

## Bekannte Einschränkungen

Externer Code, der gegen die entfernten Common-Funktionen linkt, lässt sich nicht mehr bauen. In den beiden Repositories ist kein solcher Verbraucher bekannt. Die unbenutzte One-Shot-API von HAProxy, der unbenutzte Apache-Mapper und `scripts/generate_connector_guides.py` bleiben, weil Framework-Tests sie lesen.

## Verbleibende Risiken

Pull Request 26 ändert Text in einer Funktion von `scripts/generate_compiler_guides.py`, die diese Änderung löscht. Wer als Zweites gemergt wird, löst diesen Konflikt, indem die Löschung bestehen bleibt.

## Nicht ausgeführte Prüfungen mit Begründung

Lokal lief kein Test mit einem laufenden Apache, NGINX, HAProxy oder lighttpd; die Host-Jobs deckt die CI des Pull Requests ab. Die Framework-Suiten für Berichte und Release-Governance außerhalb von `quick-check` liefen nicht, weil sich keine von ihnen gelesene Datei geändert hat. `test_nginx_common_adoption` wurde auf keiner der beiden Revisionen innerhalb von 280 Sekunden fertig; die Adoptionsprüfung, die es testet, besteht in `quick-check`.

## Finaler Diff- und Review-Status

Der Autor hat den vollständigen Diff geprüft. Das Review durch den Owner und das CI-Ergebnis stehen im Pull Request.
