# HAProxy native connector

**Language:** English | [Deutsch](README.de.md)

The retained HAProxy connector is the C HTX filter in
[`htx-overlay/`](htx-overlay/). The overlay copies the filter, its
[`src/`](src/) binding and mapper, Common sources, and the Makefile patch
into a version-checked HAProxy source tree. It produces a HAProxy binary
with the filter compiled in; it does not produce a standalone service.

The host source and libModSecurity headers/library must be selected by the
documented build inputs. The build entry point is
`make -C connectors/haproxy build-htx-overlay`, with `BUILD_ROOT` outside
the checkout and `HAPROXY_HTX_SOURCE_DIR` pointing to the verified source.
`build-modsecurity-binding` checks and builds the C binding first.
`check-htx-overlay` checks the overlay contract without claiming traffic
behavior. Native host smoke and capability claims require current run
artifacts; see the [HAProxy guide](../../docs/connectors/haproxy.md) and
[capability declaration](capabilities.json).

No upstream HAProxy source is vendored here. Origin and version details are
in [ORIGIN](ORIGIN.md) and
[`htx-overlay/version-contract.json`](htx-overlay/version-contract.json).

## Phase-4 result by response type

The connector holds no response back. Headers and body go to the client as the
host delivers them, and Phase 4 is decided at the end of the body. The
headers are forwarded after Phase 3, so the response has always started by then.
Safe then delivers the original response and logs the match. Off and Strict cut
the response off: HTTP/1 closes the connection, and HTTP/2 or HTTP/3 resets only
the affected stream. Native Reject and processing failures are enforced in every
mode. The table and the error cases are in
[What the client sees when a Phase-4 rule matches](../../docs/phase4-response-result.md).

On HAProxy:

- To keep a request away from the backend until Phase 2 is decided, set
  `option http-buffer-request` in the proxy and `request-body-mode buffered` on
  the filter. The example configurations do this. Complete requests that fit
  in HTX retain the in-memory path. Data that must leave HTX to make room is
  inspected incrementally and retained in a private, immediately unlinked
  temporary file. Headers and body stay away from the backend until P2 allows
  them; allowed bytes are replayed in order through the bounded HTX buffer.
  `tune.bufsize` is not a request-body size limit: exceeding it alone does not
  produce `503` or a replacement `413`. Native `SecRequestBodyLimit`,
  `SecRequestBodyNoFilesLimit` and Reject/ProcessPartial still own WAF policy.
  Provision a writable trusted `TMPDIR` (default `/tmp`), disk space and file
  descriptors in the actual service environment. Storage, I/O and timeout
  failures remain hard failures. Streamed mode can forward before P2 decides.
- Declare `filter modsecurity-htx` in the frontend and before
  `filter compression`. Filters run in this order, and behind the compression
  filter the rules would only see compressed bytes. HAProxy refuses to start
  when the order is wrong within one proxy.
- `haproxy -c` also loads the rules file and names the file and line of an
  error.
- HTTP/2 needs no extra build option. For HTTP/3 build the overlay with
  `HAPROXY_HTX_QUIC=1`; this needs the QUIC API of OpenSSL 3.5 or newer.
