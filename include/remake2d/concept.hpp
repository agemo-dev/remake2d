#ifndef REMAKE2D_CONCEPT_
#define REMAKE2D_CONCEPT_

#include <span>
#include <concepts>
#include <exception>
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

template<typename E>
concept IsBasicError = std::derived_from<E, std::exception>;

template<typename E>
concept IsError = std::derived_from<E, class Error>;

template<typename U>
concept Is2DUnit = requires {
    requires sizeof(U) > 1;
    typename U::_rmk_unit2d_id_;
};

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
concept IsString = std::same_as<std::remove_cvref_t<S>, std::string_view> ||
                   std::convertible_to<std::remove_cvref_t<S>, std::string_view> ||
                   std::constructible_from<std::string_view, std::remove_cvref_t<S>&>;

template<typename S>
concept IsBasicString = IsString<S> && !std::same_as<std::remove_cvref_t<S>, class SmartStringView>;

template<typename T> class SmartArrayView;

template<typename Data, typename C>
concept IsContainer = std::same_as<std::remove_cvref_t<C>, std::span<Data>> ||
                      std::convertible_to<std::remove_cvref_t<C>, std::span<Data>> ||
                      std::constructible_from<std::span<Data>, std::remove_cvref_t<C>&>;

template<typename Data, typename C>
concept IsBasicContainer = IsContainer<Data, C> && !std::same_as<std::remove_cvref_t<C>, SmartArrayView<Data>>;

} // namespace rmk
#endif