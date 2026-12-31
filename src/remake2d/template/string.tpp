#ifndef REMAKE2D_STRING_TPP_
#define REMAKE2D_STRING_TPP_

namespace rmk {

template<IsBasicString T> SmartStringView::SmartStringView(T&& str) {
    if constexpr (std::is_lvalue_reference_v<T&&>) {
        m_data = std::string_view(str);
    } else {
        m_data = std::string(std::forward<T>(str));
    }
}

} // namespace rmk
#endif