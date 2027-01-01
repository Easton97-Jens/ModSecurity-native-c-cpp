# Change Record: CR-20270101-native-nginx-root-broker-caller

**Language:** English | [Deutsch](CR-20270101-native-nginx-root-broker-caller.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20270101-native-nginx-root-broker-caller |
| Date (UTC) | 2027-01-01 |
| Base revision | `577aad258e75544ec2a445e318ee2e60bfa216ef` |

## Motivation and problem statement

The protected NGINX root workflow did not start. Its caller pinned a commit of the retired repository, and the guards compared with the retired repository name.

## Acceptance criteria

The caller pins one reviewed Connector commit and the Framework commit that this Connector commit selects. The generated caller equals the Framework source, and the Framework checks for workflows and pins pass.

## Implementation decision and rationale

The root job and the broker program now belong to the Framework (Framework pull request 15). Framework pull request 18 pins the caller source to Connector `1651a59a82f08d76aafc8e818828b052dab2485c` and Framework `dcc62efb5015d3d38032e925068a5f6e6445b3a2`. This change selects the Framework revision `b87b82590c211a27fc6f63ca81d3256a8d1db0ef` and projects that caller. The automatic submodule update stops at a changed protected contract, so this change is made by hand and reviewed.

`update-workflow-tools.py` no longer needs its exception for the retired repository, because no workflow refers to it anymore.

## Changed files

- `modules/ModSecurity-test-Framework` and all Framework pins in `.github/workflows` and `ci/tooling/project-versions.lock.json`
- `.github/workflows/run-protected-nginx-root-broker.yml`, generated from the Framework source
- `ci/tools/sync-framework-component-versions.py`: digest of the reviewed caller source
- `ci/tools/update-workflow-tools.py`: exception for the retired repository removed
- `docs/security/trusted-nginx-root-broker.md`, `docs/security/protected-exact-head-host-gate.md` and their German counterparts

## Commands executed

- `ci/tools/sync-framework-component-versions.py --check`: no difference.
- Framework test modules for the caller projection, the caller evidence check and the root workflow: passed.
- Framework test module `test_ci_security_workflows`: the same failures as without this change, no new one.

## Security impact

The workflow can start again and then runs a fixed broker as root on a hosted runner. It accepts only a manual start on the protected `master`, has read access to the repository and receives no secrets. All code that root reaches is pinned to full commit IDs.

## Runtime evidence

All steps of the workflow passed locally with a real NGINX master as root, without CRS and with CRS. No hosted evidence was collected or claimed.

## Known limitations

A new broker version needs two steps again: first a commit on `master` that selects it, then a caller that pins this commit.

## Remaining risks

The hosted runner uses Ubuntu 26.04, the local runs used Ubuntu 24.04.

## Checks not run and rationale

The hosted workflow starts only from `master`, so it runs after the merge.

## Final diff and review status

The author reviewed the full diff. The CI result is recorded in the pull request.
