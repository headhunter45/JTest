#include <JTest/DescribeOptions.h>
#include <JTest/JTest.h>
#include <JTest/Test.h>
#include <JTest/TestBundle.h>
#include <JTest/TestFailedException.h>
#include <JTest/TestFunction.h>
#include <JTest/TestOptions.h>
#include <JTest/TestPendingException.h>
#include <JTest/TestResults.h>
#include <chrono>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace JTest {
using std::cout;
using std::endl;
using std::exception;
using std::optional;
using std::ostream;
using std::runtime_error;
using std::string;
using std::vector;

void throw_unimplemented_function_error(string method_name) {
  throw runtime_error("Unimplemented function: " + method_name);
}

void throw_unimplemented_method_error(string class_name, string method_name) {
  throw runtime_error("Unimplemented method in class " + class_name + ": " +
                      method_name);
}

void throw_unimplemented_feature_error(string feature_name) {
  throw runtime_error("Unimplemented feature: " + feature_name);
}

void print_current_function(ostream &out,
                            string function_name = __builtin_FUNCTION()) {
  out << "\033[32m" << function_name << "\033[39m" << endl;
}

Test it(const string &label, const test_fn &test_method,
        optional<TestOptions> options) {
  Test test;
  test.label_ = label;
  test.test_method_ = test_method;
  test.options_ = options.value_or(TestOptions());
  return test;
}

Test xit(const string &label, const test_fn &test_method,
         optional<TestOptions> options) {
  Test test = it(label, test_method, options);
  test.disabled_ = true;
  return test;
}

namespace {
// Rounds up, so that a test that is just too slow does not seem to be in time.
string milliseconds_text(std::chrono::steady_clock::duration time) {
  return std::to_string(
      std::chrono::ceil<std::chrono::milliseconds>(time).count());
}

// TODO: This should name the test and the hook, if one of those failed.
void print_bundle_exception(const TestBundle &bundle, const exception *ex) {
  cout << "🔥 Unhandled exception running test bundle: "
       << bundle.fully_qualified_label();
  if (ex != nullptr) {
    cout << " what: " << ex->what();
  }
  cout << endl;
}

// Runs one test of a bundle with the hooks around it. A hook that throws does
// not stop the tests after it.
TestResults execute_with_hooks(const TestBundle &bundle, const Test &test) {
  TestResults results;
  try {
    if (!test.disabled_ && bundle.beforeEach_.has_value()) {
      bundle.beforeEach_.value()();
    }
    results += execute(test, bundle.fully_qualified_label());
    if (!test.disabled_ && bundle.afterEach_.has_value()) {
      bundle.afterEach_.value()();
    }
  } catch (const exception &ex) {
    print_bundle_exception(bundle, &ex);
    results.failed++;
  } catch (...) {
    print_bundle_exception(bundle, nullptr);
    results.failed++;
  }
  return results;
}
} // namespace

TestResults execute(TestBundle bundle, const string &path) {
  TestResults results;
  // TODO: Set this during bundle creation or parsing.
  // bundle.fully_qualified_path_ = path.length() > 0 ? path + "::" : "";

  try {
    // TODO: Try to do this in parallel where possible
    if (!bundle.disabled_ && bundle.beforeAll_.has_value()) {
      bundle.beforeAll_.value()();
    }
    for (const TestItem &item : bundle.items_) {
      if (const Test *item_test = std::get_if<Test>(&item)) {
        Test test = *item_test;
        test.disabled_ = test.disabled_ || bundle.disabled_;
        results += execute_with_hooks(bundle, test);
      } else {
        // TODO: Find a way to make child tests get our beforeEach and
        // afterEach callbacks without modifying child.
        TestBundle child = std::get<TestBundle>(item);
        child.disabled_ = child.disabled_ || bundle.disabled_;
        child.beforeEach_ = combine(bundle.beforeEach_, child.beforeEach_);
        child.afterEach_ = combine(child.afterEach_, bundle.afterEach_);
        child.fully_qualified_path_ = bundle.fully_qualified_label();
        results += execute(child);
      }
    }
    if (!bundle.disabled_ && bundle.afterAll_.has_value()) {
      bundle.afterAll_.value()();
    }
  } catch (const exception &ex) {
    print_bundle_exception(bundle, &ex);
    results.failed++;
  } catch (...) {
    print_bundle_exception(bundle, nullptr);
    results.failed++;
  }

  return results;
}

