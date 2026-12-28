# Native C/C++ source import and maintenance reduction

**Language:** English | [Deutsch](CR-20261227-native-cpp-import.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261227-native-cpp-import |
| Date (UTC) | 2026-12-27 |
| Base revision | 6009ea94e83b162ec34981eea488bb4d562c354e |

The reported native GitHub source state is `40db68ea` on `master`.
That source identity is not a current C/C++, Sonar or load-test PASS.

## Motivation and problem statement

Create the independent public `ModSecurity-native-c-cpp` product from the native
source while retaining licensing and provenance. Apache, NGINX, HAProxy HTX and
patched lighttpd are its four integrations. Reusable testing remains in the
independently versioned external Framework.

The import contains Parent `2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60` plus
PR #618, integrated locally as the base revision above. The source/header
comparison reported 163 matching C/C++ Git blobs and zero mismatches.
The paired provenance documents retain the earlier history and notices.

## Acceptance criteria

- Preserve the native source/header blobs and applicable upstream licenses.
- Retain the four native product routes and remove unused Go maintenance and
  six documentation-template files.
- Keep shared lock-schema compatibility without introducing a Go product
  toolchain or weakening independent security gates.
- Provide the native Sonar project binding and its manual master-only workflow.
- Keep English/German product guidance equivalent and separate evidence from
  open production, protocol, CRS and load acceptance.
- Preserve actual failures and missing qualification rather than replacing them
  with build, scanner or documentation success.

## Implementation decision and rationale

The import retains the native product and removes the unused Go selector,
tool lock and updater plus `connectors/_template` documentation.
Security-tool provisioning and maintenance paths are simplified while release
asset checksums and independent security workflows remain.

The shared project-version schema remains for external Framework compatibility.
Python is the generated infrastructure toolchain view in this product.
Build, CI and documentation infrastructure are distinguished from product
language statistics. The recorded Framework gitlink remains
`0cfd1963e859ff87f77a71a4abb4535464927abe` at the documented import state.

The native Sonar project is bound through `sonar-project.properties` and
`.github/workflows/sonarqube.yml`. The workflow is manually dispatched on
`master` and waits for its Quality Gate; this record claims no successful
current-source scan. No repository-local Secrets-before-read rules or separate
Sonar helper layer are introduced.

LF checkout rules and executable Git modes are preserved. The README pair adds
architecture, verified Make entry points, configuration, P4 semantics,
protocol/CRS boundaries, operations and troubleshooting.

The subsequent local CI bootstrap defaults and exports
`CONNECTOR_TEST_SOURCE_PROFILE=native-cpp` in the native Product Makefile.
Nineteen workflow files receive a fixed native source profile at their direct
or Composite inventory entry context. Existing workflow environments are
preserved. In CodeQL only `bounded-c-cpp` receives this job environment; the
independent Actions-analysis job remains unchanged.

Only the three ordinary updater workflows and their Product repository
classifier are ported to `Easton97-Jens/ModSecurity-native-c-cpp`.
Master, non-fork, default-branch, exact-origin and publisher boundaries remain.
Protected broker/receiver files, existing SHA values, Framework gitlinks and
MRTS pins are unchanged by this bootstrap.

The Sonar YAML is also changed: workflow-level `permissions: {}` replaces
workflow-level `contents: read`, while its analysis job explicitly receives
`contents: read`. The effective analysis-job rights remain the same; the
workflow now expresses default-deny permissions with the required job grant.
This is part of the local candidate, not a hosted Quality Gate result.

The classifier preserves only the existing full historical broker tuple:
`Easton97-Jens/ModSecurity-conector/.github/workflows/nginx-root-broker.yml@8ae707d72f1a8acb25d239e55e28a73cbc7522b1`.
Any other old-Parent path or SHA is rejected. This reference is excluded from
ordinary Action classification and Action replacement patterns; the updater
cannot treat it as a normally updatable Action pin.

## Changed files

The recorded import and maintenance surface includes these main file groups
and named paths; this is not a newly reconstructed Git diff:

- `common/`, `connectors/`, `licenses/` and `LICENSE`: native source and retained notices.
- `PROVENANCE.md` / `PROVENANCE.de.md`: source attribution and history.
- `.gitattributes`: checkout and language-classification metadata.
- `.go-version`, `ci/tooling/go-tools.lock.json` and `scripts/update-go-version.py`: removed unused inputs.
- `connectors/_template`: six removed documentation files.
- `ci/tools/ensure-security-tools.py`, `ci/lib/maintenance_changes.py`,
  `ci/tools/update-workflow-tools.py` and `scripts/version_updater_common.py`:
  simplified native-product maintenance.
- `sonar-project.properties` and `.github/workflows/sonarqube.yml`:
  native project and workflow.
- `README.md` / `README.de.md` and the affected paired getting-started,
  migration, version-pin and CI-security guidance.
- `reports/audits/change-records/CR-20261227-native-cpp-import.md` /
  `reports/audits/change-records/CR-20261227-native-cpp-import.de.md`:
  this schema repair.

The earlier comparison reported a net reduction of 243 Python source lines
across six changed/deleted infrastructure files. Documentation and workflow
additions are accounted for separately.

The current local CI-bootstrap file set contains exactly 24 changed files:

~~~text
Makefile
.github/workflows/lint.yml
.github/workflows/quick-framework-check.yml
.github/workflows/test-apache.yml
.github/workflows/test-nginx.yml
.github/workflows/test-haproxy.yml
.github/workflows/test-lighttpd.yml
.github/workflows/test-common.yml
.github/workflows/ci-findings-regressions.yml
.github/workflows/ci-security-codeql.yml
.github/workflows/ci-security-workflow-lint.yml
.github/workflows/sonarqube.yml
.github/workflows/test-nginx-exact-head.yml
.github/workflows/test-full-smoke-sequential.yml
.github/workflows/test-connectors-with-crs-no-mrts.yml
.github/workflows/reusable-five-connectors-profile.yml
.github/workflows/protocol-contract.yml
.github/workflows/verified-report-governance.yml
.github/workflows/update-python-version.yml
.github/workflows/update-submodules.yml
.github/workflows/update-workflow-tools.yml
ci/tools/update-workflow-tools.py
reports/audits/change-records/CR-20261227-native-cpp-import.md
reports/audits/change-records/CR-20261227-native-cpp-import.de.md
~~~

No additional `all-connectors-no-crs` workflow is part of this diff.

## Commands executed

The earlier record retains maintainer-reported checks, not every original
command line. No unknown invocation is reconstructed here.

| Reported check | Actual reported result | Scope |
| --- | --- | --- |
| Initial deterministic Secrets scan | Clean for the 643-file export | Initial export; raw output remains private |
| Normalized export and provenance/Sonar rescans | Clean | Those checked inputs; later edits require their own scans |
| Source/header Git-blob comparison | 163 matches, zero mismatches | Import versus the stated local integration |
| Earlier Common unit runs | Six executions passed | Three programs in optimized C17 and ASan/UBSan builds |
| Earlier native-source Common runs with SDK 3.0.18 | Six executions passed | The reported earlier native source/SDK tuple |
| Earlier local HTTP/1.1 lifecycle candidate | Apache 54/54 and NGINX 54/54 passed | Local Framework candidate, separate from the published dependency |
| Expanded README local-link review | 44 valid local links per language | The reviewed README pair |
| Sonar project read-interface verification | Project binding verified | Project identity only; no current-source Quality Gate PASS |
| Official Framework `lint_workflows.py` | PASS | Includes the existing `$`/`-` compatibility handling |
| Pinned Zizmor on the original YAML, offline | PASS, exit 0 | No new suppression |
| Central lock coverage | PASS | Local CI-bootstrap candidate |
| Updater and broker-reference regressions | 3 positive and 6 negative checks passed | Native updater identity and the exact retained legacy broker tuple |
| Native source-profile regressions | 18 tests passed | Focused closed-profile behavior; no hosted CI or host qualification |
| Main-agent post-LF Secrets checks | All 24 candidate files clean | Reviewed candidate before this record refresh; raw output remains private |
| Later local protocol/lifecycle runs | Apache 144/144 and NGINX 189/189 passed | C/C++ base `6009` with clean Framework `8b72`; protocol scope below |

These are maintainer-reported local candidate checks. They do not establish
hosted CI success, the prescribed Framework pin handoff or production acceptance.
The direct raw Actionlint trial was unsuitable for the existing `$`/`-` syntax;
its tentative changes were reverted. The accepted workflow result uses the
official Framework linter and the offline check of the original YAML.
The refreshed record pair still requires its own main-agent scan and review.

## Security impact

Licenses, source provenance, checksum admission and independent security gates
are retained. The change is not a claimed security remediation.
The Sonar workflow requires its configured authentication prerequisite; this
record contains no credential value or raw scanner finding.

A public source import or reduced maintenance surface does not certify runtime
security. Potential security findings remain subject to confidential reporting.

The native source-profile value is a closed non-secret contract selector.
Effective permissions and trigger/branch guards are retained. The Sonar
workflow moves `contents: read` into its job beneath workflow-level
`permissions: {}`; the ordinary updaters' canonical repository identity changes.
The historical broker tuple remains immutable and is not a general
foreign-Action exception.

## Runtime evidence

Historical observations are retained without promoting their scope:

- Three unchanged Common programs passed plain optimized C17 and ASan/UBSan
  execution, for six runs. Their source matches the imported Common code.
- A later reported native-source run with the freshly pinned SDK 3.0.18 also
  passed all six Common executions.
- Apache and NGINX each passed 54/54 HTTP/1.1 lifecycle cases with the local
  Framework candidate. Earlier failed attempts remain recorded.
- Later local runs on C/C++ base `6009` with clean Framework `8b72` passed
  Apache 144/144 cases over H1/H2c/H2 and NGINX 189/189 over H1/H2c/H2/H3.

These observations are not fresh acceptance of GitHub source `40db68ea`.
They do not define a new qualification tuple for the current GitHub master.
Common programs do not establish whole-host logging or traffic behavior.
The named protocol runs cover their stated two-host matrix only. They do not
establish four-host, CRS, throughput, latency, memory or ten-minute stability
acceptance.

## Known limitations

Initial CI on published source `361d99ae92ff0447a30449c60d6dc0e390128bcf`
exposed retired-path inventory incompatibility. The local native-profile
regressions now pass, but the Product's Framework/MRTS pins remain unchanged.
Published Product pin consumption and hosted CI success are not asserted.

The related broader Framework run remains **FAIL**: 155 tests, 8 failures,
15 errors and 2 skips. Focused success does not replace that result.
Current C/C++ CodeQL, native Sonar Quality Gate and load acceptance remain open.

The local candidate passed the workflow, lock-coverage, focused profile and
updater/broker-reference checks listed above. The Sonar permission placement
now expresses workflow default-deny with the same effective job read grant.
The final published Framework handoff, hosted CI and production acceptance
remain open.

## Remaining risks

Further host/protocol/CRS and resource qualification is required.
Repository-identity and source-profile handoff changes must preserve exact
origin, revision, non-fork and privilege boundaries.
Historical results cannot substitute for validation of a later source/pin tuple.
MRTS remains unchanged; separate original-PR traceability and closure are not
established by this record.

## Checks not run and rationale

- Hosted CI, publication and the prescribed Framework/MRTS pin handoff remain
  pending; local checks do not substitute for those steps.
- Current Product C/C++ CodeQL and native Sonar Quality Gate acceptance are not
  established by the reported configuration and offline-linter results.
- Complete four-host CRS and resource/load acceptance remains open; the named
  two-host protocol runs are separate evidence on their recorded source tuple.
- The updated records require fresh Secrets scans, bilingual/schema checks
  and final link/diff review by the main agent after writing.

## Final diff and review status

The English/German records now use the native repository's required headings
and identical mandatory identity values. Existing observations and failures
are retained with their actual scope.
The 24-file bootstrap is a locally checked candidate with unchanged
Framework/MRTS pins. Its reported successful checks and the broader Framework
failure are both retained. The main agent must scan and verify the refreshed
record pair before further use. Publication, final handoff, hosted CI and
production acceptance remain open.
