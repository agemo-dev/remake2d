#ifndef REMAKE2D_STRING_TPP_
#define REMAKE2D_STRING_TPP_

namespace rmk {

template<IsBasicString T> SmartStringView::SmartStringView(T&& string) {
    if constexpr (std::is_lvalue_reference_v<T&&>) {
        m_data = std::string_view(string);
    } else {
        m_data = std::string(std::forward<T>(string));
    }
}

} // namespace rmk
#endif