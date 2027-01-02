# Selected native core completion

**Language:** English | [Deutsch](core-completion.de.md)

<!-- readiness-evidence revision=9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97 common-tree=a6127cc881a4c2be31bd96405d436cb3b7840a10 connectors-tree=cc918fe98ef5c7ba9ee1325cd68553d801e63726 status=current -->

Checked on `2027-01-02` UTC. Common run ID: `release20270102-core-v3`. Actual tested Native candidate: `9b5f0d7b1fc70017435d1dcd0d9cba38f02c0a97`; Framework `6ffbd93728e301853f4b022a1002d1933d8c590c`; MRTS `488e75388d917615feecab91650c3278b9c78b1e`. The current checkout has the same `common/` and `connectors/` trees. Documentation outside those trees does not rename the run.

Shared run ID: `release20270102-core-v3`

| Connector | P1 allow | P1 deny | P2 deny | P3 deny | P4 rule | Safe late | First byte before EOS | No full response buffer |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Apache | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| NGINX | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| HAProxy | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| lighttpd | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |

## Actual catalog counts

| Connector | PASS | FAIL | BLOCKED | NOT_EXECUTED | NOT_APPLICABLE |
| --- | ---: | ---: | ---: | ---: | ---: |
| apache | 21 | 0 | 0 | 0 | 0 |
| nginx | 128 | 0 | 0 | 2 | 41 |
| haproxy | 34 | 0 | 0 | 134 | 3 |
| lighttpd | 32 | 0 | 0 | 136 | 3 |

All four normal `full-lifecycle-*` targets and same-run `evidence-check-*` validators pass with exit `0` each. Finalized bundles were copied byte-for-byte into the joint evidence root, then unchanged targets `make check-four-native-core-completion` and `make capabilities-all-connectors-evidence` passed. The aggregate invocation `full-lifecycle-all-connectors` was not additionally executed: its four host profiles ran individually with the same run ID and their own execution context. The run-bound capability report does not replace checked-in manifest states.

PASS covers the selected native HTTP/1.1 core and complete artifact validation, not the entire extended catalog. Safe logs the late Phase-4 rule decision; first bytes arrive before EOS without fully holding the response. Strict, further protocols, compression, audit and reload need their own evidence. Unexecuted cases stay unexecuted.

Advisory and raw receipts remain private. Public summaries do not allow a complete public recount of raw data. v0.1.0 stays unchanged. Documentation does not promote any capability manifest; the revision-bound disposable report promotes only flags actually supported by its run.

SHA256 of the private joint proof receipt: `50427c2a9ea534e394f645866754c173f0843da9396a74de781e7ccc3bf4df60`.

[Common status](readiness.md)
