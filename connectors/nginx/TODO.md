# NGINX connector: state and open work

**Language:** English | [Deutsch](TODO.de.md)

Status: native NGINX module, tested with HTTP/1.1, HTTP/2, and HTTP/3

The [README table](../../README.md#what-each-connector-can-do) compares all
four connectors. This page describes each open task for NGINX: why it matters,
how far it is, what has to be done, and when it is finished.

## Current maintenance status (2026-12-29 UTC)

Qualified release: [v0.1.0](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0), Native `aeff626f387fa9dc577f9f41cc4457329cdf2471`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. The final integrated product revision is qualified; old `07c5dbe` candidate and pending Framework follow-up descriptions are superseded. The default selection remains 66 executions / 100 cases; this documentation update does not promote capability flags.

This connector passed six additional full 600-second profiles with 10000 continuously active client slots each: Safe/Strict/Off without CRS and with CRS PL1, totaling 1415249 correct requests inside the measurement windows. No request errors, unexpected 5xx, OOM or worker replacement. Actual open backend requests are reported separately from client slots. Whole-test-group RAM including client/backend: tested cap 4 GiB, maximum peak 2.959 GiB. This is not a connector minimum requirement.

The [qualification report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.md), [individual measurements](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json), [complete load-test proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz) and [checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-10000-600s) are published. The package includes original drivers, all synthetic per-request records and observation series, plus `verify_receipts.py` for offline verification. Earlier reference stability runs and separate performance gates at 128 active transfers retain their own scope.

The new workload is H1 GET with small unique responses and an intentional 10-second backend delay. It does not establish a corresponding TLS/H2/H3, large-body, maximum-throughput or ordinary low-latency SLA run. The connector-free comparison, H2/H3 load/canonical protocol promotion, 100/1000/5000-connection cells with multiple response sizes, other worker arrangements and audit/reload flags remain open.


## Overview of open work

| No. | Task | Priority |
| --- | --- | --- |
| 1 | [Record the evidence run for NGINX](#1-record-the-evidence-run-for-nginx) | High |
| 2 | [Bring the HTTP/2, HTTP/3, and live tests into the Framework](#2-bring-the-http2-http3-and-live-tests-into-the-framework) | High |
| 3 | [Run load tests](#3-run-load-tests) | Medium |
| 4 | [Repair or remove failing NGINX test modules](#4-repair-or-remove-failing-nginx-test-modules) | Medium |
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
| Response sizes | Responses from 0 bytes to 16 MB; up to 64 KiB the client always sees the decision, above that the selected mode applies |
| Request bodies | `Content-Length` and chunked, slow clients, bodies over the limit, broken chunks, and both headers at once |
| Compression by the host | 63 checks. Phase 4 sees the uncompressed text, also when the gzip filter compresses the response. |
| OWASP CRS 4.30.0 | 24 checks: normal requests pass, attacks are blocked |
| Operation | 8 checks: audit log, reload under traffic without a failed request, refusal of a broken rules file |
| Aborted clients | 400 connections closed at different points: the host keeps running and releases its descriptors |

Code and build:

- [x] The dynamic module is the [supported
  build](../../docs/build/compilers/nginx.md). `config` keeps a static branch
  for the test-only body-buffer fixture.
- [x] License of the imported code: Apache-2.0, recorded per file in
  [ORIGIN.md](ORIGIN.md) and `SOURCE_MAP.json`. Check each further import.
- [x] Filter ordering is documented under [Filter
  order](README.md#filter-order).

## Open tasks in detail

### 1. Record the evidence run for NGINX

**Why:** The local live tests passed, but nobody else can check them from the
repository. Only a recorded run may raise a flag to `verified`.

**State:** `make no-crs-baseline-nginx` and `make evidence-check-nginx` are
**NOT EXECUTED** for the current revision. `capabilities.json` therefore says
`implemented_not_asserted`.

**Steps:**

- [ ] Build the host and libModSecurity 3.0.18 from the pinned sources, in a
  clean checkout of the revision under test.
- [ ] Run `make no-crs-baseline-nginx`. Exit code 77 means that a prerequisite
  is missing; it does not count as a pass.
- [ ] Run `make evidence-check-nginx` on the same run ID.
- [ ] Keep the artifacts below `EVIDENCE_ROOT` and name the run ID in the
  change record.
- [ ] Set only those flags to `verified` whose case passed in this run.

**Files:** [`capabilities.json`](capabilities.json); Framework:
`connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`

**Done when:** Both commands end with exit code 0 for the same revision, and
every flag set to `verified` names the run.

### 2. Bring the HTTP/2, HTTP/3, and live tests into the Framework

**Why:** The behavior was tested with a local script only. Five protocol flags
must stay `not_implemented`, although the connector handles these cases.

**State:** Partly migrated: maintained held H1/H2 and transport-cancellation routes are present. Full canonical H2/H3 protocol receipts and promotion of all five flags are still required.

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

**Why:** The documented 10000-slot H1 reference profile is qualified. Comparative costs for other protocols, configurations and response sizes still need their own measurements.

**State:** The requested six H1 duration profiles with 10000 continuously renewed slots and publication of their complete proof are done (1415249 correct requests inside the windows). Earlier 128-transfer performance gates remain separate. The historical comparison cells below remain open; 10000 slots do not substitute for those differently configured measurements.

**Steps:**

- [ ] Choose a load generator that supports HTTP/1.1 and HTTP/2 and record its
  version.
- [ ] Measure three setups: without the connector, with a small rule set, and
  with the OWASP CRS.
- [ ] Use 100, 1000, and 5000 parallel connections with small and with 64 KiB
  responses. A held response needs up to 64 KiB of memory, so 1000 of them need
  about 64 MiB.
- [ ] Run with one worker and with one worker per CPU. Rules run inside the
  event loop, so a slow rule delays every connection of that worker.
- [ ] Record requests per second, latency (50 %, 95 %, 99 %), memory, open
  descriptors, and wrong decisions.

**Files:** Results: [operations and
security](../../docs/operations-and-security.md)

**Done when:** No request gets a wrong decision, memory and descriptors return
to their starting level after the load, and the numbers are documented.

### 4. Repair or remove failing NGINX test modules

**Why:** NGINX has the most test modules. Some expect an older source text,
others need the protected CI environment.

**State:** The prioritised upstream-security and P3 technical-source modules passed their selected source/compiled checks. This does not qualify every retained historical NGINX module.

**Steps:**

- [ ] Sort each module by cause: product removed, source text changed, or
  special environment needed.
- [ ] Start with `test_nginx_upstream_security_contract` and
  `test_nginx_p3_technical_source`, because they check security-relevant source
  code.
- [ ] Adapt tests of code that still exists to the current behavior, without
  weakening them.
- [ ] Delete a test only when its product no longer exists, and give the reason
  in the pull request.
- [ ] Make modules that need a special environment skip with a clear message.

**Files:** Framework:
`connector_suite/modsecurity_connector_tests/test_*nginx*.py`

**Done when:** Every NGINX module passes or skips with a stated reason.

### 5. Add capability flags for audit log and reload

**Why:** Both work in the live test, but `capabilities.json` cannot say so,
because no flag exists for them.

**State:** Not started. The list of allowed flags belongs to the Framework, so
the Framework change comes first.

**Steps:**

- [ ] Add two flags to the schema and the catalog check of the Framework, for
  example `audit_log` and `config_reload`.
- [ ] Add one case for each flag: an audit entry with the rule ID, and a reload
  under traffic without a failed request.
- [ ] Update the Framework submodule through the `Update submodules` workflow.
- [ ] Declare both flags in the `capabilities.json` of all four connectors.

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
