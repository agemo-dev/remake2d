#ifndef REMAKE2D_SPAN_TPP_
#define REMAKE2D_SPAN_TPP_

namespace rmk {

template<typename Data>
SmartArrayView<Data>::SmartArrayView(std::initializer_list<Data> list) {
    if (list.size() <= SBO_SIZE) {
        this->m_data = IVector<MutType, SBO_SIZE>(list.begin(), list.end());
    } else {
        this->m_data = std::vector<MutType>(list.begin(), list.end());
    }
}

template<typename Data>
template<typename T> requires IsBasicContainer<Data, T>
SmartArrayView<Data>::SmartArrayView(T&& list) {
    if constexpr (std::is_lvalue_reference_v<T&&>) {
        this->m_data = std::span<ConstType>(list);
    } else {
        if (list.size() <= SBO_SIZE) {
            this->m_data = IVector<MutType, SBO_SIZE>(list.begin(), list.end());
        } else {
            this->m_data = std::vector<MutType>(list.begin(), list.end());
        }
    }
}

template<typename Data>
std::vector<typename SmartArrayView<Data>::MutType> SmartArrayView<Data>::vector (void) const noexcept {
    auto tmp = this->view();
    return std::vector<MutType>(tmp.begin(), tmp.end());
}

} // namespace rmk
#endif