---
id: 07a665a0-e33c-49ab-a717-8a95d6b9e2f7
title: Print lists in failure messages
type: feature
status: planned
size: small
created_at: 2027-01-02T01:29:28.214940+00:00
parent: cdd81882-abc8-4105-a0bc-f7c7c4e10036
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Print lists in failure messages

`expect(list).toEqual(other)` does not compile for a `std::vector`, because the failure message in `include/JTest/Expectable.h` needs an `operator<<` for the value.

sbf works around it with `PrintableList` and `ExpectEqualLists` in `sbf-cpp/test_helpers.h`.

Done when:

- `expect` accepts a `std::vector` and other standard containers, and a failure prints them like `[1, 2, 3]`.
- Lists in lists work.
- `uint8_t` items are printed as numbers, not characters.
- It does not add an `operator<<` for standard types, which could clash with one in the user's project.
- sbf can drop its helpers.

"Limit matchers to types they make sense for" (46c531ec) covers types that cannot be printed at all.

Found when sbf moved its tests to JTest: https://github.com/headhunter45/sbf/pull/41
