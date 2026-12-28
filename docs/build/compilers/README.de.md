<!-- Generated from scripts/generate_compiler_guides.py; do not edit directly. -->

# Compiler-, Source-Build- und Paketwege

**Sprache:** [English](README.md) | Deutsch

## Zweck

Jeder Detailguide beginnt mit einem eigenständigen Source-Build und der
Laufzeitinstallation ohne internen Builder; der optionale Framework-Testweg
folgt in Abschnitt 12. Ein Build, Link,
Config-Check, Start oder Paketinstallationsresultat ist für sich allein keine
Runtime-, CRS-, Sicherheits-, Produktions- oder Vollmatrix-Evidence.

## Gemeinsamer Einstieg

Vor jedem Connector zuerst [libmodsecurity v3 bauen](libmodsecurity.de.md).
Der Einsteigerablauf steht nur dort; die Connector-Guides beginnen danach mit
ihrem jeweiligen Host und Connector.

## Entscheidungsmatrix

| Connector | Testweg | Source-Build | Paketstatus | Ausgewählter Kernpfad |
| --- | --- | --- | --- | --- |
| [Apache HTTP Server](apache.de.md) | `make build-apache` | `Autotools + APXS → mod_security3.so` | `package-assisted source build` | `native-httpd-module` |
| [NGINX](nginx.de.md) | `make build-nginx` | `./configure + make modules → ngx_http_modsecurity_module.so` | `package-assisted source build` | `native-nginx-http-module` |
| [HAProxy](haproxy.de.md) | `make build-haproxy` | `patch + make → haproxy` | `package-assisted source build` | `native-htx-filter` |
| [lighttpd](lighttpd.de.md) | `make build-lighttpd` | `patch + ./configure + make + cc → lighttpd + mod_msconnector.so` | `selected profile not available package-only` | `patched-native` |

## Entscheidungsbaum

Nur testen?
→ Repository-Testweg verwenden.

Eigene Builds oder Änderungen entwickeln?
→ Abschnitte 4–10 des jeweiligen Guides verwenden; Framework nicht nötig.

Systempakete für Host und Abhängigkeiten verwenden?
→ Paketweg prüfen, Verfügbarkeit vor Installation abfragen und v3/ABI validieren.

Benötigt der Kernpfad Hostpatch, Modul, Middleware oder Service?
→ Paketgestützten Source-Build verwenden, kein Standardpaket als gleichwertig ausgeben.

## Externe Arbeitsverzeichnisse

Für die optionalen Repository-Tests gilt:

```sh
export VERIFIED_RUN_PARENT="$HOME/modsecurity-connector-work"
```

Der externe Stamm liegt außerhalb des Checkouts, enthält Build-, Cache-,
Runtime-, Log- und Evidence-Dateien und sollte keine Secrets im Namen tragen.
Siehe auch [den Connectorüberblick](overview.de.md), die
[Variablenreferenz](../../reference/variables.de.md) und die
[Test-/Evidence-Grenzen](../../testing-and-evidence.de.md).
