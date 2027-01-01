# Change Record: CR-20270101-phase4-without-response-hold

**Language:** English | [Deutsch](CR-20270101-phase4-without-response-hold.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20270101-phase4-without-response-hold |
| Date (UTC) | 2027-01-01 |
| Base revision | `062f3fa6e9edc58129c1a9d92dbe7aef7f25688d` |

## Motivation and problem statement

Apache, HAProxy and lighttpd held a response of up to 64 KiB until Phase 4 was decided, while NGINX no longer did. The owner decided on 2026-12-31 that all connectors follow the upstream ModSecurity-nginx pull requests #464–#466.

## Acceptance criteria

No connector holds a response back. Before the response starts, every mode uses the status or redirect of the rule. Afterwards Safe logs and delivers, while Off and Strict close the HTTP/1 connection or reset only the affected HTTP/2 or HTTP/3 stream. Engine errors and native Reject are enforced in every mode.

## Implementation decision and rationale

The hold and the shared header `response_hold.h` are deleted from all three hosts. Apache and lighttpd keep the early decision when the host itself delivers a complete response at once. HAProxy forwards the headers after Phase 3, so its Phase-4 decision always comes late; the capability `phase4_pre_commit_deny` is therefore `not_implemented` there.

The larger JSONL event log stays for now. HAProxy no longer needs a minimum `tune.bufsize` for Phase 4.

## Changed files

- `connectors/apache/src`, `connectors/haproxy/htx-overlay`, `connectors/lighttpd/module` and the lighttpd core patch
- `common/runtime/msconnector_runtime_events.c`, `common/tests/common_contract_test.c`; `common/include/msconnector/response_hold.h` deleted
- `capabilities.json` of the three hosts, their README, TODO and example files
- `README`, `docs/` and the generated configuration references, in English and German

## Commands executed

- Native late-response runner of the Framework on Apache 2.4.58 and HAProxy: 9 of 9 controls each, for Safe, Strict and Off over HTTP/1.1 and HTTP/2, including a neighbour stream that continues.
- lighttpd over HTTP/1.1 with `server.stream-response-body` 0 and 1: results as documented.
- `common/tests/run-unit-tests.sh`: pass.
- 40 lint targets with the matching Framework revision: pass.

## Security impact

A Phase-4 rule can no longer keep a small response from the client on HAProxy, and on Apache and lighttpd only when the host delivers it at once. Use Phase 1 to 3 to block reliably. This is the intended upstream behavior. Failures stay fail-closed in every mode.

## Runtime evidence

The local runs above are focused controls, not canonical evidence.

## Known limitations

The event log of the connectors is still not identical in every field.

## Remaining risks

Deployments that relied on a 403 for small responses in Phase 4 see a started or cut-off response instead.

## Checks not run and rationale

HTTP/3 was not run locally. NGINX is unchanged and was not run again.

## Final diff and review status

The author reviewed the full diff. Review by the owner and the CI result are recorded in the pull request.
