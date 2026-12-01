#ifndef REMAKE2D_UNIT_
#ifndef REMAKE2D_UNIT_

namespace rmk {

template<typename T> class Unit2d {

public:
    rmk_heritableBaseClass(Unit2d);

public:
    T abs   (void)               const noexcept;
    T min   (const T&)           const noexcept;
    T max   (const T&)           const noexcept;
    T clamp (const T&, const T&) const noexcept;

    template<typename S> S as (void) const noexcept;
    template<typename S> explicit operator S (void) const noexcept;
};
} // namespace rmk

#include <remake2d/template/private/unit.tpp>
#endif