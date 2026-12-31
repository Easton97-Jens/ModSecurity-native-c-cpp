# Change Record: CR-20261231-audit-log-config-reload-capabilities

**Language:** English | [Deutsch](CR-20261231-audit-log-config-reload-capabilities.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-audit-log-config-reload-capabilities |
| Date (UTC) | 2026-12-31 |
| Base revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation and problem statement

The TODO lists of all four connectors ask for capability flags for the audit
log and for a reload. `capabilities.json` had no names for them.

## Acceptance criteria

- All four manifests declare `audit_log` and `config_reload`.
- The manifest check of the Framework accepts both names.
- No flag claims `verified`.

## Implementation decision and rationale

Both flags are `implemented_not_asserted`: the behavior was seen in a local live
test, but no canonical run covers it. The Framework change and the submodule
update are separate deliveries and come first.

## Changed files

`capabilities.json`, `TODO.md`, and `TODO.de.md` of Apache, NGINX, HAProxy, and
lighttpd, and this paired record. No product code, no gitlink, and no pin.

## Commands executed

| Command | Result |
| --- | --- |
| `connector_capabilities.py check` of the changed Framework | exit 0, 4 connectors, 62 capabilities |
| `new-change-record.py check` | exit 0 |
| `git diff --check` | exit 0 |

## Security impact

None. Metadata and documentation only.

## Runtime evidence

Local live tests on 2026-12-31 with libModSecurity 3.0.18, one host at a time on
loopback. They are not canonical evidence and have no run ID.

| Host | Audit entry with rule ID 1100001 after a `403` | One reload with 4 workers | Repeated reloads |
| --- | --- | --- | --- |
| Apache 2.4.72, rules at server level | present | 0 failed requests, 3 of 3 runs | 60 reloads, 0 of 75819 requests failed |
| NGINX 1.31.11 | present | 0 failed requests | 20 reloads, 0 of 166828 requests failed |
| HAProxy 3.2.28 | present | 0 failed requests | 20 reloads, 0 of 29308 requests failed |
| lighttpd 1.4.85 with the connector patches | present | 0 failed requests | 20 reloads, 0 of 56853 requests failed |

## Known limitations

The Apache result covers rules loaded at server level only. No statement is made about other configuration scopes.
The reload case has no canonical executor for any connector.

## Remaining risks

The manifest check fails while the Framework pin does not know both names. The
submodule update must be merged before this change.

## Checks not run and rationale

No canonical no-CRS run and no CRS run: this change promotes no capability.

## Final diff and review status

The author reviewed the final diff. Independent review and CI are open.
