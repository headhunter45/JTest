#ifndef JTEST_H__
#define JTEST_H__
namespace JTest {
}
#include <cstddef>
#include <initializer_list>
#include <string>
#include <optional>
#include <utility>
#include <vector>
#include <JTest/TestResults.h>
#include <JTest/TestBundle.h>
#include <JTest/Test.h>
#include <JTest/Expectable.h>
#include <JTest/TestOptions.h>
#include <JTest/DescribeOptions.h>
#include <JTest/TestFunction.h>
#include <JTest/TestBundle.h>

namespace JTest {
    // Jasmine methods

    // Executes the tests in tests. Possibly in parallel. Will block until all async tests have completed.
    TestResults execute(TestBundle tests, const std::string& path="");
    TestResults execute(Test test, const std::string& bundle_label="");

    // A group of tests and other groups: describe("Addition", {it(...), it(...), describe(...)}).
    TestBundle describe(const std::string& label, std::initializer_list<TestItem> items, std::optional<DescribeOptions> options = std::nullopt);
    TestBundle xdescribe(const std::string& label, std::initializer_list<TestItem> items, std::optional<DescribeOptions> options = std::nullopt);

    // The same, for a list that is put together first.
    TestBundle describe(const std::string& label, const std::vector<TestItem>& items, std::optional<DescribeOptions> options = std::nullopt);
    TestBundle xdescribe(const std::string& label, const std::vector<TestItem>& items, std::optional<DescribeOptions> options = std::nullopt);

    // The same, with a function that makes the group. Use this to set up values the tests share.
    TestBundle describe(const std::string& label, const make_testbundle_fn& make_tests, std::optional<DescribeOptions> options = std::nullopt);
    TestBundle xdescribe(const std::string& label, const make_testbundle_fn& make_tests, std::optional<DescribeOptions> options = std::nullopt);

    Test it(const std::string& label, const test_fn& test_method, std::optional<TestOptions> options = std::nullopt);
    Test xit(const std::string& label, const test_fn& test_method, std::optional<TestOptions> options = std::nullopt);

    void fail(const std::string& reason);
    void pending(const std::string& reason);

    // Stores the actual value, so that the result is safe to keep.
    template<typename T>
    Expectable<T> expect(T actual) {
        return Expectable<T>(std::move(actual));
    }

    // Compares string literals by their text. Otherwise they would be compared as pointers.
    template<std::size_t N>
    Expectable<std::string> expect(const char (&actual)[N]) {
        return Expectable<std::string>(actual);
    }
}
#endif