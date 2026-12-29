# Change Record: CR-20261229-loadtest-10000-qualification

**Language:** English | [Deutsch](CR-20261229-loadtest-10000-qualification.de.md)


## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261229-loadtest-10000-qualification |
| Date (UTC) | 2026-12-29 |
| Base revision | `aeff626f387fa9dc577f9f41cc4457329cdf2471` |

## Motivation and problem statement

The eight connector TODO pages retain pre-release candidate wording and pending work that has since been integrated or qualified. The requested continuous-load qualification and its full execution proof are now published.

## Acceptance criteria

Update all four EN/DE TODO pairs with exact released source identities, six passed 10000-slot/600-second profiles per connector, published proof links and correct completed/open status. Keep unexecuted comparison matrices and canonical capability promotion open.

## Implementation decision and rationale

Documentation only: replace stale maintenance/load statements, add explicit completed qualification checklists, and move the already recorded HAProxy twelve-case H2 repair to completed work. Preserve remaining protocol/configuration/feature tasks and historical evidence boundaries. No product, pin, workflow or capability changes.

## Changed files

`connectors/{apache,nginx,haproxy,lighttpd}/TODO.md` and `TODO.de.md`, plus this EN/DE Change Record. Full raw evidence remains in release attachments rather than the source tree.

## Commands executed

Actual host load: `/usr/bin/python3 /var/tmp/codex/modsecurity-master-01a2b82e/concurrency-10000-duration-v1/run-v2.py continuous1` — all 24 full profiles passed. Independent recount and offline `verify_receipts.py` passed. `git diff --check`, `make check-bilingual-docs`, `make check-doc-links` and `python3 ci/tools/new-change-record.py check` passed with the pinned Framework. The first docs-checkout attempt lacked its Framework files and remains a failed prerequisite attempt; the completed pinned checkout passes without gate changes.

## Security impact

Reader-facing status correction only; no runtime/security control changes. No additional deep security assessment was performed. Existing confidential advisories remain outside this public documentation change.

## Runtime evidence

[Release](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/tag/v0.1.0); [qualification JSON](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/QUALIFICATION-10000-600s.json); [full proof](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.1.0/LOADTEST-10000-600s-EVIDENCE.tar.gz). All 24 windows passed: 5565209 correct in-window requests, 6061274 including warmup/drain, no errors/unexpected 5xx/OOM/worker replacement. Every slot completed at least 15 requests inside its window. Evidence archive SHA256 `d6df0d79616f798d7f7107123cc969f2259869da1b2c4090acf97bf4e8ae8136`.

## Known limitations

H1 benign GET load, 10-second intentional backend delay, separately observed sent/open/backend populations, four hosts concurrently on one 16-CPU host. This adds no equivalent TLS/H2/H3, large-body, mixed-attack, maximum-throughput or ordinary latency-SLA claim. Whole-group caps: Apache6GiB, each other host4GiB including client/backend.

## Remaining risks

Additional canonical evidence/capability promotion, connector-free and historical 100/1000/5000 comparison cells, wider protocol/worker/MPM matrices and feature backlog remain visibly open. Existing performance gates at 128 active transfers retain their separate scope.

## Checks not run and rationale

No new product build, load rerun, deep security analysis or dependency scan was performed for this documentation-only follow-up. Documentation checks passed; hosted CI is recorded separately on the current PR head.

## Final diff and review status

Task-owned documentation branch based on aeff626f387fa9dc577f9f41cc4457329cdf2471. The scoped local diff and documentation checks are reviewed; hosted checks remain a separate PR-head requirement. No merge is claimed.
