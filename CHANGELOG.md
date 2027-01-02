# Changelog

## [0.2.0] - Unreleased

### Added

- `describe` and `xdescribe` take tests and groups directly: `describe("Addition", {it(...), describe(...)})`, with the hooks as an optional third argument. A `std::vector<TestItem>` works too.
- `TestOptions().timeLimit(...)` fails a test that takes too long.
- `execute` runs a single test without a label for its group.

### Changed

- `it` and `xit` return a `Test` instead of a `TestBundle`. Groups that list their tests in `TestBundle({...}, DescribeOptions())` do not change.
- A `TestBundle` holds its tests and groups together in `items_`, in the order they run, instead of in `tests_` and `children_`.

### Removed

- The `TestBundle` constructor that takes a label and tests. Use `describe`.

## [0.1.0] - 2027-01-01

### Added

- CMake build with install rules, a `JTest::JTest` target for `find_package` and `FetchContent`, and packages for Linux, macOS and Windows.
- CI on all three systems, and a release workflow that publishes the packages CI tested.
- Open Tasks for tracking work. The README's TODO list and the findings of an earlier code review are now tasks.
- A modernization plan.
- Tests of every matcher, hook and runner path.
- `toThrow<E>()` and `toThrow<E>("text")` check the type of an exception.

### Changed

- `Project.md` is now `docs/guide.md`.
- `toThrow(exception)` checks the type as well as the text.
- `expect` stores the value instead of a reference to it. Values that cannot be copied have to be moved into it.
- The boolean matchers and `toThrow` return nothing. They used to promise a `bool` without returning one.

### Fixed

- The example returns 1 when tests fail, and reports every kind of exception.
- A group's `afterEach` runs after the `afterEach` of the groups inside it, not before. The same goes for after-hooks given to `describe` and those of its bundle.
- `xdescribe` exists, and counts every test in the group as skipped. It was declared, but using it did not link.
- `beforeEach` and `afterEach` no longer run for tests disabled with `xit`.
- `toBe` and `toThrow` passed when they should fail, and failed when they should pass.
- `toThrow` works with lambdas that capture variables. They did not compile.
- `expect("text").toEqual("text")` compares the text, not the addresses.
- Test names no longer contain `<anonymous>`. Groups without a label are left out of the name.
- Nesting a group with one item in a group without a label no longer throws `std::out_of_range`.
- Pending and failing tests could crash the test program, because their exceptions read a label that did not exist yet.
