#ifndef REMAKE2D_UNIT_TPP_
#define REMAKE2D_UNIT_TPP_

#include <algorithm>

namespace rmk {

template<typename T> T Unit2d<T>::abs (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    return T( std::abs(first) , std::abs(second) );
}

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

template<typename T, typename S> S Unit2d<T>::as (void) const noexcept {
    auto [first , second] = *static_cast<const T*>(this);
    return S( first , second );
}

template<typename T, typename S> Unit2d<T>:: operator S (void) const noexcept {
    return as<S>();
}

} // namespace rmk
#endif