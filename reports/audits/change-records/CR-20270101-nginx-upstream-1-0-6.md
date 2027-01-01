# Change Record: CR-20270101-nginx-upstream-1-0-6

**Language:** English | [Deutsch](CR-20270101-nginx-upstream-1-0-6.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20270101-nginx-upstream-1-0-6 |
| Date (UTC) | 2027-01-01 |
| Base revision | `062f3fa6e9edc58129c1a9d92dbe7aef7f25688d` |

## Motivation and problem statement

ModSecurity-nginx v1.0.6 of 2026-12-21 fixes two published security advisories, GHSA-9mwg-4g8r-7jrf and GHSA-9f3j-c4wv-h6jg. The NGINX connector lacked both fixes.

## Acceptance criteria

The upstream tests of both advisories pass against the connector. No upstream test that passed before the change fails after it.

## Implementation decision and rationale

A request that the connector has ended is recognized again by request, not by policy, because the location that NGINX runs next can have other rules or none. It is ended with the same status in a named location, in the locations it leads to, and in a `post_action` pass. An `error_page` to a URI keeps the configured page and loses the request body.

Response data after the end of the response is dropped.

A request without a body is no longer taken for an unfinished body when it arrives from a location without inspection.

## Changed files

- `ci/tools/test-nginx-upstream-v105.py`
- `connectors/nginx/ORIGIN.de.md`
- `connectors/nginx/ORIGIN.md`
- `connectors/nginx/README.de.md`
- `connectors/nginx/README.md`
- `connectors/nginx/SOURCE_MAP.json`
- `connectors/nginx/src/ngx_http_modsecurity_access.c`
- `connectors/nginx/src/ngx_http_modsecurity_body_filter.c`
- `connectors/nginx/src/ngx_http_modsecurity_common.h`
- `connectors/nginx/src/ngx_http_modsecurity_header_filter.c`
- `connectors/nginx/src/ngx_http_modsecurity_module.c`

## Commands executed

- Build of NGINX 1.31.11 with the connector and libModSecurity 3.0.19, warnings as errors: pass.
- 66 upstream test files with 1227 tests, before and after the change: 85 failures are gone, no new failure. 124 failures remain from before the change.
- `python3 ci/tools/test-nginx-upstream-v105.py`: pass.

## Security impact

The change closes both advisories in the connector. A named location that served a custom page for a WAF block now needs `modsecurity off` of its own, otherwise NGINX's own page is sent.

## Runtime evidence

No runtime evidence was collected or claimed.

## Known limitations

The 124 remaining differences to the upstream suite existed before. Most of those reviewed come from stricter handling of incomplete requests, such as a missing Host header. They were not all analyzed.

## Remaining risks

Configurations that serve a page from a named location without `modsecurity off` change their visible response.

## Checks not run and rationale

The protected host runs are left to the CI.

## Final diff and review status

The author reviewed the full diff. Review by the owner and the CI result are recorded in the pull request.
