---
id: bc3bd1ae-1957-4b69-8943-877bca458bd0
title: Count tests whose hooks fail
type: bug
status: planned
size: small
created_at: 2027-01-02T01:48:08.055012+00:00
updated_at: 2027-01-02T02:29:18.167270+00:00
parent: 038c25a7-7605-4296-8dd0-280cd2755bfa
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Count tests whose hooks fail

When a hook throws, the run fails as it should, but the numbers do not add up:

- A test whose `beforeEach` throws counts as failed, but not in the total.
- A test whose `afterEach` throws counts as both passed and failed.
- When `beforeAll` throws, the tests in the group are not counted at all.

The output also names only the group, not the test.

`tests/runner.cpp` checks today's behavior.

## Decision

Every test counts exactly once, so the total is always passed + failed + skipped.

| What throws | Result |
| --- | --- |
| `beforeEach` | The test does not run and counts as failed. Its `afterEach` still runs, to clean up. |
| `afterEach` | The test counts as failed, even if it passed before that. If the test failed too, both reasons are printed, but it counts once. |
| `beforeAll` | No test in the group runs. Each counts as failed, except disabled ones, which stay skipped. `afterAll` still runs. |
| `afterAll` | The tests keep their results. The hook itself counts as one more failed item in the total, named `Group::afterAll`. |

`fail` and a failed `expect` in a hook work the same way. `pending` in `beforeEach` or `beforeAll` skips the tests instead of failing them.

## Acceptance Criteria

- [ ] `tests/runner.cpp` covers each row, also for hooks inherited from an outer group.
- [ ] The output names the test and the hook, for example `Group::test beforeEach`.
- [ ] Tests after the failing one, and groups next to it, still run.
