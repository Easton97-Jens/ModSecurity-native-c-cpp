# lighttpd connector: state and open work

**Language:** English | [Deutsch](TODO.de.md)

Status: native lighttpd module for a patched host, tested with HTTP/1.1 and HTTP/2

The [README table](../../README.md#what-each-connector-can-do) compares all
four connectors. This page describes each open task for lighttpd: why it
matters, how far it is, what has to be done, and when it is finished.

<!-- release-retest-metrics -->
## Retest qualification (2027-01-01 UTC)

**Current load evidence:** All six profiles for this connector pass independent recounting: `safe`, `strict`, `off`, without CRS and with CRS PL1; each 600 real seconds with 10000 continuously renewed client slots. There are 1589535 correct measured requests, no request errors, unexpected 5xx, OOM or worker changes. Tested quota for the complete group including client, backend and proof processing: 4 GiB; highest peak 1.918 GiB. This is not a minimum connector requirement.

**Source binding and scope:** Load measurements retain Native `3670f849d775b8f8b73074aa295b15ba2c86966c` and Framework `f4437881f8b539a1892f92154a00518d5ae35d65` as the actual tested tuple. [SOURCE-LOCK.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SOURCE-LOCK.json) records applicability to the released product code. The [common readiness report](../../reports/current/readiness.md) records current selected-core qualification and its actual run ID; the steps below define its completion conditions.

**Interpretation:** H1 GET with unique small responses, an intentional ten-second backend delay and continuously renewed slots. P95/P99 include that delay and are not pure connector latency. Open backend requests are observed separately from slots. Earlier unsuccessful or aborted attempts remain unqualified; their verdicts are not replaced. Raw receipts stay private.

**Resource recovery:** After 60 idle seconds the combined cold-start condition is observed in 0/6 profiles: descriptors 6/6, RSS sum 0/6. RSS sums can count shared pages more than once. These observations are separate from passed 600-second profiles; the original broader recovery condition and historical comparison matrix are not marked complete by implication.

[Verified load summary](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.md), [JSON values](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.csv) and [checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SHA256SUMS) belong to qualification of `v0.2.0`. v0.1.0 remains an unchanged historical release.

<a id="current-maintenance-status-2026-12-30-utc"></a>
## Historical v0.1.0 qualification (2026-12-30 UTC)

Qualified release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. The final integrated product revision is qualified; old `07c5dbe` candidate and pending Framework follow-up descriptions are superseded. The default selection remains 66 executions / 100 cases; this documentation update does not promote capability flags.

The required non-root UID mapping is available through the task-specific isolation profile; the maintained namespace launcher still verifies zero capabilities and NoNewPrivs. No host-root fallback was used. The matched lighttpd 1.4.85 core/module passed full H1 lifecycle, six preventive P2 controls, physical H2 Safe/Strict and certificate-verified TLS 1.3 H1/H2 witnesses, plus sixteen request-body allow/deny controls through 2 MiB under explicit native 8 MiB limits.

This connector passed six additional full 600-second profiles with 10000 continuously active client slots each: Safe/Strict/Off without CRS and with CRS PL1, totaling 1460121 correct requests inside the measurement windows. No request errors, unexpected 5xx, OOM or worker replacement. Actual open backend requests are reported separately from client slots. Whole-test-group RAM including client/backend: tested cap 4 GiB, maximum peak 1.953 GiB. This is not a connector minimum requirement.

The [qualification report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.md), [individual measurements](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [complete load-test proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) and [checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) are published. The package includes original drivers, all synthetic per-request records and observation series, plus `verify_receipts.py` for offline verification. Earlier reference stability runs and separate performance gates at 128 active transfers retain their own scope.

The published 10000-slot run uses H1 GET with small unique responses and a deliberate ten-second backend delay. The additional H1/H2c comparison matrix has now executed; its actual scope, remaining unqualified cells, resource recovery and publication are recorded in the load-test section below. Canonical promotion and remaining functional tasks stay separate.


## Task overview

| No. | Task | Priority |
| --- | --- | --- |
| 1 | [Record the evidence run for lighttpd](#1-record-the-evidence-run-for-lighttpd) | High |
| 2 | [Move the live test into the Framework](#2-move-the-live-test-into-the-framework) | Medium |
| 3 | [Correct outdated capability entries](#3-correct-outdated-capability-entries) | Medium |
| 4 | [Run load tests](#4-run-load-tests) | Medium |
| 6 | [Add capability flags for audit log and reload](#6-add-capability-flags-for-audit-log-and-reload) | Low |

## Done

### Completed release and load qualification

- [x] Qualify integrated release product revision `aeff626f387fa9dc577f9f41cc4457329cdf2471`.
- [x] Run Safe/Strict/Off without CRS and with CRS PL1 for 600 seconds each with 10000 continuously renewed slots.
- [x] Complete 1460121 requests for this connector inside its windows; zero errors, unexpected 5xx, OOM or worker replacement.
- [x] Publish original drivers, receipts, observation series, results and checksums as release assets.
- [x] Pass offline verification of the complete evidence package.


The following table describes historical checks from 2026-12-25. It is not a new qualification of the current candidate; use the current maintenance status and linked revision-bound evidence.

Tested on 2026-12-25 on a running lighttpd 1.4.85 with the connector patches
and libModSecurity 3.0.18. All listed checks passed, except that larger backend
responses stay uncompressed, as the table explains.

| Area | What was checked |
| --- | --- |
| Phases 1 to 4 | 227 checks in each of the modes `safe`, `strict`, and `off`: allow, deny with `403`, and redirect |
| Protocols | HTTP/1.1 and HTTP/2, each with and without TLS |
| Response sizes | Responses from 0 bytes to 16 MB, measured with the earlier response hold; repeat this for the current behavior |
| Request bodies | `Content-Length` and chunked, slow clients, bodies over the limit, broken chunks, and both headers at once |
| Compression by the host | Content and decisions are correct. lighttpd compresses only a response that is already complete, so a backend response over 64 KiB can reach the client uncompressed. |
| OWASP CRS 4.30.0 | 24 checks: normal requests pass, attacks are blocked |
| Operation | 7 checks: audit log, reload under traffic without a failed request, refusal of a broken rules file |
| Aborted clients | 400 connections closed at different points: the host keeps running and releases its descriptors |

Code and build:

- [x] The 2 failing lighttpd test modules prove their contract again. They were
  repaired in [Framework pull request 9](https://github.com/Easton97-Jens/ModSecurity-native-test-framework/pull/9).
- [x] The patched host and the native module are built together and checked for
  a matching version.
- [x] The build can include `mod_openssl` for HTTP/2 over TLS
  (`LIGHTTPD_PATCHED_OPENSSL=1`).

## Tasks in detail

### 1. Record the evidence run for lighttpd

**Why:** Evidence must name the actual native host profile, selected cases, source revisions and run. A valid failure report is not a passed host qualification.

**Completion status:** The [current readiness report](../../reports/current/readiness.md) is the common status source for the selected core of all four connectors. It names the revision and run ID actually checked. A `status=none` or `status=stale` stamp is not a current runtime promotion. This keeps the outcome from depending on four separately maintained copies of the same result counts.

**Profile and procedure:** The selected integration is `patched-native-lighttpd`. Prerequisites are clean pinned sources, managed build requirements and explicitly selected external test storage (`TEST_STORAGE_ROOT`, build/cache/runtime/evidence roots).

1. Run `ON_DEMAND_TESTS=1 NO_CRS_RUN_ID=<run-id> make full-lifecycle-lighttpd-patched`. Missing prerequisites and exit code 77 do not count as passing.
2. Run `NO_CRS_RUN_ID=<run-id> make evidence-check-lighttpd` for the same run. Retain the complete artifacts under `EVIDENCE_ROOT`. A successful validator alone cannot turn failed or blocked cases into PASS.
3. Use the same explicit run ID for all four connectors and pass `make check-four-native-core-completion`.
4. Generate `make capabilities-all-connectors-evidence` with `CAPABILITY_REPORT_RUN_ID=<run-id>` and `CAPABILITY_REPORT_EVIDENCE_ROOT`. Only `capabilities_verified` actually supported by that run may be promoted in this disposable report view. The checked-in capability catalog stays unchanged.

**Compatibility route:** `make no-crs-baseline-lighttpd` remains a compatibility/smoke route and does not replace the selected full-lifecycle run. `NOT EXECUTED` and `NOT_EXECUTED` mean not run and never count as PASS.

**Historical attempts:** The generic compatibility attempt `canonical-master038-v1` was not selected native host qualification. The previously documented native run `native-master038-h1-v1` (Native `038077dc24774dbd3a331b83dddde1b851c18609`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`): 32 PASS, 136 NOT_EXECUTED and three NOT_APPLICABLE. Earlier failures and partial reports remain retained; a fresh run does not rewrite their verdicts. `NOT_EXECUTED` means not run, and `implemented_not_asserted` means implemented without a matching runtime assertion. Neither status counts as PASS.

**Files:** [`capabilities.json`](capabilities.json); Framework: `connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`, `connector_suite/modsecurity_connector_ci/evidence/collectors/connector_capabilities.py`.

**Done when:** The selected native H1 obligations and complete artifact validation pass for the same run, the joint core check passes, and every promoted report flag names that run. Extended catalog cases, other protocols, audit and reload need their own evidence. Raw receipts remain private; published summaries name their actual scope.

### 2. Move the live test into the Framework

**Why:** The 227 checks per mode ran with a local script that is not part of
the repository. A later change can break this behavior without a failing test.

**State:** The shared late-response runner currently supports the other three hosts. lighttpd integration and real execution still need the trusted non-root namespace prerequisite on the approved host.

**Steps:**

- [ ] Turn the checks into Framework cases that all four connectors share.
- [ ] Express host differences as data, for example that Apache has no HTTP/3.
- [ ] Add a runner that starts lighttpd with a test backend in `safe`,
  `strict`, and `off`.
- [ ] Break one behavior on purpose and confirm that the test fails.

**Files:** Framework: `tests/cases/`,
`connector_suite/modsecurity_connector_ci/runtime/lifecycle/`

**Done when:** One Framework command repeats the checks, and its result is kept
as an artifact.

### 3. Correct outdated capability entries

**State:** Reasons and source states corrected. `response_body_buffered` and `request_body_streaming` remain negative for the unimplemented full BUFFERED/streaming-phase contracts. Native request limits and MIME scope are `implemented_not_asserted`, not canonical runtime qualification. Both modern-protocol witnesses remain `not_implemented`, now for the correct reason: the H2 entity hook exists, but dedicated H2 barriers are missing.

**Checked:** Matched lighttpd 1.4.85 core/module, libModSecurity 3.0.18 and the unchanged unprivileged namespace chain. Configuration loading accepts `none`/`streaming` and rejects `buffered`. H1 covers selected/unlisted MIME types with healthy controls, native P2 limits at 63/64/65 bytes with exact backend admission, and 81920 bytes before backend EOS. The complete 83040-byte response remains exact. Together with HAProxy MIME controls, 18 bounded configuration/functional controls pass. This adds no canonical H2/H3 witness or qualification of all Engine MIME directives.

**Steps:**

- [x] Reconcile all six entries with current source and the actual contract they name.
- [x] Check changed positive source classifications on the running H1 host; retain negative full BUFFERED and protocol-witness entries.
- [x] Distinguish incremental byte ingestion, completed P2 decisions, bounded holding and canonical protocol proof consistently.

**Files:** [`capabilities.json`](capabilities.json), [`module/mod_msconnector.c`](module/mod_msconnector.c).

**Done:** Obsolete statements are removed. Missing canonical evidence remains open; no flag is set to `verified`.


### 4. Run load tests

**Fresh 600-second qualification (2027-01-01):** The six current 10000-slot profiles pass independent verification (1589535 correct measured requests). Their [individual values](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.json) belong to a separate source tuple and do not replace the older 288-cell comparison matrix. The combined cold-start condition is observed after 60 seconds in 0/6 profiles; descriptors 6/6, RSS sum 0/6. The broader task remains open where its conditions lack evidence.

**Why:** The six published H1 duration profiles with 10000 continuously renewed slots retain their own scope. The comparison matrix now executed measures different protocols, response sizes and host layouts.

**Historical comparison:** All 72 planned comparison cells for this connector have executed: 71 PASS, 1 not qualified. The 4065236 correct window receipts of passing cells have been independently recounted. Overall matrix: 285/288 PASS, three unqualified cells. Original attempts are retained. The original memory/descriptor return-to-baseline condition is not yet fully established; this task remains open. The reviewed comparison report and sanitized original evidence are published with explicit INCOMPLETE qualification.

**Published comparison:** [English report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.md), [JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.json), [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.csv), [original evidence and offline verifier](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE-EVIDENCE.tar.gz), and [SHA-256 checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-COMPARISON-288). The archive retains unsuccessful cells and earlier attempts; it does not close the remaining acceptance conditions.

**Executed measurement:** NativeComparison/1.3 with libcurl 8.18.0 and nghttp2 1.68.0; H1 and H2c without multiplexing, one continuously renewed slot per separate TCP connection. Without the loaded/active connector, small rules and CRS PL1; 100/1000/5000 connections, 1024/65536 response bytes and `server.max-worker=0/16` (one process/16 workers). Each cell measures 30 seconds after every slot's first completion and five seconds of warmup. Socket minimum/maximum are recorded separately; attained peak and window maximum must match the target population. All body bytes, status and protocol are checked; pre/post controls check Allow and Deny. No RPS floor or latency SLA is specified.

**Steps:**

- [x] Record the H1/H2c load generator, version, source/binary hashes and positive plus intentionally invalid controls.
- [x] Execute all three rule setups, three connection populations, both response sizes and the stated host layout; preserve unsuccessful cells.
- [x] Record RPS, P50/P95/P99 for actual qualified windows, client errors, TCP population, resources and ten-second post-load observation. Do not invent quantiles without qualified completions.
- [x] Independently verify passing-window receipts offline. Short setup controls remain unqualified.
- [ ] Finish classification of unqualified cells and, if needed, run separate follow-ups; keep the original matrix unchanged.
- [ ] Resolve the observed post-load memory/FD values against the original recovery criterion. Ten idle seconds do not establish general return to a cold baseline.
- [x] Publish and link the reviewed comparison report and sanitized original evidence after maintainer approval.

**Resources:** Maximum observed RAM of the entire test group 2.386 GiB, including client and any backend. No OOM kill. Apache prefork has its own 24-GiB cap, otherwise 12 GiB; swap is disabled. Summed process RSS can count shared pages more than once. HAProxy without its filter uses the same native build; lighttpd without its module uses the same patched core. This is not a comparison with unchanged stock binaries.

**Files:** Revision-bound reports and raw evidence are kept separate from the [published 10000-slot proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0). Those earlier six profiles retain their 1460121 correct window requests for this connector.

**Done when:** No request gets a wrong decision, memory and descriptors return to their starting level after the load, and the numbers are documented. Executing the matrix alone does not close this condition.


### 6. Add capability flags for audit log and reload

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
| HTTP/3 to the client | lighttpd itself has no HTTP/3. The connector cannot add it. | `http3_downstream` and the other `http3_*` flags |
| Load rules from a URL | Switched off for security: a changed remote file would change the rules without a check. | `config_remote_rules` |
| A separate `drop` action | The connector has no separate action that closes the connection without an answer. | `drop` |
| Unpack a response that the backend has compressed | Rules see only the compressed bytes. Remove `Accept-Encoding` from the request to the backend instead. | `response_body_decompression` |
| HTTP/2 or HTTP/3 to the backend | Not built and not tested. The connector inspects the client side. | `http2_upstream`, `http3_upstream` |
| An unpatched lighttpd | The host has no hook for request and response bodies. The connector needs its own patch. | none |

The labels `link_verified`, `minimal_runtime_smoke`, and `partial_runtime_path`
in `metadata.c` describe the build. They are no result of a canonical run.
