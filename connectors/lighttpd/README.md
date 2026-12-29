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

An ordinary response of up to 64 KiB waits for a successful Phase-4 EOS
decision. For a healthy rule match, Safe logs the match and delivers the original
response; Strict withholds the original and closes the entire client connection,
including neighbouring HTTP/2 streams on this host. Off applies the native status
or redirect. Native Reject and processing failures remain mandatory failures in
every mode. Larger or exempt streaming responses retain their documented late
handling. The table, exceptions, and error statuses are in
[What the client sees when a Phase-4 rule matches](../../docs/phase4-response-result.md).

On lighttpd:

- The hold works with every value of `server.stream-response-body`. With `0`,
  the lighttpd default, the host collects the whole response, so a larger
  response also gets the status of the rule.
- With `2` the module uses the buffering of value `1` for an inspected
  response, unless the backend asks for incremental delivery.
- lighttpd offers HTTP/1.1 and, with `mod_h2`, HTTP/2. It has no HTTP/3.
- For HTTPS and HTTP/2 over TLS, build with `LIGHTTPD_PATCHED_OPENSSL=1`. The
  build then places `mod_openssl` next to the connector module. The default is
  `0`, a build without TLS.

## Redirect rules

A rule with `redirect:` answers with the redirect status and the `Location`
header before commitment in Phases 1–3 and in Off. A healthy complete small
held Phase-4 rule follows Safe/Strict as described above; Safe preserves the
original headers and Strict closes the connection. A
target that contains a line break is rejected, and the client receives `400`
without a `Location` header.
