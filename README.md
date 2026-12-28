# ModSecurity native C/C++ connectors

**Language:** English | [Deutsch](README.de.md)

Native libModSecurity integrations for **Apache, NGINX, HAProxy HTX and patched
lighttpd**, with a shared C-first runtime and host-specific C/C++ adapters.
The host supplies request and response data; libModSecurity evaluates the rules;
the connector translates an eligible engine decision into a host action.

This repository contains the native product, build glue and operator guidance.
Reusable test infrastructure belongs to the independently pinned
[Test Framework](https://github.com/Easton97-Jens/ModSecurity-test-Framework).
Go and Rust implementations, Envoy and Traefik are outside this product.

## Contents

- [Current status](#current-status-and-evidence) and [architecture](#product-boundaries-and-architecture)
- [Choose a connector](#choose-a-native-integration), [prerequisites](#prerequisites) and [first checks](#checkout-and-first-checks)
- [Build and test commands](#make-entry-points)
- [Configuration](#configuration-and-transaction-phases), [Phase 4](#phase-4-early-decisions-and-late-decisions) and [protocols](#protocols-compression-and-rule-visibility)
- [CRS](#crs-and-resource-policy), [acceptance targets](#open-load-and-acceptance-targets) and [test evidence](#test-layers-and-interpretation)
- [CI and scanners](#ci-codeql-and-sonar), [operations](#operations-logs-and-upgrades) and [troubleshooting](#troubleshooting)
- [Repository map and licensing](#repository-map-and-further-reading)

## Current status and evidence

Production acceptance remains open. Source availability, successful compilation
and a green individual check each establish a narrower result than a release.
The [readiness criteria](docs/decisions/ADR-006-production-readiness-criteria.md)
describe the release checklist; they do not declare that it has been completed.

| Area | Current bounded observation | Remaining boundary |
| --- | --- | --- |
| Common C17 | Six local executions passed with the freshly pinned libModSecurity SDK 3.0.18: three unit programs in plain and ASan/UBSan builds | Common results do not establish host behavior or load capacity |
| NGINX HTTP/1.1 | 54/54 cases passed using a private lifecycle-matrix candidate | This candidate is not the published Framework pin; HTTP/2, HTTP/3 and release qualification are separate |
| Apache HTTP/1.1 | 54/54 cases passed using the same local lifecycle-matrix candidate after correcting test-directory access | This candidate is not the published Framework pin; HTTP/2, CRS and release qualification are separate |
| HAProxy HTX and patched lighttpd | Native product routes are retained | Current complete host, protocol, CRS and load acceptance still need scoped evidence |
| Published CI integration | Native-only inventory compatibility work is in progress | A rejection before tests start is an integration blocker, not executed test evidence |

The forthcoming Framework `native-cpp` source profile is compatibility work,
not a published setup requirement. Until its reviewed pin handoff is complete,
the selected Framework inventory can still reject removed product paths.
Do not infer a four-host PASS from these HTTP/1.1 results or from the Common programs.

Start with [Getting started](docs/getting-started.md), choose a
[connector guide](docs/connectors/README.md), and adapt an
[example bundle](examples/README.md). Existing installations should read
[Migration](docs/migration.md) before reusing older options.

## Product boundaries and architecture

The four integrations run in the selected host process as modules or native
filters. Host transport, transaction ownership and engine policy remain distinct.

| Layer | Responsibility |
| --- | --- |
| Host server | Connections, protocol framing, TLS where configured, native request/response objects, workers and reload lifecycle |
| Host connector | Lifecycle hooks, header/body mapping, response commitment, engine intervention and cleanup |
| `common/` | Connector-neutral types, transaction/phase contracts, parsing helpers, counters, event shapes and reusable runtime support |
| libModSecurity | Rule execution, request/response inspection, engine limits, disruptive results and audit behavior |
| External Framework | Reusable tests, cases, selection inventory, fixtures, provisioning, runners, normalization and evidence validation |

Common does not replace a host SDK or provide a universal server ABI.
Its public headers and matching implementations must be rebuilt together.
A neutral helper test cannot prove a host filter's buffer ownership or shutdown.
See [Architecture](docs/architecture.md), the [Common overview](common/README.md)
and the [shared phase contract](common/docs/transaction-phase-contract.md).

<a id="what-each-connector-can-do"></a>

## Choose a native integration

| Host | Logical profile | Product route | Guide |
| --- | --- | --- | --- |
| Apache | `apache` | Native HTTPD module built against the selected host/APXS inputs | [Apache](docs/connectors/apache.md) / [TODO](connectors/apache/TODO.md) |
| NGINX | `nginx` | Native NGINX HTTP module with matching source/configuration compatibility | [NGINX](docs/connectors/nginx.md) / [TODO](connectors/nginx/TODO.md) |
| HAProxy | `haproxy-htx` | HTX filter compiled into the matched patched host | [HAProxy](docs/connectors/haproxy.md) / [TODO](connectors/haproxy/TODO.md) |
| lighttpd | `lighttpd-patched` | Native module paired with the patched lighttpd core | [lighttpd](docs/connectors/lighttpd.md) / [TODO](connectors/lighttpd/TODO.md) |

A distribution HAProxy or stock lighttpd binary is not automatically equivalent
to these patched routes. Retain the matching host source, patches, configuration
and module identity as one tested tuple.
Apache and NGINX also require their documented module/host compatibility.
The [body-inspection matrix](docs/body-inspection-review-matrix.md) records
route boundaries; the connector [index](docs/connectors/README.md) explains
host differences in URI normalization, duplicate headers and protocol metadata.

## Prerequisites

Use the [build guide](docs/build/README.md) and
[compiler guides](docs/build/compilers/README.md) for the selected route.

For a connector built separately for your own proxy, follow Sections 4–10 of
its compiler guide. Those manual commands need no internal builder or Framework
checkout. They explain matching host inputs, compilation, installation and
runtime library loading. The Python and submodule requirements below apply to
the repository-managed test path.

| Input | Requirement |
| --- | --- |
| Base tools | Git, GNU Make, a POSIX shell and the documented native compiler/linker toolchain |
| Python | The exact interpreter selected by the version-pin contract, with reviewed locked Framework dependencies |
| Engine SDK | Matching libModSecurity headers and libraries from the reviewed pinned build |
| Apache | The selected HTTPD/APXS and development headers, including its APR-related build inputs |
| NGINX | The selected source/build configuration and optional protocol/TLS dependencies |
| HAProxy/lighttpd | The exact source and patch route required by the retained native profile |
| Traffic clients | Clients built with the protocol features required by the particular test |

The harnesses and hosted jobs use Linux/POSIX facilities. Other platforms need
their own build and runtime qualification.
An installed library with the right filename is not sufficient SDK provenance.
Header/library identity, compiler flags, shared-library lookup and host ABI
must match the selected build.
Missing prerequisites remain blocked or failed results rather than a PASS.

## Checkout and first checks

For the repository-managed checks, clone the native repository and initialize
its pinned submodules. A manual connector build can use a plain clone and the
selected compiler guide instead:

~~~sh
git clone --recurse-submodules https://github.com/Easton97-Jens/ModSecurity-native-c-cpp.git
cd ModSecurity-native-c-cpp
export RUNNER_TEMP="$(mktemp -d)"
export BUILD_ROOT="$RUNNER_TEMP/build"
mkdir -p "$BUILD_ROOT"
make python-env
make check-framework
make check-active-inventory
make quick-check
~~~

For an existing checkout with missing submodules:

~~~sh
git submodule update --init --recursive
~~~

`RUNNER_TEMP` must select a private invocation-owned external directory.
Keep generated builds, runtime files, caches, logs and evidence outside tracked
source. The managed Python environment follows its documented `.venv` behavior;
`PYTHON_ENV_ROOT` can relocate its store.
Use the [variable reference](docs/reference/variables.md) before overriding paths.

The default Framework location is `modules/ModSecurity-test-Framework`.
The checked-in [project version lock](ci/tooling/project-versions.lock.json)
and [version-pin contract](docs/reference/version-pins.md) are authoritative.
Do not replace an exact revision with a floating branch or an arbitrary checkout.
A Framework pin handoff changes compatibility; it does not itself execute tests.
Directory availability and revision authentication are separate checks.

`check-active-inventory` admits the selection without starting its cases.
`quick-check` runs its defined checks and admitted subsets.
The current inventory integration blocker described above must be resolved
before interpreting a subsequent test run as accepted native-product evidence.

## Make entry points

Run these commands from the repository root with their documented prerequisites.
The root [Makefile](Makefile) owns local wrappers and delegates reusable targets
to the pinned Framework's `connector_suite/connector.mk`.

| Task | Entry point | Result boundary |
| --- | --- | --- |
| Prepare the managed Python environment | `make python-env` | Interpreter/dependency preparation |
| Verify Framework availability | `make check-framework` | The configured Framework directory exists |
| Admit the active inventory | `make check-active-inventory` | Selection/source admission without case execution |
| Run routine checks | `make quick-check` / `make lint` | Their selected static and functional checks |
| Run the admitted standard suite | `make test` | Cases actually executed with their real prerequisites |
| Prepare pinned runtime components | `make prepare-runtime-components` | Build/cache inputs and invocation snapshot |
| Build Apache or NGINX | `make build-apache` / `make build-nginx` | The selected native build stage |
| Build patched integrations | `make build-haproxy` / `make build-lighttpd` | The selected HTX or lighttpd build route |
| Standalone configuration diagnostic | `ON_DEMAND_TESTS=1 make check-config-apache` / `ON_DEMAND_TESTS=1 make check-config-nginx` | Explicit specialist configuration-load check |
| Run Common unit programs | `make test-common-unit` | Plain and ASan/UBSan Common checks |
| Run Common concurrency diagnostics | `make test-common-runtime-concurrency` | Common throughput observations and ThreadSanitizer checks |
| Check documentation | `make check-bilingual-docs` / `make check-doc-links` | Pairing and link consistency |

A target name does not override its pin, profile, source checks or prerequisites.
Specialist campaigns require their documented explicit authorization and opt-in.
`ON_DEMAND_TESTS=1` is not an ordinary default and does not turn an unsupported
route, a skipped case or missing evidence into a pass.

## Configuration and transaction phases

Choose the host integration first, then configure engine rules separately.
Host directives attach inspection to traffic; `Sec*` directives define engine
policy. Shared metadata does not make host configuration syntax interchangeable.

| Phase | Engine input | Intervention boundary |
| --- | --- | --- |
| P1 | Request headers after connection/URI prerequisites | An eligible decision can stop the request before later processing |
| P2 | Request body and end-of-body | Backend forwarding depends on the selected request-hold route |
| P3 | Response headers | Status and headers can change only while the host permits mutation |
| P4 | Response body and end-of-stream | Early decisions and already-committed responses need different handling |

A small engine-policy starting point is:

~~~apache
SecRuleEngine On
SecRequestBodyAccess On
SecResponseBodyAccess On
SecResponseBodyMimeType text/plain text/html
~~~

This is not a complete host configuration or CRS installation.
An NGINX location can then use its registered directives, for example:

~~~nginx
modsecurity on;
modsecurity_rules_file /absolute/rules/main.conf;
modsecurity_phase4_mode safe;
modsecurity_use_error_log on;
modsecurity_phase4_log /absolute/private-log/phase4.jsonl;
~~~

Replace the example paths and prepare the documented ownership/permissions.
Use the complete [configuration guide](docs/configuration.md) and matching
[examples](examples/README.md) for loading modules, listeners and upstreams.

Inspection limits belong to libModSecurity: `SecRequestBodyLimit`,
`SecRequestBodyNoFilesLimit`, `SecRequestBodyLimitAction`,
`SecResponseBodyLimit` and `SecResponseBodyLimitAction`.
Omitted directives retain native engine semantics.
Connector modes do not choose an inspection prefix, a body limit or Reject
versus ProcessPartial.
Host request limits, working buffers, file ranges, metadata bounds and timeouts
remain separate resource controls.

## Phase 4: early decisions and late decisions

A deny or redirect can replace the response only before commitment.
The shared contract holds ordinary finite responses up to 64 KiB for the P4
decision; this hold is not an engine inspection limit.
Streaming responses and host-specific exceptions need their documented route.

| Mode | Eligible decision before commitment | Eligible late rule decision after commitment |
| --- | --- | --- |
| `safe` | Apply the native status/redirect | Preserve the committed response and record the late match |
| `strict` | Apply the native status/redirect | Use the selected host's supported abort/cut-off action |
| `off` | Apply native intervention handling | Retain the native intervention/error path, including its cut-off behavior |

`off` does not disable rules or response inspection.
`safe` does not forgive engine failures, invalid input or native Reject results.
A genuine failure remains different from a healthy late rule match.
Bytes already delivered cannot be recalled, and the connector must not invent
a second HTTP response after commitment.
Protocol-specific stream termination still needs live proof on that host.

HAProxy's documented small-response hold requires `tune.bufsize` of at least
`81920`. Request isolation until P2 additionally needs `option http-buffer-request`
and the filter's `request-body-mode buffered`.
A buffer setting does not establish a general body-size or concurrency promise.
See [P4 response results](docs/phase4-response-result.md),
[limit ownership](docs/phase4-mode-budget.md) and [Migration](docs/migration.md).
Removed connector body-limit options are not silently accepted aliases.
`all` is an example layout, not a fourth Phase-4 mode.

## Protocols, compression and rule visibility

HTTP/1.1, cleartext HTTP/2, TLS HTTP/2 and HTTP/3 are separate test dimensions.
A host's protocol feature or build flag is not connector runtime evidence.

| Host | Protocol qualification boundary |
| --- | --- |
| Apache | Qualify HTTP/1.1 and HTTP/2 on the selected build; no native released HTTP/3 route is claimed here |
| NGINX | Qualify each enabled HTTP/1.1, HTTP/2 and QUIC/HTTP/3 route independently |
| HAProxy HTX | Qualify the patched host and each enabled protocol, including any optional QUIC build |
| Patched lighttpd | Qualify HTTP/1.1 and HTTP/2 with its selected build/TLS options; no native HTTP/3 claim |

The current Apache and NGINX H1 observations do not cover the other protocols.
TLS termination in a front proxy does not prove that the backend connector
observes the same transport or end-of-stream semantics.
See [Protocol parity](docs/protocol-parity.md).

An already-compressed backend body is not automatically decoded for rules.
Where the guide requires it, remove backend `Accept-Encoding` and let the host
compress after inspection. Filter order matters, particularly for HAProxy HTX.
Streaming, upgrades, gRPC/SSE and unusual response endings need their own cases.

## CRS and resource policy

Load the pinned OWASP Core Rule Set through the selected Framework preparation
and the documented setup/include order.
Record the CRS source identity, paranoia level, anomaly thresholds, exclusions
and engine body/MIME policy with the run.
A single SQL-injection block case is not complete CRS qualification.

The current With-CRS/no-MRTS CI profile selects Apache and patched lighttpd.
It does not qualify NGINX or HAProxy HTX for that CRS gate.
See the [bounded CRS profile contract](docs/reference/with-crs-no-mrts-profile-contract.md).
MRTS selection is a separate dependency/test dimension, not another connector.

## Open load and acceptance targets

These are goals for future recorded acceptance, not measured PASS results.

| Profile | Sustained throughput goal | P95 latency | P99 latency | In-flight requests | RAM budget |
| --- | --- | --- | --- | --- | --- |
| Without CRS | At least 1,000 requests/s | At most 50 ms | At most 100 ms | 128 | 1 GiB |
| CRS paranoia level 1 | At least 300 requests/s | At most 100 ms | At most 250 ms | 128 | 2 GiB |

Each logical profile also needs a ten-minute functional/soak campaign at
100 requests/s. This campaign is distinct from the throughput goals above.
Up to 10,000-way parallelism is a possible exploration ceiling, not a measured
supported capacity or the default load configuration.
Define whether a campaign counts connections, streams or requests before
comparing protocols.

Fix the reference machine, host/backend baseline, payload mix, client placement,
warm-up, TLS/protocol options and memory-accounting boundary in the test plan.
Report completed throughput, error/timeout counts, latency distributions,
process restarts, retained memory and descriptor cleanup.
Retries must not hide failed operations.
Apply these goals together with the ADR-006 release checklist and a reviewed,
reproducible acceptance plan.

## Test layers and interpretation

| Layer | What a successful result establishes |
| --- | --- |
| Build/link | The selected source and dependency tuple compiles and links |
| Configuration | The host accepts the chosen module, directives and rules |
| Common units/sanitizers | The exercised neutral value, lifetime and phase contracts |
| Functional case | The observed action/status/body/log behavior for that case |
| Live host/protocol matrix | The executed combinations, with actual transport and cleanup evidence |
| Recorded evidence validation | Matching identities, cases, artifacts and normalized results for one run |
| Load/soak | The measured workload, resource use and stability on its stated environment |

Normal selection has a 100-case core ceiling; use the pinned inventory and
its admission output for the actual case count.
Archived/on-demand cases have separate accounting and do not add automatic
host E2E coverage.
A blocked, timed-out, skipped or unexecuted case must retain that disposition.

For the local Common programs, replace these SDK paths with the verified prefix:

~~~sh
export MODSECURITY_INCLUDE_DIR="/absolute/pinned-sdk/include"
export MODSECURITY_LIB_DIR="/absolute/pinned-sdk/lib"
make test-common-unit OUTPUT_ROOT="$RUNNER_TEMP"
make test-common-runtime-concurrency OUTPUT_ROOT="$RUNNER_TEMP"
~~~

The concurrency runner supports its documented benchmark/TSan modes.
Its throughput measures the Common harness, not a web server or CRS workload.
Use [Testing and evidence](docs/testing-and-evidence.md) to interpret receipts,
run IDs, capability declarations and historical [reports](reports/README.md).

## CI, CodeQL and Sonar

| CI surface | Scope |
| --- | --- |
| Native host jobs | Their selected build, configuration and runtime cases |
| Common concurrency workflow | Common units, benchmark observations and sanitizer checks |
| CodeQL | GitHub Actions plus the bounded C/C++ build scope; not every connector translation unit |
| Workflow lint | Reviewed workflow parsing/security tools and their contract fixtures |
| Secret/dependency scanning | The declared revision range or dependency snapshot |
| Scorecard | Repository/workflow configuration signals requiring scoped review |
| SonarQube | Automatic Analysis of the native project and a manual check of that commit's Quality Gate |

The native project uses SonarQube Cloud Automatic Analysis. The manual Sonar
workflow is restricted to `master`: it verifies the checkout and project binding,
waits up to ten minutes for an analysis of that exact commit, and checks its
Quality Gate by analysis ID through the public API. Missing analysis, API errors,
timeouts and failed conditions fail the workflow. Analysis and Gate helper code
for this check lives inside the workflow YAML.
No scanner result certifies all host behavior or production readiness.

Action/tool identities belong to the [security-tool lock](ci/tooling/security-tools.lock.yml);
interpreter and ordinary Framework/MRTS selection belong to the project lock.
Workflow permissions, exact-head checks and independent security gates remain
part of their own contracts.
See [CI security tooling](docs/security/ci-security-tooling.md).

## Operations, logs and upgrades

Run workers with the documented non-root identities and minimum permissions.
Keep rule files, module binaries and configuration under controlled ownership.
Check listeners, upstreams, TLS policy, timeouts and temporary storage before
exposing a selected host.
Use [Operations and security](docs/operations-and-security.md) for the full guide.

Phase-4 JSONL events, the host's general error log and engine audit output have
different purposes and privacy properties.
Choose the supported log destination explicitly and validate actual routing.
Do not assume disabling error-log forwarding disables audit logging or rules.
Prepare safe private log directories and rotate them using the host's supported
descriptor/reopen behavior.
Audit policy can capture sensitive data; payload-free diagnostic events do not
make arbitrary audit output safe to publish.

Monitor response status, engine errors, late decisions, queue/backpressure,
worker memory, open descriptors and cleanup.
Exercise client cancellation, upstream failure and reload while requests are
active before treating a configuration as operationally accepted.

Upgrade the pinned host, SDK, patches and module as a reviewed tuple.
Rebuild consumers when Common headers or SDK-facing interfaces change.
Validate configuration, repeat the affected functional/protocol tests and
retain a tested rollback tuple.
Do not reuse an old successful receipt for a new build or dependency pin.

## Troubleshooting

| Symptom | First checks |
| --- | --- |
| Framework missing or mismatched | Submodule initialization, project lock and trusted `FRAMEWORK_ROOT` |
| `ACTIVE_INVENTORY_REJECTED` before tests | Selected Framework/product compatibility; the pending native inventory handoff |
| Missing compiler, headers or library | Exact SDK prefix, host build prerequisites and linker/runtime lookup |
| HAProxy/lighttpd module will not load | Matched patched host, module and build options |
| Strict mode rejected | The selected profile's supported late-action contract |
| Rule does not inspect a body | Engine access/MIME/limit policy, decoded body visibility and actual phase completion |
| Unexpected P4 status | Whether headers/body were committed before the decision |
| Missing own/general log | Destination setting, ownership, permissions and transaction correlation |
| Output path rejected | An existing trusted external invocation directory and the documented path variables |
| Test blocked or incomplete | Preserve its real status and resolve the prerequisite before rerunning |

Use sanitized diagnostics with revision/profile/case identifiers.
Remove cookies, authorization values, bodies and keys before sharing artifacts.
Report potential vulnerabilities through [SECURITY.md](SECURITY.md).

## Repository map and further reading

| Path | Purpose |
| --- | --- |
| `common/` | Shared C-first interfaces, runtime support and current local Common programs |
| `connectors/` | Four native host integrations, build glue, origin notes and host-specific guidance |
| `docs/` | Architecture, configuration, migration, operations and acceptance contracts |
| `examples/` | Configurations to adapt to the selected host and rules |
| `ci/` and `.github/workflows/` | Product bootstrap, pin metadata and CI orchestration |
| `modules/ModSecurity-test-Framework/` | Independently versioned reusable testing dependency |
| `licenses/` | Third-party source attribution and retained notices |
| `reports/` | Revision/run-scoped summaries and historical records |

Use the [documentation index](docs/README.md),
[variable reference](docs/reference/variables.md), [glossary](docs/reference/glossary.md)
and the per-host guides/TODO lists above to navigate further.
Older reports and route descriptions retain their original scope; they do not
activate removed implementations.

Project-owned material uses the [Apache License, Version 2.0](LICENSE).
Third-party files retain their applicable terms and upstream notices.
Read [Provenance](PROVENANCE.md), [third-party notices](licenses/README.md)
and the connector-local `ORIGIN.md`/source maps for source attribution.
English and German documentation are maintained together.
