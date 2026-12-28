# Change Record: CR-20261228-native-readme-anchors

**Language:** English | [Deutsch](CR-20261228-native-readme-anchors.de.md)


## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261228-native-readme-anchors |
| Date (UTC) | 2026-12-28 |
| Base revision | `b1c5bee4a0a6be686738d364fe2e6e6b2ca13906` |

## Motivation and problem statement

Official updater run 52256477387 passes Common projection but its candidate quick-check rejects 17 Markdown fragments after the expanded README section names changed. Sixteen references use the former connector-capability anchors; the German contents link also depends on ambiguous repeated-hyphen heading normalization.

## Acceptance criteria

Restore both former capability anchors at the current native-integration sections. Give the German acceptance-target contents link an explicit stable destination. Preserve all technical content, current headings, C/C++ source, dependency pins, CI rules and validators. Reproduce the 17 errors and pass the canonical candidate link check; record further checks separately.

## Implementation decision and rationale

Add explicit HTML anchor aliases rather than editing sixteen callers. Use the explicit German last-und-abnahmeziele anchor for the contents entry; the heading text remains unchanged. This restores old capability links and avoids relying on heading-slug punctuation normalization without changing the checker.

## Changed files

README.md, README.de.md, and this Change Record with its German companion. No index change.

## Commands executed

The private Linux candidate uses Parent base b1c5bee4a0a6be686738d364fe2e6e6b2ca13906 and exact Framework 7014c18a4180ed95f6451ce1f0856a998fc0d589. The candidate Framework checkout is test setup only; no Parent gitlink commit is made. Here base is the task root, root is the candidate Parent and frame is the selected Framework. The following native command payloads use these aliases.

| Exact command | Observed result |
| --- | --- |
| `"$base/venv/bin/python" -B "$root/ci/tools/new-change-record.py" create --name native-readme-anchors --date 2026-12-28 --base-revision b1c5bee4a0a6be686738d364fe2e6e6b2ca13906` | 0; official paired scaffolds created |
| `CONNECTOR_ROOT="$root" "$base/venv/bin/python" -B "$frame/ci/checks/documentation/check-doc-links.py"` | 1 before the fix with exactly 17 anchor errors; 0 after the README fix |
| `"$PYTHON" -B "$root/ci/tools/new-change-record.py" check` | 0; record structure only |
| `make --no-print-directory quick-check PYTHON="$PYTHON" PYTHON_BASE="$PYTHON_BASE" FRAMEWORK_ROOT="$frame"` | 0; full candidate quick-check including link and EN/DE checks |

A separate Windows preflight without an initialized submodule also reported missing Framework targets; it is retained as a setup failure, not the canonical candidate result. All 314 tracked Parent Markdown inputs passed the deterministic Secrets scanner before that preflight. The complete native candidate quick-check also exits 0, including canonical links, EN/DE documentation, selected inventory/Common/path controls, shell/Python syntax and workflow checks. Native NGINX/HAProxy C17 host compile checks remain explicitly optional/BLOCKED in this lint environment; they are not counted as executed runtime proof.

## Security impact

Documentation navigation only. No runtime, authentication, authorization, isolation, redaction, dependency pin, workflow, compiler flag, scanner rule or Quality Gate is changed. No finding or private raw evidence is included.

## Runtime evidence

No runtime evidence was collected or claimed for this documentation-only repair. Link validation does not qualify connector behavior, performance or stability.

## Known limitations

The full hosted updater and official dependency handoff must run after the documentation is available on master. Ordinary checks still use the old Framework pin. No hosted green result or completed adoption is claimed.

## Remaining risks

Later independent updater stages may still fail. The focused documentation result does not establish a production release.

## Checks not run and rationale

Complete hosted candidate validation and post-adoption native CI await integration and the official updater. Native runtime tests were not repeated for HTML anchors because product source and runtime configuration are unchanged. The recorded candidate quick-check completed successfully; hosted current-head results remain separate.

## Final diff and review status

The intended review scope is the two READMEs and this paired record. Existing section text, technical tables and code examples remain unchanged. The complete candidate quick-check and its EN/DE/link stages pass; final record checks and exact-path diff review are required before publication. Hosted current-head CI and official handoff remain separate.
