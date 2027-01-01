# Change Record: CR-20261231-remove-unused-common-code

**Language:** English | [Deutsch](CR-20261231-remove-unused-common-code.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-remove-unused-common-code |
| Date (UTC) | 2026-12-31 |
| Base revision | `1651a59a82f08d76aafc8e818828b052dab2485c` |

## Motivation and problem statement

`common/` may only contain active code that the connectors use. About 88 functions, several headers and all C++ wrappers were called only by tests.

## Acceptance criteria

No connector calls a removed function, all shared sources and connector build lists compile and link without them, and the behavior of the connectors does not change.

## Implementation decision and rationale

Every function was checked for callers in the four connectors, the shared runtime and the profile registry. Functions that only tests call are deleted together with their declarations and with helpers that became unused. Files without remaining content are deleted and removed from the build lists of Apache, NGINX and HAProxy. `capabilities.h`, `origin.h` and `adapter_metadata.h` stay because the connector metadata uses their types.

There is no replacement interface. Outside users of these undocumented helpers must copy what they need.

## Changed files

- `common/src`, `common/include/msconnector`: unused functions removed; `limits.c`, `adapter_metadata.c`, `origin.c`, `redaction.c`, `transaction.c`, `crs.c`, `capabilities.c`, `phase_release.h`, `crs.h`, `logging.h`, `redaction.h`, `transaction.h` and the seven `.hpp` files deleted
- `common/tests`: tests use the remaining functions; `phase_release_test.c` deleted
- Build lists: `connectors/apache/build/apxs-wrapper.in`, `connectors/haproxy/Makefile`, `connectors/haproxy/htx-overlay/build-overlay.sh`, `connectors/haproxy/htx-overlay/haproxy-makefile.patch`, `connectors/nginx/config`
- `connectors/haproxy/src/haproxy_modsecurity_binding.h`: unused CRS field removed
- `connectors/profile_registry.c`, `connectors/profile_registry.h`: list function without a caller removed
- `common/README.md`, `common/README.de.md`

## Commands executed

- Compilation of `common/src`, `common/runtime` and the profile registry with `-Wall -Wextra -Werror`: no warning.
- Link check of all connector objects: no unresolved shared symbol.
- `common/tests/run-unit-tests.sh`, plain and with AddressSanitizer and UndefinedBehaviorSanitizer: pass.
- 160 Framework test modules with Framework pull request 12: the same results as before the change (126 pass, 34 fail before and after).

## Security impact

The active redaction, limits, header validation and event handling are unchanged. The removed checks had no caller in a connector, so no protection is lost.

## Runtime evidence

No runtime evidence was collected or claimed.

## Known limitations

Thirteen functions in `common/runtime` that only tests call stay for now. They are handled together with the planned split of the shared runtime.

## Remaining risks

Code outside this repository that used the removed headers no longer compiles. No such user is known.

## Checks not run and rationale

No live host was started locally; the pull request CI runs the host tests. The lighttpd module could not be compiled locally because its host headers are missing.

## Final diff and review status

The author reviewed the full diff. Review by the owner and the CI result are recorded in the pull request.
