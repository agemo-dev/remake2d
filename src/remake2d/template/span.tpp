#ifndef REMAKE2D_SPAN_TPP_
#define REMAKE2D_SPAN_TPP_

namespace rmk {

template<typename Data>
SmartArrayView<Data>::SmartArrayView(std::initializer_list<Data> items) {
    if (items.size() <= SBO_SIZE) {
        this->m_data = IVector<MutType, SBO_SIZE>(items.begin(), items.end());
    } else {
        this->m_data = std::vector<MutType>(items.begin(), items.end());
    }
}

template<typename Data>
template<typename T> requires IsBasicContainer<Data, T>
SmartArrayView<Data>::SmartArrayView(T&& items) {
    if constexpr (std::is_lvalue_reference_v<T&&>) {
        this->m_data = std::span<ConstType>(items);
    } else {
        if (items.size() <= SBO_SIZE) {
            this->m_data = IVector<MutType, SBO_SIZE>(items.begin(), items.end());
        } else {
            this->m_data = std::vector<MutType>(items.begin(), items.end());
        }
    }
}

template<typename Data>
std::vector<typename SmartArrayView<Data>::MutType> SmartArrayView<Data>::vector (void) const {
    auto tmp = this->view();
    return std::vector<MutType>(tmp.begin(), tmp.end());
}

} // namespace rmk
#endif