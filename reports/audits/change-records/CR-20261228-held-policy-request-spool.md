# Change Record: CR-20261228-held-policy-request-spool

**Language:** English | [Deutsch](CR-20261228-held-policy-request-spool.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261228-held-policy-request-spool |
| Date (UTC) | 2026-12-28 |
| Base revision | `6651531cfd3d54b08e1a4f6a2f227c980a973a11` |

## Motivation and problem statement

The owner requires a healthy complete small held P4 response to remain original
in Safe and to close the entire connection in Strict. HAProxy must also hold a
request away from the backend until P2 without treating its HTX buffer as a
total request-body size limit.

## Acceptance criteria

Preserve native limits, Reject/ProcessPartial, first-error ownership, real EOS,
once-only audit and cleanup. Prove held Safe/Strict/Off and mandatory native
failure controls on matching builds, including multiplexed neighbours where
the host supports them. Run the selected ten-minute stability and separate
performance gates; report blocked profiles separately.

## Implementation decision and rationale

The hosts select the held rule action after successful P4 completion. NGINX
defers native header/status replacement until that policy has run and classifies
an independently witnessed cancelled neighbour without inventing response
phases. Common host-action events preserve an explicitly validated transport
status of zero. HAProxy retains request data removed from HTX to make room in
an immediately unlinked private file and replays bounded chunks only after P2
allows it. Complete requests that already fit in HTX keep the in-memory path.

## Changed files

Common held-response/event contracts, shared event runtime and its unit test;
Apache output filter; NGINX body filter, logging and native dispatcher;
lighttpd module; HAProxy filter, Makefile overlay and context verifier; paired
READMEs, P4/body-limit and HAProxy guides; this Change Record pair. Framework
tests and its generated inventory/archive belong to a separate change. The
Framework and MRTS pins remain unchanged.

## Commands executed

Targeted compiled regression selections passed with warnings treated as
errors. The transport-zero control failed twelve subcases before its fix;
four held-dispatch subcases failed before the NGINX dispatcher fix. The
existing manual build routes compiled all four connectors. Current real-wire
assertions passed for Apache, NGINX and HAProxy. Full final validation and
qualification results will replace this in-progress statement before delivery.

## Security impact

This is a private review candidate. Publication requires the maintainer's
specific approval under the global confidential-reporting rule. Native Reject,
engine/transport errors, prior mandatory sink errors and resource failures
remain hard failures. No compiler warning, isolation prerequisite, branch gate
or Sonar requirement is disabled. Spool descriptors are close-on-exec and
immediately unlinked; no new WAF body-size budget is introduced.

## Runtime evidence

Run-local manifests bind the fourteen native source files, matching host
binaries/modules and the selected Framework base. Apache has fourteen current
H1/H2/native-Reject controls; NGINX has twenty H1/H2/H3/native-Reject controls;
HAProxy has fifty-six capacity, boundary, cleanup, P4 and H3 controls. These are
control counts, not a count of independent HTTP test cases. The final NGINX
dispatcher module has its own repeated wire run. All nine No-CRS ten-minute
profiles passed, totalling 545,400 qualified requests. Six CRS NGINX/HAProxy
profiles also passed. The first three Apache CRS runs had no request errors,
unexpected 5xx, crashes or OOMs, but failed the unchanged two-second maximum
monitor-sample-gap check (2.38–2.74 seconds). Their failed results are retained;
the isolated three-profile repeat passed all unchanged gates. Eighteen
qualified ten-minute profiles now cover 1,090,800 requests with no request
failures, unexpected 5xx, host crashes, OOMs or missing correlated rule logs.
The maximum observed concurrency is 128, not 10,000. The shared nine-profile
CRS run had tail latencies up to 4.82 seconds; this is stability evidence,
not a pass of the separate latency/performance gates. Those separate thirty-
second gates passed with 128 active transfers and zero transfer errors:

| Host | Profile | RPS | P95 ms | P99 ms |
| --- | --- | --- | --- | --- |
| Apache | No CRS | 7314.14 | 28.95 | 49.87 |
| NGINX | No CRS, eight workers | 6078.06 | 37.05 | 69.62 |
| HAProxy | No CRS | 6635.69 | 34.85 | 55.56 |
| Apache | CRS PL1 | 2835.23 | 84.71 | 128.11 |
| NGINX | CRS PL1, sixteen workers | 2730.62 | 82.78 | 127.60 |
| HAProxy | CRS PL1 | 2984.24 | 68.45 | 97.96 |

All runs preserve Engine On, Safe P4 original-response controls and the agreed
1 GiB/2 GiB host limits. The earlier NGINX sixteen-worker No-CRS run remains
FAIL at P95 60.85/P99 110.00 ms; no threshold or logging requirement was changed
for the eight-worker repeat. The peak NGINX eight-worker cgroup usage was
1,012,686,848 bytes, including charged file cache, below its 1 GiB limit.
These are configured H1 measurements, not universal deployment or H2/H3 load
claims. Apache standalone uses sixteen processes and 256 worker slots;
HAProxy's separately captured static Apache backend uses eight processes and
256 slots. Final candidate Quick Check passed with the explicitly selected
private Framework delta and the canonical sixty-six-execution/one-hundred-
case default inventory. All earlier fifty executions/sixty cases remain;
the new sixteen witness methods contribute forty cases at the unchanged
one-hundred-case hard limit. All three Common tests passed both plain and combined ASan/UBSan
builds. The final targeted current-source selection passed all eighty-seven
methods with warnings as errors. Published-head CI remains a separate gate.

## Known limitations

The required non-root lighttpd user/mount/PID namespace cannot currently write
its UID map on the only approved host. Its fresh module build is not full
lifecycle acceptance. Existing older measurements retain their original source
bindings and are not promoted to this candidate.

## Remaining risks

Four-host release qualification, final source CI and the separate Framework
delivery/pin update remain outstanding. Temporary storage and host resource
limits must be provisioned for each deployment; a tested request size does not
establish a universal maximum.

## Checks not run and rationale

The blocked lighttpd host tests are not replaced with a host-root invocation.
No additional host, OS/package matrix, toolchain installation or MRTS change
was authorized. Current-source performance and final CI are separate gates.

## Final diff and review status

Independent review covered all fourteen native source paths. The two confirmed
event/header issues were corrected and reviewed; no additional substantiated
HIGH/CRITICAL delta finding was reported. Runtime acceptance and publication
approval are independent of that source review. No production release is
claimed by this record.
