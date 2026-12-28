# Change Record: CR-20261228-native-updater-body-file

**Language:** English | [Deutsch](CR-20261228-native-updater-body-file.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261228-native-updater-body-file |
| Date (UTC) | 2026-12-28 |
| Base revision | `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` |

## Motivation and problem statement

The existing-PR publisher uses pr_body both for remote PR description text and for its generated Markdown filename. A repeated identity check replaces the filename with the existing description before gh pr edit --body-file. The official updater can therefore update its maintenance branch and then fail to update the draft PR description.

## Acceptance criteria

An existing authorized draft PR must read the generated description file after identity revalidation. Both short and long existing descriptions must be handled. Wrong head, non-draft status, foreign repository and missing marker must still reject before any edit.

## Implementation decision and rationale

Give the generated filename its own pr_body_file variable at the assignment, cat target and two --body-file call sites. Keep the existing identity function and all of its checks. This is four variable-reference changes within the existing Workflow YAML; no runtime helper file is added.

## Changed files

Only .github/workflows/update-submodules.yml and this English/German Change Record pair. No Framework or MRTS gitlink, component pin, credential, permission or product C/C++ source changes are included. The separately versioned Framework owns the offline regression and closed publisher-shape admission.

## Commands executed

The official new-change-record.py create command generated this pair at native base a54bd69c94bd34dec17aeac4f7788dd14ec395de. The offline checked-in-shell harness passes twelve original/corrected expectations, with no network, credentials, Git push or real PR edit. Canonical combined validation v5 passes 36 focused Framework methods and the complete native candidate make quick-check (exit 0), using Framework base fbc096d plus its separately reviewed handoff/contract delta. Official inventory/archive checks and the independent staged 50-execution/60-case selection proof pass. The development-only nested Framework projection supplies documentation links without changing the recorded gitlink. Final record, language-pair, scoped secret and staged-diff checks are repeated before publication.

## Security impact

The maintainer explicitly authorized publication of this reviewed correction. Authentication, App permissions, token scope, PR identity, draft requirement, exact head, marker and Gate controls stay enforced. The confirmed effect is a publication failure; no exploit or privilege impact is established. This record makes no broader security claim.

## Runtime evidence

No connector host execution is claimed for a Workflow-only variable correction. The offline checks observe the selected shell and synthetic edit result, not a live GitHub publication or C/C++ runtime.

## Known limitations

The current official updater still runs the old master Workflow until this PR is separately integrated. Existing failures and partial publication remain recorded. Framework contract delivery and its official pin adoption are separate prerequisites for current-head CI.

## Remaining risks

A real official existing-PR publication must be rerun after authorized master integration. The ordinary lease, identity, default-branch and validation controls remain authoritative; an offline PASS cannot replace that run.

## Checks not run and rationale

Current-head hosted CI awaits publication. A real official updater rerun awaits separately authorized master integration. Final production acceptance remains a distinct task on the eventual exact native/Framework tuple.

## Final diff and review status

The workflow delta matches the maintainer-reviewed four-reference patch. The complete local candidate quick-check and 36 focused Framework methods pass. Exactly three native paths are selected; final paired documentation, scoped secret and staged-path checks precede publication. No public pin edits, private raw logs or credentials are included. Hosted current-head CI and a real official publication remain separate.

After the explicitly authorized native PR #7, this branch inherits master `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` and official Framework `5b5f996a1d69e474e567ed52c6f7645d87bec4f1` through a normal branch merge. The complete candidate `make quick-check` passes for `82f1a422cfebd1a8f160e06b399da9978ed93d1b` with that exact Framework revision, including registered execution accounting and workflow checks. These are local results; hosted checks of the subsequently published head remain separate. Only this paired record changes after that run. No manual pin edit, history rewrite, additional finding publication or automatic master integration is included.
