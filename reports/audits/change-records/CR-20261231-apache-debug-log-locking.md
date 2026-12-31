# Change Record: CR-20261231-apache-debug-log-locking

**Language:** English | [Deutsch](CR-20261231-apache-debug-log-locking.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20261231-apache-debug-log-locking |
| Date (UTC) | 2026-12-31 |
| Base revision | `304789ce5dda5bedae45e58aa2f4b57bca510923` |

## Motivation and problem statement

The lock around the log file table of libModSecurity covered merges, cleanup, and
the audit log. The library also reads that table for each debug log entry, in
every phase. With an active debug log a worker process could still end under
parallel requests.

## Acceptance criteria

- No worker process ends during parallel requests with an active debug log.
- Every denied request has its audit entry.
- The behavior of rules, phases, and directives does not change.

## Implementation decision and rationale

A new header holds the shared lock around each native call that can write a log.
The lock is held only while the library runs, never while Apache waits for a
client. The header routes the plain function names, so no call site can miss the
lock. The locked log hook is no longer needed.

Where the C library offers it, a waiting merge goes before new readers, so a
steady stream of requests cannot hold the merge back.

## Changed files

`connectors/apache/src/msc_native_log.h` (new), `msc_config.c`, `msc_config.h`,
`mod_security3.c`, `msc_filters.c`, `SOURCE_MAP.json`, and this paired record.

## Commands executed

| Command | Result |
| --- | --- |
| `check-apache-rules-set-cleanup.sh` | exit 0 |
| `check-apache-c-standards.sh` | exit 0 for C17 and C23 |
| `check-apache-common-adoption.py` | exit 0 |
| `pytest` for the Apache, native, Phase 4, and event modules | 611 passed, 48 failed, 44 errors; the base has the same failures in this environment |
| `git diff --check` | exit 0 |

## Security impact

Improves availability under parallel requests. No default, validation, or
logged content changes.

## Runtime evidence

Local load tests with Apache 2.4.72 and libModSecurity 3.0.18, two parallel runs
of 35 seconds each with an active debug log. They are not canonical evidence.

| Build | Requests | Failed requests | Ended worker processes | Denied requests / audit entries |
| --- | --- | --- | --- | --- |
| Base | 151464 | 18 | 12 | 75722 / 75720 |
| This change | 172015 | 0 | 0 | 86008 / 86008 |

This change was loaded with one reload per run. Helgrind reported conflicts on the
table for the base and none for the calls with the lock.

## Known limitations

A merge waits until the running native calls end. In a saturated local test with
1500 additional rules and per-location rules, throughput was about 25 percent
lower. With the small rules set there was no measurable difference.

## Remaining risks

The table itself stays without a lock inside libModSecurity. Other hosts do not
merge per request and are not changed.

## Checks not run and rationale

No canonical no-CRS or CRS run was started locally. The automated regression test
belongs to the Framework and follows there in its own pull request.

## Final diff and review status

The author reviewed the final diff. Independent review and CI are open.
