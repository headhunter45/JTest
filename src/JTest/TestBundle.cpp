#include <JTest/TestBundle.h>
#include <algorithm>
#include <vector>
#include <JTest/DescribeOptions.h>
#include <JTest/Test.h>
#include <string>
#include <optional>
#include <iostream>

namespace JTest {
    using std::string;
    using std::vector;
    using std::nullopt;

    // Every test and group stays a child of its own, so that they run in the order they are written.
    TestBundle::TestBundle(const vector<TestBundle>& bundles, const DescribeOptions& options)
    : label_("")
    , fully_qualified_path_("")
    , tests_({})
    , children_(bundles)
    , afterAll_(options.getAfterAll())
    , afterEach_(options.getAfterEach())
    , beforeAll_(options.getBeforeAll())
    , beforeEach_(options.getBeforeEach())
    , disabled_(false) {}

    TestBundle::TestBundle(const string& label, const vector<Test>& tests)
    : label_(label)
    , fully_qualified_path_("")
    , tests_({})
    , children_({})
    , afterAll_(nullopt)
    , afterEach_(nullopt)
    , beforeAll_(nullopt)
    , beforeEach_(nullopt)
    , disabled_(false) {
        for_each(tests.begin(), tests.end(), [this](Test test) {
            tests_.push_back(test);
        });
    }

    string TestBundle::fully_qualified_label() const {
        // it() and groups without a label add nothing to the path.
        return join_labels(fully_qualified_path_, label_);
    }

    string join_labels(const string& path, const string& label) {
        return path.empty() || label.empty() ? path + label : path + "::" + label;
    }
}
