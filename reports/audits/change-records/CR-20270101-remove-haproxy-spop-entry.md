# Change Record: CR-20270101-remove-haproxy-spop-entry

**Language:** English | [Deutsch](CR-20270101-remove-haproxy-spop-entry.de.md)

## Identity

| Field | Value |
| --- | --- |
| Change ID | CR-20270101-remove-haproxy-spop-entry |
| Date (UTC) | 2027-01-01 |
| Base revision | `577aad258e75544ec2a445e318ee2e60bfa216ef` |

## Motivation and problem statement

The HAProxy binding still contained one-call entry points of the former SPOP agent. The agent was removed earlier, and the HTX filter never calls them.

## Acceptance criteria

The HTX filter behaves as before. The binding builds without the entry points, and its tests pass through the HTX transaction calls.

## Implementation decision and rationale

The one-call evaluation functions, their request and result types and the helpers only they used are deleted. The transaction calls of the HTX filter are unchanged.

There is no replacement interface, because no host used the old one.

## Changed files

- `connectors/haproxy/src/haproxy_modsecurity_binding.c`
- `connectors/haproxy/src/haproxy_modsecurity_binding.h`

## Commands executed

- Native self-test of the binding against libModSecurity 3.0.18, including the CRS probe with a small rule: pass.
- 40 HAProxy and native contract modules of the Framework: no new failure.
- Build of HAProxy with the overlay: pass.

## Security impact

No protection is lost. Body limits, endpoint validation and fail-closed handling stay in the transaction calls that HAProxy runs.

## Runtime evidence

No runtime evidence was collected or claimed.

## Known limitations

None.

## Remaining risks

Code outside this repository that used these functions no longer compiles. No such user is known.

## Checks not run and rationale

The full CRS was not available locally; the CI runs the host tests.

## Final diff and review status

The author reviewed the full diff. Review by the owner and the CI result are recorded in the pull request.
