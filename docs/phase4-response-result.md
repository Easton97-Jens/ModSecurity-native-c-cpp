# What the client sees when a Phase-4 rule matches

**Language:** English | [Deutsch](phase4-response-result.de.md)

Phase 4 inspects the response body. A rule such as `phase:4,deny,status:403`
can change the status only while no part of the response has been forwarded.
Apache, HAProxy, and lighttpd follow this bounded-hold rule: **a
response of up to 64 KiB (65536 bytes) waits until Phase 4 is decided.**

## Apache, HAProxy and lighttpd: result by response size

| Response | `safe` | `strict` | `off` (default) |
| --- | --- | --- | --- |
| Ordinary, complete body up to 64 KiB | Log the healthy rule match; deliver original status, headers and body | Withhold the original response and close the entire connection | Status or redirect of the rule |
| Larger, a part was already forwarded | Complete response with its original status; the match is logged | The response is cut off | The response is cut off |

- The size counts body bytes, whether the backend sends a `Content-Length`,
  chunks, or closes the connection at the end.
- Held Strict means a physical connection close, including neighbouring
  HTTP/2 or HTTP/3 streams; a reset of only the matching stream is insufficient.
  The host-action event has `visible_http_status=0` when no response was sent.
- For a larger response already forwarded, "cut off" uses the supported host
  connection/stream termination. Bytes already sent cannot be recalled.
- Without a `Content-Length`, the client may already have every body byte when
  the decision falls, because the end of the response is not known earlier. It
  can still tell that the response is invalid: the final chunk is missing, the
  HTTP/2 or HTTP/3 stream is reset, or HAProxy resets the TCP connection of a
  response that ends with the connection.
- A larger response can still receive the status of the rule when the host has
  the whole response before it forwards the first byte. Examples are a static
  file on Apache and `server.stream-response-body = 0` on lighttpd. Do not
  rely on it.
- `off` does not switch inspection off. It adds no softer handling to the
  decision of the engine.

The wait delays the first byte of a small response until the response is
complete. It does not limit what the engine inspects; that remains the job of
`SecResponseBodyLimit` and `SecResponseBodyLimitAction`, see
[Body-limit ownership](phase4-mode-budget.md).

## Responses that are never held

These responses can stay open for a long time and are forwarded at once. A
late match gets the result of the second table row.

- Media types `text/event-stream`, `application/grpc` and its variants, and
  `multipart/x-mixed-replace`
- Interim responses (`1xx`), protocol upgrades, and `CONNECT`
- lighttpd: a backend response that asks for incremental delivery

## Errors while a response is held

The Safe exception applies only to a healthy, correlated rule decision after
all four phases and real engine EOS complete. Native body-limit Reject, engine
errors, transport failures and earlier mandatory event failures remain errors.
Optional Safe event-write failures produce a warning; native audit and cleanup
still execute exactly once. A missing event does not prove a successful write.

| Event | Status for the client |
| --- | --- |
| The backend ends its response too early | `502` |
| The connector or the engine fails | `500` |

After the first byte was forwarded, both cases cut off the response.

## Host settings

| Host | Setting |
| --- | --- |
| Apache | None |
| NGINX | Native scheduling in all modes; remove the obsolete `modsecurity_phase4_streaming_only` directive |
| HAProxy | Set `tune.bufsize` to at least `81920`. The held response waits in this buffer. With a smaller value HAProxy starts with a warning and releases every response that does not fit |
| lighttpd | None; the hold works with every value of `server.stream-response-body` |

## NGINX: native streaming scheduling

NGINX follows the P4 behavior of upstream PRs #464–#466 and adds no 64 KiB
hold. `off` preserves the native decision. A healthy late P4 rule is only
logged in `safe`; `strict` and `off` terminate HTTP/1 or reset only the affected
H2/H3 stream. Other streams and follow-up requests on the connection survive.
Before header commitment all modes keep native status/redirect handling.
Native Reject, Engine and transport failures remain enforced.

The same directive names therefore no longer imply the held-response behavior
of older native revisions. Body bytes, sometimes the complete proxy body, can
already have reached the client before EOS and the abort. A small static
response may deliver no HTTP status. An incomplete upstream can leave status
200 plus a partial body instead of a connector-generated 502. These are native
scheduling effects, not a Safe exception. See the [NGINX migration](../connectors/nginx/README.md#phase-4-result-by-response-type).

The current candidate has 26 passing H1/H2 controls and nine certificate-verified
H3 controls. Six new H1 load profiles also pass: Safe/Strict/Off without and
with CRS PL1, each 600 seconds with 10000 renewed client slots; 2095707 correct
window responses and zero request errors. [Full proof, EN/DE reports and
offline verifier](https://github.com/Easton97-Jens/ModSecurity-native-c-cpp/pull/23#issuecomment-8227577076)
retain actual runtime bases and bind the candidate sources to the published
PR heads. Small unique GET bodies and a deliberate ten-second backend delay
define this load scope; it is not H2/H3 load qualification, a latency SLA,
canonical promotion or a clean-master run. The older v0.1.0 receipts do not
qualify this changed scheduling path. See the [current NGINX TODO](../connectors/nginx/TODO.md#3-run-load-tests).

## Protocols

| Client protocol | Apache | NGINX | HAProxy | lighttpd |
| --- | --- | --- | --- | --- |
| HTTP/1.1 | Yes | Yes | Yes | Yes |
| HTTP/2 | Yes | Yes | Yes | Yes |
| HTTP/3 | Not offered by the host | Yes | Yes, with a QUIC build | Not offered by the host |

Build requirements are in the README of each connector:
[Apache](../connectors/apache/README.md),
[NGINX](../connectors/nginx/README.md),
[HAProxy](../connectors/haproxy/README.md),
[lighttpd](../connectors/lighttpd/README.md).

With the matched patched lighttpd core and module, response-header producers and Phase 3 finish before entity-body inspection starts. A completely held chunked upstream entity may be sent with its exact Content-Length; this changes transfer framing, not the inspected entity bytes.
