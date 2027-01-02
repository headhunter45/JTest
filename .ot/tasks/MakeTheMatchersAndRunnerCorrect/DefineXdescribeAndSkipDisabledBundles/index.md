---
id: 746633a5-4efc-45cf-9a0a-5a2204d82fac
title: Define xdescribe and skip disabled bundles
type: bug
status: completed
size: small
created_at: 2027-01-01T23:09:07.217240+00:00
updated_at: 2027-01-02T01:46:47.515924+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Define xdescribe and skip disabled bundles

Line numbers in the finding are from the review and may have moved.

`xdescribe` has to report each test below it as skipped, so both findings are one change.

## Finding T-07

`include/JTest/JTest.h:25` declares `xdescribe`; there is **no** definition in
`src/JTest/JTest.cpp` (grep finds 0 hits). Verified link failure:
```
Undefined symbols: JTest::xdescribe(...), referenced from _main
ld: symbol(s) not found for architecture arm64
```
Add a definition (it can mirror `describe` and force `disabled_ = true`, like `xit`
already does for tests at `JTest.cpp:53-57`).

## Finding T-18

`src/JTest/JTest.cpp:65-67`:
```cpp
if (bundle.disabled_) {
    // TODO: Recursively report all tests as skipped.
}
```
A `xdescribe` (once T-07 lands) would silently run nothing and report zero tests
instead of a per-child "skipped". Implement the recursive skip.
