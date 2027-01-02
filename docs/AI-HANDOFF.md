# AI handoff

**Language:** English | [Deutsch](AI-HANDOFF.de.md)

Checked on `2027-01-02` UTC. Common run ID: `release20270102-core-v3`. Actual tested Native candidate: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`; Framework `6ffbd93728e301853f4b022a1002d1933d8c590c`; MRTS `488e75388d917615feecab91650c3278b9c78b1e`. The current checkout has the same `common/` and `connectors/` trees. Documentation outside those trees does not rename the run.

## Verified state

Official pin PR #51 is integrated as `28b1ac0a0e0c90f5c5559b5cff482f3509dc18a9`. This documentation adds retest qualification on that official master without product changes or another submodule pin.

Separate load qualification passes 24/24 profiles, each 600 real seconds with 10000 continuously renewed client slots, totalling 6526860 correct measured requests. It retains Native `3670f849d775b8f8b73074aa295b15ba2c86966c` / Framework `f4437881f8b539a1892f92154a00518d5ae35d65` as the actual load tuple. P95/P99 include an intentional ten-second backend delay. These are not pure connector latency or maximum throughput. The historical comparison matrix remains 285/288 PASS / INCOMPLETE; return to cold RSS/descriptors is reported separately.

PASS covers the selected native HTTP/1.1 core and complete artifact validation, not the entire extended catalog. Safe logs the late Phase-4 rule decision; first bytes arrive before EOS without fully holding the response. Strict, further protocols, compression, audit and reload need their own evidence. Unexecuted cases stay unexecuted.

## Continuation and boundaries

Complete final documentation checks, PR CI, authorized regular integration and exact final master CI before the conditionally authorized release. Publish only after successful completion. Do not rename earlier qualified runs; record product-tree equivalence in the final source lock.

Advisory and raw receipts remain private. Public summaries do not allow a complete public recount of raw data. v0.1.0 stays unchanged. Documentation does not promote any capability manifest; the revision-bound disposable report promotes only flags actually supported by its run.

[Current readiness report](../reports/current/readiness.md)
