# Change Record: CR-20261230-native-framework-source

**Language:** English | [Deutsch](CR-20261230-native-framework-source.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261230-native-framework-source |
| Date (UTC) | 2026-12-30 |
| Base revision | c24c6ee39e6e61bad37dcf92298d2b30c0774508 |

## Motivation and problem statement

The owner selected an independent native Framework maintenance line. The native repository still resolves its original Framework repository, so its official updater cannot yet select the separately reviewed native master.

## Affected components and security boundaries

Parent-owned source configuration, existing immutable caller projectors/verifiers and updater metadata. Framework/MRTS source and the current gitlink are separate and unchanged. No connector product behavior is changed.

## Acceptance criteria

Bind the new exact repository URL; preserve current gitlink/revision pins in this PR. A later official update projects the new repository and SHA through the existing fixed path/count registry. Historical projection calls remain reproducible. Unknown repositories, duplicate configuration and mismatched SHAs remain errors. No candidate Python is executed to validate a candidate.

## Alternatives considered

Changing only the URL leaves future remote callers aimed at the old repository. Manually changing pins in this dependent PR would violate the official updater process. Use a separate configuration change followed by the normal generated pin PR.

## Implementation decision and rationale

Keep the existing submodule path and exact pinned revision. Configure the new public maintenance line and recognize the two explicitly named namespaces. Only a genuine revision update selects the configured repository for generated callers; no-op checks preserve current callers. The candidate verifier normalizes only the new exact plain immutable caller alias for older trusted parser compatibility, preserving the committed parser and immutable source reads.

## Changed files and tests

Submodule/updater configuration, three existing updater/projector/verifier tools, four emitted architecture labels, README pair, focused regression tool, its read-only CI workflow and this paired Change Record. No Framework gitlink or corresponding revision pin is edited.

## Commands executed

`git diff --check` passes. `python3 -I ci/tools/test-native-framework-source-adoption.py` passes all four cases; `python3 -I ci/tools/test-reviewed-nginx-transition.py` passes all three historical cases. The synchronizer's current-pin `--check` and new-candidate `--validate` pass. The independent candidate verifier passes for Framework `447c30be2f1371f5efd098aa299985142881ab1e`, current Parent pin `24a03c0ab1c7810ddeb93ff5536490212698f5c9` and unchanged MRTS `488e75388d917615feecab91650c3278b9c78b1e`.

The first synchronizer attempt rejected a private test input outside its runner temporary root; extracting both immutable inputs under that root corrected the test setup without changing the validator. The first bilingual check found missing mandatory Change Record headings, which were corrected. The repeated `make check-bilingual-docs check-doc-links` passes. The complete default `make quick-check` passes with exit 0 in 527.897 seconds. Optional host actionlint was unavailable; the separate GitHub actionlint check passes.

At initial PR head `7a5f43486715f2b0bef353ae827a0611e075f35b`, all 31 CI checks completed: 27 success and four intended skips, including the exact Sonar Quality Gate. Its first NGINX provisioning job reported a missing module before functional tests and could not expose its inner build log. One identical-head job retry passed; the original failure is retained, and no build-cause correction is claimed.

The five Sonar maintainability notes are addressed by reusing the existing Framework path constant, removing an unused private keyword and a redundant exception subclass, binding the replacement callback's loop value, and preparing the test mutation outside its exception assertion. Four source-adoption and three historical NGINX regressions pass again. Seven applicable existing workflow-projection tests also pass, followed by the current-pin check, real Framework-447 candidate validation and independent candidate verifier.

The additionally invoked archived 14-case original-Parent projection module has identical results on the tested initial index and the follow-up: seven pass, three failures and four errors. Its seven incompatible legacy cases require removed Sonar workflow roles or the former 23-target registry instead of Native's 18 targets. These archived results remain non-passing; no expectations, default selections or gates were changed to accommodate them. Exact follow-up CI is tracked independently in the PR.

## Security impact

Planned source-identity migration to the owner's reviewed repository. Existing path/count/SHA constraints and trusted-parser ownership remain in force; no new finding or product fix is asserted.

## Runtime evidence

READMEs link the new active test source. Historical upstream PR and runtime references retain their original identities. This infrastructure change provides no new host/runtime qualification.

## Checks not run and rationale

The follow-up's exact-head GitHub CI, post-integration master CI and official pin update are independent delivery prerequisites, recorded in the PR. No new host or load qualification is claimed for this configuration-only change.

## Known limitations

The current revision remains 24a03c0ab1c7810ddeb93ff5536490212698f5c9 until the separate official update. The new Framework master and any chosen future candidate require their own exact-SHA checks. No automatic Parent merge is authorized.

## Remaining risks

The migration becomes active for remote callers only after a separately reviewed official pin PR. Existing runtime qualification gaps remain open; infrastructure validation does not close them.

## Final diff and review status

Scoped diff reviewed; initial CI and focused follow-up results recorded above. Parent gitlink unchanged; MRTS read-only; private NGINX follow-up excluded. Current-SHA CI/review status is maintained in the PR before any integration request.
