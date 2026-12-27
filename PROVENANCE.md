# Source provenance

**Language:** English | [Deutsch](PROVENANCE.de.md)

This independent repository starts from the native C/C++ `master` tree of
[ModSecurity-conector](https://github.com/Easton97-Jens/ModSecurity-conector/tree/2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60),
revision `2d2c5cb3bbfd9f2779ad39e6e0231dff5344bb60`.
It also incorporates the Apache/NGINX logging changes and readiness proposal from
[PR #618](https://github.com/Easton97-Jens/ModSecurity-conector/pull/618),
head `761ee6b8163a668e39fd99ae6b7aaebff549985a`.

Existing copyright, SPDX and upstream notices and the [Apache-2.0 license](LICENSE)
are retained. The new Git history records this source import; earlier history
remains available in the source repository.

Product scope consists of Apache, NGINX, HAProxy HTX, patched lighttpd and the
shared C/C++ runtime. The retired Go/Rust, Envoy and Traefik products are excluded.
Unused Go tool provisioning and the documentation-only connector template were
removed. Python and shell files serve build, CI, maintenance or documentation.
Language statistics exclude that infrastructure and describe the native product.

The test framework remains an independently versioned external repository.
Its recorded gitlink is preserved at `0cfd1963e859ff87f77a71a4abb4535464927abe`.
Separate local framework candidates and their test results do not silently change
that dependency or certify production readiness.
