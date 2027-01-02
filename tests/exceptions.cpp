// Checks the exceptions that end a test, and how the runner counts them.
//
// This does not use JTest's own matchers, because they throw the exceptions being tested.
#include <JTest/JTest.h>
#include <JTest/TestFailedException.h>
#include <JTest/TestPendingException.h>

#include <iostream>
#include <string>

namespace {
int failures = 0;

void check(bool passed, const std::string& what) {
    if (!passed) {
        std::cout << "Failed: " << what << std::endl;
        failures++;
    }
}
}   // namespace

int main() {
    const JTest::TestFailedException failed("label", "path", "reason");
    check(failed.what() == std::string("Failed Test: path::label"), "text of TestFailedException");
    check(failed.fully_qualified_test_label() == "path::label", "label of TestFailedException");
    check(failed.reason() == "reason", "reason of TestFailedException");

    const JTest::TestPendingException pending("label", "path", "reason");
    check(pending.what() == std::string("Pending Test: path::label"), "text of TestPendingException");

    const JTest::TestResults results = JTest::execute(JTest::describe("Exceptions", []() {
        return JTest::TestBundle(
            {
                JTest::it("is pending on purpose", []() { JTest::pending("reason"); }),
                JTest::it("fails on purpose", []() { JTest::fail("reason"); }),
                JTest::it("does not meet its expectation on purpose", []() { JTest::expect(1).toEqual(2); }),
                JTest::it("passes", []() { JTest::expect(1).toEqual(1); }),
            },
            JTest::DescribeOptions());
    }));
    check(results.total == 4, "total");
    check(results.skipped == 1, "pending tests count as skipped");
    check(results.failed == 2, "failed tests");
    check(results.passed == 1, "passed tests");

    return failures == 0 ? 0 : 1;
}
