#include <JTest/TestBundle.h>
#include <vector>
#include <JTest/DescribeOptions.h>
#include <JTest/Test.h>
#include <string>
#include <optional>

namespace JTest {
    using std::string;
    using std::vector;

    TestBundle::TestBundle(const vector<TestItem>& items, const DescribeOptions& options)
    : label_("")
    , fully_qualified_path_("")
    , items_(items)
    , afterAll_(options.getAfterAll())
    , afterEach_(options.getAfterEach())
    , beforeAll_(options.getBeforeAll())
    , beforeEach_(options.getBeforeEach())
    , disabled_(false) {}

    string TestBundle::fully_qualified_label() const {
        // Groups without a label add nothing to the path.
        return join_labels(fully_qualified_path_, label_);
    }

    string join_labels(const string& path, const string& label) {
        return path.empty() || label.empty() ? path + label : path + "::" + label;
    }
}
