---
id: 36ddbef0-2ed9-4cf2-a928-152e335ae57b
title: Rewrite the inverted toBe and toThrow matchers
type: bug
status: completed
size: medium
created_at: 2027-01-01T23:09:06.757441+00:00
updated_at: 2027-01-02T01:46:15.177716+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Rewrite the inverted toBe and toThrow matchers

Line numbers in the finding are from the review and may have moved.

Checked against `develop` at ea670c3: `toBe` and every `toThrow` overload are inverted. `toEqual`, `toBeTrue`, `toBeFalse` and `toBeNull` use the same helpers but give the right answer, so T-03 overstates the damage. Replacing `is_true`/`is_false` is still the right fix, because the helpers are what makes the mistake easy.

## Acceptance Criteria

- [ ] Each matcher has a test for match and mismatch, both plain and with `nevermore()`.
- [ ] `is_true` and `is_false` are gone.
- [ ] No control path of a `toThrow` overload falls off the end.

## Finding T-01

`include/JTest/Expectable.h:37-46`:
```cpp
void toBe(std::function<std::optional<std::string>(const T&)> matcher) {
    auto reason = matcher(actual_);
    if (is_false(reason.has_value())) {            // throws when reason is empty
        throw FailedExpectation(make_failure_message(*reason));
     }
}
```
A matcher returns `nullopt` on **match** and a reason on **mismatch**. The
condition `is_false(reason.has_value())` is true exactly when the matcher *succeeded*
(`nullopt`), so it throws on success. It also dereferences `*reason` (which is
`nullopt`) — a second bug.

Verified:
```
nullopt FAILED:  with actual = 5        # should PASS, throws
toBe mismatch failed=0 (want true)      # should FAIL, does not throw
```
Fix: throw when `reason.has_value()` (respecting `is_inverted_`), and guard the
dereference.

## Finding T-02

`include/JTest/Expectable.h:80-187`. All four `toThrow` variants share the broken
pattern. For `toThrow(const std::string&)` (`:161-187`):
```cpp
has_failed = is_true(what == actual.what());   // true when it DID throw the expected msg
...
if (has_failed) { throw FailedExpectation(...); }
```
So a matching exception (the case that should pass) throws, and the "did not
throw" branch (`has_failed = is_false()`) leaves `has_failed` false and never throws.

Verified:
```
Case A (throw matches expected) passed=0 (want true)   # matched but reported failure
Case B (no throw, expected throw) failed=0 (want true)  # didn't throw but reported pass
```
`toThrow(const std::exception&)` (`:103-129`) additionally: assigns `reason` after a
`throw` (dead code, `:119`), does `expected.what() + reason` mixing `const char*`
and `std::string`, and uses `strcmp` (needs `<cstring>`, not included).

## Finding T-03

`include/JTest/Expectable.h:192-197`:
```cpp
bool is_true(bool condition = true) { return condition != is_inverted_; }
bool is_false(bool condition = true) { return condition == is_inverted_; }
```
These try to fold "expectation is inverted" into "negate the condition" at the same
time, which inverts *every* matcher that uses them uniformly (T-01, T-02, and the
bool matchers). The design is the source of the correctness bugs. Recommend removing
`is_true`/`is_false` entirely; use an explicit `bool failed = !matched ^ invert;`
(or equivalent) per matcher, and make the inversion come from `nevermore()` setting
a flag that each matcher checks explicitly. This is the highest-leverage fix.

## Finding T-15

`include/JTest/Expectable.h:80-187`:
- The `const std::exception&` overload (`:103`) and the matcher overload
  (`:131`) are declared with the same SFINAE `is_invocable<T2>` and ambiguous in
  shape; `toThrow(const exception&)` does an exact `strcmp(expected.what(),
  actual.what())` — message equality is far too strict for a matcher.
- All `toThrow` overloads declare `bool` return but several control paths fall
  through without `return`, producing `-Wreturn-type` warnings (verified).
- `is_inverted_` is referenced in the `toThrow(exception&)` path but the
  `has_failed` logic ignores it (same family as T-02/T-03).
Rewrite the throwing logic once (shared helper) and fix the return-type contract.
