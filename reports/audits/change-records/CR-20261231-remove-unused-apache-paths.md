# Change Record: CR-20261231-remove-unused-apache-paths

**Language:** English | [Deutsch](CR-20261231-remove-unused-apache-paths.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-remove-unused-apache-paths |
| Date (UTC) | 2026-12-31 |
| Base revision | `0bd9d67ec496973b30b3bbf3d90270bcbc344f6e` |

## Motivation and problem statement

Framework tests required three pieces of code that the product never runs. With Framework pull request 6 they no longer do, so the code can go.

## Acceptance criteria

The Apache connector compiles without new warnings, the active request path is unchanged, and the Framework checks pass with the Framework revision that contains pull request 6.

## Implementation decision and rationale

`hook_request_early` only returned `DECLINED`; its other branches led to `#error`. The full request and response mapper in `msc_apache_mapper.c` had no caller; the target and socket helpers that the module uses stay. Request and response headers are now counted by one function, `msc_apache_header_metrics`, instead of two copies with the same limits.

Framework pull request 6 and the submodule update (pull request 32) are merged. This change does not touch the Framework pin itself.

## Changed files

- `connectors/apache/src/mod_security3.c`, `mod_security3.h`, `msc_filters.c`, `msc_filters.h`, `msc_apache_mapper.c`, `msc_apache_mapper.h`
- `scripts/generate_connector_guides.py` is deleted; it had no caller and wrote to directories that do not exist.

## Commands executed

- Compilation of all Apache sources with `-Wall -Wextra`: no warning.
- `make -i quick-check` with the pinned Framework revision `6ec0a94`: no failed check.
- On-demand Framework test modules that read the changed areas, run before the submodule update with the branch of Framework pull request 6: apart from the tests for the removed code, which are skipped, the only new errors were four workflow tests that needed the Framework revision pins from that update.

## Security impact

Header limits, connection handling and fail-closed behavior of the active path are unchanged.

## Runtime evidence

No runtime evidence was collected or claimed.

## Known limitations

No limitation is known.

## Remaining risks

No further risk is known.

## Checks not run and rationale

No live host was started locally; the pull request CI runs the Apache host tests.

## Final diff and review status

The author reviewed the full diff. Review by the owner and the CI result are recorded in the pull request.
