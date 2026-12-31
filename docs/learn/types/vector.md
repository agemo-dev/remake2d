# Vector

---

## Overview

**Vectors**, **dimensions**, **factors** and **grids** are four closely related types, each holding two numeric members,
but each carrying a distinct meaning depending on what they represent: a position, a size, a scaling factor, or a grid coordinate.

---

## Vector

`Vec2d` represents a **position** in space. It holds two `f32` members:

- `f32 x` : coordinate on the X axis
- `f32 y` : coordinate on the Y axis

```cpp
constexpr Vec2d(void);
constexpr Vec2d(f32 XY);
constexpr Vec2d(f32 X, f32 Y);
```

---

## Dimension

`Dim2d` represents a **size**, holding two `f32` members:

- `f32 w` : width
- `f32 h` : height

```cpp
constexpr Dim2d(void);
constexpr Dim2d(f32 WH);
constexpr Dim2d(f32 W, f32 H);
```

---

## Factor

`Fact2d` represents a **scaling factor**, holding two `f32` members:

- `f32 x` : factor on the X axis
- `f32 y` : factor on the Y axis

```cpp
constexpr Fact2d(void);
constexpr Fact2d(f32 XY);
constexpr Fact2d(f32 X, f32 Y);
```

---

## Grid

`Grid2d` represents a **grid coordinate** or a **number of divisions**, holding two `usize` members:

- `usize x` : column
- `usize y` : row

```cpp
constexpr Grid2d(void);
constexpr Grid2d(usize XY);
constexpr Grid2d(usize X, usize Y);
```

---

## Usage

All four types live in the header **"remake2d/vector.hpp"**:

```cpp
#include <remake2d/vector.hpp>

int main(void) {

    rmk::Vec2d vec   = { 50.0f, 30.0f }; // position at (50, 30)
    rmk::Dim2d dim   = { 400, 300 };     // size 400x300
    rmk::Fact2d fact = { 1.5f, 1.5f };   // scaling factor (1.5, 1.5)
    rmk::Grid2d grid = { 3, 3 };         // 3x3 grid

    rmk::f32 x = vec.x; // retrieve the X value
    rmk::f32 h = dim.h; // retrieve the height value

}
```

---

## Units

### Methods

All 2d types inherit from `Unit2d<T>` trait (a CRTP base class) who allow them to used all of those methods:

```cpp
T min   (const T&)           const noexcept; // minimum of each components
T max   (const T&)           const noexcept; // maximum of each components
T clamp (const T&, const T&) const noexcept; // clamp each components

T abs   (void) const noexcept; // absolute value of each components
T swap  (void) const noexcept; // swap component values
T sign  (void) const noexcept; // component signs (-1 if negative, 1 otherwise (0 gives 1))

T ceil  (void) const noexcept; // round up of each components (ceilling)
T floor (void) const noexcept; // round down of each components (floor)
T round (void) const noexcept; // round to the nearest integer

template<typename S> S as (void) const noexcept; // convert to another 2d type
template<typename S> explicit operator S (void) const noexcept; // explicit conversion from other 2d type

constexpr auto operator<=>(const Unit2d&) const noexcept = default; // full comparison support
```

Example:

```cpp

#include <remake2d/vector.hpp>

int main(void) {

    rmk::Vec2d pos(500, 400);
    rmk::Dim2d size(-720, -1260);

    pos = (rmk::Vec2d) size.abs(); // or static_cast<rmk::Vec2d>(size.abs())
    pos = pos.swap(); // become (1260, 720)

}
```

### Arithmetic

Units support the following operators: `+`, `-`, `/`, `*`, `%`, `+=`, `-=`, `/=`, `*=`, and `%=`.
Since these operators aren't native to these types, the header **"remake2d/math.hpp"** must be included to use them:

```cpp
#include <remake2d/math.hpp>

int main(void) {
    rmk::Vec2d vec = { 100, 200 };
    rmk::Dim2d dim = { 200, 300 };

    rmk::Vec2d vec2 = vec + dim;   // Vec2d ( 300, 500 )
    rmk::Dim2d dim2 = dim + vec;   // Dim2d ( 300, 500 )

    rmk::Vec2d vec3 = vec - vec2;  // Vec2d ( -200, -300 )
    rmk::Vec2d vec4 = vec2 / 2;    // Vec2d ( 150, 250 )

}
```

As shown above, the result takes the type of the left operand if both values are 2D types. This operation can also be used
with a 2D type and a numeric value, in which case it takes the 2D type.

The same applies to `Fact2d` and `Grid2d`.

### Custom 2D type

User class can also inherit from this base expected to have **only two public members**:

```cpp
class My2DType : public rmk::Unit2d<My2DType> {
public:
    int first, second;
};
```

---

## Property

| Type | Copiable | Movable | Bases and Traits |
|---|---|---|---|
| Unit2d | Yes | Yes | None |
| Vec2d | Yes | Yes | Unit2d |
| Dim2d | Yes | Yes | Unit2d |
| Fact2d | Yes | Yes | Unit2d |
| Grid2d | Yes | Yes | Unit2d |

---

[:octicons-arrow-left-24: Previous chapter](numeric.md){ .md-button }
[Next chapter :octicons-arrow-right-24:](area.md){ .md-button .md-button--primary }