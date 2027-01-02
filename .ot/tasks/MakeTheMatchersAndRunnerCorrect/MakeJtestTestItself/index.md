---
id: 50245e30-4802-4496-80f1-b15b39e2a4b3
title: Make JTest test itself
type: feature
status: completed
size: medium
created_at: 2027-01-01T23:09:08.383673+00:00
updated_at: 2027-01-02T01:48:47.906498+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Make JTest test itself

Line numbers in the finding are from the review and may have moved.

CI and a smoke test exist now. What is missing is a real test of each matcher, hook and runner path, including the failing ones. The README suggested running a second instance in another namespace; calling `execute` on a bundle and checking the returned `TestResults` is simpler and needs no tricks.

## Finding T-19

README lists "make JTest self testing." There is no test target and no CI. After the
correctness fixes above, add a self-test (e.g. `examples/selftest.cpp` exercising each
matcher in both polarities) wired through CMake's `enable_testing()`, plus a GitHub
Actions workflow that runs it on macOS + Linux.
