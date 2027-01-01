# What the client sees when a Phase-4 rule matches

**Language:** English | [Deutsch](phase4-response-result.de.md)

Phase 4 inspects the response body and is decided at its end. A rule such as
`phase:4,deny,status:403` can change the status only while no part of the
response has been sent. **No connector holds a response back for this
decision.** The behavior follows the upstream ModSecurity-nginx pull requests
#464–#466 on all four hosts.

## Result by mode

| State when Phase 4 is decided | `safe` | `strict` | `off` (default) |
| --- | --- | --- | --- |
| Nothing was sent yet | Status or redirect of the rule | Status or redirect of the rule | Status or redirect of the rule |
| The response has started | Complete response with its original status; the match is logged | The response is cut off | The response is cut off |

- "Cut off" means: HTTP/1 closes the connection. HTTP/2 and HTTP/3 reset only
  the affected stream; the other streams and later requests continue.
- Bytes already sent cannot be recalled. The client may already have the whole
  body when the decision falls. It can still tell that the response is invalid:
  the final chunk or the last announced byte is missing, the stream is reset,
  or HAProxy resets the TCP connection of a response that ends with the
  connection.
- `off` does not switch inspection off. It adds no softer handling to the
  decision of the engine.
- To keep data from the client reliably, use a rule of Phase 1 to 3. These
  phases are decided before the response starts.

## When the decision still changes the status

Do not rely on the first table row. It depends on the host and on the backend.

| Host | Nothing was sent yet, when |
| --- | --- |
| Apache | the host passes the whole response at once, for example a static file or a short backend response with a `Content-Length` |
| NGINX | another host filter has not released the headers yet |
| HAProxy | never; the headers are forwarded after Phase 3 |
| lighttpd | `server.stream-response-body` is `0`, the lighttpd default; the host then collects the whole response |

## Errors

The Safe exception applies only to a healthy, correlated rule decision after
all four phases and the real end of the response. Native body-limit Reject,
engine errors, transport failures and earlier mandatory event failures remain
errors in every mode. An optional Safe event that cannot be written produces a
warning; native audit and cleanup still run exactly once. A missing event does
not prove a successful write.

| Event | Nothing was sent yet | The response has started |
| --- | --- | --- |
| The backend ends its response too early | `502` | The response is cut off |
| The connector or the engine fails | `500` | The response is cut off |

On NGINX an incomplete backend response follows the native scheduling, see
below. What the engine inspects is set by `SecResponseBodyLimit` and
`SecResponseBodyLimitAction`, see [Body-limit ownership](phase4-mode-budget.md).

## Host settings

| Host | Setting |
| --- | --- |
| Apache | None |
| NGINX | Remove the obsolete `modsecurity_phase4_streaming_only` directive |
| HAProxy | None; Phase 4 no longer needs a minimum `tune.bufsize` |
| lighttpd | `server.stream-response-body` decides whether the host collects the response first, see above |

## NGINX: native streaming scheduling

`off` preserves the native decision. A healthy late P4 rule is only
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

With the matched patched lighttpd core and module, response-header producers and Phase 3 finish before entity-body inspection starts. A chunked upstream entity that the host has collected completely may be sent with its exact Content-Length; this changes transfer framing, not the inspected entity bytes.
