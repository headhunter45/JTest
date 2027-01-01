# JTest

[![CI](https://github.com/headhunter45/JTest/actions/workflows/ci.yml/badge.svg?branch=develop)](https://github.com/headhunter45/JTest/actions/workflows/ci.yml)

A C++17 test framework that reads like [Jasmine](https://jasmine.github.io/): `describe`, `it` and `expect`. It has no dependencies.

> **JTest is at an early stage.** `toBe` and `toThrow` give the opposite result of what they should; `toEqual`, `toBeTrue`, `toBeFalse` and `toBeNull` work. The fixes are the first tasks on the list.

```cpp
#include <JTest/JTest.h>

#include <iostream>

using namespace JTest;

int main() {
    TestResults results = execute(describe("Addition", []() {
        return TestBundle({
            it("adds two numbers", []() { expect(2 + 2).toEqual(4); }),
            it("is not string concatenation", []() { expect(2 + 2).nevermore().toEqual(22); }),
        }, DescribeOptions());
    }));
    std::cout << results << std::endl;
    return results.failed == 0 ? 0 : 1;
}
```

## Use it in your project

With CMake 3.21 or later:

```cmake
include(FetchContent)
FetchContent_Declare(JTest
  GIT_REPOSITORY https://github.com/headhunter45/JTest.git
  GIT_TAG develop) # Better: the tag or commit you tested with.
FetchContent_MakeAvailable(JTest)
target_link_libraries(my_tests PRIVATE JTest::JTest)
```

An installed or downloaded package works with `find_package(JTest REQUIRED)` and the same target.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

| Option | Default | What it does |
| --- | --- | --- |
| `JTEST_BUILD_TESTS` | on, unless embedded | Builds the tests |
| `JTEST_BUILD_EXAMPLES` | on, unless embedded | Builds `example`, which fails on purpose to show the output |
| `JTEST_INSTALL` | on, unless embedded | Adds the install and package targets |

## Documentation

- [Guide to JTest](docs/guide.md): concepts, layout and conventions
- [Modernization plan](docs/plans/modernization.md)
- [Releasing](docs/releasing.md)
- [Changelog](CHANGELOG.md)

## Tasks

Work is tracked with [Open Tasks](https://github.com/headhunter45/opentasks) in `.ot/tasks`. List it with `./oat task list` (`oat.bat` on Windows), and read one task with `./oat task show <id>`.

## License

MIT. See [LICENSE](LICENSE).
