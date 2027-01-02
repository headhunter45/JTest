---
id: bc3bd1ae-1957-4b69-8943-877bca458bd0
title: Count tests whose hooks fail
type: bug
status: triage
size: small
created_at: 2027-01-02T01:48:08.055012+00:00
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

Decide how to count these. Jasmine reports the test as failed once. `tests/runner.cpp` checks today's behavior.
