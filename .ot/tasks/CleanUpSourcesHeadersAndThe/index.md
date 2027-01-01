---
id: ade3b73c-8346-4723-a711-0fb16900293f
title: Clean up sources, headers and the Makefile
type: chore
status: planned
size: medium
created_at: 2027-01-01T23:09:11.164102+00:00
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - chore
---

# Clean up sources, headers and the Makefile

Line numbers in the finding are from the review and may have moved.

CMake replaces the Makefile, so delete the Makefile instead of fixing it. That settles T-06 and T-20. Update `docs/guide.md` at the same time.

## Finding T-06

`Makefile:14`: `.Phony: clean all run` should be `.PHONY:` (case-sensitive).
Because `all`/`run`/`clean` are not marked phony and no such files exist, after a
`clean` that deletes `build/`, `make all` reports "Nothing to be done for 'all'".
Verified:
```
$ make clean run all
rm -rf build; mkdir ... ; build/examples/example
make: Nothing to be done for `all'.
```
(`run` "works" only because it re-links as a side effect of being listed; `all` does
not.) Also note `clean` currently *creates* the dirs it deletes — odd for a clean target.

## Finding T-20

`Makefile:3` `ARCHS = -arch arm64` hardcodes the host arch (no `x86_64`/universal
build). `Makefile:6` ships `-fno-elide-type` and `-fdiagnostics-show-template-tree`,
which are diagnostic aids that slow real builds and aren't appropriate for a
`-O2` release target. CMake (T-04) should not inherit these; keep them behind an
explicit debug/verbose Makefile variable at most.

## Finding T-21

`src/JTest/Test.cpp`, `TestFunction.cpp`, `TestOptions.cpp`, `TestStatus.cpp` are all
**0 bytes** but are part of the build graph. `TestOptions` and `TestStatus` are
effectively empty types/enum with no implementation; delete the empty `.cpp` or
remove them from the build. Also `src/JTest/JTest.cpp:27-41`
(`throw_unimplemented_function_error`, `throw_unimplemented_method_error`,
`throw_unimplemented_feature_error`, `print_current_function`) are defined but unused
outside that file — mark them `static`/`[[maybe_unused]]` or delete.

## Finding T-22

`.project.sh` and `.gitattributes` are 0-byte tracked files. Either populate them
(`.gitattributes` is a good place to set `* -text=auto` / `eol=lf`; `.project.sh`
could hold the build env) or remove them.

## Finding T-23

Guard macros are non-uniform: `JTEST_H__` (`JTest.h`), `JTEST__TEST_H__`
(`Test.h`), `JTEST_TESTRESULTS_H__` (`TestResults.h`), and
`JEST__TESTBUNDLE_H__` (`TestBundle.h` — **JEST**, a typo). Standardize on
`#pragma once` (or a single `JTEST_…_H` scheme). No functional bug, but the typo and
inconsistency invite copy-paste mistakes.

## Finding T-24

`include/JTest/JTest.h:8` and `:14` both include `<JTest/TestBundle.h>`. Headers
also use a `namespace JTest { class X; } … #include <std…> … namespace JTest { … }`
pattern (e.g. `TestBundle.h:3-7`, `Test.h:3-5`); it works but interleaves
forward-declaration and std includes confusingly and the double include is a smell.
Clean up to a single, ordered include block per header.

## Finding T-25

Compiling with `-Wall -Wextra` flags unused parameters/variables that hide real
intent:
- `JTest.cpp:43` `options` (T-11: `it`/`xit` ignore `TestOptions`),
- `JTest.cpp:59` `path` (`execute` ignores its `path` arg — the fully-qualified
  path TODO at `:62` is commented out),
- `JTest.cpp:113` unused `int status = 0;`,
- `TestPendingException.cpp:9` unused `reason`,
- `Expectable.h:221` unused `actual` param,
- example functions ignore `argv`/`argc`.
These are the concrete TODOs; fix the intent or mark `[[maybe_unused]]`.
