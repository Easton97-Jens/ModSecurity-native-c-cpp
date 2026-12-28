# Change Record: CR-20261228-native-common-projection

**Language:** English | [Deutsch](CR-20261228-native-common-projection.de.md)



## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261228-native-common-projection |
| Date (UTC) | 2026-12-28 |
| Base revision | `a0ccc76eb1a91c65a7c38cd23a3101d156831d03` |

## Motivation and problem statement

The first official native submodule update stopped at Common document projection with `unrecognized Common prose contract`. Its two legacy service-text rewrites target removed Envoy/Traefik prose. The native Common configuration reference already documents the current C Runtime parser. [Failed updater run](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/actions/runs/52235876017).

## Acceptance criteria

- Preserve the native Runtime parser references and reject updater changes to them.
- Retain the registered design/directive projections and all existing provenance, mode and path controls.
- Reproduce the failure, pass the full projection suite, and run the canonical workflow linters.
- Keep C/C++ runtime source and Framework/MRTS pins unchanged.

## Implementation decision and rationale

Remove the two obsolete Common configuration prose entries from the projector registry. Remove the same paths from the maintenance-branch allowlist, actual publisher raw-diff guard and staging list. The projection writer therefore has a smaller output set. Unknown prose for the remaining registered documents is still rejected; there is no permissive fallback.

## Changed files

- `ci/tools/submodule-document-projection.py`: remove obsolete service-text rewrites.
- `.github/workflows/update-submodules.yml`: narrow the corresponding publisher paths.
- `ci/tools/test-common-design-projection.py`: three regression methods covering committed native documents, projection target rejection and actual publisher path rejection.
- This Change Record and its German companion. No index change.

## Commands executed

The commands ran in the task-owned Linux checkout. `run` denotes the task root, `root=$run/src/native-common-projection-candidate`, and `frame=$run/src/framework-native-crs-ready-clean` (db6a405). Python is the existing Framework-owned environment.

| Exact command | Observed result |
| --- | --- |
| `"$run/venv/bin/python" -B ci/tools/test-common-design-projection.py -v` | 0; 29 tests pass |
| `"$run/venv/bin/python" -B ci/tools/submodule-document-projection.py project-common-documents --repo-root "$root" --parent-sha a0ccc76eb1a91c65a7c38cd23a3101d156831d03` | 0; six committed documents remain byte-identical |
| `"$run/venv/bin/python" -B ci/tools/submodule-document-projection.py restore-common-documents --repo-root "$root" --parent-sha a0ccc76eb1a91c65a7c38cd23a3101d156831d03` | 0; round trip preserves the native documents |
| `"$run/venv/bin/python" -B "$frame/connector_suite/modsecurity_connector_ci/tools/lint_workflows.py"` | 0; canonical workflow adapter |
| `"$run/runtime/ci-tools/security-tools/zizmor" --offline .github/workflows` | 0; existing 62 suppressions unchanged |

Before the fix, the three new test methods were run explicitly against the unmodified base projector/workflow. They reproduced four failed subtests and one error in three test methods. The full fixed suite passes. An initial lint invocation used the wrong RUNNER_TEMP tool directory; the corrected invocation uses the existing `$run/runtime/ci-tools` and passes. No tool was installed or replaced.

## Security impact

This is a documentation-projection compatibility repair. The registered write surface is narrowed. Parent/candidate identity, exact origins, gitlink modes, artifact sealing, private namespace controls, non-fork/master publisher boundaries and independent gates are retained. The candidate cannot supply native parser references as projection outputs.

## Runtime evidence

No connector runtime evidence was collected or claimed for this CI-only patch. The executed projector and filesystem/Git controls establish only documentation adoption behavior. Other acceptance runs retain their own source scopes.

## Known limitations

The complete hosted updater has not been rerun with this correction on master. Ordinary native checks still depend on the official adoption of the newer Framework. A separately approved bootstrap repair integration is required before the master-only updater can publish its dependency PR.

## Remaining risks

Later updater stages may reveal other independent problems. The focused success does not imply a green hosted pipeline, a completed dependency handoff or a production release.

## Checks not run and rationale

Hosted current-head checks and the official post-merge updater are pending publication/integration. Native runtime, protocol, performance and stability tests were not repeated because this patch changes only CI projection behavior; their earlier evidence is not relabeled.

## Final diff and review status

The review scope is the three CI files and this paired record. No dependency pins, C/C++ implementation files, credentials, scanner findings or local raw logs are included. Secrets and final record/diff checks must pass before publication; final current-head hosted results remain separate.
