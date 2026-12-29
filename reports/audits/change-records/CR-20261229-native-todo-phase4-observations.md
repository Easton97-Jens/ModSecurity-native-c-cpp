# Change Record: CR-20261229-native-todo-phase4-observations

**Language:** English | [Deutsch](CR-20261229-native-todo-phase4-observations.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261229-native-todo-phase4-observations |
| Date (UTC) | 2026-12-29 |
| Base revision | `07c5dbeebc490176530cf6f9dde325ed1bd1cf21` |

## Motivation and problem statement

The TODO review reproduced a missing structured healthy Phase-4 snapshot in
the native HTX H2 campaign. Native processing and benign rule logging occurred,
but no complete Common P4 observation was produced.

## Acceptance criteria

Use the real native RuleMessage list and inspected body length after a healthy
completed Allow lifecycle. Exclude prior phases and nolog matches. Incomplete,
unsupported or overflowing observations must never claim completion. Preserve
sink failures, first-cause ownership, real EOS and existing policy/cleanup.

## Implementation decision and rationale

Capture the logged-message boundary immediately before native P4. A bounded
snapshot copies only the subsequently added native IDs after validating stable
counts and the complete Common FSM. The actual native getter supplies retained
body length. Emit ordered rule_match records followed by one completion under
the existing sink lock. Missing optional APIs or inconsistent/overflowing lists
emit observation_incomplete. No client-visible action is inferred.

For an empty native match list, stream-owned snapshot preparation and pure
Common JSON rendering happen before the shared file mutex. Physical write and
flush, sticky-error admission and contiguous multi-rule groups remain locked.
The locked path checks existing sink state directly; it must not recursively
call a helper that acquires the same mutex. A concurrent earlier IO error takes
precedence over a later local preparation error.

Healthy P2 records use the same local-error preparation path. Native getters
and pure rendering run outside the shared mutex; correlation, serialization,
physical write/flush and sticky admission remain mandatory. A concurrent sink
failure keeps priority over a later local preparation failure. Disruptive and
technical events retain their existing locked rendering path.

## Changed files

HAProxy Binding C/header and HTX filter; eight paired connector TODO documents;
this Change Record pair. Framework fixtures and evidence remain a separate
change. No Framework/MRTS pin, workflow or capability flag is changed.

## Commands executed

Run the Framework `prepare-haproxy-h2-test-build.py` source-bound build,
`haproxy_h2_acceptance.py` focused campaign and explicit on-demand unittest
modules for native P4 snapshots, physical events and host callers.

The fresh source-matched HTX build passed. Six real-engine snapshot methods
passed, including prior-phase/nolog separation, MIME exclusion, ProcessPartial,
native deny, invalid state, missing API and malformed getter observations.
Controlled writer tests passed with sanitizers, physical sink failures,
parallel batches and omission mutations. Two focused H2 cases passed; bundle
production correctly rejected dirty source worktrees. Final committed-pair H2
evidence and affected HAProxy load/stability qualification remain required.

## Security impact

This additional private follow-up is separate from the already released v14
packet. It remains unpublished pending maintainer review and release. A list
of logged RuleMessages is not a claim to enumerate all silent rule matches.

## Runtime evidence

TODO pages distinguish historical v14 receipts from this new unqualified
observation candidate. Current source identities, failed attempts and final
receipts are retained separately; the original advisory remains private.

## Known limitations

No production readiness, 10000 observed concurrency or completed lighttpd
qualification is claimed. The optional snapshot cap bounds logging work without
changing native request/response inspection or delivery limits.

## Remaining risks

New observation writes need current HAProxy throughput and stability evidence;
earlier v14 results do not qualify this changed product source.

## Checks not run and rationale

Final clean committed-pair H2 evidence follows private commits. Hosted CI and
master adoption require publication/integration authority. lighttpd remains
blocked by the authorized host's unavailable non-root UID mapping.

The first committed snapshot pair passed twelve complete H2 cases and default
Quick Check. With the optional Common sink enabled, its initial sixteen-thread
No-CRS performance run failed P95 (66.21 ms; limit 50 ms), despite 3448 RPS and no
incorrect responses or OOM. Eight threads were worse (81.63/123.13 ms P95/P99).
Both failures are retained. The subsequent local lock-time experiment initially
deadlocked in a recursively locking check; it was stopped and corrected before
publication. Seven corrected writer/sanitizer/mutation methods passed. Final
source-bound H2 and measured performance were then run on d9d0fb0 / f938ae3:
twelve H2 cases and the clean bundle, eight maintained held-response cases,
thirty-seven request-spool cases and six H3 controls passed. CRS performance
passed. No-CRS retained a P95 failure (61.828 ms; limit 50), despite 3763 RPS,
112976 correct transfers and complete P4 observations without loss. Eight
writer/sanitizer/mutation methods passed after additionally moving healthy P2
preparation outside the lock. The subsequent clean runtime pair bf7ceca /
25cb3b6 passed fresh H2 and production QUIC builds, all twelve H2 cases and
the clean bundle, eight held-response, thirty-seven request-spool and six H3
controls. With the actual Common sink enabled, No-CRS with eight threads and
CRS PL1 with sixteen threads passed both thirty-second performance gates at
128 active transfers. The sixteen-thread No-CRS and eight-thread CRS failures
remain retained comparison configurations.

All six subsequent ten-minute HAProxy profiles passed at at least 100 RPS:
363600 requests without unexpected response/transport errors, OOM or worker
loss. Peak observed stability concurrency was 41; 10000 remains a permitted
ceiling, not measured concurrency. A separate default Quick Check passed all
66 executions / 100 cases with additional uncommitted Framework fixture/checker
maintenance. It is not a clean 25cb3b6 Quick Check receipt. Runtime evidence
remains bound to the exact three implementation blobs at bf7ceca; these later
documentation updates do not relabel old runs as tests of another revision.

## Final diff and review status

The earlier native implementation and API semantics were independently
reviewed. The subsequent healthy-P2 preparation delta has targeted writer,
sanitizer, mutation and source-bound runtime coverage; no independent review
of that later delta is implied. Framework writer/extractor follow-up controls
are checked separately before delivery. No merge or publication approval is implied.

## Publication decision

After confidential review of the exact 13-file Native and 25-file Framework
packets, the maintainer explicitly approved publication as separate PRs on
2026-12-29. The advisory remains private. The current official pins are adopted
through the already integrated updater PR; no manual pin edit is included.
This delivery approval does not authorize either follow-up merge or production release.
