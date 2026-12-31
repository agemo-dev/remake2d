#ifndef REMAKE2D_UNIT_TPP_
#define REMAKE2D_UNIT_TPP_

#include <cmath>
#include <algorithm>
#include <type_traits>

namespace rmk {

template<typename T> T Unit2d<T>::min (const T& mn) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    auto [minA  ,   minB] = mn;
    return T( std::min(first, minA) , std::min(second, minB) );
}

template<typename T> T Unit2d<T>::max (const T& mx) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    auto [maxA  ,   maxB] = mx;
    return T( std::max(first, maxA) , std::max(second, maxB) );
}

template<typename T> T Unit2d<T>::clamp (const T& mn, const T& mx) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    auto [minA  ,   minB] = mn;
    auto [maxA  ,   maxB] = mx;
    return T( std::clamp(first, minA, maxA) , std::clamp(second, minB, maxB) );
}

template<typename T> T Unit2d<T>::abs (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    // already positive : std::abs is ambiguous on unsigned types
    if constexpr (std::is_unsigned_v<decltype(first)>) {
        return T( first , second );
    } else {
        return T( std::abs(first) , std::abs(second) );
    }
}

template<typename T> T Unit2d<T>::ceil (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    return T( (decltype(first))std::ceil(first) , (decltype(second))std::ceil(second) );
}

template<typename T> T Unit2d<T>::floor (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    return T( (decltype(first))std::floor(first) , (decltype(second))std::floor(second) );
}

template<typename T> T Unit2d<T>::round (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    return T( (decltype(first))std::round(first) , (decltype(second))std::round(second) );
}

template<typename T> T Unit2d<T>::swap (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    return T( second , first );
}

template<typename T> T Unit2d<T>::sign (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    return T( (decltype(first))(first < 0 ? -1 : 1) , (decltype(second))(second < 0 ? -1 : 1) );
}

template<typename T> template<typename S> S Unit2d<T>::as (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    [[maybe_unused]] auto [a , b] = S{};
    return S( (decltype(a))first , (decltype(b))second );
}

template<typename T> template<typename S> Unit2d<T>:: operator S (void) const noexcept {
    return as<S>();
}

} // namespace rmk
#endif