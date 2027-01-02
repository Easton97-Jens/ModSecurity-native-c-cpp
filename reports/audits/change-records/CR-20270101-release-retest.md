# Change Record: CR-20270101-release-retest

**Language:** English | [Deutsch](CR-20270101-release-retest.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20270101-release-retest |
| Date (UTC) | 2027-01-02 |
| Base revision | `28b1ac0a0e0c90f5c5559b5cff482f3509dc18a9` |

## Motivation and problem statement

After repairs, removals and official pin integration, evidence runs and load tests needed reassessment. Earlier releases and partial reports did not qualify the current source checkout.

## Acceptance criteria

All four connectors: six independently verified profiles, each 600 real seconds with 10000 continuously renewed client slots; Safe/Strict/Off without CRS and with CRS PL1. Current common canonical H1 core and complete artifact validation; truthful TODOs and bounded bilingual public summaries. A new release requires successful final master and CI checks.

## Implementation decision and rationale

Only documentation and evidence attribution change. All eight TODO pages use common readiness for core status, document maintained Make targets and separate current load data from historical attempts. TODO changes are completed before freezing canonical sources. Later readiness/core reports do not change `common/` or `connectors/`.

The first CI run additionally required the readable status form `NOT EXECUTED`. The readiness reports now name both valid spellings, `NOT EXECUTED` and `NOT_EXECUTED`, and explicitly associate them with unexecuted cases. The existing check, selection, results and product sources remain unchanged.

## Changed files

- `README.de.md`
- `README.md`
- `connectors/apache/TODO.de.md`
- `connectors/apache/TODO.md`
- `connectors/haproxy/TODO.de.md`
- `connectors/haproxy/TODO.md`
- `connectors/lighttpd/TODO.de.md`
- `connectors/lighttpd/TODO.md`
- `connectors/nginx/TODO.de.md`
- `connectors/nginx/TODO.md`
- `docs/AI-HANDOFF.de.md`
- `docs/AI-HANDOFF.md`
- `reports/audits/change-records/CR-20270101-release-retest.de.md`
- `reports/audits/change-records/CR-20270101-release-retest.md`
- `reports/current/core-completion.de.md`
- `reports/current/core-completion.md`
- `reports/current/readiness.de.md`
- `reports/current/readiness.md`

## Commands executed

On Linux, the 18-file candidate passed `git diff --check`, `ci/tools/new-change-record.py check`, `make check-bilingual-docs check-doc-links`, `ci/tools/check-readiness-evidence.py`, `make check-no-crs-doc-consistency`, `make check-remaining-connectors-claim-policy` and a fully redacted Gitleaks 8.30.1 scan of the documentation payload, each with exit 0. After updating this record, the same full check set is applied again before committing. The four normal `full-lifecycle-*` targets, complete `evidence-check-*` validators and both joint gates are bound to their actual run under Runtime evidence. Common tests including ASan/UBSan and `make quick-check` of unchanged product code also passed.

## Security impact

No product code, rules, qualification predicates, permissions or secrets change. This is not a new deep security audit or blanket security certification. Advisory and raw receipts remain private; only explicitly selected summaries, source binding and checksums are published.

## Runtime evidence

24/24 current duration profiles pass with 6526860 correct measured requests and no request errors, unexpected 5xx, OOM or worker changes. Actual load tuple: Native `3670f849d775b8f8b73074aa295b15ba2c86966c`, Framework `f4437881f8b539a1892f92154a00518d5ae35d65`. Five earlier unsuccessful/aborted attempts remain unqualified, including three OOM of the earlier proof reader. Its private streaming correction preserves selection predicates; no product defect was inferred. Seven separate reports contain another 82 passing logical functional controls, each with its actual source tuple.

Fresh common run `release20270102-core-v3` passes the four selected native H1 profiles, every complete same-run artifact validation, `make check-four-native-core-completion` and `make capabilities-all-connectors-evidence`. Tested Native candidate: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`. Unexecuted extended cases stay unexecuted.

## Known limitations

The load test uses H1 GET, unique small responses and an intentional ten-second backend delay. P95/P99 include that delay; neither pure connector latency nor maximum throughput is claimed. Client slots and open backend requests are observed separately. RSS sums can count shared pages more than once. Combined return to cold RSS/descriptors after 60 seconds is reported separately. The historical comparison matrix remains 285/288 PASS and INCOMPLETE.

## Remaining risks

No blanket production approval of arbitrary host/module/TLS/rule configurations. Extended catalogs and complete H2/H3 load acceptance are not covered by these H1 profiles. lighttpd requires the matching patched core and Hook ABI 3 module. A late Phase-4 decision cannot recall response bytes already sent.

## Checks not run and rationale

No new deep security audit, as requested by the user. No repetition of the entire historical 288-cell comparison matrix or implied completion of its three unqualified cells. No complete H2/H3 load acceptance. PR/master CI, including the exact Sonar master gate, is evidenced separately for each GitHub commit; this record claims no future outcome.

## Final diff and review status

18 task-owned EN/DE documentation files based on the separately verified official pin master; no product-code or Framework/MRTS pin change. The eight TODO files were frozen before the joint core run. Later readiness, core, README, handoff and Change Record updates remain outside `common/` and `connectors/`. Final CI, merge and release facts remain revision-bound on GitHub and in the published source lock. No direct master push, force-push or gate bypass.
