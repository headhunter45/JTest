// Checks how tests and groups are put together, and the names they are reported with.
#include "check.h"

#include <chrono>
#include <string>
#include <thread>
#include <vector>

using namespace JTest;

namespace {
TestBundle group(const std::string& label, const std::vector<TestItem>& items) {
    return describe(label, [items]() { return TestBundle(items, DescribeOptions()); });
}

void names() {
    const Test failing = it("fails", []() { fail("reason"); });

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
    const Test passing = it("passes", []() {});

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

// Each way to make a group should give the same one.
void forms() {
    std::string log;
    const auto add = [&log](const std::string& name) { return it(name, [&log, name]() { log += name; }); };
    const auto hooks = DescribeOptions().beforeEach([&log]() { log += "("; }).afterEach([&log]() { log += ")"; });
    const auto check_log = [&log](const TestItem& item, const std::string& expected, const std::string& what) {
        log.clear();
        run(item);
        check_equal(log, expected, what);
    };

    check_log(describe("Group", {add("1"), describe("Inner", {add("2")}), add("3")}, hooks), "(1)(2)(3)", "a list");
    const std::vector<TestItem> items = {add("1"), describe("Inner", {add("2")}), add("3")};
    check_log(describe("Group", items, hooks), "(1)(2)(3)", "a vector");
    check_log(describe("Group", [&]() { return TestBundle({add("1"), describe("Inner", {add("2")}), add("3")}, hooks); }),
              "(1)(2)(3)", "a function");
    check_log(describe("Group", {add("1")}), "1", "a list with one test");
    check_log(add("1"), "1", "a test on its own");

    const RunOutput inner = run(describe("Outer", {describe("Inner", {it("fails", []() { fail("reason"); })})}));
    check_equal<std::string>(inner.text, "❌ Failed Test: Outer::Inner::fails reason: reason\n",
                             "a list with one group keeps the label of that group");
    check_results(run(describe("Empty", {})).results, 0, 0, 0, "an empty list");

    check_results(run(xdescribe("Group", {add("1"), describe("Inner", {add("2")})}, hooks)).results, 0, 0, 2,
                  "xdescribe with a list");
    check_results(run(xdescribe("Group", items, hooks)).results, 0, 0, 3, "xdescribe with a vector");
}

void time_limit() {
    const auto slow = []() { std::this_thread::sleep_for(std::chrono::milliseconds(30)); };
    const auto limit = [](int time) { return TestOptions().timeLimit(std::chrono::milliseconds(time)); };

    const RunOutput late = run(describe("Group", {it("is slow", slow, limit(5))}));
    check_results(late.results, 0, 1, 0, "a test over its time limit");
    check(late.text.find("❌ Failed Test: Group::is slow reason: it took ") == 0 &&
              late.text.find(" ms, longer than the limit of 5 ms\n") != std::string::npos,
          "message of a test over its time limit: " + late.text);
    check_results(run(it("is slow", slow, limit(60000))).results, 1, 0, 0, "a test within its time limit");
    check_results(run(it("is slow", slow, TestOptions())).results, 1, 0, 0, "a test without a time limit");
    check_results(run(xit("is slow", slow, limit(5))).results, 0, 0, 1, "a disabled test with a time limit");
    check_equal<std::string>(run(it("fails", []() { fail("reason"); }, limit(60000))).text,
                             "❌ Failed Test: fails reason: reason\n", "a test that fails within its time limit");
    check_results(run(describe("Group", {it("is quick", []() {}, limit(20))},
                               DescribeOptions().beforeEach(slow)))
                      .results,
                  1, 0, 0, "hooks do not count towards the time limit");
}
}   // namespace

int main() {
    names();
    shapes();
    order();
    forms();
    time_limit();
    return finish();
}
