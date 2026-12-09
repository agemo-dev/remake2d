#ifndef REMAKE2D_UNIT_
#define REMAKE2D_UNIT_

#include <remake2d/concept.hpp>
#include <remake2d/private/struct.hpp>

namespace rmk {

template<typename T> class Unit2d {

public:
    using _rmk_unit2d_id_ = void;

protected:
    rmk_baseClass(Unit2d);

public:
    T min   (const T&)           const noexcept;
    T max   (const T&)           const noexcept;
    T clamp (const T&, const T&) const noexcept;

public:
    T abs   (void) const noexcept;
    T swap  (void) const noexcept;
    T sign  (void) const noexcept;

public:
    T ceil  (void) const noexcept;
    T floor (void) const noexcept;
    T round (void) const noexcept;

public:
    template<typename S> S as (void) const noexcept;
    template<typename S> explicit operator S (void) const noexcept;
    constexpr auto operator<=>(const Unit2d&) const noexcept = default;

protected:
    ~Unit2d (void) = default;
};
} // namespace rmk

#include <remake2d/template/private/unit.tpp>
#endif