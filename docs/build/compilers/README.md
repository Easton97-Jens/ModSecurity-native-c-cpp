<!-- Generated from scripts/generate_compiler_guides.py; do not edit directly. -->

# Compiler, source-build, and package paths

**Language:** English | [Deutsch](README.de.md)

## Purpose

Each detailed guide starts with a standalone source build and runtime
installation without an internal builder; the optional Framework test path
follows in Section 12. A build, link, config check, start, or
package-install result alone is not runtime, CRS, security, production, or
full-matrix evidence.

## Shared starting point

Before any connector, [build libmodsecurity v3](libmodsecurity.md). The
beginner sequence exists only there; the connector guides then start with their
own host and connector.

## Decision matrix

| Connector | Test path | Source build | Package status | Selected core path |
| --- | --- | --- | --- | --- |
| [Apache HTTP Server](apache.md) | `make build-apache` | `Autotools + APXS → mod_security3.so` | `package-assisted source build` | `native-httpd-module` |
| [NGINX](nginx.md) | `make build-nginx` | `./configure + make modules → ngx_http_modsecurity_module.so` | `package-assisted source build` | `native-nginx-http-module` |
| [HAProxy](haproxy.md) | `make build-haproxy` | `patch + make → haproxy` | `package-assisted source build` | `native-htx-filter` |
| [lighttpd](lighttpd.md) | `make build-lighttpd` | `patch + ./configure + make + cc → lighttpd + mod_msconnector.so` | `selected profile not available package-only` | `patched-native` |

## Decision tree

Only need to test?
→ Use the repository test path.

Developing a build or change?
→ Use Sections 4–10 of the selected guide; no Framework is needed.

Need system packages for host and dependencies?
→ Check the package path, query availability before installation, and validate v3/ABI.

Does the core path need a host patch, module, middleware, or service?
→ Use a package-assisted source build; do not present a standard package as equivalent.

## External work directories

For the optional repository tests:

```sh
export VERIFIED_RUN_PARENT="$HOME/modsecurity-connector-work"
```

The external parent stays outside the checkout, holds build, cache, runtime,
log, and evidence files, and should not contain secrets in its name. See the
[connector overview](overview.md), [variable reference](../../reference/variables.md),
and [testing/evidence boundary](../../testing-and-evidence.md).
