#ifndef REMAKE2D_NIL_
#define REMAKE2D_NIL_

namespace rmk {

class Nil {
public:
    template<typename T> inline constexpr operator T(void) const noexcept;

public:
    inline constexpr bool operator==(const Nil&) const noexcept;
    template<typename T> inline constexpr bool operator==(const T&) const noexcept;
};

inline constexpr Nil nil;

} // namespace rmk

#include <remake2d/template/private/nil.tpp>
#endif