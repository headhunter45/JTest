---
id: ec81de71-f29d-4390-a3c5-a58065baf3b1
title: Run parent after-hooks after child after-hooks
type: bug
status: completed
size: small
created_at: 2027-01-01T23:09:08.148555+00:00
updated_at: 2027-01-02T01:47:13.881953+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Run parent after-hooks after child after-hooks

Line numbers in the finding are from the review and may have moved.

Only `afterEach` is affected. `afterAll` is not combined: the parent's already runs after its children finish.

README TODO: recheck that bundles and tests inherit before/after methods from their parents. Parents' before-hooks run first and their after-hooks run last.

## Finding T-17

`src/JTest/ConfigureFunction.cpp:4-19`: `combine(first, second)` runs `first()` then
`second()`. At `JTest.cpp:75-76` the code does
`combine(bundle.beforeEach_, child.beforeEach_)` (parent-first — correct for
`before*`) and the same for `afterEach`. But `afterAll_`/`afterEach_` should run
**child-first, parent-last** (README: "After* of parents should be called after that
of children"). `combine` is applied symmetrically, so `after*` currently run in the
wrong order. Use a directional combine (or capture order explicitly) per hook type.
