#ifndef REMAKE2D_STRING_
#define REMAKE2D_STRING_

#include <remake2d/concept.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/private/struct.hpp>

#include <string>
#include <variant>
#include <type_traits>

namespace rmk {

class SmartStringView {

public:
    using const_iterator         = std::string_view::const_iterator;
    using iterator               = const_iterator;
    using const_reverse_iterator = std::string_view::const_reverse_iterator;
    using reverse_iterator       = const_reverse_iterator;

private:
    std::variant<std::string, std::string_view> m_data;

public:
    rmk_baseClass(SmartStringView);

public:
    template<IsBasicString T> SmartStringView(T&&);

public:
    const char *data      (void) const noexcept;
    std::string string    (void) const noexcept;
    std::string_view view (void) const noexcept;

public:
    usize size    (void) const noexcept;
    bool empty    (void) const noexcept;
    bool acquired (void) const noexcept;

public:
    auto operator<=>(const SmartStringView& other) const noexcept {
        return view() <=> other.view();
    }

    operator std::string_view (void) const noexcept { return view(); }

public:
    iterator               begin   (void) const noexcept;
    iterator               end     (void) const noexcept;
    const_iterator         cbegin  (void) const noexcept;
    const_iterator         cend    (void) const noexcept;
    reverse_iterator       rbegin  (void) const noexcept;
    reverse_iterator       rend    (void) const noexcept;
    const_reverse_iterator crbegin (void) const noexcept;
    const_reverse_iterator crend   (void) const noexcept;

public:
    ~SmartStringView (void) = default;
};

using ssv    = SmartStringView;
using String = std::string;

} // namespace rmk

#include <remake2d/template/string.tpp>

#endif