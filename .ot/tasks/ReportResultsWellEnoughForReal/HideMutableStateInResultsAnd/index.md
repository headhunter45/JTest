---
id: a4a539e8-76a3-435a-bd4a-6a00bdc8b760
title: Hide mutable state in results and bundles
type: chore
status: planned
size: small
created_at: 2027-01-01T23:09:09.305174+00:00
parent: 038c25a7-7605-4296-8dd0-280cd2755bfa
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - chore
---

# Hide mutable state in results and bundles

Line numbers in the finding are from the review and may have moved.

## Finding T-10

- `include/JTest/Test.h:11-13`: `label_`, `test_method_`, `disabled_` are public
  and mutated from `execute`/`describe`.
- `include/JTest/TestResults.h:18-21`: `total/skipped/passed/failed` public,
  incremented with `results.failed++` from outside (README TODO asks to hide them
  behind `pass()/fail()/skip()`/`total++` semantics).
- `include/JTest/TestBundle.h:21-29`: fully public fields.
Make fields private with `const` accessors and explicit increment methods. This is
also needed before parallel execution (T-13): shared counters are not thread-safe.
