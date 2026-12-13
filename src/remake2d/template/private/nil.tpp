#ifndef REMAKE2D_NIL_TPP_
#define REMAKE2D_NIL_TPP_

namespace rmk {

template<typename T>
constexpr Nil::operator T(void) const noexcept {
    return T();
}

constexpr bool Nil::operator==(const Nil&) const noexcept {
    return true;
}

template<typename T>
constexpr bool Nil::operator==(const T& other) const noexcept {
    return other == T();
}

} //namespace rmk

#endif