# Changelog

## [0.1.0] - Unreleased

### Added

- CMake build with install rules, a `JTest::JTest` target for `find_package` and `FetchContent`, and packages for Linux, macOS and Windows.
- CI on all three systems, and a release workflow that publishes the packages CI tested.
- Open Tasks for tracking work. The README's TODO list and the findings of an earlier code review are now tasks.
- A modernization plan.

### Changed

- `Project.md` is now `docs/guide.md`.

### Fixed

- Pending and failing tests could crash the test program, because their exceptions read a label that did not exist yet.
