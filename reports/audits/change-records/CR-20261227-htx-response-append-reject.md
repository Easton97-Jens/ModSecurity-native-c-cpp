# HTX response-append Reject follow-up

**Language:** English | [Deutsch](CR-20261227-htx-response-append-reject.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261227-htx-response-append-reject |
| Date (UTC) | 2026-12-27 |
| Base revision | `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` |
| Recorded code revision | 8fc33cdefd7c1fd887740d1730b2543465a316cb |
| Status | Publication approved; Draft PR #3 |

The recorded code revision is published on `codex/native-htx-response-limit`.
The current candidate also includes the runtime-smoke recipe change below.
The maintainer explicitly approved publication; [Draft PR #3](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/3)
now targets the officially updated master. Master integration and release
qualification remain separate.

## Motivation and problem statement

The private native HTX acceptance run found that a successful response-body
append could already carry a native Reject decision. The adapter retained the
decision for EOS while allowing the affected HTX slice to advance. The resulting
terminal abort did not establish the required response-limit enforcement.

The correction applies the existing postcommit failure action at the append
boundary and retains its transaction-bound native diagnostic. Publication of
this correction was approved after private review; raw evidence stays private.

## Acceptance criteria

- Stop the affected committed response before forwarding a slice carrying a
  validated native response-body-limit Reject.
- Preserve held-response precommit handling, request behavior, ProcessPartial,
  MIME selection and ordinary Safe rule semantics.
- Retain the native limit cause and use the existing EOS native-failure
  diagnostic for the early postcommit action.
- Keep the existing Framework wire verifier unchanged.
- Exercise the five P4 controls through the existing native HTX runtime-smoke
  recipe without expanding the default active inventory.
- Preserve private review and separate these results from canonical promotion,
  hosted CI and release approval.

## Implementation decision and rationale

The response-append helper checks the returned native decision after a successful
binding call. A typed body-limit Reject on an already committed response enters
the existing postcommit abort path before the callback grants forwarding
permission. The check is restricted to that response path; held responses keep
their existing precommit decision boundary.

The early native Reject uses the same transaction-bound native failure stage as
the existing EOS failure path. Its Common decision remains a pre-EOS body-limit
observation. No unobserved wire outcome is manufactured in that decision record.

The existing `connectors/haproxy/Makefile` native HTX runtime-smoke recipe now
sets `HAPROXY_HTX_P4_MODE_PROBES=1`, making the five existing P4 controls part of
that explicit recipe. The Framework verifier and its expectations are unchanged.

## Changed files

Product and record surface:

- `connectors/haproxy/htx-overlay/haproxy_modsecurity_htx_filter.c`.
- `connectors/haproxy/Makefile`.
- `reports/audits/change-records/CR-20261227-htx-response-append-reject.md`
  and its German counterpart.

The temporary private-review edits to both Change Record indices were restored
to the bootstrap base; the final PR changes only these four files.

The private workspace regression producer is
`evidence/test_htx_response_append_reject.py`. It extracts production C functions
and compiles a callback fixture with controlled binding and host boundaries.
It is not a Product or Framework inventory addition.

## Commands executed

The following are main-agent-reported results. Unknown command arguments and
private raw logs are not reconstructed here.

| Reported check | Result | Scope |
| --- | --- | --- |
| Compiled callback regressions | 7 PASS | Before the fix, exactly the Reject regression failed |
| Native overlay build | PASS | SDK 3.0.18 and HAProxy 3.2.28 |
| Framework HTX helper tests | 39 PASS | Existing helper validation |
| Private wire-v3 P4 controls | All 5 PASS | Real native H1 host; unchanged Framework verifier |
| Existing native baseline cases | All 9 PASS | Same private acceptance campaign |

The callback fixture checks immediate abort and forwarding permission. The
separate wire run supplies the client-visible evidence. The paired records
passed the main-agent Secrets, structure, link and final-diff checks.

## Security impact

The committed response honors the native Reject before releasing the affected
slice. The typed native cause and the existing postcommit action remain linked
to the same transaction. The correction does not change ordinary Safe rule
downgrades, MIME exclusion or ProcessPartial into generic delivery limits.

The potential security relevance required private review before publication.
The maintainer has now explicitly approved publication of this correction.
This approval does not establish a release or publish the private raw evidence.

## Runtime evidence

The main agent reports the following private wire-v3 observations:

| P4 control | Received entity bytes | Terminal result |
| --- | --- | --- |
| Native Reject, limit 70,032, complete fixture 70,044 | 70,017 | Incomplete; transaction-bound postcommit failure action verified |
| Strict | 70,017 | Incomplete; expected abort action verified |
| Off | 70,017 | Incomplete; expected abort action verified |
| Higher limit | 70,044 | Complete |
| MIME excluded | 70,044 | Complete |

The Reject follow-up remained healthy. All five controls passed the existing
Framework wire verifier, alongside the nine existing baseline cases. The
private source records retain artifact correlation and the actual observations;
this document contains no raw payload, private server address or key material.

## Known limitations

The recorded runtime evidence concerns the native HAProxy HTX H1 route on the
stated SDK/host build. It does not qualify every protocol, the other three host
families, CRS, throughput or long-duration resource behavior.

The compiled callback fixture uses controlled binding and host primitives. It
does not independently certify the native SDK or replace the real wire run.
Canonical promotion was not performed. Hosted CI and release approval remain
open.

## Remaining risks

Final review must bind the complete private candidate, including the recipe and
documentation, to its reviewed source identity. The code revision above is not
a public release identifier.

Broader runtime and resource qualification remains separate. Publication of
this correction was approved; unrelated findings and raw evidence stay private.

## Checks not run and rationale

- Hosted CI and release approval are not established by these local results.
  The approved public branch and Draft PR #3 exist.
- Canonical capability promotion was not requested or performed.
- Four-host, CRS, H2/H3 and load/stability acceptance are outside this bounded
  HTX correction record.
- The paired records passed main-agent Secrets, structure, link and final-diff
  checks; these documentation checks do not replace runtime or hosted CI.

## Final diff and review status

The candidate retains the unchanged Framework wire contract and the reported
successful callback, build, helper and native wire results. The native recipe
includes the existing P4 probes. This paired record reflects the maintainer's
explicit publication approval and the verified public branch / Draft PR #3.
Hosted CI, master integration and release acceptance remain open.

After the explicitly authorized native PR #7, this branch inherits master `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` and official Framework `5b5f996a1d69e474e567ed52c6f7645d87bec4f1` through a normal branch merge. The complete candidate `make quick-check` passes for `48e58ed7a86bafca0315f101944d2e193d8556e2` with that exact Framework revision, including registered execution accounting and workflow checks. These are local results; hosted checks of the subsequently published head remain separate. Only this paired record changes after that run. No manual pin edit, history rewrite, additional finding publication or automatic master integration is included.
