#ifndef JEST__TESTBUNDLE_H__
#define JEST__TESTBUNDLE_H__
#include <functional>
namespace JTest {
    class TestBundle;
    typedef std::function<TestBundle()> make_testbundle_fn;
}
#include <vector>
#include <optional>
#include <string>
#include <variant>
#include <JTest/ConfigureFunction.h>
#include <JTest/DescribeOptions.h>
#include <JTest/TestBundle.h>
#include <JTest/Test.h>
namespace JTest {
    // What a group holds: tests and other groups.
    typedef std::variant<Test, TestBundle> TestItem;

    class TestBundle {
        public:
            TestBundle(const std::vector<TestItem>& items, const DescribeOptions& options);
            std::string fully_qualified_label() const;
            std::string label_;
            std::string fully_qualified_path_;
            // In the order they run.
            std::vector<TestItem> items_;
            maybe_configure_fn afterAll_;
            maybe_configure_fn afterEach_;
            maybe_configure_fn beforeAll_;
            maybe_configure_fn beforeEach_;
            bool disabled_;
        private:
    };

    // Joins two parts of the path to a test with "::", leaving out empty ones.
    std::string join_labels(const std::string& path, const std::string& label);
}
#endif
