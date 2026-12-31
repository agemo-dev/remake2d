#ifndef REMAKE2D_STRING_
#define REMAKE2D_STRING_

#include <remake2d/concept.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/private/scv.hpp>
#include <remake2d/private/struct.hpp>

#include <string>
#include <variant>
#include <type_traits>

namespace rmk {

class SmartStringView : public SmartContainerView<char, std::string_view, std::string> {

public:
    rmk_baseClass(SmartStringView);

public:
    template<IsBasicString T> SmartStringView(T&&);

public:
    std::string string (void) const;

public:
    bool operator==(const SmartStringView& other) const noexcept {
        return view() == other.view();
    }
    auto operator<=>(const SmartStringView& other) const noexcept {
        return view() <=> other.view();
    }

public:
    ~SmartStringView (void) = default;
};

using ssv    = SmartStringView;
using String = std::string;

} // namespace rmk

#include <remake2d/template/string.tpp>

#endif