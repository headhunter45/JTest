#ifndef JTEST__TESTOPTIONS_H__
#define JTEST__TESTOPTIONS_H__
namespace JTest {
    class TestOptions;
}
#include <chrono>
#include <optional>

namespace JTest {
    class TestOptions {
        public:
            // Fails the test if it takes longer than this. The time is checked when the test is done, so this does not
            // stop a test that hangs. Hooks are not counted.
            TestOptions& timeLimit(std::chrono::milliseconds limit);
            std::optional<std::chrono::milliseconds> getTimeLimit() const;
        private:
            std::optional<std::chrono::milliseconds> timeLimit_;
    };
}
#endif
