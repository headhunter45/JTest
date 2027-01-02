---
id: d28ccf9c-609f-48aa-8246-6f03ec425df2
title: Store the actual value in Expectable
type: bug
status: completed
size: small
created_at: 2027-01-01T23:09:07.446711+00:00
updated_at: 2027-01-02T01:46:15.388357+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Store the actual value in Expectable

Line numbers in the finding are from the review and may have moved.

## Finding T-08

`include/JTest/Expectable.h:19-21,190`: `Expectable` stores `const T& actual_`
and `expect(const T&)` returns `Expectable` by value. When the argument is a
temporary, the reference dangles after the full expression. Verified this compiles
with **no warning** under `-Wall`:
```cpp
auto e = expect(4);  // temporary int dies here; e.actual_ dangling
e.toEqual(4);        // reads dangling reference -> UB (benign for int today, but UB)
```
Fix: store the actual by value (`T actual_`); or capture it lazily. This also makes
`Expectable` copyable and safe across the `execute` boundary.
