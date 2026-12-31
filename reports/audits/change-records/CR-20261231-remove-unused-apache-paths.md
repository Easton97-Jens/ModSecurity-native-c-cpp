# Change Record: CR-20261231-remove-unused-apache-paths

**Language:** English | [Deutsch](CR-20261231-remove-unused-apache-paths.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-remove-unused-apache-paths |
| Date (UTC) | 2026-12-31 |
| Base revision | `611ed5cc7d5cddaf4fabdab0b9726c730b41a471` |

## Motivation and problem statement

Framework tests required three pieces of code that the product never runs. With Framework pull request 6 they no longer do, so the code can go.

## Acceptance criteria

The Apache connector compiles without new warnings, the active request path is unchanged, and the Framework checks pass with the Framework revision that contains pull request 6.

## Implementation decision and rationale

`hook_request_early` only returned `DECLINED`; its other branches led to `#error`. The full request and response mapper in `msc_apache_mapper.c` had no caller; the target and socket helpers that the module uses stay. Request and response headers are now counted by one function, `msc_apache_header_metrics`, instead of two copies with the same limits.

This change waits for Framework pull request 6 and the separate submodule update. It does not change the Framework pin itself.

## Changed files

- `connectors/apache/src/mod_security3.c`, `mod_security3.h`, `msc_filters.c`, `msc_filters.h`, `msc_apache_mapper.c`, `msc_apache_mapper.h`
- `scripts/generate_connector_guides.py` is deleted; it had no caller and wrote to directories that do not exist.

## Commands executed

- Compilation of all Apache sources with `-Wall -Wextra`: no warning.
- `make -i quick-check` with the Framework branch of pull request 6: no failed check.
- On-demand Framework test modules that read the changed areas, with the same Framework branch: apart from the tests for the removed code, which are skipped, the only new errors are four workflow tests. They need the Framework revision pins that the submodule update will set.

## Security impact

Header limits, connection handling and fail-closed behavior of the active path are unchanged.

## Runtime evidence

No runtime evidence was collected or claimed.

## Known limitations

Until the submodule update is merged, the checks of this pull request fail, because the pinned Framework still requires the removed code.

## Remaining risks

No further risk is known.

## Checks not run and rationale

No live host was started locally. The complete check runs again after the submodule update.

## Final diff and review status

The author reviewed the full diff. Review by the owner and the CI result are recorded in the pull request.
