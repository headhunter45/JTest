---
id: 46c531ec-59df-4487-9eb2-380563c3fb80
title: Limit matchers to types they make sense for
type: feature
status: planned
size: small
created_at: 2027-01-01T23:09:10.464833+00:00
parent: cdd81882-abc8-4105-a0bc-f7c7c4e10036
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Limit matchers to types they make sense for

Line numbers in the finding are from the review and may have moved.

Related README and code TODOs: clean up the failure messages in `Expectable`, and only stream values when `operator<<` exists for the type.

## Finding T-14

`include/JTest/Expectable.h:48-70` gate `toBeFalse`/`toBeTrue` on
`is_convertible<T,bool>` and `toBeNull` on `is_pointer`. But an `int` is
`is_convertible<bool>`, so `expect(5).toBeTrue()` compiles and means nothing.
Tighten to `std::is_same<T,bool>` (or constrain via C++20 concepts) so misuse is a
compile error, matching the user intent that these match bool/pointer only.
