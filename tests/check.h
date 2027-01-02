// Helpers for testing JTest itself.
//
// These tests do not use JTest's own matchers to decide whether they passed, because a broken
// matcher could then hide its own mistake.
#pragma once

#include <JTest/JTest.h>

#include <iostream>
#include <sstream>
#include <string>
#include <variant>

inline int failed_checks = 0;

inline void check(bool passed, const std::string& what) {
    if (!passed) {
        std::cout << "Failed: " << what << std::endl;
        failed_checks++;
    }
}

template<typename T>
void check_equal(const T& actual, const T& expected, const std::string& what) {
    if (!(actual == expected)) {
        std::cout << "Failed: " << what << "\n  expected: " << expected << "\n  actual:   " << actual << std::endl;
        failed_checks++;
    }
}

struct RunOutput {
    JTest::TestResults results;
    std::string text;
};

// Runs a test or group and returns the results and everything that was printed.
inline RunOutput run(const JTest::TestItem& item) {
    std::ostringstream text;
    std::streambuf* const original = std::cout.rdbuf(text.rdbuf());
    const JTest::TestResults results = std::visit([](const auto& it) { return JTest::execute(it); }, item);
    std::cout.rdbuf(original);
    return {results, text.str()};
}

inline void check_results(const JTest::TestResults& actual, uint32_t passed, uint32_t failed, uint32_t skipped,
                          const std::string& what) {
    std::ostringstream actual_text, expected_text;
    actual_text << actual;
    expected_text << JTest::TestResults(passed + failed + skipped, skipped, passed, failed);
    check_equal(actual_text.str(), expected_text.str(), what);
}

// The exit code for main.
inline int finish() {
    return failed_checks == 0 ? 0 : 1;
}
