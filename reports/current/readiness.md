# Connector readiness

**Language:** English | [Deutsch](readiness.de.md)

<!-- readiness-evidence revision=9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97 common-tree=a6127cc881a4c2be31bd96405d436cb3b7840a10 connectors-tree=cc918fe98ef5c7ba9ee1325cd68553d801e63726 status=current -->

Checked on `2027-01-02` UTC. Common run ID: `release20270102-core-v3`. Actual tested Native candidate: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`; Framework `6ffbd93728e301853f4b022a1002d1933d8c590c`; MRTS `488e75388d917615feecab91650c3278b9c78b1e`. The current checkout has the same `common/` and `connectors/` trees. Documentation outside those trees does not rename the run.

The extended catalog is outside this core run; no result is asserted for it. The status forms `NOT EXECUTED` and `NOT_EXECUTED` mean unexecuted cases; they do not count as PASS.

| Connector | Integration | Selected core | Scope |
| --- | --- | --- | --- |
| apache | `native-httpd-module` | PASS | 0 NOT_EXECUTED; 0 NOT_APPLICABLE |
| nginx | `native-nginx-http-module` | PASS | 2 NOT_EXECUTED; 41 NOT_APPLICABLE |
| haproxy | `native-htx-filter` | PASS | 134 NOT_EXECUTED; 3 NOT_APPLICABLE |
| lighttpd | `patched-native-lighttpd` | PASS | 136 NOT_EXECUTED; 3 NOT_APPLICABLE |

PASS covers the selected native HTTP/1.1 core and complete artifact validation, not the entire extended catalog. Safe logs the late Phase-4 rule decision; first bytes arrive before EOS without fully holding the response. Strict, further protocols, compression, audit and reload need their own evidence. Unexecuted cases stay unexecuted.

Separate load qualification passes 24/24 profiles, each 600 real seconds with 10000 continuously renewed client slots, totalling 6526860 correct measured requests. It retains Native `3670f849d775b8f8b73074aa295b15ba2c86966c` / Framework `f4437881f8b539a1892f92154a00518d5ae35d65` as the actual load tuple. P95/P99 include an intentional ten-second backend delay. These are not pure connector latency or maximum throughput. The historical comparison matrix remains 285/288 PASS / INCOMPLETE; return to cold RSS/descriptors is reported separately.

## Claims deliberately not made

No complete protocol load qualification, extended-catalog PASS or blanket production/security certification.

Advisory and raw receipts remain private. Public summaries do not allow a complete public recount of raw data. v0.1.0 stays unchanged. Documentation does not promote any capability manifest; the revision-bound disposable report promotes only flags actually supported by its run.

[Core completion](core-completion.md) · [Load summary](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/LOADTEST-10000-600s.md) · [SOURCE-LOCK.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/SOURCE-LOCK.json) · [FUNCTIONAL-CONTROLS.json](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/releases/download/v0.2.0/FUNCTIONAL-CONTROLS.json)
