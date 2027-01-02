// Checks the exceptions that end a test, and how the runner counts them.
#include "check.h"

#include <JTest/TestFailedException.h>
#include <JTest/TestPendingException.h>

#include <string>

int main() {
    const JTest::TestFailedException failed("label", "path", "reason");
    check(failed.what() == std::string("Failed Test: path::label"), "text of TestFailedException");
    check(failed.fully_qualified_test_label() == "path::label", "label of TestFailedException");
    check(failed.reason() == "reason", "reason of TestFailedException");

    const JTest::TestPendingException pending("label", "path", "reason");
    check(pending.what() == std::string("Pending Test: path::label"), "text of TestPendingException");

    const JTest::TestResults results = run(JTest::describe("Exceptions", []() {
        return JTest::TestBundle(
            {
                JTest::it("is pending on purpose", []() { JTest::pending("reason"); }),
                JTest::it("fails on purpose", []() { JTest::fail("reason"); }),
                JTest::it("does not meet its expectation on purpose", []() { JTest::expect(1).toEqual(2); }),
                JTest::it("passes", []() { JTest::expect(1).toEqual(1); }),
            },
            JTest::DescribeOptions());
    })).results;
    check_results(results, 1, 2, 1, "results of a pending, two failing and a passing test");

    return finish();
}
