# Change Record: CR-20261231-remove-dead-code

**Language:** English | [Deutsch](CR-20261231-remove-dead-code.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-remove-dead-code |
| Date (UTC) | 2026-12-31 |
| Base revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation and problem statement

The owner asked for outdated code to be found and then removed. Functions, disabled preprocessor blocks and documentation generators without any caller make the connectors harder to read and review.

## Acceptance criteria

Only code without a caller is removed. All four connectors compile without new warnings, the Common unit tests pass, the generated compiler guides stay byte-identical, and every Framework check gives the same result as on the base revision. Default behavior, directives and log formats stay unchanged.

## Implementation decision and rationale

A function counts as dead when neither the product, its tests nor the pinned Framework names it and the linker drops it with `--gc-sections`. `msconnector_runtime_config_snapshot_get` stays because pull request 26 uses it. `msconnector_non_crypto_hash_bytes` and `msconnector_non_crypto_hash_string` stay because `check-common-security-contract` requires the `non_crypto` names.

`common/src/transaction.c` now calls `msconnector_decision_init` instead of its own identical copy. The Apache branches for httpd 2.2 are removed: the module includes `ap_expr.h`, which exists only since 2.4, so they could never compile. The fallback name that HAProxy passes to libModSecurity no longer says SPOA; the HTX filter always sets its own name, so this is not visible at run time.

Code that Framework tests still read is not touched here. It needs a Framework change first.

## Changed files

- `common/`: 17 unused functions with their prototypes, the unused `MSCONNECTOR_OPTION_*` macros and the unused header `intervention.hpp`.
- `connectors/apache/src/`: two `#if 0` blocks, httpd 2.2 branches, `send_error_bucket` and `pass_error_bucket`, two unused macros.
- `connectors/nginx/src/`: three `#if 0` blocks, `ngx_http_modsecurity_map_response`, an unused version macro.
- `connectors/haproxy/src/`: `haproxy_modsecurity_transaction_process_response_body`, the fallback name.
- `connectors/profile_registry.*`: `msconnector_profile_registry_find_route`.
- `scripts/generate_compiler_guides.py`: 17 unreachable functions and the constants only they used. `scripts/generate_current_documentation.py` is deleted; it had no caller and wrote to directories that no longer exist.
- `examples/lighttpd/patched/*/msconnector-runtime.conf` and ADR-006 (English and German): they now say that the lighttpd module does not use `use_error_log`; the examples say the same for `late_intervention_timeout`.

## Commands executed

Every command ran on the base revision and on this change, with Python 3.15.3, GCC 13 and libModSecurity 3.0.18.

- `make -i quick-check`: no failed check in either run. The first run of this change failed in `check-common-security-contract` because the two `non_crypto` hash functions were missing; they were restored and the check passes.
- `sh common/tests/run-unit-tests.sh` (plain, ASan and UBSan): pass on both.
- Compilation of the Apache, HAProxy and Common sources with `-Wall -Wextra` (Common also with `-Wconversion -Werror`): no warning on both.
- NGINX dynamic module (`auto/configure --add-dynamic-module`, `make modules`): builds on both without a warning.
- `scripts/generate_compiler_guides.py`: the generated guides are identical to the committed ones on both.
- On-demand Framework test modules that read Common, Apache, NGINX, HAProxy or the guide generator (`ON_DEMAND_TESTS=1`, 178 modules, about 1,800 test results): same results on both. About 240 results fail in this environment on the base revision as well; this change adds none.
- `git diff --check`: pass.

## Security impact

No validation, limit, default or log field changes. No active code path is removed. The documentation correction matters for operators: on lighttpd, `use_error_log` and `late_intervention_timeout` have no effect.

## Runtime evidence

No runtime evidence was collected or claimed.

## Known limitations

External code that links against the removed Common functions no longer builds. No such consumer is known in the two repositories. The unused HAProxy one-shot API, the unused Apache mapper and `scripts/generate_connector_guides.py` remain, because Framework tests read them.

## Remaining risks

Pull request 26 changes text inside a function of `scripts/generate_compiler_guides.py` that this change deletes. Whoever merges second resolves that conflict by keeping the deletion.

## Checks not run and rationale

No live host run was made locally with a running Apache, NGINX, HAProxy or lighttpd; the pull request CI covers the host jobs. The Framework suites for reports and release governance outside `quick-check` were not run, because no file they read changed. `test_nginx_common_adoption` did not finish within 280 seconds on either revision; the adoption check it exercises passes in `quick-check`.

## Final diff and review status

The author reviewed the full diff. Review by the owner and the CI result are recorded in the pull request.
