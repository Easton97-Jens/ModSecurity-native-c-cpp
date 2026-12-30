# Change Record: CR-20261230-native-capability-reasons

**Language:** English | [Deutsch](CR-20261230-native-capability-reasons.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261230-native-capability-reasons |
| Date (UTC) | 2026-12-30 |
| Base revision | `d852267554df9f16052d4ecfc582180665fbe090` |

Correct lighttpd and HAProxy capability explanations.

## Motivation and problem statement

lighttpd TODO 3 incorrectly says response_body_mode must be none and that no decoded modern-protocol entity hook exists. Other entries conflate source implementation with canonical promotion. HAProxy TODO 7 still describes an obsolete experimental response-sample branch.

## Affected components and security boundaries

Two native capability manifests, four connector TODO pages and this paired record. No product, workflow, Framework/MRTS pin or ruleset change.

## Acceptance criteria

Match the owner-selected behavior and current source, retain legitimate controls and truthful evidence layers, preserve unrelated hosts and repository boundaries, and keep both documentation languages and generated material current. No runtime promotion without its actual current run.

## Implementation decision and rationale

Document accepted none/streaming response modes and rejected full BUFFERED mode. Separate incremental request ingestion from a completed preventive P2 decision. Classify native request limits and MIME scope as implemented_not_asserted, without setting verified. Keep missing protocol-specific first-byte/no-full-buffer witnesses negative while acknowledging the existing H2 entity hook. Replace HAProxy sample-branch prose with native Engine-owned MIME scope and the precise bounded evidence layer.

## Changed files

HAProxy and lighttpd TODO EN/DE pairs and their source manifests. The completed correction is distinct from remaining canonical protocol evidence.

## Commands executed

Use the existing unchanged lighttpd namespace launcher with explicit task-owned storage. Run bounded MIME/P2/first-byte and configuration probes against the verified existing binaries. Then apply connector_capabilities.py check and the documentation checks to the metadata state. Commands and actual outcomes remain in the private review receipt.

## Runtime evidence

Eighteen bounded controls passed in the unchanged unprivileged user/mount/PID namespace chain with zero capability sets and NoNewPrivs. They comprise twelve selected/unlisted MIME and healthy H1 controls across the two hosts, two lighttpd mode-load controls, native P2 limits at 63/64/65 bytes with exact backend admission, and an exact 83040-byte response whose 81920-byte prefix arrived before backend EOS. Versions: lighttpd 1.4.85 and libModSecurity 3.0.18. Verified binary hashes and 131 immutable source inputs bind the existing qualified builds to the selected native product sources. This is not a rebuild or relabelling of their original revisions.

## Security impact

Metadata correction only. H1 client status and HAProxy native rule intent are separate observations; no missing host-action correlation is invented. The task-specific existing AppArmor profile is loaded only during the approved namespace process chain and then removed. Global restrictions remain enabled. No scanner/secret requirement is added to the repository.

## Known limitations

No canonical runtime flag, H2/H3 MIME claim or new load/production qualification is promoted. SecResponseBodyMimeTypesClear is outside the qualified MIME profile; earlier unsuccessful configurations/selection attempts remain private and unqualified. Existing broader load/recovery TODOs remain open.

## Remaining risks

Public exact-head CI and review are not yet available. Historical green checks do not qualify this private packet. Required delivery gates remain binding.

## Checks not run and rationale

No additional deep security audit, historical matrix expansion, unrelated host campaign or MRTS work was started. Final scoped documentation/secret checks are recorded in the maintained private review receipt before publication.

## Final diff and review status

Local private candidate, not committed or pushed at record creation. Final diff checks, exact file manifests and source receipts are retained separately. No public PR or merge is claimed.

## Publication decision

Private maintainer review. No new public branch, advisory publication, merge or release is authorized by this record. The existing public release is unchanged.

The maintainer explicitly approved publication of this reviewed packet as a separate draft PR on 2026-12-30. This approval does not authorize merge, advisory publication or a new release. Additional load evidence is collected separately and may only update the result documentation without expanding the reviewed product changes.
