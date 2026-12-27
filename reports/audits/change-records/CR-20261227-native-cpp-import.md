# Native C/C++ source import and maintenance reduction

**Language:** English | [Deutsch](CR-20261227-native-cpp-import.de.md)

## Purpose and scope

Create the independent public `ModSecurity-native-c-cpp` repository on `master`
from the native product source, retaining licensing and source provenance.
Apache, NGINX, HAProxy HTX and patched lighttpd are the four product integrations.
Reusable tests remain in the external Framework repository.

The import contains Parent `2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60` plus the
changes of PR #618, integrated locally as `6009ea94e83b162ec34981eea488bb4d562c354e`.
All 163 imported C/C++ source/header Git blobs match that integration candidate.
Existing license and upstream notices are retained; history is linked through
the paired provenance documents.

## Changes

- Remove the unused Go selector, Go tool lock, Go updater and six documentation
  template files. Simplify the security-tool provisioner and maintenance paths
  accordingly. Retain release-tool checksums and independent security workflows.
- Preserve the shared version-lock schema for external Framework compatibility;
  Python is the only generated infrastructure toolchain view in this product.
- Keep product code in C/C++; describe build/documentation infrastructure and
  its explicit exclusion from product language statistics.
- Keep the recorded Framework gitlink at `0cfd1963e859ff87f77a71a4abb4535464927abe`.
- Add the verified native Sonar project binding in `sonar-project.properties`
  and a manually dispatched, master-only Quality Gate workflow. There are no
  standalone repository Sonar helpers or repository Secrets-before-read rules.
- Use LF checkouts and preserve the original executable Git modes.
- Expand both READMEs with architecture, verified Make entry points, configuration,
  Phase-4 behavior, protocol/CRS boundaries, operations and troubleshooting.
  Distinguish observed results from open release and load acceptance.

## Verification and limits

The complete 643-file source export passed the deterministic Secrets scanner.
The normalized export and new provenance/Sonar files passed again. Changed files
are checked separately after subsequent edits. Scanner output is kept private.

Three unchanged Common test programs passed as optimized C17 builds and again
with ASan/UBSan: six executions. These tests are bound to the original master
Common sources, which are unchanged in the native import. They do not prove
Apache/NGINX logging or whole-host behavior. Source/header blob comparison
confirmed 163 matches and zero mismatches against the local integration.

The published native source also passed all six Common executions with the freshly
pinned SDK 3.0.18. Apache and NGINX each passed 54/54 HTTP/1.1 lifecycle cases
with the local Framework candidate. This candidate is separate from the published
Framework dependency. Earlier failed attempts remain recorded. Other host and
protocol combinations, CRS, throughput, latency, memory and ten-minute stability
acceptance remain open. Production readiness is not claimed.

The import removes a net 243 Python source lines across six changed/deleted
infrastructure files relative to the Parent integration. This is a scoped
maintenance reduction; documentation and workflow additions are accounted for
separately. Both expanded READMEs have 44 valid local file links each.

Sonar project `Easton97-Jens_ModSecurity-native-c-cpp` was verified through the
configured read interface. No current-source Quality Gate result is claimed.
The workflow requires the repository's `SONAR_TOKEN` secret and analyzes native
sources with automatic C/C++ configuration and installed system headers;
its result does not replace native builds or host acceptance.

## Delivery state

The public repository's `master` contains source commit
`361d99ae92ff0447a30449c60d6dc0e390128bcf`. Initial CI exposed a Framework inventory
compatibility blocker for retired product paths; native profile support is being
reviewed before updating the dependency. C/C++ CodeQL and the native Sonar
Quality Gate still need successful current-source runs. Original PRs stay open
until their included changes and validation are traceable in the independent
repository. MRTS is unchanged.
