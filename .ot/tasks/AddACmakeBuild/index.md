---
id: 875b4b3d-d50a-4196-8a17-684f2357dfc6
title: Add a CMake build
type: feature
status: completed
size: small
created_at: 2027-01-01T23:09:11.391009+00:00
author:
  name: Tom Hicks
  email: headhunter3@gmail.com
tags:
  - feature
---

# Add a CMake build

Done on `develop` in ea670c3 and extended with install, export and packaging.

## Finding T-04

The project is Makefile-only (`Makefile`). The stated goal is a CMake build with the
library vendored in. Because the framework has **no external dependency** (no gtest,
no gmake, no third-party headers — verified: only standard library includes), a
CMake build needs no `FetchContent`/submodules. Add a top-level `CMakeLists.txt`:
- `add_library(JTest STATIC src/JTest/*.cpp)` with `target_include_directories(... include)`
- `target_compile_features(JTest PUBLIC cxx_std_17)`
- an `examples` executable target linking `JTest`, and enable testing via
  `enable_testing()` + `add_test()` so the return-code fix (T-09) is exercised.
Also drop the Makefile's non-portable flags (T-20) from the CMake target and let
consumers opt into them.
