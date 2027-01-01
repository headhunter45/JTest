---
id: 57034b6b-5210-4c37-a8fd-ec9af2a81fe1
title: Report the full test path and source location
type: feature
status: planned
size: medium
created_at: 2027-01-01T23:09:09.073641+00:00
parent: 038c25a7-7605-4296-8dd0-280cd2755bfa
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Report the full test path and source location

Line numbers in the finding are from the review and may have moved.

README and code TODOs covered here: set label and path when the bundle is built instead of when it runs; report the fully qualified name for unhandled exceptions; let `FailedExpectation` know where it came from by adding the label and path where it is caught.

`__builtin_FILE()` and `__builtin_LINE()` as default arguments give the caller's location in C++17 with GCC, Clang and MSVC 2019 16.6 or later, so this needs no macros and no C++20.

## Finding T-12

`src/JTest/JTest.cpp:173-185`:
```cpp
void fail(const std::string& reason) {
    string label = ""; string path = "";
    throw TestFailedException(label, path, reason);
}
```
Both pass empty `label`/`path`, so the exception itself is location-less and the
runner can only guess. Either thread the current test context through a
`thread_local`/stack (so `fail()`/`pending()`/`expect()` self-locate — which also
unblocks T-16 source-location reporting), or pass the context explicitly.

## Finding T-16

`include/JTest/TestException.h:14` declares a 4th ctor
`(function, file, line, reason)` and member `line_` (`:24`), but nothing constructs
`TestException` that way and `line_` is never read
(`-Wunused-private-field`, verified). If location reporting is wanted, wire it up
(macro `JTEST_FAIL()` / `JTEST_PENDING()` capturing `__FILE__`/`__LINE__`, plus
T-12); otherwise delete the dead ctor/field.
