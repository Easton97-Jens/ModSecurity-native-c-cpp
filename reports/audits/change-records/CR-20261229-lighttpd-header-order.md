# Change Record: CR-20261229-lighttpd-header-order

**Language:** English | [Deutsch](CR-20261229-lighttpd-header-order.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261229-lighttpd-header-order |
| Date (UTC) | 2026-12-29 |
| Base revision | `bda2b260c19c79ca8f7efb6235feed98148c8b8d` |

## Motivation and problem statement

Host acceptance reproduced Phase-3 capture before response-header producers had completed, both for an empty local response and a proxied entity. A local-only ordering change failed the proxy counterexample and was retained as an unsuccessful private attempt.

## Acceptance criteria

Run all normal response-header producers and Phase 3 before every response-entity callback. Preserve preventive P2, complete held Safe/Strict/Off decisions, native failures, byte accounting and cleanup.

## Implementation decision and rationale

Before response-start dispatch finishes, retain unframed entity ranges in the existing queue. The existing inspection flag records disabled, awaiting-headers and ready states without changing request layout. After header producers and Phase 3, visit the retained queue once and resume normal borrowed callbacks. Do not retain borrowed pointers or introduce another size policy.

## Changed files

The version-pinned lighttpd core patch, paired response-policy documentation, root README and lighttpd TODO status updates, and this record pair. Final documentation corrects obsolete UID/load blockers without changing the approved product patch. Framework fixtures and validators are separate. No dependency pin or MRTS source is manually edited.

## Commands executed

A fresh matched lighttpd 1.4.85 core/module build passed. Both empty-local and proxy-header counterexamples now block with real correlated Phase-3 decisions. Full maintained H1 lifecycle, P2 pre-upstream controls, H2 Safe/Strict physical-connection witnesses and 44 targeted regression methods passed. The final matched candidate passed six 600-second profiles (Safe/Strict/Off, without CRS and with CRS PL1), 363600 requests and no incorrect decisions or unexpected 5xx. Four native workers met at least 100 RPS in every profile; observed in-flight peak was 77. Separate 30-second, 128-active-transfer gates used 32 native workers: without CRS 8070.04 RPS, P95 22.4184 ms, P99 42.049 ms and 66662400 peak bytes; CRS PL1 2613.72 RPS, P95 86.0619 ms, P99 141.957 ms and 654602240 peak bytes. Both passed their 1/2 GiB caps with no OOM or remaining cgroup processes. Verified-certificate TLS 1.3 H1 controls and H2 Safe/Strict physical-connection witnesses also passed. The full Quick Check passed with 66 executions / 100 cases; scoped secret scans and Framework lint passed.

## Security impact

Reported confidentially before public delivery. The earlier capture could omit a header added by a preceding response-start producer. The maintainer explicitly approved public delivery and regular integration after green CI; no advisory publication is requested.

## Runtime evidence

Retain actual private patch and binary identities for each run. Historical master runs and failed candidates are not relabelled. The final candidate has its own six ten-minute profiles and two 128-transfer performance receipts. Default request limits remain the engine administrator's decision; 16 real 32 KiB through 2 MiB fixed/chunked allow/deny controls passed under an explicit native 8 MiB request limit. No 10000 observed concurrency claim is made.

## Known limitations

Evidence covers the configured native H1/H2 profiles. lighttpd offers no HTTP/3. No compression-order or arbitrary third-party response filter qualification is claimed.

## Remaining risks

Matching patched core and modules remain mandatory. Additional modules that change response bodies need their own filter-order evidence.

## Checks not run and rationale

Private host evidence does not replace current-head CI or official dependency adoption. Native PR #15 records those delivery results; release publication additionally requires final-master and artifact verification.

## Final diff and review status

One unchanged approved product patch and paired documentation. Native PR #15 publishes the correction; the final documentation follow-up updates the two README/TODO pairs. Inspect its final exact diff and current-head checks before regular integration.

## Publication decision

After confidential review, the maintainer approved Native b960f096 and Framework a96d0c2e publication, regular integration after green CI, official pin adoption and release after final verification. The advisory remains unpublished.
