#include <remake2d/string.hpp>

namespace rmk {

const char *SmartStringView::data (void) const noexcept {
    return view().data();
}

std::string SmartStringView::string (void) const noexcept {
    return std::string(view());
}

std::string_view SmartStringView::view (void) const noexcept {
    return std::visit([](const auto& string) -> std::string_view {
        return string;
    }, m_data);
}

usize SmartStringView::size (void) const noexcept {
    return view().size();
}

bool SmartStringView::empty (void) const noexcept {
    return view().empty();
}

bool SmartStringView::acquired (void) const noexcept {
    return std::holds_alternative<std::string>(m_data);
}

SmartStringView::iterator SmartStringView::begin(void) const noexcept {
    return view().begin();
}

SmartStringView::iterator SmartStringView::end(void) const noexcept {
    return view().end();
}

SmartStringView::const_iterator SmartStringView::cbegin(void) const noexcept {
    return view().cbegin();
}

SmartStringView::const_iterator SmartStringView::cend(void) const noexcept {
    return view().cend();
}

SmartStringView::reverse_iterator SmartStringView::rbegin(void) const noexcept {
    return view().rbegin();
}

SmartStringView::reverse_iterator SmartStringView::rend(void) const noexcept {
    return view().rend();
}

SmartStringView::const_reverse_iterator SmartStringView::crbegin(void) const noexcept {
    return view().crbegin();
}

SmartStringView::const_reverse_iterator SmartStringView::crend(void) const noexcept {
    return view().crend();
}

} // namespace rmk