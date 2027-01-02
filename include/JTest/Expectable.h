#ifndef JTEST__EXPECTABLE_H__
#define JTEST__EXPECTABLE_H__
namespace JTest {
    template<typename T>
    class Expectable;
}
#include <exception>
#include <functional>
#include <optional>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <JTest/FailedExpectation.h>

namespace JTest {
    // Holds the actual value of an expectation. Each matcher throws FailedExpectation if it is not met.
    //
    // Every matcher works out whether the value matches, and passes that to verify(). Only verify() knows about
    // nevermore().
    template<typename T>
    class Expectable {
        public:
            explicit Expectable(T actual, bool is_inverted = false)
            : actual_(std::move(actual))
            , is_inverted_(is_inverted) {}

            const T& actual() const {
                return actual_;
            }

            bool isInverted() const {
                return is_inverted_;
            }

            // Inverts the next matcher.
            // Other possible names since Expectable<T> not() is not an option
            // Wanted, but can't have: expect(2+2).not().toBe(5);
            // expect(2+2).absolutelyNot().toBe(5);
            // expect(2+2).definitelyNot().toBe(5);
            // expect(2+2).isNot().toBe(5);
            // expect(2+2).isNotGoing().toBe(5);
            // expect(2+2).nay().toBe(5);
            // expect(2+2).neer().toBe(5);
            // expect(2+2).neither().toBe(5);
            // expect(2+2).never().toBe(5);
            // expect(2+2).nevermore().toBe(5);
            // expect(2+2).nix().toBe(5);
            // expect(2+2).no().toBe(5);
            // expect(2+2).notAtAll().toBe(5);
            // expect(2+2).notByAnyMeans().toBe(5);
            // expect(2+2).surelyNot().toBe(5);
            Expectable<T> nevermore() const& {
                return Expectable(actual_, !is_inverted_);
            }

            Expectable<T> nevermore() && {
                return Expectable(std::move(actual_), !is_inverted_);
            }

            // The matcher returns nothing if the value matches, and otherwise the reason it does not.
            void toBe(const std::function<std::optional<std::string>(const T&)>& matcher) {
                const std::optional<std::string> mismatch = matcher(actual_);
                verify(!mismatch.has_value(), [&]() {
                    return (mismatch.has_value() ? *mismatch : "to match") + with_actual();
                });
            }

            template<typename T2 = T>
            typename std::enable_if<std::is_convertible<T2, bool>::value, void>::type
            toBeFalse() {
                verify(!static_cast<bool>(actual_), [&]() { return "to be false" + with_actual(); });
            }

            template<typename T2 = T>
            typename std::enable_if<std::is_pointer<T2>::value, void>::type
            toBeNull() {
                verify(actual_ == nullptr, []() { return std::string("to be null"); });
            }

            template<typename T2 = T>
            typename std::enable_if<std::is_convertible<T2, bool>::value, void>::type
            toBeTrue() {
                verify(static_cast<bool>(actual_), [&]() { return "to be true" + with_actual(); });
            }

            template<typename T2 = T>
            typename std::enable_if<decltype(std::declval<std::equal_to <>>()(std::declval<T2>(), std::declval<T2>()), void(), std::true_type())::type::value, void>::type
            toEqual(const T& value) {
                verify(actual_ == value, [&]() {
                    std::ostringstream os;
                    os << "to equal with expected = " << value << ", and actual = " << actual_;
                    return os.str();
                });
            }

            // Expects the value to throw anything when it is called.
            void toThrow() {
                verify_throws("to throw", nullptr);
            }

            // Expects any std::exception with this what().
            void toThrow(const std::string& what) {
                verify_throws("to throw \"" + what + "\"", [&what](const std::exception& actual) {
                    return what == actual.what()
                        ? std::nullopt
                        : std::optional<std::string>("it threw \"" + std::string(actual.what()) + "\"");
                });
            }

            void toThrow(const char* what) {
                toThrow(std::string(what));
            }

            // Expects an exception that the matcher accepts. The matcher returns nothing if the exception matches, and
            // otherwise the reason it does not.
            void toThrow(const std::function<std::optional<std::string>(const std::exception&)>& matcher) {
                verify_throws("to throw a matching exception", matcher);
            }

            // Expects this type or one derived from it, as in a catch block. It does not have to be a std::exception.
            template<typename E>
            void toThrow() {
                verify_throws_type<E>(nullptr);
            }

            // Expects this type or one derived from it, with this what().
            template<typename E>
            void toThrow(const std::string& what) {
                static_assert(std::is_base_of<std::exception, E>::value,
                              "Only types derived from std::exception have a message");
                verify_throws_type<E>(&what);
            }

            template<typename E>
            void toThrow(const char* what) {
                toThrow<E>(std::string(what));
            }

            // Expects the type of this exception or one derived from it, with the same what(). The type is the one the
            // compiler sees, so a reference to std::exception accepts every exception with that what().
            template<typename E>
            typename std::enable_if<std::is_base_of<std::exception, E>::value, void>::type
            toThrow(const E& expected) {
                toThrow<E>(std::string(expected.what()));
            }

        private:
            T actual_;
            bool is_inverted_;

            // Throws if the expectation is not met. make_message describes the expectation without "not", and is only
            // called when it is needed.
            template<typename MakeMessage>
            void verify(bool matches, const MakeMessage& make_message) {
                if (matches == is_inverted_) {
                    throw FailedExpectation((is_inverted_ ? "not " : "") + make_message());
                }
            }

            void call() {
                static_assert(std::is_invocable<T&>::value, "toThrow needs something that can be called without arguments");
                std::invoke(actual_);
            }

            // Calls the value and checks what it throws. Without a matcher, anything it throws is accepted.
            void verify_throws(const std::string& expectation,
                               const std::function<std::optional<std::string>(const std::exception&)>& matcher) {
                std::optional<std::string> mismatch;
                try {
                    call();
                    mismatch = "it did not throw";
                } catch (const std::exception& actual) {
                    if (matcher) {
                        mismatch = matcher(actual);
                    }
                } catch (...) {
                    if (matcher) {
                        mismatch = "it threw something that is not a std::exception";
                    }
                }
                verify_no_mismatch(expectation, mismatch);
            }

            // Calls the value and checks the type of what it throws, and its what() unless that is null.
            template<typename E>
            void verify_throws_type(const std::string* what) {
                std::optional<std::string> mismatch;
                try {
                    call();
                    mismatch = "it did not throw";
                } catch (const E& actual) {
                    if constexpr (std::is_base_of<std::exception, E>::value) {
                        if (what != nullptr && *what != actual.what()) {
                            mismatch = "it threw \"" + std::string(actual.what()) + "\"";
                        }
                    }
                } catch (...) {
                    mismatch = describe_other_type();
                }
                verify_no_mismatch(
                    "to throw the expected type" + (what != nullptr ? " with \"" + *what + "\"" : std::string()), mismatch);
            }

            // Only call this while handling an exception.
            static std::string describe_other_type() {
                try {
                    throw;
                } catch (const std::exception& actual) {
                    return "it threw another type with \"" + std::string(actual.what()) + "\"";
                } catch (...) {
                    return "it threw another type";
                }
            }

            void verify_no_mismatch(const std::string& expectation, const std::optional<std::string>& mismatch) {
                verify(!mismatch.has_value(), [&]() {
                    return expectation + (mismatch.has_value() ? ", but " + *mismatch : ", but it did");
                });
            }

            std::string with_actual() const {
                std::ostringstream os;
                os << " with actual = " << actual_;
                return os.str();
            }
    };
}
#endif
