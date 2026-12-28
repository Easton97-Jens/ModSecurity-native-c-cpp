# Change Record: CR-20261228-native-sonar-automatic-gate

**Language:** English | [Deutsch](CR-20261228-native-sonar-automatic-gate.de.md)


## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261228-native-sonar-automatic-gate |
| Date (UTC) | 2026-12-28 |
| Base revision | `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` |

## Motivation and problem statement

Native master dispatch 52267597270 is rejected because CI scanning conflicts with enabled SonarQube Cloud Automatic Analysis. The maintainer selects keeping Automatic Analysis and checking the Quality Gate for the exact selected commit.

## Acceptance criteria

Retain master-only manual dispatch, exact checkout/project checks and read-only GitHub permissions. Match the requested revision in the native project master analysis list, query its Gate by analysis ID, and require nonempty OK conditions. Missing, foreign, malformed, rejected or timed-out results fail. Keep helper code inside workflow YAML and preserve product source, dependency pins, project properties and the active inventory.

## Implementation decision and rationale

Use the public project API without credentials. Preserve Automatic Analysis and use a 600-second bounded polling loop for the selected revision. Reject redirects and check the returned analysis ID. Require the exact Gate result instead of a project-wide latest-green shortcut. The separate Framework change admits this exact closed workflow identity while retaining its prior scanner contract.

## Changed files

.github/workflows/sonarqube.yml, README.md, README.de.md, and this Change Record with its German companion. No index change.

## Commands executed

The private candidate uses Native base a54bd69c94bd34dec17aeac4f7788dd14ec395de and Framework base 7014c18a4180ed95f6451ce1f0856a998fc0d589 with the separately reviewed contract patch. Here root is the Native candidate, frame its selected Framework, and PYTHON/PYTHON_BASE the reviewed existing interpreter.

| Actual command payload | Exit | Result |
| --- | --- | --- |
| `new-change-record.py create --name native-sonar-automatic-gate --date 2026-12-28 --base-revision a54bd69c94bd34dec17aeac4f7788dd14ec395de` | 0 | Official paired scaffolds with explicit CONNECTOR_ROOT, TEST_ROOT and Framework PYTHONPATH |
| `ON_DEMAND_TESTS=1 python -B -m unittest modsecurity_connector_tests.test_native_automatic_sonar_gate modsecurity_connector_tests.test_ci_security_workflows.NativeCppSonarContractTests -v` | 0 | Seven methods; 17 API scenarios, 12 closed mutations and four legacy methods |
| `make --no-print-directory quick-check PYTHON="$PYTHON" PYTHON_BASE="$PYTHON_BASE" FRAMEWORK_ROOT="$frame"` | 0 | Complete candidate quick-check v4; links, language pairs, workflow checks and selected controls |
| Extracted unchanged inline helper under Node 22.16.0 with GITHUB_SHA=a54bd69c94bd34dec17aeac4f7788dd14ec395de | 0 | Actual public analysis ce8ee2e4-958f-4217-b19f-28d91977bd03; Gate OK, five actual OK conditions |

Both record contracts and Framework links/96 language pairs pass. Optional NGINX/HAProxy C17 host compilation remains BLOCKED in this lint context. Initial context, class-selection, source-digest, Windows-archive mode and derived-archive setup failures are retained. The official metadata tools and an independent comparison prove exactly one existing source-SHA update, three archived specialist definitions and unchanged 50/60 default selection. No guard was disabled.

## Security impact

The API helper reads fixed public HTTPS endpoints and uses no token. No threshold, finding resolution, project setting, default inventory, pin or runtime protection changes. Checkout identity, source cleanliness, project binding and the immutable checkout Action remain closed by the separately reviewed Framework contract. API errors and missing Gate data retain a failing outcome.

## Runtime evidence

No connector runtime, performance or stability qualification is claimed. The live integration proves the public API helper on the named already analyzed master revision; it is not a hosted run of the new workflow.

## Known limitations

The public project API must remain readable and contain an analysis of the selected master revision. The bounded check fails if that prerequisite changes. The required Framework contract and official Parent pin were adopted by authorized native PR #7.

## Remaining risks

Current public master and its pins remain unchanged by this prepared branch. Hosted current-head CI and a master dispatch after adoption remain required. The separate updater authentication and host namespace prerequisites are outside this source change.

## Checks not run and rationale

Hosted checks of the renewed native PR head and a master dispatch after separately authorized Native workflow adoption remain required. The Framework contract and official pin adoption are complete. Product C/C++ and host configuration are unchanged; no additional runtime campaign was executed or claimed for this control-plane change.

## Final diff and review status

The intended five paths and source changes are reviewed. Whitespace checks and the complete local candidate quick-check pass. Final staged-path and paired documentation checks precede publication; hosted current-head results remain separate. No public pin edits, private raw logs, credentials or finding details are included.

After the explicitly authorized native PR #7, this branch inherits master `78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1` and official Framework `5b5f996a1d69e474e567ed52c6f7645d87bec4f1` through a normal branch merge. The complete candidate `make quick-check` passes for `c3d9fccca8102ff42ad82b3ee23283d5a23aa507` with that exact Framework revision, including registered execution accounting and workflow checks. These are local results; hosted checks of the subsequently published head remain separate. Only this paired record changes after that run. No manual pin edit, history rewrite, additional finding publication or automatic master integration is included.
