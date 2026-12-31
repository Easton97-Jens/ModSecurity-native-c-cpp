# Change Record: CR-20261231-apache-log-file-locking

**Language:** English | [Deutsch](CR-20261231-apache-log-file-locking.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-apache-log-file-locking |
| Date (UTC) | 2026-12-31 |
| Base revision | `062442921d2d0707aab428a5ed3d12519f64b253` |

## Motivation and problem statement

Apache merges rules sets on worker threads. libModSecurity keeps its open log
files in one process-wide table without a lock, so parallel requests could
damage that table and end a worker process.

## Acceptance criteria

- No worker process ends during parallel requests with per-location rules.
- Every denied request has its audit entry.
- The behavior of rules, phases, and directives does not change.

## Implementation decision and rationale

One read-write lock in the Apache connector. A merge and a cleanup of a rules set
take it exclusively. The log hook takes it shared, so requests still log in
parallel. The lock needs no setup or teardown, so it also covers pool cleanup at
process end.

## Changed files

`connectors/apache/src/msc_config.c`, `msc_config.h`, `mod_security3.c`, two
reasons in `SOURCE_MAP.json`, and this paired record.

## Commands executed

| Command | Result |
| --- | --- |
| `check-apache-rules-set-cleanup.sh` | exit 0 |
| `check-apache-c-standards.sh` | exit 0 for C17 and C23 |
| `check-apache-common-adoption.py` | exit 0 |
| `pytest modsecurity_connector_tests/test_apache*.py` | 330 passed, 8 failed, 44 errors; the base has the same failures in this environment |
| `git diff --check` | exit 0 |

## Security impact

Improves availability under parallel requests. No default, validation, or
logged content changes.

## Runtime evidence

Local load tests with Apache 2.4.72 and libModSecurity 3.0.18, 12 clients, two
locations with their own audit logs. They are not canonical evidence.

| Build | Requests | Failed requests | Ended worker processes | Denied requests / audit entries |
| --- | --- | --- | --- | --- |
| Base, two configurations | 148631 | 22 | 39 | 74303 / 74260 |
| This change, three runs, two of them with 20 reloads each | 160941 | 0 | 0 | 80471 / 80471 |

## Known limitations

Merges of one process run one after another. The debug log is written outside the
lock. An own debug log together with an audit log whose engine is switched on in
another scope was not tested.

## Remaining risks

The table itself stays without a lock inside libModSecurity. Other hosts do not
merge per request and are not changed.

## Checks not run and rationale

No canonical no-CRS or CRS run was started locally. No automated regression test
was added, because the tests belong to the Framework.

## Final diff and review status

The author reviewed the final diff. Independent review and CI are open.
