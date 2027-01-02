// Checks that each matcher passes and fails when it should, with and without nevermore().
#include "check.h"

#include <functional>
#include <optional>
#include <stdexcept>
#include <string>

using namespace JTest;

namespace {
struct MoveOnly {
    explicit MoveOnly(int value) : value(value) {}
    MoveOnly(MoveOnly&&) = default;
    MoveOnly& operator=(MoveOnly&&) = default;
    int value;
};

std::ostream& operator<<(std::ostream& os, const MoveOnly& item) {
    return os << item.value;
}

// Runs an expectation and returns the reason it failed, or "passed".
std::string outcome(const std::function<void()>& expectation) {
    try {
        expectation();
    } catch (const TestFailedException& ex) {
        return ex.reason();
    }
    return "passed";
}

void passes(const std::string& what, const std::function<void()>& expectation) {
    check_equal<std::string>(outcome(expectation), "passed", what);
}

void fails(const std::string& what, const std::string& reason, const std::function<void()>& expectation) {
    check_equal<std::string>(outcome(expectation), reason, what);
}

std::optional<std::string> is_even(const int& value) {
    return value % 2 == 0 ? std::nullopt : std::optional<std::string>("to be even");
}

void to_be() {
    passes("toBe, match", []() { expect(4).toBe(is_even); });
    fails("toBe, mismatch", "to be even with actual = 5", []() { expect(5).toBe(is_even); });
    passes("not toBe, mismatch", []() { expect(5).nevermore().toBe(is_even); });
    fails("not toBe, match", "not to match with actual = 4", []() { expect(4).nevermore().toBe(is_even); });
}

void to_be_true_and_false() {
    passes("toBeTrue, true", []() { expect(true).toBeTrue(); });
    fails("toBeTrue, false", "to be true with actual = 0", []() { expect(false).toBeTrue(); });
    passes("not toBeTrue, false", []() { expect(false).nevermore().toBeTrue(); });
    fails("not toBeTrue, true", "not to be true with actual = 1", []() { expect(true).nevermore().toBeTrue(); });

    passes("toBeFalse, false", []() { expect(false).toBeFalse(); });
    fails("toBeFalse, true", "to be false with actual = 1", []() { expect(true).toBeFalse(); });
    passes("not toBeFalse, true", []() { expect(true).nevermore().toBeFalse(); });
    fails("not toBeFalse, false", "not to be false with actual = 0", []() { expect(false).nevermore().toBeFalse(); });
}

void to_be_null() {
    static int value = 1;
    int* const null = nullptr;
    const char* const null_text = nullptr;
    passes("toBeNull, null", [=]() { expect(null).toBeNull(); });
    fails("toBeNull, pointer", "to be null", []() { expect(&value).toBeNull(); });
    passes("not toBeNull, pointer", []() { expect(&value).nevermore().toBeNull(); });
    fails("not toBeNull, null", "not to be null", [=]() { expect(null).nevermore().toBeNull(); });
    passes("toBeNull, null text", [=]() { expect(null_text).toBeNull(); });
}

void to_equal() {
    passes("toEqual, equal", []() { expect(4).toEqual(4); });
    fails("toEqual, different", "to equal with expected = 5, and actual = 4", []() { expect(4).toEqual(5); });
    passes("not toEqual, different", []() { expect(4).nevermore().toEqual(5); });
    fails("not toEqual, equal", "not to equal with expected = 4, and actual = 4",
          []() { expect(4).nevermore().toEqual(4); });

    // Two arrays, so that the addresses differ.
    static const char text[] = "text";
    static const char same_text[] = "text";
    passes("toEqual, text", []() { expect(text).toEqual(same_text); });
    fails("toEqual, different text", "to equal with expected = other, and actual = text",
          []() { expect("text").toEqual("other"); });
    passes("toEqual, string and literal", []() { expect(std::string("text")).toEqual("text"); });
}

void throws_error() {
    throw std::runtime_error("oops");
}

void to_throw() {
    const auto error = []() { throw std::runtime_error("oops"); };
    const auto number = []() { throw 1; };
    const auto nothing = []() {};

    passes("toThrow, exception", [=]() { expect(error).toThrow(); });
    passes("toThrow, number", [=]() { expect(number).toThrow(); });
    fails("toThrow, nothing", "to throw, but it did not throw", [=]() { expect(nothing).toThrow(); });
    passes("not toThrow, nothing", [=]() { expect(nothing).nevermore().toThrow(); });
    fails("not toThrow, exception", "not to throw, but it did", [=]() { expect(error).nevermore().toThrow(); });
    fails("not toThrow, number", "not to throw, but it did", [=]() { expect(number).nevermore().toThrow(); });

    passes("toThrow, function", []() { expect(throws_error).toThrow("oops"); });
    std::string captured = "captured";
    passes("toThrow, lambda that captures",
           [=]() { expect([captured]() { throw std::runtime_error(captured); }).toThrow("captured"); });
    passes("toThrow, mutable lambda", []() {
        int calls = 0;
        expect([calls]() mutable { throw std::runtime_error(std::to_string(++calls)); }).toThrow("1");
    });
}

void to_throw_text() {
    const auto error = []() { throw std::runtime_error("oops"); };
    const auto number = []() { throw 1; };
    const auto nothing = []() {};

    passes("toThrow text, same", [=]() { expect(error).toThrow(std::string("oops")); });
    fails("toThrow text, different", "to throw \"other\", but it threw \"oops\"",
          [=]() { expect(error).toThrow("other"); });
    fails("toThrow text, number", "to throw \"oops\", but it threw something that is not a std::exception",
          [=]() { expect(number).toThrow("oops"); });
    fails("toThrow text, nothing", "to throw \"oops\", but it did not throw",
          [=]() { expect(nothing).toThrow("oops"); });
    fails("not toThrow text, same", "not to throw \"oops\", but it did",
          [=]() { expect(error).nevermore().toThrow("oops"); });
    passes("not toThrow text, different", [=]() { expect(error).nevermore().toThrow("other"); });
    passes("not toThrow text, number", [=]() { expect(number).nevermore().toThrow("oops"); });
    passes("not toThrow text, nothing", [=]() { expect(nothing).nevermore().toThrow("oops"); });
}

struct ImplicitError : std::runtime_error {
    ImplicitError(const char* what) : std::runtime_error(what) {}
};

void to_throw_type() {
    const auto error = []() { throw std::runtime_error("oops"); };
    const auto derived = []() { throw std::range_error("oops"); };
    const auto logic = []() { throw std::logic_error("oops"); };
    const auto number = []() { throw 1; };
    const auto nothing = []() {};

    passes("toThrow type, same", [=]() { expect(error).toThrow<std::runtime_error>(); });
    passes("toThrow type, derived", [=]() { expect(derived).toThrow<std::runtime_error>(); });
    passes("toThrow type, std::exception", [=]() { expect(error).toThrow<std::exception>(); });
    passes("toThrow type, number", [=]() { expect(number).toThrow<int>(); });
    fails("toThrow type, base", "to throw the expected type, but it threw another type with \"oops\"",
          [=]() { expect(error).toThrow<std::range_error>(); });
    fails("toThrow type, other", "to throw the expected type, but it threw another type with \"oops\"",
          [=]() { expect(logic).toThrow<std::runtime_error>(); });
    fails("toThrow type, other number", "to throw the expected type, but it threw another type",
          [=]() { expect(number).toThrow<long>(); });
    fails("toThrow type, nothing", "to throw the expected type, but it did not throw",
          [=]() { expect(nothing).toThrow<std::runtime_error>(); });
    fails("not toThrow type, same", "not to throw the expected type, but it did",
          [=]() { expect(error).nevermore().toThrow<std::runtime_error>(); });
    passes("not toThrow type, other", [=]() { expect(logic).nevermore().toThrow<std::runtime_error>(); });
    passes("not toThrow type, nothing", [=]() { expect(nothing).nevermore().toThrow<std::runtime_error>(); });
}

void to_throw_type_and_text() {
    const auto error = []() { throw std::runtime_error("oops"); };
    const auto derived = []() { throw std::range_error("oops"); };
    const auto logic = []() { throw std::logic_error("oops"); };
    const auto number = []() { throw 1; };
    const auto nothing = []() {};

    passes("toThrow type and text, same", [=]() { expect(error).toThrow<std::runtime_error>("oops"); });
    passes("toThrow type and std::string", [=]() { expect(error).toThrow<std::runtime_error>(std::string("oops")); });
    passes("toThrow type and text, derived", [=]() { expect(derived).toThrow<std::runtime_error>("oops"); });
    passes("toThrow type and text, type made from text",
           []() { expect([]() { throw ImplicitError("oops"); }).toThrow<ImplicitError>("oops"); });
    fails("toThrow type and text, other text", "to throw the expected type with \"other\", but it threw \"oops\"",
          [=]() { expect(error).toThrow<std::runtime_error>("other"); });
    fails("toThrow type and text, other type",
          "to throw the expected type with \"oops\", but it threw another type with \"oops\"",
          [=]() { expect(logic).toThrow<std::runtime_error>("oops"); });
    passes("not toThrow type and text, other type",
           [=]() { expect(logic).nevermore().toThrow<std::runtime_error>("oops"); });

    passes("toThrow exception, same", [=]() { expect(error).toThrow(std::runtime_error("oops")); });
    passes("toThrow exception, derived", [=]() { expect(derived).toThrow(std::runtime_error("oops")); });
    fails("toThrow exception, other text", "to throw the expected type with \"other\", but it threw \"oops\"",
          [=]() { expect(error).toThrow(std::runtime_error("other")); });
    fails("toThrow exception, other type",
          "to throw the expected type with \"oops\", but it threw another type with \"oops\"",
          [=]() { expect(logic).toThrow(std::runtime_error("oops")); });
    fails("toThrow exception, number", "to throw the expected type with \"oops\", but it threw another type",
          [=]() { expect(number).toThrow(std::runtime_error("oops")); });
    fails("toThrow exception, nothing", "to throw the expected type with \"oops\", but it did not throw",
          [=]() { expect(nothing).toThrow(std::runtime_error("oops")); });
    fails("not toThrow exception, same", "not to throw the expected type with \"oops\", but it did",
          [=]() { expect(error).nevermore().toThrow(std::runtime_error("oops")); });
    passes("not toThrow exception, other text",
           [=]() { expect(error).nevermore().toThrow(std::runtime_error("other")); });
    passes("not toThrow exception, other type",
           [=]() { expect(logic).nevermore().toThrow(std::runtime_error("oops")); });
}

void to_throw_matcher() {
    const auto is_logic_error = [](const std::exception& ex) {
        return dynamic_cast<const std::logic_error*>(&ex) != nullptr
            ? std::nullopt
            : std::optional<std::string>("it is not a logic_error");
    };
    const auto logic = []() { throw std::logic_error("oops"); };
    const auto runtime = []() { throw std::runtime_error("oops"); };
    const auto number = []() { throw 1; };
    const auto nothing = []() {};

    passes("toThrow matcher, match", [=]() { expect(logic).toThrow(is_logic_error); });
    fails("toThrow matcher, mismatch", "to throw a matching exception, but it is not a logic_error",
          [=]() { expect(runtime).toThrow(is_logic_error); });
    fails("toThrow matcher, number",
          "to throw a matching exception, but it threw something that is not a std::exception",
          [=]() { expect(number).toThrow(is_logic_error); });
    fails("toThrow matcher, nothing", "to throw a matching exception, but it did not throw",
          [=]() { expect(nothing).toThrow(is_logic_error); });
    fails("not toThrow matcher, match", "not to throw a matching exception, but it did",
          [=]() { expect(logic).nevermore().toThrow(is_logic_error); });
    passes("not toThrow matcher, mismatch", [=]() { expect(runtime).nevermore().toThrow(is_logic_error); });
    passes("not toThrow matcher, nothing", [=]() { expect(nothing).nevermore().toThrow(is_logic_error); });
}

void stored_values() {
    passes("expectation kept in a variable", []() {
        auto expectation = expect(std::string("a text that is too long to be stored inside the string"));
        expectation.toEqual("a text that is too long to be stored inside the string");
        expectation.nevermore().toEqual("other");
        expectation.toEqual("a text that is too long to be stored inside the string");
    });
    passes("nevermore() twice", []() { expect(4).nevermore().nevermore().toEqual(4); });
    passes("value that cannot be copied", []() {
        expect(MoveOnly(1)).toBe([](const MoveOnly& item) {
            return item.value == 1 ? std::nullopt : std::optional<std::string>("to be 1");
        });
    });
}
}   // namespace

int main() {
    to_be();
    to_be_true_and_false();
    to_be_null();
    to_equal();
    to_throw();
    to_throw_text();
    to_throw_type();
    to_throw_type_and_text();
    to_throw_matcher();
    stored_values();
    return finish();
}
