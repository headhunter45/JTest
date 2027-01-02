// Checks how the runner counts and reports tests, also when hooks fail.
#include "check.h"

#include <stdexcept>
#include <string>

using namespace JTest;

namespace {
void throws() {
    throw std::runtime_error("oops");
}

void counting() {
    const RunOutput output = run(describe("Group", []() {
        return TestBundle(
            {
                it("passes", []() {}),
                it("fails", []() { fail("reason"); }),
                it("does not match", []() { expect(1).toEqual(2); }),
                it("throws", throws),
                it("throws a number", []() { throw 1; }),
                it("is pending", []() { pending("reason"); }),
                xit("is disabled", throws),
                it("passes too", []() {}),
            },
            DescribeOptions());
    }));
    check_results(output.results, 2, 4, 2, "one test of each kind");
    check_equal<std::string>(output.text,
                             "❌ Failed Test: Group::fails reason: reason\n"
                             "❌ Failed Test: Group::does not match reason: to equal with expected = 2, and actual = 1\n"
                             "🔥 Unhandled exception running test: Group::throws what: oops\n"
                             "🔥 Unhandled exception running test: Group::throws a number\n"
                             "🚧 Pending Test: Group::is pending\n",
                             "output for one test of each kind");

    check_results(run(describe("Group", []() { return TestBundle({}, DescribeOptions()); })).results, 0, 0, 0,
                  "a group without tests");
}

// Runs a passing test in a group with these hooks, followed by a passing test outside of it.
RunOutput run_with(const DescribeOptions& hooks) {
    return run(describe("Outer", [hooks]() {
        return TestBundle({describe("Inner", [hooks]() { return TestBundle({it("one", []() {})}, hooks); }),
                           it("two", []() {})},
                          DescribeOptions());
    }));
}

// A failing hook has to fail the run, and must not stop the tests after it.
void failing_hooks() {
    const std::string group = "🔥 Unhandled exception running test bundle: Outer::Inner what: oops\n";

    const RunOutput before_all = run_with(DescribeOptions().beforeAll(throws));
    check_equal<uint32_t>(before_all.results.failed, 1, "failures with a failing beforeAll");
    check_equal<uint32_t>(before_all.results.passed, 1, "passes with a failing beforeAll");
    check_equal(before_all.text, group, "output with a failing beforeAll");

    const RunOutput before_each = run_with(DescribeOptions().beforeEach(throws));
    check_equal<uint32_t>(before_each.results.failed, 1, "failures with a failing beforeEach");
    check_equal<uint32_t>(before_each.results.passed, 1, "passes with a failing beforeEach");
    check_equal(before_each.text, group, "output with a failing beforeEach");

    const RunOutput after_each = run_with(DescribeOptions().afterEach(throws));
    check_equal<uint32_t>(after_each.results.failed, 1, "failures with a failing afterEach");
    check_equal(after_each.text, group, "output with a failing afterEach");

    const RunOutput after_all = run_with(DescribeOptions().afterAll([]() { throw 1; }));
    check_equal<uint32_t>(after_all.results.failed, 1, "failures with a failing afterAll");
    check_equal<std::string>(after_all.text, "🔥 Unhandled exception running test bundle: Outer::Inner\n",
                             "output with an afterAll that throws a number");
}

// Hooks clean up after a test even if it fails.
void hooks_after_failures() {
    int cleanups = 0;
    run(describe("Group", [&cleanups]() {
        return TestBundle({it("throws", throws), it("fails", []() { fail("reason"); })},
                          DescribeOptions().afterEach([&cleanups]() { cleanups++; }).afterAll([&cleanups]() {
                              cleanups += 10;
                          }));
    }));
    check_equal(cleanups, 12, "after-hooks run after failing tests");
}

void adding_results() {
    const TestResults left(10, 1, 7, 2);
    const TestResults right(5, 2, 2, 1);
    check_results(left + right, 9, 3, 3, "adding results");
    TestResults sum;
    sum += left;
    sum += right;
    check_results(sum, 9, 3, 3, "adding to results");
}

void tests_after_a_failing_hook() {
    for (const bool is_exception : {true, false}) {
        const auto fail_once = [is_exception](int& calls) {
            return [is_exception, &calls]() {
                if (calls++ == 0) {
                    if (is_exception) {
                        throw std::runtime_error("oops");
                    }
                    throw 1;
                }
            };
        };
        std::string log;
        const auto add = [&log](const std::string& name) { return it(name, [&log, name]() { log += name; }); };
        int before_calls = 0;
        const RunOutput before = run(describe("Group", {add("1"), add("2"), describe("Inner", {add("3")})},
                     DescribeOptions().beforeEach(fail_once(before_calls))));
        check_equal<std::string>(log, "23", "the tests after a failing beforeEach run");
        check_equal<uint32_t>(before.results.failed, 1, "a failing beforeEach counts as failed");

        log.clear();
        int after_calls = 0;
        const RunOutput after = run(describe("Group", {add("1"), add("2"), describe("Inner", {add("3")})},
                     DescribeOptions().afterEach(fail_once(after_calls))));
        check_equal<std::string>(log, "123", "the tests after a failing afterEach run");
        check_equal<uint32_t>(after.results.failed, 1, "a failing afterEach counts as failed");
    }
}
}   // namespace

int main() {
    counting();
    failing_hooks();
    hooks_after_failures();
    adding_results();
    tests_after_a_failing_hook();
    return finish();
}
