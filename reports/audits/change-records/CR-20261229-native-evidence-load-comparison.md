# Change Record: CR-20261229-native-evidence-load-comparison

**Language:** English | [Deutsch](CR-20261229-native-evidence-load-comparison.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261229-native-evidence-load-comparison |
| Date (UTC) | 2026-12-29 |
| Base revision | `9d3735800a0b4bb8289d46dacd67d5bd06f70407` |

## Motivation and problem statement

The owner selected the evidence-run and load-test TODOs for all four native connectors. The old evidence instructions named generic compatibility routes and suggested changing the source-only capability catalog. Those routes do not provide the selected native H1 qualification. The existing published 10000-slot stability evidence does not substitute for the historical comparison matrix.

## Acceptance criteria

Execute the maintained native H1 routes and their same-run artifact validators for all four connectors. Preserve failed or blocked attempts. Execute and retain the requested protocol/rules/concurrency/response-size/worker comparison cells, verify their individual records, document observed resource recovery, and update all four TODO language pairs from actual outcomes. Keep source capability declarations unchanged; only fully validated run evidence may promote the separate report view.

## Implementation decision and rationale

Documentation only. Maintained native targets, explicit run identities and storage/profile prerequisites replace obsolete generic instructions. Executed failures, validated partial reports and passed profiles remain distinct. Comparison executions are complete (285/288 PASS); native evidence and resource recovery remain partly open. Source-only capability catalogs remain unchanged.

## Changed files

`connectors/{apache,nginx,haproxy,lighttpd}/TODO.md` and `TODO.de.md`, plus this EN/DE Change Record. No product, pin, workflow, capability manifest or Framework change.

## Commands executed

All four `make no-crs-baseline-<connector>` compatibility targets and matching `make evidence-check-<connector>` were actually run with `NO_CRS_RUN_ID=canonical-master038-v1`. That sequence is incomplete; three validators accept valid failure/blocker reports and do not establish host PASS. All four maintained native targets were then executed. Apache passes 21/21 selected cases and its full artifact checker. lighttpd's target and checker exit 0 with a valid partial report: 32 PASS, 136 NOT_EXECUTED, zero FAIL/BLOCKED. The earlier HAProxy parser failure is retained; the fresh master run validates 34 PASS/132 NOT_EXECUTED/two NOT_APPLICABLE without FAIL/BLOCKED; NGINX exits 2 before canonical finalization. Incompletely evidenced cases are not promoted. The 288-cell comparison is finished: 285 PASS, three unqualified; eight short setup controls remain separate. The four existing Linux documentation checks (diff, bilingual companions, links/paths and Change Record contract) were executed for the ten-file draft; exact file hashes and full results remain in the private validation manifest.

## Security impact

No product or runtime control changes. Existing validation, source authority, isolation, response-byte checks and resource limits remain in force. No additional deep security assessment. Confidential advisories remain outside this public documentation change.

## Runtime evidence

Native source `038077dc24774dbd3a331b83dddde1b851c18609`, Framework `8620f918ed7aa70e8b2920bf5f255c5e4d568225`. The generic attempts remain incomplete; native outcomes retain the distinctions above. The separate Framework test-parser fix is [PR #342](https://github.com/Easton97-Jens/ModSecurity-test-Framework/pull/342), head `07de1ba8e0b6a4598be895c82a043e1f886359bd`: 40 focused methods and all hosted checks pass, and the authorized merge is complete as `24a03c0ab1c7810ddeb93ff5536490212698f5c9`; Native #18 is regularly merged as `9d3735800a0b4bb8289d46dacd67d5bd06f70407`; its fresh HAProxy target and artifact validation passed as partial evidence. The comparison collection uses unchanged frozen sources. The previously published [v0.1.0 evidence](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0) retains its original scope and digests.

## Known limitations

The comparison design uses benign static traffic, H1/H2c, 100/1000/5000 client connections and 1024/65536-byte bodies. It is not a TLS/H3, mixed-attack, maximum-throughput or latency-SLA claim. Short setup controls are not qualification. Earlier client versions and unsuccessful population measurements remain separate; no failure is relabeled PASS.

## Remaining risks

The full comparison matrix has executed but not fully passed. Remaining native evidence, classification of the three unqualified cells, resource recovery and final TODO closure are pending. The reviewed comparison packet has been published after maintainer approval. Wider protocol canonical evidence, audit/reload and feature backlog remain separate work.

## Checks not run and rationale

Hosted CI for this documentation PR is pending at preparation time; integration is authorized only after all applicable checks pass. These documentation-only changes do not require a broad default-suite rerun or extra deep security scan. The already integrated Framework/pin PRs and their current evidence remain separate deliveries.

## Final diff and review status

Documentation task based on `9d3735800a0b4bb8289d46dacd67d5bd06f70407`. The maintainer authorized publication and regular integration after green CI. Instruction corrections and actual comparison results are recorded; unresolved acceptance conditions remain explicitly open. Six additional release assets have been published and their GitHub SHA-256 digests verified; the 14 previous assets and release tag are unchanged.

## Result update 2026-12-30 UTC

All 288 planned cells executed: Apache 108/108, NGINX 70/72, HAProxy 36/36 and lighttpd 71/72 PASS. A total of 17340982 window receipts have been independently recounted. Three cells remain unqualified; original failures are retained. Complete memory/descriptor return to baseline is not established; the reviewed packet is published, while final TODO completion remains pending.

Framework #342 was merged as `24a03c0ab1c7810ddeb93ff5536490212698f5c9`. Official updater 52681851141 passed; Native pin PR #18 is fully green/intentionally skipped at head `f63db5806741346f8fddac37b27408576deab66d` and was subsequently regularly merged. Fresh master partial report: 34 PASS, 132 NOT_EXECUTED, two NOT_APPLICABLE; zero FAIL/BLOCKED, no full production approval.

All 20 native master checks (18 successful, two intended skips) and exact Sonar Quality Gate 52689515529 pass for `9d3735800a0b4bb8289d46dacd67d5bd06f70407`. The reviewed comparison report and sanitized evidence are published after explicit maintainer approval; no complete new production approval.

## Published comparison packet

[Report](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.md) · [JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.json) · [CSV](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE.csv) · [Evidence](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/COMPARISON-288-H1-H2C-INCOMPLETE-EVIDENCE.tar.gz) · [SHA-256](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/SHA256SUMS-COMPARISON-288).

The first hosted HAProxy scaffold check required the literal status spelling `NOT EXECUTED`. The TODO now explains its equivalence to the canonical `NOT_EXECUTED` value; no case is promoted and no workflow changes. The German maintenance summaries are synchronized with the executed comparison described in their English companions.

The subsequent no-CRS documentation consistency check additionally required explicit historical compatibility target names and source-only/unexecuted status boundaries. These are documented as history and definitions, without restoring obsolete instructions or changing any result.
