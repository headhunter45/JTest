---
id: fb7a96b1-9f86-4efa-8c52-fa86ab5f26dc
title: Fix the crash when flattening bundles
type: bug
status: planned
size: small
created_at: 2027-01-01T23:09:07.919114+00:00
parent: f540021e-65ba-4afc-be9b-9fdc2931225c
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Fix the crash when flattening bundles

Line numbers in the finding are from the review and may have moved.

As written the branch always throws: it only runs when `tests_` is empty, and then reads `tests_.at(0)`.

## Finding T-11

`src/JTest/TestBundle.cpp:25-31`:
```cpp
if (bundle.tests_.size() == 0 && bundle.children_.size() == 1 && bundle.label_.size() == 0)
    tests_.push_back(bundle.tests_.at(0));   // <-- .at(0) on a vector we assumed empty?
else
    children_.push_back(bundle);
```
The guard claims "0 tests, 1 child, empty label" then calls `bundle.tests_.at(0)`,
which throws `std::out_of_range` whenever the child's `tests_` is actually empty.
Even when it "works" it flattens *any* single unnamed test into the parent, changing
the reported tree shape. This is a heuristic that will surprise users. Decide the
tree rules explicitly (label + options always make a bundle; otherwise inline) and
add tests.
