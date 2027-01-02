// Checks how tests and groups are put together, and the names they are reported with.
#include "check.h"

#include <string>

using namespace JTest;

namespace {
TestBundle group(const std::string& label, const std::vector<TestBundle>& items) {
    return describe(label, [items]() { return TestBundle(items, DescribeOptions()); });
}

void names() {
    const TestBundle failing = it("fails", []() { fail("reason"); });

    check_equal<std::string>(run(group("Group", {failing})).text, "❌ Failed Test: Group::fails reason: reason\n",
                             "name of a failed test");
    check_equal<std::string>(run(group("Group", {it("waits", []() { pending("reason"); })})).text,
                             "🚧 Pending Test: Group::waits\n", "name of a pending test");
    check_equal<std::string>(run(group("Group", {it("throws", []() { throw std::runtime_error("oops"); })})).text,
                             "🔥 Unhandled exception running test: Group::throws what: oops\n",
                             "name of a test that throws");
    check_equal<std::string>(run(group("Group", {it("throws", []() { throw 1; })})).text,
                             "🔥 Unhandled exception running test: Group::throws\n",
                             "name of a test that throws something else");
    check_equal<std::string>(run(group("Outer", {group("Inner", {failing})})).text,
                             "❌ Failed Test: Outer::Inner::fails reason: reason\n", "name of a test in two groups");
    check_equal<std::string>(run(group("Outer", {group("", {failing})})).text,
                             "❌ Failed Test: Outer::fails reason: reason\n", "name of a test in a group without a label");
    check_equal<std::string>(run(failing).text, "❌ Failed Test: fails reason: reason\n",
                             "name of a test without a group");
}

// Each of these used to throw std::out_of_range, or would be easy to get wrong in the same place.
void shapes() {
    const TestBundle passing = it("passes", []() {});

    check_results(run(group("", {group("", {})})).results, 0, 0, 0, "groups without labels or tests");
    check_results(run(group("", {group("", {passing})})).results, 1, 0, 0, "one test in groups without labels");
    check_results(run(group("Group", {TestBundle({passing}, DescribeOptions())})).results, 1, 0, 0,
                  "a bundle used without describe");
    check_results(run(group("Group", {passing, group("Inner", {passing, passing}), passing})).results, 4, 0, 0,
                  "tests and groups side by side");
}

void order() {
    std::string log;
    const auto add = [&log](const std::string& name) { return it(name, [&log, name]() { log += name; }); };
    run(group("Group", {add("1"), group("Inner", {add("2"), add("3")}), add("4")}));
    check_equal<std::string>(log, "1234", "tests run in the order they are written");
}
}   // namespace

int main() {
    names();
    shapes();
    order();
    return finish();
}
