# JTest

A Jasmine-style C++17 test framework with no dependencies. Read `docs/guide.md` for the concepts and `docs/plans/modernization.md` for where it is going.

- Public headers are in `include/JTest`, sources in `src/JTest`, tests in `tests`.
- Keep it free of dependencies, and building with GCC, Clang and MSVC.
- `examples/example.cpp` fails on purpose. Real tests go in `tests` and are registered with CTest.

## Workflow

- Branch from `develop` as `feat/…`, `fix/…` or `tasks/…`, and open pull requests into `develop`. `main` only moves when a release is made.
- Tasks are in `.ot/tasks`; use `./oat`. See the skills in `.agents/skills`.
- Every change that users notice gets a line in `CHANGELOG.md`.
- CI skips builds that already passed with the same files and options. See `docs/releasing.md`.
