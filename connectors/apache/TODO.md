# Apache connector: state and open work

**Language:** English | [Deutsch](TODO.de.md)

Status: native Apache module, tested with HTTP/1.1 and HTTP/2

The [README table](../../README.md#what-each-connector-can-do) compares all
four connectors. This page describes each open task for Apache: why it matters,
how far it is, what has to be done, and when it is finished.

## Current maintenance status (2026-12-29 UTC)

The source candidate is `07c5dbe`; the Framework follow-up is tracked in [PR #337](https://github.com/Easton97-Jens/ModSecurity-test-Framework/pull/337). These are candidate results, not a qualification of the final integrated master. The automatic default selection remains 66 executions / 100 expanded cases. The requested specialist checks are separate. Canonical baseline/evidence checks and capability promotion remain open where no matching receipt exists.

The maintained held-response H1/H2 runner covers `safe`, `strict`, and `off`. Six ten-minute profiles and two H1 performance gates passed at observed concurrency 128. The current Apache adoption and process-guard selections passed 27 and 64 methods. The full historical live script, H2 load matrix, 1000/5000-connection cells, other MPMs, audit/reload flags and the canonical baseline remain open.

[Candidate evidence](../../reports/audits/change-records/CR-20261228-held-policy-request-spool.md).

## Overview of open work

| No. | Task | Priority |
| --- | --- | --- |
| 1 | [Record the evidence run for Apache](#1-record-the-evidence-run-for-apache) | High |
| 2 | [Move the live test into the Framework](#2-move-the-live-test-into-the-framework) | Medium |
| 3 | [Run load tests](#3-run-load-tests) | Medium |
| 4 | [Repair or remove failing Apache test modules](#4-repair-or-remove-failing-apache-test-modules) | Medium |
| 5 | [Add capability flags for audit log and reload](#5-add-capability-flags-for-audit-log-and-reload) | Low |

## Done

The following table describes historical checks from 2026-12-25. It is not a new qualification of the current candidate; use the current maintenance status and linked revision-bound evidence.

Tested on 2026-12-25 on a running Apache 2.4.72 and libModSecurity 3.0.18. All
listed checks passed.

| Area | What was checked |
| --- | --- |
| Phases 1 to 4 | 239 checks in each of the modes `safe`, `strict`, and `off`: allow, deny with `403`, and redirect |
| Protocols | HTTP/1.1 and HTTP/2, each with and without TLS |
| Response sizes | Responses from 0 bytes to 16 MB; up to 64 KiB the client always sees the decision, above that the selected mode applies |
| Request bodies | `Content-Length` and chunked, slow clients, bodies over the limit, broken chunks, and both headers at once |
| Hold of the request body | 126 checks with an own backend and an own handler: a request that Phase 2 denies reaches neither a backend nor a script. An allowed body arrives unchanged. See the [README](README.md#request-body-hold). |
| Compression by the host | 63 checks. Phase 4 sees the uncompressed text, also when `mod_deflate` compresses the response. |
| OWASP CRS 4.30.0 | 24 checks: normal requests pass, attacks are blocked |
| Operation | 8 checks: audit log, reload under traffic without a failed request, refusal of a broken rules file |
| Aborted clients | 400 connections closed at different points: the host keeps running and releases its descriptors |

Code and build:

- [x] The Autotools/APXS build works with Apache development tools.
- [x] License of the imported code: Apache-2.0, recorded per file in
  [ORIGIN.md](ORIGIN.md) and `SOURCE_MAP.json`. Check each further import.

## Open tasks in detail

### 1. Record the evidence run for Apache

**Why:** The local live tests passed, but nobody else can check them from the
repository. Only a recorded run may raise a flag to `verified`.

**State:** `make no-crs-baseline-apache` and `make evidence-check-apache` are
**NOT EXECUTED** for the current revision. `capabilities.json` therefore says
`implemented_not_asserted`.

**Steps:**

- [ ] Build the host and libModSecurity 3.0.18 from the pinned sources, in a
  clean checkout of the revision under test.
- [ ] Run `make no-crs-baseline-apache`. Exit code 77 means that a prerequisite
  is missing; it does not count as a pass.
- [ ] Run `make evidence-check-apache` on the same run ID.
- [ ] Keep the artifacts below `EVIDENCE_ROOT` and name the run ID in the
  change record.
- [ ] Set only those flags to `verified` whose case passed in this run.

**Files:** [`capabilities.json`](capabilities.json); Framework:
`connector_suite/connector.mk`, `ci/checks/catalog/no_crs_baseline.py`

**Done when:** Both commands end with exit code 0 for the same revision, and
every flag set to `verified` names the run.

### 2. Move the live test into the Framework

**Why:** The 239 checks per mode and the 126 checks of the request body hold ran
with local scripts that are not part of the repository. A later change can break this behavior without a failing test.

**State:** Partly migrated: the maintained held-response runner covers Apache, NGINX and HAProxy in all three modes. The entire historical script and the lighttpd route are still outstanding.

**Steps:**

- [ ] Turn the checks into Framework cases that all four connectors share.
- [ ] Express host differences as data, for example that Apache has no HTTP/3.
- [ ] Add a runner that starts Apache with a test backend in `safe`, `strict`,
  and `off`.
- [ ] Test the request body hold with a slow client and a backend that records
  what it received.
- [ ] Break one behavior on purpose and confirm that the test fails.

**Files:** Framework: `tests/cases/`,
`connector_suite/modsecurity_connector_ci/runtime/lifecycle/`

**Done when:** One Framework command repeats the checks, and its result is kept
as an artifact.

### 3. Run load tests

**Why:** It is not known how many parallel requests the connector handles, how
much memory it needs then, and how much time the rules add.

**State:** Six ten-minute profiles and two H1 performance gates passed at observed concurrency 128. The three-setup, H2, 1000/5000-connection and additional-MPM matrix remains unqualified.

**Steps:**

- [ ] Choose a load generator that supports HTTP/1.1 and HTTP/2 and record its
  version.
- [ ] Measure three setups: without the connector, with a small rule set, and
  with the OWASP CRS.
- [ ] Use 100, 1000, and 5000 parallel connections with small and with 64 KiB
  responses. A held response needs up to 64 KiB of memory, so 1000 of them need
  about 64 MiB.
- [ ] Run with the MPMs `event`, `worker`, and `prefork`. Only `event` has been
  tested so far.
- [ ] Record requests per second, latency (50 %, 95 %, 99 %), memory, open
  descriptors, and wrong decisions.

**Files:** Results: [operations and
security](../../docs/operations-and-security.md)

**Done when:** No request gets a wrong decision, memory and descriptors return
to their starting level after the load, and the numbers are documented.

### 4. Repair or remove failing Apache test modules

**Why:** Many of these modules belong to an earlier acceptance run (`i12`). A
failing test that nobody looks at hides real errors.

**State:** The prioritised adoption and process-guard modules now pass 27 and 64 methods. Path relocation, the reviewed checker fingerprint and descriptor reuse are repaired; a double-close mutation is rejected. Other historical modules are not declared passed.

**Steps:**

- [ ] Sort each module by cause: product removed, source text changed, or
  special environment needed.
- [ ] Start with `test_apache_common_adoption` and `test_apache_process_guard`,
  because they check code that still exists.
- [ ] Repair the opt-in HTTP/2 acceptance run.
- [ ] Adapt tests of code that still exists to the current behavior, without
  weakening them.
- [ ] Delete a test only when its product no longer exists, and give the reason
  in the pull request.
- [ ] Make modules that need a special environment skip with a clear message.

**Files:** Framework:
`connector_suite/modsecurity_connector_tests/test_*apache*.py`

**Done when:** Every Apache module passes or skips with a stated reason.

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
| HTTP/3 to the client | Apache itself has no HTTP/3. The connector cannot add it. | `http3_downstream` and the other `http3_*` flags |
| Load rules from a URL | Switched off for security: a changed remote file would change the rules without a check. | `config_remote_rules` |
| A separate `drop` action | The connector has no separate action that closes the connection without an answer. | `drop` |
| Unpack a response that the backend has compressed | Rules see only the compressed bytes. Remove `Accept-Encoding` from the request to the backend instead. | `response_body_decompression` |
| HTTP/2 or HTTP/3 to the backend | Not built and not tested. The connector inspects the client side. | `http2_upstream`, `http3_upstream` |
