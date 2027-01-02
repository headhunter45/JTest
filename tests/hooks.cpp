// Checks which hooks and tests run, and in which order.
#include "check.h"

#include <string>

using namespace JTest;

namespace {
std::string events;

configure_fn record(const std::string& event) {
    return [event]() { events += event + " "; };
}

// Runs a bundle and returns what was logged.
std::string events_of(const TestBundle& bundle) {
    events.clear();
    run(bundle);
    return events;
}

DescribeOptions all_hooks(const std::string& name) {
    return DescribeOptions()
        .beforeAll(record(name + ".beforeAll"))
        .beforeEach(record(name + ".beforeEach"))
        .afterEach(record(name + ".afterEach"))
        .afterAll(record(name + ".afterAll"));
}

void disabled() {
    const auto make_tests = []() {
        return TestBundle(
            {
                it("one", record("one")),
                xit("two", record("two")),
                describe("Inner", []() { return TestBundle({it("three", record("three"))}, all_hooks("inner")); }),
            },
            all_hooks("outer"));
    };
    const RunOutput output = run(xdescribe("Outer", make_tests));
    check_results(output.results, 0, 0, 3, "every test in a disabled group is skipped");
    check_equal<std::string>(events_of(xdescribe("Outer", make_tests)), "", "a disabled group runs nothing");

    const TestBundle partly = describe("Outer", []() {
        return TestBundle({xdescribe("Off", []() { return TestBundle({it("one", record("one"))}, DescribeOptions()); }),
                           xit("two", record("two")), it("three", record("three"))},
                          DescribeOptions().beforeEach(record("before")).afterEach(record("after")));
    });
    check_results(run(partly).results, 1, 0, 2, "disabled and enabled tests side by side");
    check_equal<std::string>(events_of(partly), "before three after ", "hooks do not run for disabled tests");
}
}   // namespace

int main() {
    disabled();
    return finish();
}
