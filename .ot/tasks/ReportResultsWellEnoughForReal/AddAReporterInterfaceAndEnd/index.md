---
id: e92870f5-fc85-47d5-b9d0-e8e2e68bbd85
title: Add a reporter interface and end-of-run summary
type: feature
status: planned
size: medium
created_at: 2027-01-01T23:09:08.842638+00:00
parent: 038c25a7-7605-4296-8dd0-280cd2755bfa
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Add a reporter interface and end-of-run summary

Line numbers in the finding are from the review and may have moved.

README TODO: report all errors at the end instead of inline (needed for parallel support), and add the commented-out vectors that hold skipped, failed and errored test info to `TestResults`.

## Finding T-13

Output is scattered `cout` at `JTest.cpp:95-99,123,127,131,135` with emoji/ANSI,
plus a single end `operator<<` on `TestResults`. README explicitly wants
"report all errors at the end instead of printing inline … needed for parallel
support." Factor a `Reporter`/`Sink` interface with an end-of-run aggregate
(`TestSuccess`/`TestFailure`/`TestSkip` records — currently commented out in
`TestResults.h:23-25`). This is the precondition for parallel execution.
