# NGINX connector: state and open work

**Language:** English | [Deutsch](TODO.de.md)

Status: native NGINX module, tested with HTTP/1.1, HTTP/2, and HTTP/3

The [README table](../../README.md#what-each-connector-can-do) compares all
four connectors. This page describes each open task for NGINX: why it matters,
how far it is, what has to be done, and when it is finished.

<!-- release-retest-metrics -->
## Retest qualification (2027-01-01 UTC)

**Current load evidence:** All six profiles for this connector pass independent recounting: `safe`, `strict`, `off`, without CRS and with CRS PL1; each 600 real seconds with 10000 continuously renewed client slots. There are 1688687 correct measured requests, no request errors, unexpected 5xx, OOM or worker changes. Tested quota for the complete group including client, backend and proof processing: 4 GiB; highest peak 3.221 GiB. This is not a minimum connector requirement.

**Source binding and scope:** Load measurements retain Native `3670f849d775b8f8b73074aa295b15ba2c86966c` and Framework `f4437881f8b539a1892f92154a00518d5ae35d65` as the actual tested tuple. [SOURCE-LOCK.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SOURCE-LOCK.json) records applicability to the released product code. The [common readiness report](../../reports/current/readiness.md) records current selected-core qualification and its actual run ID; the steps below define its completion conditions.

**Interpretation:** H1 GET with unique small responses, an intentional ten-second backend delay and continuously renewed slots. P95/P99 include that delay and are not pure connector latency. Open backend requests are observed separately from slots. Earlier unsuccessful or aborted attempts remain unqualified; their verdicts are not replaced. Raw receipts stay private.

**Resource recovery:** After 60 idle seconds the combined cold-start condition is observed in 0/6 profiles: descriptors 6/6, RSS sum 0/6. RSS sums can count shared pages more than once. These observations are separate from passed 600-second profiles; the original broader recovery condition and historical comparison matrix are not marked complete by implication.

[Verified load summary](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.md), [JSON values](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.csv) and [checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SHA256SUMS) belong to qualification of `v0.2.0`. v0.1.0 remains an unchanged historical release.

<a id="current-maintenance-status-2026-12-30-utc"></a>
## Historical v0.1.0 qualification (2026-12-30 UTC)

**Unreleased NGINX scheduling change:** [Native PR #23](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/23) removes the connector-added 64 KiB hold and follows native scheduling in every mode. Safe logs healthy late rules; Off/Strict end HTTP/1 or only the affected H2/H3 stream. The candidate passed 26 H1/H2 controls, nine certificate-verified H3 controls and six new ten-minute / 10000-slot H1 profiles. [Complete new load proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/23#issuecomment-8227577076): 2095707 correct window responses, zero request errors. Official Framework adoption, final current-head CI and canonical follow-up remain open. The older release/load receipts below retain their original scope. See [migration](README.md#phase-4-result-by-response-type).


Qualified release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. The final integrated product revision is qualified; old `07c5dbe` candidate and pending Framework follow-up descriptions are superseded. The default selection remains 66 executions / 100 cases; this documentation update does not promote capability flags.

This connector passed six additional full 600-second profiles with 10000 continuously active client slots each: Safe/Strict/Off without CRS and with CRS PL1, totaling 1415249 correct requests inside the measurement windows. No request errors, unexpected 5xx, OOM or worker replacement. Actual open backend requests are reported separately from client slots. Whole-test-group RAM including client/backend: tested cap 4 GiB, maximum peak 2.959 GiB. This is not a connector minimum requirement.

The [qualification report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.md), [individual measurements](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [complete load-test proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) and [checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) are published. The package includes original drivers, all synthetic per-request records and observation series, plus `verify_receipts.py` for offline verification. Earlier reference stability runs and separate performance gates at 128 active transfers retain their own scope.

The published 10000-slot run uses H1 GET with small unique responses and a deliberate ten-second backend delay. The additional H1/H2c comparison matrix has now executed; its actual scope, remaining unqualified cells, resource recovery and publication are recorded in the load-test section below. Canonical promotion and remaining functional tasks stay separate.


## Task overview

| No. | Task | Priority |
| --- | --- | --- |
| 1 | [Record the evidence run for NGINX](#1-record-the-evidence-run-for-nginx) | High |
| 2 | [Bring the HTTP/2, HTTP/3, and live tests into the Framework](#2-bring-the-http2-http3-and-live-tests-into-the-framework) | High |
| 3 | [Run load tests](#3-run-load-tests) | Medium |
| 5 | [Add capability flags for audit log and reload](#5-add-capability-flags-for-audit-log-and-reload) | Low |

## Done

### Completed release and load qualification

- [x] Qualify integrated release product revision `aeff626f387fa9dc577f9f41cc4457329cdf2471`.
- [x] Run Safe/Strict/Off without CRS and with CRS PL1 for 600 seconds each with 10000 continuously renewed slots.
- [x] Complete 1415249 requests for this connector inside its windows; zero errors, unexpected 5xx, OOM or worker replacement.
- [x] Publish original drivers, receipts, observation series, results and checksums as release assets.
- [x] Pass offline verification of the complete evidence package.


The following table describes historical checks from 2026-12-25. It is not a new qualification of the current candidate; use the current maintenance status and linked revision-bound evidence.

Tested on 2026-12-25 on a running NGINX 1.31.11 and libModSecurity 3.0.18. All
listed checks passed.

| Area | What was checked |
| --- | --- |
| Phases 1 to 4 | 221 checks in each of the modes `safe`, `strict`, and `off`: allow, deny with `403`, and redirect |
| Protocols | HTTP/1.1 and HTTP/2, each with and without TLS, and HTTP/3 (268 checks with HTTP/3) |
| Response sizes | Responses from 0 bytes to 16 MB, measured with the earlier response hold; repeat this for the current behavior |
| Request bodies | `Content-Length` and chunked, slow clients, bodies over the limit, broken chunks, and both headers at once |
| Compression by the host | 63 checks. Phase 4 sees the uncompressed text, also when the gzip filter compresses the response. |
| OWASP CRS 4.30.0 | 24 checks: normal requests pass, attacks are blocked |
| Operation | 8 checks: audit log, reload under traffic without a failed request, refusal of a broken rules file |
| Aborted clients | 400 connections closed at different points: the host keeps running and releases its descriptors |

Code and build:

- [x] The 26 failing NGINX test modules prove their contract again. They were
  repaired in [Framework pull request 9](https://github.com/Easton97-Jens/ModSecurity-native-test-framework/pull/9).
- [x] The dynamic module is the [supported
  build](../../docs/build/compilers/nginx.md). `config` keeps a static branch
  for the test-only body-buffer fixture.
- [x] License of the imported code: Apache-2.0, recorded per file in
  [ORIGIN.md](ORIGIN.md) and `SOURCE_MAP.json`. Check each further import.
- [x] Filter ordering is documented under [Filter
  order](README.md#filter-order).

## Tasks in detail

### 1. Record the evidence run for NGINX

**Why:** Evidence must name the actual native host profile, selected cases, source revisions and run. A valid failure report is not a passed host qualification.

**Completion status:** The [current readiness report](../../reports/current/readiness.md) is the common status source for the selected core of all four connectors. It names the revision and run ID actually checked. A `status=none` or `status=stale` stamp is not a current runtime promotion. This keeps the outcome from depending on four separately maintained copies of the same result counts.

**Profile and procedure:** The selected integration is `native-nginx-http-module`. Prerequisites are clean pinned sources, managed build requirements and explicitly selected external test storage (`TEST_STORAGE_ROOT`, build/cache/runtime/evidence roots).

1. Run `ON_DEMAND_TESTS=1 NO_CRS_RUN_ID=<run-id> make full-lifecycle-nginx`. Missing prerequisites and exit code 77 do not count as passing.
2. Run `NO_CRS_RUN_ID=<run-id> make evidence-check-nginx` for the same run. Retain the complete artifacts under `EVIDENCE_ROOT`. A successful validator alone cannot turn failed or blocked cases into PASS.
3. Use the same explicit run ID for all four connectors and pass `make check-four-native-core-completion`.
4. Generate `make capabilities-all-connectors-evidence` with `CAPABILITY_REPORT_RUN_ID=<run-id>` and `CAPABILITY_REPORT_EVIDENCE_ROOT`. Only `capabilities_verified` actually supported by that run may be promoted in this disposable report view. The checked-in capability catalog stays unchanged.

**Compatibility route:** `make no-crs-baseline-nginx` remains a compatibility/smoke route and does not replace the selected full-lifecycle run. `NOT EXECUTED` and `NOT_EXECUTED` mean not run and never count as PASS.

**Historical attempts:** The generic compatibility attempt `canonical-master038-v1` was not selected native host qualification. The previously documented native run `native-master038-h1-v1` (Native `038077dc24774dbd3a331b83dddde1b851c18609`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`): ended before canonical finalization with exit 2. Earlier failures and partial reports remain retained; a fresh run does not rewrite their verdicts. `NOT_EXECUTED` means not run, and `implemented_not_asserted` means implemented without a matching runtime assertion. Neither status counts as PASS.

**Files:** [`capabilities.json`](capabilities.json); Framework: `connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`, `connector_suite/modsecurity_connector_ci/evidence/collectors/connector_capabilities.py`.

**Done when:** The selected native H1 obligations and complete artifact validation pass for the same run, the joint core check passes, and every promoted report flag names that run. Extended catalog cases, other protocols, audit and reload need their own evidence. Raw receipts remain private; published summaries name their actual scope.

### 2. Bring the HTTP/2, HTTP/3, and live tests into the Framework

**Why:** The behavior was tested with a local script only. Five protocol flags
must stay `not_implemented`, although the connector handles these cases.

**State:** Partly migrated: maintained late-response H1/H2 and transport-cancellation routes are present. Full canonical H2/H3 protocol receipts and promotion of all five flags are still required.

**Steps:**

- [ ] Add an NGINX runner for HTTP/2 with and without TLS.
- [ ] Add HTTP/3 to the runner. This needs a client that supports HTTP/3 and
  OpenSSL 3.5 or newer.
- [ ] Run allowed, blocked, and cut-off streams on one connection and compare
  each result.
- [ ] Move the other checks of the local script into shared Framework cases, in
  `safe`, `strict`, and `off`.
- [ ] Update the flags `http2_multiplexing`, `http2_stream_reset`,
  `http3_multiplexing`, `http3_stream_reset`, and
  `protocol_transaction_isolation`.

**Files:** [`capabilities.json`](capabilities.json); Framework:
`tests/cases/no-crs-baseline/catalog.json`,
`connector_suite/modsecurity_connector_ci/runtime/lifecycle/run-protocol-acceptance.py`

**Done when:** The cases pass in a Framework run with NGINX, and the five flags
no longer say `not_implemented`.

### 3. Run load tests

**Fresh 600-second qualification (2027-01-01):** The six current 10000-slot profiles pass independent verification (1688687 correct measured requests). Their [individual values](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json) belong to a separate source tuple and do not replace the older 288-cell comparison matrix. The combined cold-start condition is observed after 60 seconds in 0/6 profiles; descriptors 6/6, RSS sum 0/6. The broader task remains open where its conditions lack evidence.

**Historical streaming candidate — six profiles complete:** Safe/Strict/Off without CRS and with CRS 4.30.0 PL1 each passed 600 seconds with 10000 continuously renewed client slots. Independent recount: 2095707 correct measurement-window responses, 2247925 including warmup/drain; no request errors, unexpected 5xx, OOM or worker replacement. Pre/post Allow/P1/P4/CRS controls passed and all own cgroups were removed.

| Profile | Mode | Correct window responses | Completed RPS |
| --- | --- | ---: | ---: |
| no-crs | safe | 337384 | 562.307 |
| no-crs | strict | 360143 | 600.238 |
| no-crs | off | 352347 | 587.245 |
| crs-pl1 | safe | 335653 | 559.422 |
| crs-pl1 | strict | 367407 | 612.345 |
| crs-pl1 | off | 342773 | 571.288 |

NGINX 1.31.11 / ModSecurity 3.0.18 / OpenSSL 3.5.5; H1 GET, small unique bodies, deliberate ten-second backend delay, eight workers without CRS and sixteen with CRS. The whole proxy/client/backend group stayed below its 4 GiB cap; highest peak 4014780416 bytes (3.739 GiB), no swap. An initial backend barrier independently observed 10000 requests; sent-open/backend populations vary during renewal and are recorded separately. P95/P99 include the deliberate delay; this is not a latency SLA or TLS/H2/H3 load test.

[All three proof archives, EN/DE reports and SHA-256 checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/23#issuecomment-8227577076) are public. Extract them into one empty directory and run `python verify_receipts.py .`. Native runtime base `d852267554df9f16052d4ecfc582180665fbe090` and Framework base `447c30be2f1371f5efd098aa299985142881ab1e` retain their actual candidate changes; source binding matches public heads `61362a4f4a2ad17c9aeb489979cc136664a59bbc` and `cfd3ba982dabe02cd67b6a6a11b76538c1ebcccf` over 154 Native and 1742 Framework files. This is not a clean-master run or canonical promotion. These results do not close the historical comparison/recovery conditions below.

- [x] Complete and independently recount all six new streaming-candidate profiles.
- [x] Publish complete synthetic records, measurements, controls, verifier and source identities with checksums.

**Why:** The six published H1 duration profiles with 10000 continuously renewed slots retain their own scope. The comparison matrix now executed measures different protocols, response sizes and host layouts.

**Historical comparison:** All 72 planned comparison cells for this connector have executed: 70 PASS, 2 not qualified. The 4495484 correct window receipts of passing cells have been independently recounted. Overall matrix: 285/288 PASS, three unqualified cells. Original attempts are retained. The original memory/descriptor return-to-baseline condition is not yet fully established; this task remains open. The reviewed comparison report and sanitized original evidence are published with explicit INCOMPLETE qualification.

**Published comparison:** [English report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.md), [JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.csv), [original evidence and offline verifier](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE-EVIDENCE.tar.gz), and [SHA-256 checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-COMPARISON-288). The archive retains unsuccessful cells and earlier attempts; it does not close the remaining acceptance conditions.

**Executed measurement:** NativeComparison/1.3 with libcurl 8.18.0 and nghttp2 1.68.0; H1 and H2c without multiplexing, one continuously renewed slot per separate TCP connection. Without the loaded/active connector, small rules and CRS PL1; 100/1000/5000 connections, 1024/65536 response bytes and 1/16 workers. Each cell measures 30 seconds after every slot's first completion and five seconds of warmup. Socket minimum/maximum are recorded separately; attained peak and window maximum must match the target population. All body bytes, status and protocol are checked; pre/post controls check Allow and Deny. No RPS floor or latency SLA is specified.

**Steps:**

- [x] Record the H1/H2c load generator, version, source/binary hashes and positive plus intentionally invalid controls.
- [x] Execute all three rule setups, three connection populations, both response sizes and the stated host layout; preserve unsuccessful cells.
- [x] Record RPS, P50/P95/P99 for actual qualified windows, client errors, TCP population, resources and ten-second post-load observation. Do not invent quantiles without qualified completions.
- [x] Independently verify passing-window receipts offline. Short setup controls remain unqualified.
- [ ] Finish classification of unqualified cells and, if needed, run separate follow-ups; keep the original matrix unchanged.
- [ ] Resolve the observed post-load memory/FD values against the original recovery criterion. Ten idle seconds do not establish general return to a cold baseline.
- [x] Publish and link the reviewed comparison report and sanitized original evidence after maintainer approval.

**Resources:** Maximum observed RAM of the entire test group 0.961 GiB, including client and any backend. No OOM kill. Apache prefork has its own 24-GiB cap, otherwise 12 GiB; swap is disabled. Summed process RSS can count shared pages more than once. HAProxy without its filter uses the same native build; lighttpd without its module uses the same patched core. This is not a comparison with unchanged stock binaries.

**Files:** Revision-bound reports and raw evidence are kept separate from the [published 10000-slot proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0). Those earlier six profiles retain their 1415249 correct window requests for this connector.

**Done when:** No request gets a wrong decision, memory and descriptors return to their starting level after the load, and the numbers are documented. Executing the matrix alone does not close this condition.


### 5. Add capability flags for audit log and reload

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
