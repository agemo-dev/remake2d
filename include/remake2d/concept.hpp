#ifndef REMAKE2D_CONCEPT_
#define REMAKE2D_CONCEPT_

#include <concepts>
#include <remake2d/tracker.hpp>

namespace rmk {

template<typename G>
concept IsShape = std::derived_from<G, class Geometry>;

template<typename T>
concept IsTexture = std::derived_from<T, class TextureBase>;

template<typename P>
concept IsPhysic = std::derived_from<P, class PhysicBody>;

template<typename A>
concept IsActor  = std::derived_from<A, class Actor>;

template<typename S>
concept IsSignal = std::derived_from<S, class SignalBase>;

template<typename S>
concept IsSavable = std::derived_from<S, class Savable>;

template<typename T>
concept IsPrintable = std::derived_from<T, class Printable>;

template<typename F>
concept IsFollowable = std::derived_from<F, class Followable>;

template<typename T>
concept IsBasicType = std::same_as<std::remove_cvref_t<T>, struct Vec2d>          ||
                      std::same_as<std::remove_cvref_t<T>, struct Fact2d>         ||
                      std::same_as<std::remove_cvref_t<T>, struct Grid2d>         ||
                      std::same_as<std::remove_cvref_t<T>, struct Dim2d>          ||
                      std::same_as<std::remove_cvref_t<T>, struct Area>           ||
                      std::same_as<std::remove_cvref_t<T>, struct Triangulation>  ||
                      std::same_as<std::remove_cvref_t<T>, struct Color>          ||
                      std::same_as<std::remove_cvref_t<T>, struct HSL>            ||
                      std::is_arithmetic_v<T>;

template<typename S>
concept IsBasicString = std::same_as<std::remove_cvref_t<S>, std::string>      ||
                        std::same_as<std::remove_cvref_t<S>, std::string_view> || (
                        std::convertible_to<std::remove_cvref_t<S>, std::string_view> &&
                       !std::same_as<std::remove_cvref_t<S>, class SmartStringView>);

template<typename S>
concept IsString = std::same_as<std::remove_cvref_t<S>, std::string>      ||
                   std::same_as<std::remove_cvref_t<S>, std::string_view> ||
                   std::convertible_to<std::remove_cvref_t<S>, std::string_view>;

} // namespace rmk
#endif