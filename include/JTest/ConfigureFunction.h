#ifndef JTEST__CONFIGUREFUNCTION_H__
#define JTEST__CONFIGUREFUNCTION_H__
#include <functional>
#include <optional>
namespace JTest {
    typedef std::function<void()> configure_fn;
    typedef std::optional<configure_fn> maybe_configure_fn;
    // Returns a hook that runs first and then second. For before-hooks the parent comes first, for after-hooks the
    // child does.
    maybe_configure_fn combine(maybe_configure_fn first, maybe_configure_fn second);
}
#endif
