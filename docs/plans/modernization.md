# Modernization plan for JTest

## Decisions

**Stay on C++17.** Nothing planned needs C++20. Source locations, the one feature worth having, work in C++17 through `__builtin_FILE()` and `__builtin_LINE()` default arguments in GCC, Clang and MSVC 2019 16.6 or later. Move to C++20 when `<format>` or concepts would remove real code, and when dropping older compilers bothers nobody.

**No dependencies.** That is JTest's main advantage over GoogleTest and Catch2, so Abseil and Boost stay out. JTest and TinyTest use different namespaces, target names, options and include folders, so a project can use both.

## Order of work

### 1. Correct results

**Done.** A test framework has to be right before it is pleasant. `toBe` and `toThrow` were inverted, `xdescribe` did not link, some bundles crashed while being built, and child after-hooks ran in the wrong order. JTest now tests itself, so that everything later is covered.

### 2. Useful results

- A reporter interface with a summary at the end, replacing prints in the middle of the run.
- The full test path and source line on every failure.
- Private counters. Together with the reporter, this is what parallel runs need.

### 3. A better API

- **Done.** `it` returns a test, so a `describe` can mix tests and groups without wrapping each one in a bundle.
- **Done.** `toThrow` accepts any callable.
- Matchers that only exist for types where they make sense.
- Spies, then mocks.

Each step is an epic in `.ot/tasks`.

## Breaking changes

Steps 1 and 3 change behavior and return types. JTest is at 0.x, so they can go into 0.x releases with a changelog entry. Call it 1.0 when step 3 is done.
