# Change Record: CR-20270101-release-retest

**Language:** English | [Deutsch](CR-20270101-release-retest.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20270101-release-retest |
| Date (UTC) | 2027-01-01 |
| Base revision | `23cefe04bb322f897a6f59560592b4bf9c3acfb7` |

## Motivation and problem statement

After repairs, removals and official pin integration, evidence runs and load tests needed reassessment. Earlier releases and partial reports did not qualify the current source checkout.

## Acceptance criteria

All four connectors: six independently verified profiles, each 600 real seconds with 10000 continuously renewed client slots; Safe/Strict/Off without CRS and with CRS PL1. Current common canonical H1 core and complete artifact validation; truthful TODOs and bounded bilingual public summaries. A new release requires successful final master and CI checks.

## Implementation decision and rationale

Only documentation and evidence attribution change. All eight TODO pages use common readiness for core status, document maintained Make targets and separate current load data from historical attempts. TODO changes are completed before freezing canonical sources. Later readiness/core reports do not change `common/` or `connectors/`.

## Changed files

- `connectors/apache/TODO.de.md`
- `connectors/apache/TODO.md`
- `connectors/haproxy/TODO.de.md`
- `connectors/haproxy/TODO.md`
- `connectors/lighttpd/TODO.de.md`
- `connectors/lighttpd/TODO.md`
- `connectors/nginx/TODO.de.md`
- `connectors/nginx/TODO.md`
- `reports/audits/change-records/CR-20270101-release-retest.de.md`
- `reports/audits/change-records/CR-20270101-release-retest.md`

## Commands executed

`make check-bilingual-docs` and `make check-doc-links` already passed for the preliminary eight method updates on Linux. `ci/tools/new-change-record.py create --name release-retest --base-revision 23cefe04bb322f897a6f59560592b4bf9c3acfb7` created this pair. Common tests and `make quick-check` of the frozen load tuple passed. Final candidate checks and CI are completed separately before integration; preliminary checks are not relabelled as final.

## Security impact

No product code, rules, qualification predicates, permissions or secrets change. This is not a new deep security audit or blanket security certification. Advisory and raw receipts remain private; only explicitly selected summaries, source binding and checksums are published.

## Runtime evidence

24/24 current duration profiles pass with 6526860 correct measured requests and no request errors, unexpected 5xx, OOM or worker changes. Actual load tuple: Native `3670f849d775b8f8b73074aa295b15ba2c86966c`, Framework `f4437881f8b539a1892f92154a00518d5ae35d65`. Five earlier unsuccessful/aborted attempts remain unqualified, including three OOM of the earlier proof reader. Its private streaming correction preserves selection predicates; no product defect was inferred. Seven separate reports contain another 82 passing logical functional controls, each with its actual source tuple.

The fresh common canonical run of this finished TODO candidate has not run yet. The current readiness stamp remains `status=none`; no current selected-core promotion is claimed yet.

## Known limitations

The load test uses H1 GET, unique small responses and an intentional ten-second backend delay. P95/P99 include that delay; neither pure connector latency nor maximum throughput is claimed. Client slots and open backend requests are observed separately. RSS sums can count shared pages more than once. Combined return to cold RSS/descriptors after 60 seconds is reported separately. The historical comparison matrix remains 285/288 PASS and INCOMPLETE.

## Remaining risks

No blanket production approval of arbitrary host/module/TLS/rule configurations. Extended catalogs and complete H2/H3 load acceptance are not covered by these H1 profiles. lighttpd requires the matching patched core and Hook ABI 3 module. A late Phase-4 decision cannot recall response bytes already sent.

## Checks not run and rationale

No new deep security audit, as requested by the user. No repetition of the entire historical 288-cell comparison matrix or implied completion of its three unqualified cells. No complete H2/H3 load acceptance. Final current PR/master CI and publication remain pending until actually completed.

## Final diff and review status

Task-owned documentation based on regularly integrated pin PR #48. Framework and MRTS pins stay unchanged. No direct master push, force-push or gate bypass. Final diff/language review, secret scan and concrete PR/merge facts are updated before delivery; this record invents no future authorization.
