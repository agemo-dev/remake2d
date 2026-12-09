#ifndef REMAKE2D_MATH_TPP_
#define REMAKE2D_MATH_TPP_

namespace rmk {

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator+(const LeftType& left, const RightType& right) noexcept {
    if constexpr (Is2DUnit<LeftType> && std::is_arithmetic_v<RightType>) {
        auto [a, b] = left;
        return LeftType { static_cast<decltype(a)>(a + right), static_cast<decltype(b)>(b + right) };
    } else if constexpr (std::is_arithmetic_v<LeftType> && Is2DUnit<RightType>) {
        auto [c, d] = right;
        return RightType { static_cast<decltype(c)>(left + c), static_cast<decltype(d)>(left + d) };
    } else {
        auto [a, b] = left;
        auto [c, d] = right;
        return LeftType { static_cast<decltype(a)>(a + c), static_cast<decltype(b)>(b + d) };
    }
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator-(const LeftType& left, const RightType& right) noexcept {
    if constexpr (Is2DUnit<LeftType> && std::is_arithmetic_v<RightType>) {
        auto [a, b] = left;
        return LeftType { static_cast<decltype(a)>(a - right), static_cast<decltype(b)>(b - right) };
    } else if constexpr (std::is_arithmetic_v<LeftType> && Is2DUnit<RightType>) {
        auto [c, d] = right;
        return RightType { static_cast<decltype(c)>(left - c), static_cast<decltype(d)>(left - d) };
    } else {
        auto [a, b] = left;
        auto [c, d] = right;
        return LeftType { static_cast<decltype(a)>(a - c), static_cast<decltype(b)>(b - d) };
    }
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator/(const LeftType& left, const RightType& right) noexcept {
    if constexpr (Is2DUnit<LeftType> && std::is_arithmetic_v<RightType>) {
        auto [a, b] = left;
        return LeftType { static_cast<decltype(a)>(a / right), static_cast<decltype(b)>(b / right) };
    } else if constexpr (std::is_arithmetic_v<LeftType> && Is2DUnit<RightType>) {
        auto [c, d] = right;
        return RightType { static_cast<decltype(c)>(left / c), static_cast<decltype(d)>(left / d) };
    } else {
        auto [a, b] = left;
        auto [c, d] = right;
        return LeftType { static_cast<decltype(a)>(a / c), static_cast<decltype(b)>(b / d) };
    }
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator*(const LeftType& left, const RightType& right) noexcept {
    if constexpr (Is2DUnit<LeftType> && std::is_arithmetic_v<RightType>) {
        auto [a, b] = left;
        return LeftType { static_cast<decltype(a)>(a * right), static_cast<decltype(b)>(b * right) };
    } else if constexpr (std::is_arithmetic_v<LeftType> && Is2DUnit<RightType>) {
        auto [c, d] = right;
        return RightType { static_cast<decltype(c)>(left * c), static_cast<decltype(d)>(left * d) };
    } else {
        auto [a, b] = left;
        auto [c, d] = right;
        return LeftType { static_cast<decltype(a)>(a * c), static_cast<decltype(b)>(b * d) };
    }
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> || Is2DUnit<RightType> constexpr auto operator%(const LeftType& left, const RightType& right) noexcept {
    if constexpr (Is2DUnit<LeftType> && std::is_arithmetic_v<RightType>) {
        auto [a, b] = left;

        if constexpr (std::is_floating_point_v<decltype(a)> || std::is_floating_point_v<decltype(b)> || std::is_floating_point_v<RightType>) {
            return LeftType { static_cast<decltype(a)>(std::fmod(a, right)), static_cast<decltype(b)>(std::fmod(b, right)) };
        } else {
            return LeftType { static_cast<decltype(a)>(a % right), static_cast<decltype(b)>(b % right) };
        }

    } else if constexpr (std::is_arithmetic_v<LeftType> && Is2DUnit<RightType>) {
        auto [c, d] = right;

        if constexpr (std::is_floating_point_v<decltype(c)> || std::is_floating_point_v<decltype(d)> || std::is_floating_point_v<LeftType>) {
            return RightType { static_cast<decltype(c)>(std::fmod(left, c)), static_cast<decltype(d)>(std::fmod(left, d)) };
        } else {
            return RightType { static_cast<decltype(c)>(left % c), static_cast<decltype(d)>(left % d) };
        }

    } else {
        auto [a, b] = left;
        auto [c, d] = right;

        if constexpr (std::is_floating_point_v<decltype(a)> || std::is_floating_point_v<decltype(b)> || std::is_floating_point_v<decltype(c)> || std::is_floating_point_v<decltype(d)>) {
            return LeftType { static_cast<decltype(a)>(std::fmod(a, c)), static_cast<decltype(b)>(std::fmod(b, d)) };
        } else {
            return LeftType { static_cast<decltype(a)>(a % c), static_cast<decltype(b)>(b % d) };
        }
    }
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator+=(LeftType& left, const RightType& right) noexcept {
    return left = operator+<LeftType, RightType>(left, right);
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator-=(LeftType& left, const RightType& right) noexcept {
    return left = operator-<LeftType, RightType>(left, right);
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator/=(LeftType& left, const RightType& right) noexcept {
    return left = operator/<LeftType, RightType>(left, right);
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator*=(LeftType& left, const RightType& right) noexcept {
    return left = operator*<LeftType, RightType>(left, right);
}

template <typename LeftType, typename RightType> requires Is2DUnit<LeftType> constexpr LeftType& operator%=(LeftType& left, const RightType& right) noexcept {
    return left = operator%<LeftType, RightType>(left, right);
}

} // namespace rmk
#endif