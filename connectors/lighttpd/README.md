# lighttpd native connector

**Language:** English | [Deutsch](README.de.md)

The retained integration builds the C module
[`module/mod_msconnector.c`](module/mod_msconnector.c) with the matched
patched lighttpd core. The patch supplies borrowed request and HTTP/1.1
identity response entity hooks. The module maps these host inputs to
libModSecurity through [`src/lighttpd_modsecurity_mapper.c`](src/lighttpd_modsecurity_mapper.c)
and Common Runtime.

Use `make -C connectors/lighttpd build-lighttpd-patched-host` with an
external `BUILD_ROOT` and the selected lighttpd/libModSecurity build inputs.
`check-lighttpd-patched-host` checks the staged binary, matching module,
and configuration load. A build or config check is not P1–P4 runtime
qualification. The native runtime smoke is a separately gated host test;
consult the [lighttpd guide](../../docs/connectors/lighttpd.md) and
[capability declaration](capabilities.json) before relying on behavior.

The module is repository-owned. Host provenance is in
[ORIGIN](ORIGIN.md) and [the version contract](lighttpd-version.contract).

## Phase-4 result by response type

The connector holds no response back. Headers and body go to the client as the
host delivers them, and Phase 4 is decided at the end of the body. If
nothing was sent by then, the client gets the status or redirect of the rule in
every mode. Otherwise the response has started.
Safe then delivers the original response and logs the match. Off and Strict cut
the response off: HTTP/1 closes the connection, and HTTP/2 resets only
the affected stream. Native Reject and processing failures are enforced in every
mode. The table and the error cases are in
[What the client sees when a Phase-4 rule matches](../../docs/phase4-response-result.md).

On lighttpd:

- With `server.stream-response-body = 0`, the lighttpd default, the host
  collects the whole response first. A Phase-4 rule then still sets the status.
- With `1` or `2` the response starts before Phase 4 is decided. With `2` the
  module uses the buffering of value `1` for an inspected response, unless the
  backend asks for incremental delivery.
- lighttpd offers HTTP/1.1 and, with `mod_h2`, HTTP/2. It has no HTTP/3.
- For HTTPS and HTTP/2 over TLS, build with `LIGHTTPD_PATCHED_OPENSSL=1`. The
  build then places `mod_openssl` next to the connector module. The default is
  `0`, a build without TLS.

## Redirect rules

A rule with `redirect:` answers with the redirect status and the `Location`
header while no part of the response has been sent. A later Phase-4 match
follows the modes described above. A
target that contains a line break is rejected, and the client receives `400`
without a `Location` header.
