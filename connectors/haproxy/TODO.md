# HAProxy connector: state and open work

**Language:** English | [Deutsch](TODO.de.md)

Status: native HAProxy HTX filter, tested with HTTP/1.1, HTTP/2, and HTTP/3

The [README table](../../README.md#what-each-connector-can-do) compares all
four connectors. This page describes each open task for HAProxy: why it
matters, how far it is, what has to be done, and when it is finished.

<!-- release-retest-metrics -->
## Retest qualification (2027-01-01 UTC)

**Current load evidence:** All six profiles for this connector pass independent recounting: `safe`, `strict`, `off`, without CRS and with CRS PL1; each 600 real seconds with 10000 continuously renewed client slots. There are 1596991 correct measured requests, no request errors, unexpected 5xx, OOM or worker changes. Tested quota for the complete group including client, backend and proof processing: 4 GiB; highest peak 1.972 GiB. This is not a minimum connector requirement.

**Source binding and scope:** Load measurements retain Native `3670f849d775b8f8b73074aa295b15ba2c86966c` and Framework `f4437881f8b539a1892f92154a00518d5ae35d65` as the actual tested tuple. [SOURCE-LOCK.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SOURCE-LOCK.json) records applicability to the released product code. The [common readiness report](../../reports/current/readiness.md) records current selected-core qualification and its actual run ID; the steps below define its completion conditions.

**Interpretation:** H1 GET with unique small responses, an intentional ten-second backend delay and continuously renewed slots. P95/P99 include that delay and are not pure connector latency. Open backend requests are observed separately from slots. Earlier unsuccessful or aborted attempts remain unqualified; their verdicts are not replaced. Raw receipts stay private.

**Resource recovery:** After 60 idle seconds the combined cold-start condition is observed in 0/6 profiles: descriptors 6/6, RSS sum 0/6. RSS sums can count shared pages more than once. These observations are separate from passed 600-second profiles; the original broader recovery condition and historical comparison matrix are not marked complete by implication.

[Verified load summary](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.md), [JSON values](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.csv) and [checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SHA256SUMS) belong to qualification of `v0.2.0`. v0.1.0 remains an unchanged historical release.

<a id="current-maintenance-status-2026-12-30-utc"></a>
## Historical v0.1.0 qualification (2026-12-30 UTC)

Qualified release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. The final integrated product revision is qualified; old `07c5dbe` candidate and pending Framework follow-up descriptions are superseded. The default selection remains 66 executions / 100 cases; this documentation update does not promote capability flags.

This connector passed six additional full 600-second profiles with 10000 continuously active client slots each: Safe/Strict/Off without CRS and with CRS PL1, totaling 1496326 correct requests inside the measurement windows. No request errors, unexpected 5xx, OOM or worker replacement. Actual open backend requests are reported separately from client slots. Whole-test-group RAM including client/backend: tested cap 4 GiB, maximum peak 1.972 GiB. This is not a connector minimum requirement.

The [qualification report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.md), [individual measurements](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [complete load-test proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) and [checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) are published. The package includes original drivers, all synthetic per-request records and observation series, plus `verify_receipts.py` for offline verification. Earlier reference stability runs and separate performance gates at 128 active transfers retain their own scope.

The published 10000-slot run uses H1 GET with small unique responses and a deliberate ten-second backend delay. The additional H1/H2c comparison matrix has now executed; its actual scope, remaining unqualified cells, resource recovery and publication are recorded in the load-test section below. Canonical promotion and remaining functional tasks stay separate.


## Task overview

| No. | Task | Priority |
| --- | --- | --- |
| 1 | [Record the evidence run for HAProxy](#1-record-the-evidence-run-for-haproxy) | High |
| 2 | [Accept rules directly in the HAProxy configuration](#2-accept-rules-directly-in-the-haproxy-configuration) | Medium |
| 3 | [Move the live test into the Framework](#3-move-the-live-test-into-the-framework) | Medium |
| 5 | [Run load tests](#5-run-load-tests) | Medium |
| 7 | [Correct an outdated capability reason](#7-correct-an-outdated-capability-reason) | Low |
| 8 | [Add capability flags for audit log and reload](#8-add-capability-flags-for-audit-log-and-reload) | Low |

## Done

### Completed release and load qualification

- [x] Qualify integrated release product revision `aeff626f387fa9dc577f9f41cc4457329cdf2471`.
- [x] Run Safe/Strict/Off without CRS and with CRS PL1 for 600 seconds each with 10000 continuously renewed slots.
- [x] Complete 1496326 requests for this connector inside its windows; zero errors, unexpected 5xx, OOM or worker replacement.
- [x] Publish original drivers, receipts, observation series, results and checksums as release assets.
- [x] Pass offline verification of the complete evidence package.


The following table describes historical checks from 2026-12-25. It is not a new qualification of the current candidate; use the current maintenance status and linked revision-bound evidence.

Tested on 2026-12-25 on a running HAProxy 3.2.28 with the HTX overlay and
libModSecurity 3.0.18. All listed checks passed.

| Area | What was checked |
| --- | --- |
| Phases 1 to 4 | 171 checks in each of the modes `safe`, `strict`, and `off`: allow, deny with `403`, and redirect |
| Protocols | HTTP/1.1 and HTTP/2, each with and without TLS, and HTTP/3 (216 checks with HTTP/3) |
| Response sizes | Responses from 0 bytes to 16 MB, measured with the earlier response hold; repeat this for the current behavior |
| Request bodies | `Content-Length` and chunked, slow clients, bodies over the limit, broken chunks, and both headers at once |
| Compression by the host | 40 checks. Phase 4 sees the uncompressed text when the filter stands before `filter compression`. |
| OWASP CRS 4.30.0 | 24 checks: normal requests pass, attacks are blocked |
| Operation | 8 checks: audit log, reload under traffic without a failed request, refusal of a broken rules file |
| Aborted clients | 400 connections closed at different points: the host keeps running and releases its descriptors |

Code and build:

- [x] The 5 failing HAProxy test modules prove their contract again. They were
  repaired in [Framework pull request 9](https://github.com/Easton97-Jens/ModSecurity-native-test-framework/pull/9).
- [x] The version-checked HTX overlay and the libModSecurity binding are the
  only product path in the host.
- [x] `haproxy -c` loads the rules file and reports a broken rule.

### 4. Repair the opt-in HTTP/2 acceptance run

**Why:** This Framework run checks HTTP/2 frame by frame. Its earlier startup and observation failures have been corrected and the maintained run is recorded.

**State:** Done. The maintained native H2 acceptance passed all twelve cases and the clean source-bound bundle; the integrated P4 follow-up and runtime receipts are recorded in the [Change Record](../../reports/audits/change-records/CR-20261229-native-todo-phase4-observations.md). This is not a 10000-slot H2 load qualification.

**Steps:**

- [x] Move `load_json` and `read_text` into a shared Framework module.
- [x] Adapt the build script `prepare-haproxy-h2-test-build.py` to the current
  overlay.
- [x] Run all scenarios, including multiplexing and a stream reset.

**Files:** Framework:
`connector_suite/adapters/haproxy/harness/haproxy_h2_acceptance.py`,
`ci/provisioning/prepare-haproxy-h2-test-build.py`

**Done when:** The run ends with exit code 0 against the current overlay build.

## Tasks in detail

### 1. Record the evidence run for HAProxy

**Why:** Evidence must name the actual native host profile, selected cases, source revisions and run. A valid failure report is not a passed host qualification.

**Completion status:** The [current readiness report](../../reports/current/readiness.md) is the common status source for the selected core of all four connectors. It names the revision and run ID actually checked. A `status=none` or `status=stale` stamp is not a current runtime promotion. This keeps the outcome from depending on four separately maintained copies of the same result counts.

**Profile and procedure:** The selected integration is `native-htx-filter`. Prerequisites are clean pinned sources, managed build requirements and explicitly selected external test storage (`TEST_STORAGE_ROOT`, build/cache/runtime/evidence roots).

1. Run `ON_DEMAND_TESTS=1 NO_CRS_RUN_ID=<run-id> make full-lifecycle-haproxy-htx`. Missing prerequisites and exit code 77 do not count as passing.
2. Run `NO_CRS_RUN_ID=<run-id> make evidence-check-haproxy` for the same run. Retain the complete artifacts under `EVIDENCE_ROOT`. A successful validator alone cannot turn failed or blocked cases into PASS.
3. Use the same explicit run ID for all four connectors and pass `make check-four-native-core-completion`.
4. Generate `make capabilities-all-connectors-evidence` with `CAPABILITY_REPORT_RUN_ID=<run-id>` and `CAPABILITY_REPORT_EVIDENCE_ROOT`. Only `capabilities_verified` actually supported by that run may be promoted in this disposable report view. The checked-in capability catalog stays unchanged.

**Compatibility route:** `make no-crs-baseline-haproxy` remains a compatibility/smoke route and does not replace the selected full-lifecycle run. `NOT EXECUTED` and `NOT_EXECUTED` mean not run and never count as PASS.

**Historical attempts:** The generic compatibility attempt `canonical-master038-v1` was not selected native host qualification. The previously documented native run `native-master038-h1-v1` (Native `038077dc24774dbd3a331b83dddde1b851c18609`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`): 34 PASS, 132 NOT_EXECUTED and two NOT_APPLICABLE. Earlier failures and partial reports remain retained; a fresh run does not rewrite their verdicts. `NOT_EXECUTED` means not run, and `implemented_not_asserted` means implemented without a matching runtime assertion. Neither status counts as PASS.

**Files:** [`capabilities.json`](capabilities.json); Framework: `connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`, `connector_suite/modsecurity_connector_ci/evidence/collectors/connector_capabilities.py`.

**Done when:** The selected native H1 obligations and complete artifact validation pass for the same run, the joint core check passes, and every promoted report flag names that run. Extended catalog cases, other protocols, audit and reload need their own evidence. Raw receipts remain private; published summaries name their actual scope.

### 2. Accept rules directly in the HAProxy configuration

**Why:** Apache and NGINX accept a rule in the server configuration. HAProxy
only reads the file named by `rules-file`, so even one extra rule needs a file.

**State:** Not started. The binding can already load rule text; the filter has
no option for it. The flag `config_inline_rules` says `not_implemented`.

**Steps:**

- [ ] Add an option such as `rules '<rule>'` to the filter line and allow it
  more than once.
- [ ] Define the order when `rules-file` and `rules` are both set, and document
  it.
- [ ] Report a broken rule in `haproxy -c` with file and line of the
  configuration.
- [ ] Test quoting, a comma, and a `%` inside a rule, because HAProxy treats
  some characters specially.
- [ ] Update the [example configuration](../../examples/README.md) and the
  flag.

**Files:**
[`htx-overlay/haproxy_modsecurity_htx_filter.c`](htx-overlay/haproxy_modsecurity_htx_filter.c),
[`src/haproxy_modsecurity_binding.c`](src/haproxy_modsecurity_binding.c)

**Done when:** A rule in the filter line blocks a request in the live test, and
a broken rule stops `haproxy -c`.

### 3. Move the live test into the Framework

**Why:** The 171 checks per mode ran with a local script that is not part of
the repository. A later change can break this behavior without a failing test.

**State:** Partly migrated: maintained late-response H1/H2 and the 37-control native request-spool runner exist. The full historical live script and the fourth host remain outstanding.

**Steps:**

- [ ] Turn the checks into Framework cases that all four connectors share.
- [ ] Express host differences as data, for example that Apache has no HTTP/3.
- [ ] Add a runner that starts HAProxy with a test backend in `safe`, `strict`,
  and `off`.
- [ ] Break one behavior on purpose and confirm that the test fails.

**Files:** Framework: `tests/cases/`,
`connector_suite/modsecurity_connector_ci/runtime/lifecycle/`

**Done when:** One Framework command repeats the checks, and its result is kept
as an artifact.


### 5. Run load tests

**Fresh 600-second qualification (2027-01-01):** The six current 10000-slot profiles pass independent verification (1596991 correct measured requests). Their [individual values](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json) belong to a separate source tuple and do not replace the older 288-cell comparison matrix. The combined cold-start condition is observed after 60 seconds in 0/6 profiles; descriptors 6/6, RSS sum 0/6. The broader task remains open where its conditions lack evidence.

**Why:** The six published H1 duration profiles with 10000 continuously renewed slots retain their own scope. The comparison matrix now executed measures different protocols, response sizes and host layouts.

**Historical comparison:** All 36 planned comparison cells for this connector have executed: 36 PASS, 0 not qualified. The 2294573 correct window receipts of passing cells have been independently recounted. Overall matrix: 285/288 PASS, three unqualified cells. Original attempts are retained. The original memory/descriptor return-to-baseline condition is not yet fully established; this task remains open. The reviewed comparison report and sanitized original evidence are published with explicit INCOMPLETE qualification.

**Published comparison:** [English report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.md), [JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.csv), [original evidence and offline verifier](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE-EVIDENCE.tar.gz), and [SHA-256 checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-COMPARISON-288). The archive retains unsuccessful cells and earlier attempts; it does not close the remaining acceptance conditions.

**Executed measurement:** NativeComparison/1.3 with libcurl 8.18.0 and nghttp2 1.68.0; H1 and H2c without multiplexing, one continuously renewed slot per separate TCP connection. Without the loaded/active connector, small rules and CRS PL1; 100/1000/5000 connections, 1024/65536 response bytes and 16 threads, `tune.bufsize 81920`. Each cell measures 30 seconds after every slot's first completion and five seconds of warmup. Socket minimum/maximum are recorded separately; attained peak and window maximum must match the target population. All body bytes, status and protocol are checked; pre/post controls check Allow and Deny. No RPS floor or latency SLA is specified.

**Steps:**

- [x] Record the H1/H2c load generator, version, source/binary hashes and positive plus intentionally invalid controls.
- [x] Execute all three rule setups, three connection populations, both response sizes and the stated host layout; preserve unsuccessful cells.
- [x] Record RPS, P50/P95/P99 for actual qualified windows, client errors, TCP population, resources and ten-second post-load observation. Do not invent quantiles without qualified completions.
- [x] Independently verify passing-window receipts offline. Short setup controls remain unqualified.
- [ ] Finish classification of unqualified cells and, if needed, run separate follow-ups; keep the original matrix unchanged.
- [ ] Resolve the observed post-load memory/FD values against the original recovery criterion. Ten idle seconds do not establish general return to a cold baseline.
- [x] Publish and link the reviewed comparison report and sanitized original evidence after maintainer approval.

**Resources:** Maximum observed RAM of the entire test group 1.488 GiB, including client and any backend. No OOM kill. Apache prefork has its own 24-GiB cap, otherwise 12 GiB; swap is disabled. Summed process RSS can count shared pages more than once. HAProxy without its filter uses the same native build; lighttpd without its module uses the same patched core. This is not a comparison with unchanged stock binaries.

**Files:** Revision-bound reports and raw evidence are kept separate from the [published 10000-slot proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0). Those earlier six profiles retain their 1496326 correct window requests for this connector.

**Done when:** No request gets a wrong decision, memory and descriptors return to their starting level after the load, and the numbers are documented. Executing the matrix alone does not close this condition.


### 7. Correct an outdated capability reason

**State:** Done. The experimental response-sample explanation is removed. `content_type_scope` is `implemented_not_asserted` for the native implementation, not `verified`.

**Checked:** Native HTX integration with libModSecurity 3.0.18 in the unchanged unprivileged test environment: selected `text/plain` and `application/octet-stream`, unlisted `application/x-msconnector-unlisted`, and healthy controls. All six H1 controls pass. Native rule intent and actual client status are checked separately; this is not canonical host-action/H2/H3 evidence. `SecResponseBodyMimeTypesClear` is outside this qualified profile.

**Steps:**

- [x] Test `SecResponseBodyMimeType` with selected/unlisted content types and healthy responses.
- [x] Correct state and reason for the current native filter without claiming runtime promotion.

**Files:** [`capabilities.json`](capabilities.json).

**Done:** State and reason describe the current filter and the bounded evidence layer.


### 8. Add capability flags for audit log and reload

**Why:** Both work in the live test, but `capabilities.json` cannot say so,
because no flag exists for them.

**State:** Both flags exist in the Framework schema and catalog check, with one
case each, and all four connectors declare them as `implemented_not_asserted`.
No canonical run covers either case yet, so neither flag may become `verified`.

**Steps:**

- [x] Add two flags to the schema and the catalog check of the Framework, for
  example `audit_log` and `config_reload`.
- [x] Add one case for each flag: an audit entry with the rule ID, and a reload
  under traffic without a failed request.
- [x] Update the Framework submodule through the `Update submodules` workflow.
- [x] Declare both flags in the `capabilities.json` of all four connectors.

**Files:** [`capabilities.json`](capabilities.json); Framework:
`tests/schemas/no-crs-baseline/capability-manifest.schema.json`,
`tests/cases/no-crs-baseline/catalog.json`,
`ci/checks/catalog/no_crs_baseline.py`

**Done when:** The manifest check accepts both flags, and all four connectors
declare them.

## Not planned

These points are known limits, not open tasks. The last column names the flag
in `capabilities.json`.

| Point | Reason | Flag |
| --- | --- | --- |
| Load rules from a URL | Switched off for security: a changed remote file would change the rules without a check. | `config_remote_rules` |
| A separate `drop` action | The connector has no separate action that closes the connection without an answer. | `drop` |
| Unpack a response that the backend has compressed | Rules see only the compressed bytes. Remove `Accept-Encoding` from the request to the backend instead. | `response_body_decompression` |
| HTTP/2 or HTTP/3 to the backend | Not built and not tested. The connector inspects the client side. | `http2_upstream`, `http3_upstream` |
