---
id: fe89d45d-5582-41ba-ab64-bd7c1b828d55
title: Leave <anonymous> out of test names
type: bug
status: completed
size: small
created_at: 2027-01-02T01:29:28.037524+00:00
updated_at: 2027-01-02T01:45:12.521484+00:00
parent: 038c25a7-7605-4296-8dd0-280cd2755bfa
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - bug
---

# Leave <anonymous> out of test names

A failing test in a `describe` is reported as

    SBF::FillColors::<anonymous>::should fill colors

and should be

    SBF::FillColors::should fill colors

`it` wraps each test in a bundle without a label, and `TestBundle::fully_qualified_label` in `src/JTest/TestBundle.cpp` prints `<anonymous>` for it. The `TestBundle` constructor is meant to move such a test into its parent, but its condition is wrong. "Fix the crash when flattening bundles" (fb7a96b1) is about the same condition, so do these together.

Done when:

- Failed, pending and crashed tests are all reported without `<anonymous>`.
- A test checks the reported name, also for a `describe` inside a `describe`.

Found when sbf moved its tests to JTest: https://github.com/headhunter45/sbf/pull/41