TestResults execute(Test test, const string &bundle_label) {
  // cout << "executing Test:" << endl
  //      << "    bundle_label = " << bundle_label << endl
  //      << "    test.label = " << test.label_ << endl;
  TestResults results;
  results.total++;
  if (test.disabled_) {
    results.skipped++;
  } else {
    try {
      const auto start = std::chrono::steady_clock::now();
      test.test_method_();
      const auto time = std::chrono::steady_clock::now() - start;
      const auto limit = test.options_.getTimeLimit();
      if (limit.has_value() && time > *limit) {
        fail("it took " + milliseconds_text(time) + " ms, longer than the limit of " +
             std::to_string(limit->count()) + " ms");
      }
      results.passed++;
    } catch (const TestPendingException &ex) {
      results.skipped++;
      // TODO: This should be ex.fully_qualified_test_label() but that isn't set
      // yet.
      cout << "🚧 Pending Test: " << join_labels(bundle_label, test.label_) << endl;
    } catch (const TestFailedException &ex) {
      results.failed++;
      // TODO: This should be ex.fully_qualified_test_label() but that isn't set
      // yet.
      cout << "❌ Failed Test: " << join_labels(bundle_label, test.label_)
           << " reason: " << ex.reason() << endl;
    } catch (const exception &ex) {
      results.failed++;
      // TODO: This should include the fully qualified test name.
      cout << "🔥 Unhandled exception running test: "
           << join_labels(bundle_label, test.label_) << " what: " << ex.what()
           << endl;
    } catch (...) {
      results.failed++;
      // TODO: This should include the fully qualified test name.
      cout << "🔥 Unhandled exception running test: "
           << join_labels(bundle_label, test.label_) << endl;
    }
    // throw; can still escape these catch clauses because it calls
    // std::terminate and we can't catch/interrupt that.
  }
  return results;
}

TestBundle describe(const string &label, const make_testbundle_fn &maketests_fn,
                    optional<DescribeOptions> options) {
  TestBundle bundle = maketests_fn();
  bundle.label_ = label;
  bundle.disabled_ = false;
  if (options.has_value()) {
    DescribeOptions options_v = options.value();
    bundle.afterAll_ = combine(bundle.afterAll_, options_v.getAfterAll());
    bundle.afterEach_ = combine(bundle.afterEach_, options_v.getAfterEach());
    bundle.beforeAll_ = combine(options_v.getBeforeAll(), bundle.beforeAll_);
    bundle.beforeEach_ = combine(options_v.getBeforeEach(), bundle.beforeEach_);
  }
  return bundle;
}

TestBundle xdescribe(const string &label, const make_testbundle_fn &maketests_fn,
                     optional<DescribeOptions> options) {
  TestBundle bundle = describe(label, maketests_fn, options);
  bundle.disabled_ = true;
  return bundle;
}

TestBundle describe(const string &label, const vector<TestItem> &items,
                    optional<DescribeOptions> options) {
  TestBundle bundle(items, options.value_or(DescribeOptions()));
  bundle.label_ = label;
  return bundle;
}

TestBundle xdescribe(const string &label, const vector<TestItem> &items,
                     optional<DescribeOptions> options) {
  TestBundle bundle = describe(label, items, options);
  bundle.disabled_ = true;
  return bundle;
}

TestBundle describe(const string &label, std::initializer_list<TestItem> items,
                    optional<DescribeOptions> options) {
  return describe(label, vector<TestItem>(items), options);
}

TestBundle xdescribe(const string &label, std::initializer_list<TestItem> items,
                     optional<DescribeOptions> options) {
  return xdescribe(label, vector<TestItem>(items), options);
}

void fail(const std::string &reason) {
  // TODO: Figure out how to get label, and path
  string label = "";
  string path = "";
  throw TestFailedException(label, path, reason);
}

void pending(const std::string &reason) {
  // TODO: Figure out how to get label, and path
  string label = "";
  string path = "";
  throw TestPendingException(label, path, reason);
}

// TODO: Use these to make the unimplemented_* errors simpler to call.
// For this function
// TestBundle describe(const std::string& label, const make_testbundle_fn&
// maketests_, std::optional<DescribeOptions> options)
// __PRETTY_FUNCTION__
// Unimplemented function: JTest::TestBundle JTest::describe(const std::string
// &, const JTest::make_testbundle_fn &, std::optional<DescribeOptions>)
// __FUNCSIG__ is not defined on clang++
// __func__
// describe
// __LINE__ is an integer
//
// __FILE__
// examples/JSTest.cpp
// __FUNCTION__
// describe
} // namespace JTest
