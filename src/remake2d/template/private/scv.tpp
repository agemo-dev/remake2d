#ifndef REMAKE2D_SCV_TPP_
#define REMAKE2D_SCV_TPP_

namespace rmk {

template<typename DataType, typename ViewType, typename... OwnerTypes>
ViewType SmartContainerView<DataType, ViewType, OwnerTypes...>::view (void) const noexcept {
    return std::visit([](const auto& data) -> ViewType {
        return data;
    }, m_data);
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
const DataType *SmartContainerView<DataType, ViewType, OwnerTypes...>::data (void) const noexcept {
    return view().data();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
usize SmartContainerView<DataType, ViewType, OwnerTypes...>::size (void) const noexcept {
    return view().size();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
bool SmartContainerView<DataType, ViewType, OwnerTypes...>::empty (void) const noexcept {
    return view().empty();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
bool SmartContainerView<DataType, ViewType, OwnerTypes...>::acquired (void) const noexcept {
    return !std::holds_alternative<ViewType>(m_data);
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::begin(void) const noexcept {
    return view().begin();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::end(void) const noexcept {
    return view().end();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::const_iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::cbegin(void) const noexcept {
    return view().cbegin();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::const_iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::cend(void) const noexcept {
    return view().cend();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::reverse_iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::rbegin(void) const noexcept {
    return view().rbegin();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::reverse_iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::rend(void) const noexcept {
    return view().rend();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::const_reverse_iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::crbegin(void) const noexcept {
    return view().crbegin();
}

template<typename DataType, typename ViewType, typename... OwnerTypes>
typename SmartContainerView<DataType, ViewType, OwnerTypes...>::const_reverse_iterator
SmartContainerView<DataType, ViewType, OwnerTypes...>::crend(void) const noexcept {
    return view().crend();
}

} // namespace rmk
#endif