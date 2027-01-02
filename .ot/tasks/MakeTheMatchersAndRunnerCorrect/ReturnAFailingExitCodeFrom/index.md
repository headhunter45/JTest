---
id: 21b2967c-520b-4010-ae07-3d187f332227
title: Return a failing exit code from the example
type: bug
status: completed
size: small
created_at: 2027-01-01T23:09:07.688425+00:00
updated_at: 2027-01-02T01:47:18.728650+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Return a failing exit code from the example

Line numbers in the finding are from the review and may have moved.

## Finding T-09

`examples/example.cpp:118-136`: `main` returns `0` unconditionally. A test runner /
CI must return non-zero when `results.failed` (or a throw escapes). Change to
`return results.failed ? 1 : 0;` (and fold in the pending/skipped policy). This is
prerequisite to `enable_testing()` in T-04.

## Finding T-26

`examples/example.cpp:131-133` catches only `std::runtime_error`. Any other
`std::exception` or `...` escaping `execute` (e.g. a `std::out_of_range` from the
T-11 flattening bug, or a `TestException` subclass that isn't a direct path)
terminates the process instead of being reported. Catch `std::exception` and `...`
and surface them, and (per T-09) fail the process.
