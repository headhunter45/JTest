#include <JTest/TestOptions.h>
namespace JTest {
    TestOptions& TestOptions::timeLimit(std::chrono::milliseconds limit) {
        timeLimit_ = limit;
        return *this;
    }

    std::optional<std::chrono::milliseconds> TestOptions::getTimeLimit() const {
        return timeLimit_;
    }
}
