---
id: f540021e-65ba-4afc-be9b-9fdc2931225c
title: Make the matchers and runner correct
type: epic
status: completed
size: medium
created_at: 2027-01-01T23:09:06.531129+00:00
updated_at: 2027-01-02T01:48:48.135021+00:00
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - epic
---

# Make the matchers and runner correct

## Objective

A passing expectation passes, a failing one fails, and a failed run is visible to CI. Everything else in JTest builds on this.

Do the matcher rewrite first, then the self-tests, so later changes are covered.
