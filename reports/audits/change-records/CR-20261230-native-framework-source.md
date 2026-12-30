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

The first synchronizer attempt rejected a private test input outside its runner temporary root; extracting both immutable inputs under that root corrected the test setup without changing the validator. The first bilingual check found missing mandatory Change Record headings, which were corrected. The repeated `make check-bilingual-docs check-doc-links` passes. The complete default `make quick-check` passes with exit 0 in 527.897 seconds. Its optional installed-workflow actionlint step reports that actionlint is unavailable in the host PATH; GitHub CI must supply that separate lint check.

## Security impact

Planned source-identity migration to the owner's reviewed repository. Existing path/count/SHA constraints and trusted-parser ownership remain in force; no new finding or product fix is asserted.

## Runtime evidence

READMEs link the new active test source. Historical upstream PR and runtime references retain their original identities. This infrastructure change provides no new host/runtime qualification.

## Checks not run and rationale

No current candidate CI or post-integration official pin update has run yet.

## Known limitations

The current revision remains 24a03c0ab1c7810ddeb93ff5536490212698f5c9 until the separate official update. The new Framework master and any chosen future candidate require their own exact-SHA checks. No automatic Parent merge is authorized.

## Remaining risks

The migration becomes active for remote callers only after a separately reviewed official pin PR. Existing runtime qualification gaps remain open; infrastructure validation does not close them.

## Final diff and review status

Local candidate under validation. Parent gitlink unchanged; MRTS read-only; private NGINX follow-up excluded.
