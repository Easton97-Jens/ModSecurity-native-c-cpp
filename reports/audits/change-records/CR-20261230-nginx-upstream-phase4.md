# Change Record: CR-20261230-nginx-upstream-phase4

**Language:** English | [Deutsch](CR-20261230-nginx-upstream-phase4.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261230-nginx-upstream-phase4 |
| Date (UTC) | 2026-12-30 |
| Base revision | `d852267554df9f16052d4ecfc582180665fbe090` |

NGINX Phase-4 native scheduling and error-page handoff.

## Motivation and problem statement

The owner selected the behavior of upstream PRs #464–#466: no connector-added 64 KiB hold, native Off behavior, healthy late Safe logging and Strict termination of only the affected H2/H3 stream. The former bounded hold, physical held-Strict close and known-length substitute EOS conflict with that selection. A reproduced response-origin error_page handoff also returned 400 instead of its configured 403.

## Affected components and security boundaries

Native NGINX header/body dispatch, request context and paired documentation. Framework fixtures remain a separate change; Framework/MRTS pins are unchanged.

## Acceptance criteria

Match the owner-selected behavior and current source, retain legitimate controls and truthful evidence layers, preserve unrelated hosts and repository boundaries, and keep both documentation languages and generated material current. No runtime promotion without its actual current run.

## Implementation decision and rationale

Remove NGINX hold storage, header-release paths and modsecurity_phase4_streaming_only. Native terminal buffers define EOS. Preserve pre-header native status/redirect finalization and native Reject/Engine failures. A valid late Off intervention is not an invalid Engine result. Suppress further upstream caching after a filter error. Extend the existing exact-target/status/request-owned error-page handoff to healthy P3/P4 origins. Retain technical-error and unrelated-subrequest rejection. Stream-owned host actions are named separately; an abort records visible_http_status=0 because queued headers cannot prove what the client received.

## Changed files

README pair, NGINX README pair, phase4-response-result pair, protocol-parity pair, capabilities.json, generated NGINX configuration-reference pair and the existing generated inventory. SOURCE_MAP.json records frozen behavior references and the NGINX TODO pair distinguishes this unreleased candidate. Historical results remain revision-bound.

## Commands executed

Use the existing source-bound NGINX configure/make entrypoints, actual-C unittest fixtures, check-nginx-common-adoption.py, generate-connector-config-reference.py and its checker, update-test-archive.py and its check as applicable to the scope. Host probes use the existing execution-context/namespace preflight and task-owned loopback services. Full commands, immutable source/binary digests and failed attempts remain in private run receipts. This list describes executed operations, not a claim that every tool applies to every scope.

## Runtime evidence

Evidence-only follow-up: all six new 600-second / 10000-renewed-slot H1 profiles passed, Safe/Strict/Off without CRS and with CRS 4.30.0 PL1. Independent recount: 2095707 correct window responses, 2247925 including warmup/drain, no request errors, unexpected 5xx, OOM or worker replacement. Pre/post Allow/P1/P4/CRS controls passed; all own test cgroups were removed. Highest whole proxy/client/backend group peak: 4014780416 bytes under its 4 GiB cap. Eight workers without CRS, sixteen with CRS; small unique bodies and deliberate ten-second backend delay, not a latency SLA or TLS/H2/H3 load claim. [Published complete proof, EN/DE reports, verifier and SHA-256 checksums](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/23#issuecomment-8227577076).

Actual runtime bases remain Native `d852267554df9f16052d4ecfc582180665fbe090` and Framework `447c30be2f1371f5efd098aa299985142881ab1e` with reviewed candidate changes. The proof binds 154 Native Common/NGINX and 1742 Framework files, including actual Git symlink targets, to published heads `61362a4f4a2ad17c9aeb489979cc136664a59bbc` and `cfd3ba982dabe02cd67b6a6a11b76538c1ebcccf`. It does not relabel the run as a clean public commit. Full response bytes were compared by the bound driver; the offline verifier recounts retained outcomes rather than independently captured packets. All three deliberate in-memory verifier corruptions were rejected. Earlier failed or interrupted attempts retain their original status.

The matched static NGINX 1.31.11 / libModSecurity 3.0.18 / OpenSSL 3.5.5 build passed. Twenty-six bounded H1/H2 controls and nine certificate-verified H3 controls passed on the actual four changed product files. They cover small static/proxy and 300000-byte responses, pre-EOS prefix delivery, a concurrent neighbour and same-connection follow-up without retry, configured P1/P3 error pages, native Reject/ProcessPartial, MIME exclusion and an incomplete upstream. Four Framework regression modules passed 62 methods; three selected contracts and the strict source-adoption checker passed. The configuration generator and its checker passed; only the NGINX EN/DE references and existing inventory changed.

## Security impact

This is an intentional compatibility change. Remove both on/off forms of the obsolete streaming_only directive; nginx -t rejects them. Healthy late rules cannot recall bytes already delivered. Native body-limit and technical failures remain mandatory. The new response-origin handoff was first reported in the existing confidential maintainer channel; this packet stays private until concrete publication approval.

## Known limitations

No NGINX 1.31.12 equivalence, whole-module upstream equivalence, current-head canonical promotion, final green Native CI, Native merge or new release is claimed. The six new candidate load profiles are qualified only within the scope above. Historical release/load receipts retain their original identities. Incomplete upstream bodies have no fabricated normal P4 completion; the existing Common strict finish can diagnose missing phase EOS. The newer native scheduling does not change Apache, HAProxy or lighttpd.

## Remaining risks

Native PR #23 is public; initial CI still uses the old Framework pin and must be rerun after official dependency adoption. Framework PR #3 was separately authorized and squash-merged as `6bd0af99f06f2b133ed86ecbc6ad03f65bf2691e`, with the same tree as the reviewed Framework head. Native pins, final current-head CI and canonical follow-up remain separate gates. Historical green checks do not replace them.

## Checks not run and rationale

No additional deep security audit, historical matrix expansion, unrelated host campaign or MRTS work was started. Final scoped documentation/secret checks are recorded in the maintained private review receipt before publication.

## Final diff and review status

The reviewed 21-file Native packet was published as draft PR #23 at `61362a4f4a2ad17c9aeb489979cc136664a59bbc`. This follow-up updates six documentation files only; the four reviewed C/header files are unchanged. Final diff checks, exact manifests and original runtime receipts remain available. No Native merge is claimed.

## Publication decision

Private maintainer review. No new public branch, advisory publication, merge or release is authorized by this record. The existing public release is unchanged.

The maintainer explicitly approved publication of this reviewed packet as a separate draft PR on 2026-12-30. This approval does not authorize merge, advisory publication or a new release. Additional load evidence is collected separately and may only update the result documentation without expanding the reviewed product changes.
