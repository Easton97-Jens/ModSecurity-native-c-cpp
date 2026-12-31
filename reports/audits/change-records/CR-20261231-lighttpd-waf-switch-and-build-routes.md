# Change Record: CR-20261231-lighttpd-waf-switch-and-build-routes

**Language:** English | [Deutsch](CR-20261231-lighttpd-waf-switch-and-build-routes.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-lighttpd-waf-switch-and-build-routes |
| Date (UTC) | 2026-12-31 |
| Base revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation and problem statement

A review of master `0624429` found that lighttpd inspects nothing and logs nothing when `msconnector.enabled = "enable"` is set but the runtime file has no `enabled=on`. The generated lighttpd build guide produced exactly that configuration.

`make build-lighttpd` built the stock module, which failed to compile, although the documentation names it for the patched host. `make build-haproxy` called the overlay build without a HAProxy source. The scheduled No-CRS run 52735468882 failed on both.

The README and the readiness report also looked contradictory, and security links pointed to the former repository.

## Acceptance criteria

- lighttpd reports at startup and with `-tt` that nothing is inspected when the runtime switch is off.
- The stock and the patched module compile.
- `make build-haproxy` and `make build-lighttpd` use the build stages of the pinned Framework.
- The build guide configuration blocks its test rule.
- Security links name this repository.

## Implementation decision and rationale

The runtime default stays `off`, and an explicit `enabled=off` stays valid, so startup is not refused. A startup warning makes the state visible without breaking existing configurations.

`response_body_aborted` moves out of the patched-only part of `handler_ctx`, because common code reads it. It stays 0 on a stock host.

The root Makefile no longer overrides `build-lighttpd` and `build-haproxy`. Both now reach the Framework stage, which provisions the sources and selects the patched lighttpd host.

The readiness table keeps `NOT EXECUTED`, because no canonical run exists. Both documents now say that the load acceptance and the canonical core are separate.

## Changed files

`connectors/lighttpd/module/mod_msconnector.c`, `Makefile`, `scripts/generate_compiler_guides.py`, `.github/ISSUE_TEMPLATE/config.yml`, and these pairs: `README.md`, `SECURITY.md`, `docs/build/compilers/lighttpd.md` (generated), `docs/connectors/lighttpd.md`, `reports/current/readiness.md`, and this record, each with its `.de.md` companion.

## Commands executed

- `sh connectors/lighttpd/build/build_module.sh` with lighttpd 1.4.85: exit 1 before the change and exit 0 after it in stock mode; exit 0 in patched mode.
- Loopback request to `/blocked` on the patched host: 404 plus the warning without `enabled=on` and with `enabled=off`; 403 without a warning with `enabled=on`.
- `lighttpd -tt` without `enabled=on`: prints the warning, exit 0.
- `make check-bilingual-docs`, `make check-doc-links`, `make check-connector-config-reference`, `make check-lighttpd-common-adoption`, `make check-remaining-connectors-host-integration`, `make check-remaining-connectors-build-wiring`: exit 0.
- `python3 ci/tools/check-readiness-evidence.py`: exit 0.
- `make build-haproxy` and `make build-lighttpd` with runtime builds and downloads allowed: exit 0.
- No-CRS workflow run 52939778203 on commit `ea8a56cc`: Apache, HAProxy and lighttpd passed; NGINX was blocked, exit 77.
- `make runtime-smoke-nginx` locally as root: blocked, exit 77, with the docroot message quoted under known limitations.

## Security impact

A lighttpd host whose WAF is off by configuration now says so. Defaults and rule handling do not change. Hosts that already run without `enabled=on` stay uninspected until the operator sets it.

## Runtime evidence

No canonical runtime evidence was collected or claimed. A local loopback check with lighttpd 1.4.85 and libModSecurity 3.0.18 is listed above.

## Known limitations

The warning does not stop startup, and `lighttpd -tt` still exits with 0. NGINX stays blocked in the No-CRS workflow, as on master. The pinned Framework enables the NGINX docroot projection in `run-no-crs-baseline.sh` without passing a path (`NGINX docroot projection requires an explicit safe parent and fresh root`). The harness also requires root, which that job does not provide. Both need a Framework change.

## Remaining risks

Automation that relied on `make build-lighttpd` building the stock module must call `make -C connectors/lighttpd build-lighttpd-connector`.

## Checks not run and rationale

The complete `make lint` and `make quick-check` were not run locally; the pull request checks cover them. The No-CRS workflow was not repeated after the last commit, which changes only this record.

## Final diff and review status

The diff contains only the files listed above. No Framework gitlink or revision pin changes.
