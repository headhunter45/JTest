---
id: 3cd4cdf5-c49f-44bf-9a9f-489e4522533d
title: Build exception text from constructor arguments
type: bug
status: completed
size: small
created_at: 2027-01-01T23:09:06.987185+00:00
updated_at: 2027-01-02T01:30:29.651793+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Build exception text from constructor arguments

Line numbers in the finding are from the review and may have moved.

## Finding T-05

`src/JTest/TestPendingException.cpp:9-10` and `src/JTest/TestFailedException.cpp:9-11`:
```cpp
TestFailedException::TestFailedException(string label, string path, string reason)
 : TestException(label, path, "Failed Test: " + fully_qualified_test_label())  // <-- reads base
 , reason_(reason) {}
```
The derived init list runs **before** the base subobject is fully constructed, so
`fully_qualified_test_label_` (a `TestException` member) is still empty. Verified:
```
what()=Failed Test:           # path/label missing
fully_qualified_test_label()=myPath::myLabel   # the real value, computed later
```
Fix: build the string from the `label`/`path` arguments (or a `static` helper),
not from a base virtual/derived-visible member, in the derived ctor's init list.

## Comments

### Comment by Tom Hicks <headhunter3@gmail.com> on 2027-01-02T01:30:29.479536+00:00
<!-- comment-id: 50701ca1-dbcc-4aba-a715-962222fa7353 -->

Done. It also crashed pending and failing tests on Linux and Windows, found by sbf's CI.
