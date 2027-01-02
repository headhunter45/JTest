---
id: a7804710-7af9-4626-84ab-e93706b46ecb
title: Let it and describe return tests directly
type: feature
status: completed
size: medium
created_at: 2027-01-01T23:09:09.997251+00:00
updated_at: 2027-01-02T02:52:02.349046+00:00
parent: cdd81882-abc8-4105-a0bc-f7c7c4e10036
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Let it and describe return tests directly

README and code TODOs:

- `it` and `xit` return a `Test` instead of a `TestBundle`.
- `describe` and `xdescribe` take a variant of `Test` or `TestBundle`.
- `it` and `xit` stop ignoring `TestOptions`, and `TestOptions` holds something useful (a timeout, for example).
