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

The matched static NGINX 1.31.11 / libModSecurity 3.0.18 / OpenSSL 3.5.5 build passed. Twenty-six bounded H1/H2 controls and nine certificate-verified H3 controls passed on the actual four changed product files. They cover small static/proxy and 300000-byte responses, pre-EOS prefix delivery, a concurrent neighbour and same-connection follow-up without retry, configured P1/P3 error pages, native Reject/ProcessPartial, MIME exclusion and an incomplete upstream. Four Framework regression modules passed 62 methods; three selected contracts and the strict source-adoption checker passed. The configuration generator and its checker passed; only the NGINX EN/DE references and existing inventory changed.

## Security impact

This is an intentional compatibility change. Remove both on/off forms of the obsolete streaming_only directive; nginx -t rejects them. Healthy late rules cannot recall bytes already delivered. Native body-limit and technical failures remain mandatory. The new response-origin handoff was first reported in the existing confidential maintainer channel; this packet stays private until concrete publication approval.

## Known limitations

No NGINX 1.31.12 equivalence, whole-module upstream equivalence, current-head canonical promotion, new ten-minute load qualification, public CI, merge or new release is claimed. Historical release/load receipts retain their original identities. Incomplete upstream bodies have no fabricated normal P4 completion; the existing Common strict finish can diagnose missing phase EOS. The newer native scheduling does not change Apache, HAProxy or lighttpd.

## Remaining risks

Public exact-head CI and review are not yet available. Historical green checks do not qualify this private packet. Required delivery gates remain binding.

## Checks not run and rationale

No additional deep security audit, historical matrix expansion, unrelated host campaign or MRTS work was started. Final scoped documentation/secret checks are recorded in the maintained private review receipt before publication.

## Final diff and review status

Local private candidate, not committed or pushed at record creation. Final diff checks, exact file manifests and source receipts are retained separately. No public PR or merge is claimed.

## Publication decision

Private maintainer review. No new public branch, advisory publication, merge or release is authorized by this record. The existing public release is unchanged.

The maintainer explicitly approved publication of this reviewed packet as a separate draft PR on 2026-12-30. This approval does not authorize merge, advisory publication or a new release. Additional load evidence is collected separately and may only update the result documentation without expanding the reviewed product changes.
