# Concept

Constraining a template to only accept certain types avoids a lot of obscure compilation errors; concepts are the C++20 
tool that makes this clean.

---

## Overview

**RE:MAKE 2D** defines its own concepts to restrict its templates to the expected types: shapes, textures, physics bodies,
actors, signals, savable types, and base value types. This lives in the header **"remake2d/concept.hpp"**, relying on `std::derived_from`
and `std::same_as`/`std::is_arithmetic_v`.

---

## Inheritance concepts

Most concepts here simply check that a type derives from a given base class:

```cpp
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
```

- `IsShape`      : constrains a type to inherit from `Geometry`.
- `IsTexture`    : constrains a type to inherit from `TextureBase`.
- `IsPhysic`     : constrains a type to inherit from `PhysicBody`.
- `IsSignal`     : constrains a type to inherit from `SignalBase`.
- `IsTracker`    : constrains a type to inherit from `TrackerBaseID`.
- `IsActor`      : constrains a type to implement `Actor`.
- `IsError`      : constrains a type to implement `Actor`.
- `Is2DUnit`     : constrains a type to implement `Unit2d`.
- `IsSavable`    : constrains a type to implement `Savable`.
- `IsTrackable`  : constrains a type to implement `Trackable`.
- `IsPrintable`  : constrains a type to implement `Printable`.
- `IsFollowable` : constrains a type to implement `Followable`.



These show up throughout the engine whenever a function or class needs to stay generic while still rejecting arbitrary types:

```cpp
// collision test between two shapes
template<IsShape T> bool intersect(T a, T b) {
    return a.hasIntersected(b);
}
```

---

## Convertion concept

- `IsString`      : it can be read as a `std::string_view`
- `IsBasicString` : it's a string, but not already an `ssv`

- `IsContainer<Data, C>`      : `C` is a span like view of `Data`
- `IsBasicContainer<Data, C>` : it's a container, but not already a `sav<Data>`

Target a specific type category that does not share a common base class:

```cpp
template<IsString T> sendMessage (const T& str) {
    std::cout << "message : " << str << std::endl;
}
```

---

## `IsBasicType`

`IsBasicType` gathers every base value type of the engine, plus any arithmetic type (`int`, `float`, etc.):
This concept is what lets any base value stream directly into a `Text` with `<<`, without overloading the operator for each type one by one:

```cpp
template<IsBasicType T> T add(T a, T b) {
    return a + b;
}
```

!!! info
    `IsBasicType` accepts any arithmetic type. This means custom numeric aliases such as `rmk::i32` or `rmk::f32` also satisfy the concept.

---

## `IsRelatedTo`

`IsRelatedTo` check if first type maybe converse to a pointer of second type .

```cpp
if constexpr (IsRelatedTo<Base, Player>) {
    static_cast<Base*>(player)->doSomething();
}
```

---

[:octicons-arrow-left-24: Previous chapter](stream.md){ .md-button }
[Next chapter :octicons-arrow-right-24:](utility.md){ .md-button .md-button--primary }