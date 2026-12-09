#ifndef REMAKE2D_MATH_
#define REMAKE2D_MATH_

#include <remake2d/all/types.hpp>
#include <remake2d/clock.hpp>

#include <cmath>

namespace rmk {

inline constexpr fmax pi = 3.14159265358979;


Color& operator+=(Color&, const Color&) noexcept;
Color& operator-=(Color&, const Color&) noexcept;
Color& operator%=(Color&, const Color&) noexcept;

Color operator+(const Color&, const Color&) noexcept;
Color operator-(const Color&, const Color&) noexcept;
Color operator%(const Color&, const Color&) noexcept;

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator+(const LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator-(const LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator/(const LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator*(const LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator%(const LeftType&, const RightType&) noexcept;

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator+=(LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator-=(LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator/=(LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator*=(LeftType&, const RightType&) noexcept;
template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator%=(LeftType&, const RightType&) noexcept;


Area& operator+=(Area&, const Area&) noexcept;
Area& operator-=(Area&, const Area&) noexcept;
Area& operator/=(Area&, const Area&) noexcept;
Area& operator*=(Area&, const Area&) noexcept;
Area& operator%=(Area&, const Area&) noexcept;

Area operator+(const Area&, const Area&) noexcept;
Area operator-(const Area&, const Area&) noexcept;
Area operator/(const Area&, const Area&) noexcept;
Area operator*(const Area&, const Area&) noexcept;
Area operator%(const Area&, const Area&) noexcept;


bool operator==(const Date&, const Date&) noexcept;
bool operator!=(const Date&, const Date&) noexcept;
bool operator<(const Date&, const Date&) noexcept;
bool operator>(const Date&, const Date&)  noexcept;
bool operator<=(const Date&, const Date&) noexcept;
bool operator>=(const Date&, const Date&) noexcept;


bool operator==(const Clock&, const Clock&) noexcept;
bool operator!=(const Clock&, const Clock&) noexcept;
bool operator<(const Clock&, const Clock&) noexcept;
bool operator>(const Clock&, const Clock&)  noexcept;
bool operator<=(const Clock&, const Clock&) noexcept;
bool operator>=(const Clock&, const Clock&) noexcept;

} //namespace rmk

#include <remake2d/template/math.tpp>
#endif