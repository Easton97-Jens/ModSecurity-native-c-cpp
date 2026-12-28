# Change Record: CR-20261228-standalone-native-builds

**Language:** English | [Deutsch](CR-20261228-standalone-native-builds.de.md)


## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261228-standalone-native-builds |
| Date (UTC) | 2026-12-28 |
| Base revision | `86335dddfd08bd606110170c80a3d2a7ef9815f7` |

## Motivation and problem statement

The individual connector guides mixed manual installation with internal component builders, so readers could not reliably build one connector for their selected proxy using native tools.

## Acceptance criteria

Apply the owner's requested README organization in both languages: status overview/comparison/per-host detail/next steps, host selection, quick start, commands, body/P4, repository map, results/security/provenance and documentation. Keep facts bound to the four native profiles and correct the obsolete pending Framework handoff text.

Document independent Apache, NGINX, HAProxy and lighttpd build/install paths, matching host/SDK inputs and runtime library resolution. Prove the manual compile and configuration-load layer, including NGINX module-only loading. Preserve EN/DE shell parity, generator reproducibility and the separate optional Framework test path.

## Implementation decision and rationale

The repeated HAProxy version command is kept in HAPROXY_VERSION_COMMAND, addressing the generator's duplication warning without changing any rendered command or guide output.

Apache uses Autotools and matching APXS. NGINX explains a complete host/module pair and a module-only build with matching source, distribution patches and configure features. HAProxy copies and patches the selected source, then uses its native Makefile. lighttpd builds the matching patched core and compiles/links the connector directly with cc. Header, linker and runtime-loader paths are explicit. Optional repository tests follow in Section 12 and select the public native repository/master.

## Changed files

The README organization follows the owner's [reference README](https://github.com/Easton97-Jens/ModSecurity-Connectors/blob/main/README.md), read as blob 5ff39d1b51116c5e95336de95099fdb84b140edc, with its German companion 4983e7e09ac96779e46fc4b210b44f4f75f963fb. Content is rewritten for this repository's current contracts. Reference measurements, retired integrations and private follow-up details are not imported. Earlier navigation anchors are retained. The branch regularly merged master86335dd before this update, preserving its Automatic Analysis and exact-commit Gate documentation.

scripts/generate_compiler_guides.py; README.md/README.de.md; docs/build/README.md/docs/build/README.de.md; generated docs/build/compilers/README and apache/nginx/haproxy/lighttpd EN/DE pairs; this Change Record pair. Seventeen paths in total. No C/C++ product, Framework/MRTS pin, dependency, workflow or deployment setting changes.

## Commands executed

The canonical new-change-record.py create command generated both scaffolds at base 78d9f2bf0fccdf0e9024c18986f22cd1455a6ef1 with explicit official Framework 5b5f996a1d69e474e567ed52c6f7645d87bec4f1. generate_compiler_guides.py rendered all 14 outputs. A read-only rerender comparison passes; all 69 shell blocks per language match exactly and pass sh -n. Sections 4–10 contain no executable internal-builder call. Commands extracted from the actual guides compiled all four connectors. Apache/HAProxy/NGINX configuration loads passed. Supplemental lighttpd -tt and NGINX make modules plus matching-host -t passed. git diff --check passed. Final bilingual documentation, repository-path and documentation-link checks passed with the official Framework 5b5f996a1d69e474e567ed52c6f7645d87bec4f1. The canonical Change Record structure check passed. All seventeen intended files passed the scoped Gitleaks scan with no leaks; the exact file scope and generator syntax check also passed. Staged-path verification is performed immediately before commit.

## Security impact

After the regular master merge, the README follow-up passed the official bilingual, repository-path, documentation-link and Change Record structure checks on the matching Framework pin. All four README shell blocks per language are identical and pass sh -n; all fourteen generated compiler guides still exactly match their generator. These follow-up checks validate documentation, not another native runtime execution.

Documentation and its generator only. No finding resolution, source exclusion, compiler warning, host isolation, permission, service or Quality Gate is changed. The guides keep ABI matching and library validation explicit and never advise evaluating nginx -V output as shell code. Existing reviewed toolchains and SDKs were used; no package was installed and no shared host cache was overwritten.

## Runtime evidence

These results establish compilation, linking and configuration loading only. No running host service or connector traffic is claimed by this record. The broader connector acceptance task retains its separate source/profile/run evidence.

## Known limitations

The original manual-build proof used source base 78d9f2bf, the reviewed libModSecurity 3.0.18 SDK and existing selected Apache/NGINX/HAProxy/lighttpd sources on the isolated Linux test host. The README-only follow-up on the regularly merged master86335dd did not repeat those builds; the generator and all fourteen guide outputs are unchanged. Engine downloads/rebuilds and package installation were not repeated. Example HOME directories were replaced by owned external task directories; Apache make install into the shared cached host was deliberately omitted and its new external module was configuration-loaded instead. The NGINX example and module-only proof use the documented basic host features, not an H2/H3 qualification.

## Remaining risks

Distribution patches, host build options and SDK/loader locations vary. Each deployment must rebuild against its selected matching host and repeat the config check in its actual service environment. A successful build or module load is not production readiness.

## Checks not run and rationale

The original published head 48d9a13 completed its sixteen PR workflows successfully. That evidence remains bound to that head; the new README follow-up needs fresh local documentation checks and current-head CI after publication. OS/package matrices, full engine rebuilds and new traffic/load/stability runs are outside this documentation-only validation; final product acceptance is separate.

## Final diff and review status

The manual native paths, generated output ownership, language-equivalent commands and observed compile/config boundaries are reviewed. The paired record remains in the same PR as the generator and guides. Current-head CI, merge authorization and production approval are not inferred from these local results.
