# Shapes

---

## Overview

**Shapes** are classes that all inherit from the `Geometry` interface.
**Shapes** serve as the base for any **copyable** or **drawable** element on the
screen, so learning them is essential.

---

## Usage

To start, we'll use the `Shape` class, contained in the header **"remake2d/shape.hpp"**,
whose class is **templated** on a number of points, and whose constructor takes **two parameters**:

```cpp
template<size_t PointCount> requires IsValidPointCount<PointCount>
Shape(const Vec2d& center, const Dim2d& size);
```

- `PointCount` : number of sides of the shape.
- `center`      : the shape's center.
- `size`        : the shape's size/diameters.

Unlike `Window`, shapes are positioned directly from their center.
The size represents the shape's **vertical** and **horizontal** **diameter**.
Indeed, shapes can be irregular on X and Y.
`PointCount` itself determines the **number of sides of the shape**.
Let's declare a shape named triangle with derived type `Triangle`:

```cpp
rmk::Triangle triangle({200, 200}, {50, 50});
```

Numbers limit point are represented by following enumeration:

```cpp
enum class point : u8 {
    min = 0,
    max = 50
};
```

---

## Methods

The `Geometry` class has several **pure virtual methods** that `Shape` inherits from.
Among these, we have:

```cpp
Dim2d                  size(void) const noexcept;             // bounding box size
Vec2d                  center(void) const noexcept;           // center position
const Vec2d*           data(void) const noexcept;             // raw vertex array
template<IsShape S> S  as(void) const noexcept;               // cast to another shape type

virtual u8             pointCount(void) const noexcept = 0;   // number of point
virtual void           rotate(f32) noexcept = 0;              // rotate shape (radians)
virtual void           move(const Vec2d&) noexcept = 0;       // move shape (absolute move)
virtual void           scale(const Fact2d&) noexcept = 0;     // scale shape
virtual void           resize(const Dim2d&) noexcept = 0;     // set new bounding box size
virtual void           translate(const Vec2d&) noexcept = 0;  // translate shape (relative move)
virtual void           transform(const Vec2d&, f32, const Fact2d&) noexcept = 0; // translate + rotate + scale
virtual bool           hasIntersected(const Geometry&) const noexcept = 0; // collision test (SAT)
```

---

## Drawing a shape

Now we can display our triangle on screen thanks to the `draw` method of the
`Window` class and the `color` method of `Geometry` :

```cpp
void  Geometry::color(Color color) noexcept; // set color
Color Geometry::color(void)  const noexcept; // get current color

void Window::draw(const Printable& object) noexcept;
```

- color     : draw color
- object    : drawable object

Your question is probably this:

> The `object` parameter is of type `Printable`, but my figure is of type `Triangle`!
> Furthermore, Geometry does not have any `color` methods!

This is perfectly normal, and the answer is simply that the `geometry` class inherits
from the `Printable` trait class, which makes it drawable on the screen.
Note that the `color` method actually belongs to the `Printable` class, but this will
be covered in another lesson.

Let's place ourselves in the game loop and write:

```cpp
triangle.color(rmk::color::red); // set draw color to red

//In render loop
win.draw(triangle);
```

```cpp
#include <remake2d/window.hpp>
#include <remake2d/shape.hpp>
#include <remake2d/loop.hpp>

int main(void) {
    rmk::Window win;
    rmk::Triangle triangle({200, 200}, {50, 50});
    triangle.color(rmk::color::red);

    rmk::loop.execute(win, [&](void) {
        win.draw(triangle);
    });

    rmk::loop.update();
}
```

![drew triangle](assets/graphics1.png)

It is also possible to **fill** the shape with the `fill` method, similar to `draw`:

```cpp
void fill(const Printable& object) noexcept;
```

```cpp
win.fill(triangle);
```

![filled triangle](assets/graphics2.png)

### Transparency

It is possible to make shapes somewhat transparent. By reducing the *alpha* value of `Color`,
we also reduce **the opacity** of the shape drawn on screen.

example:

without transparency:

```cpp
triangle.color(rmk::color::red);
win.clear(rmk::color::green);
win.fill(triangle);
```

![opaque triangle](assets/graphics3.png)

with transparency:
```cpp
triangle.color({255, 0, 0, 128}); // semi-transparent red triangle
win.clear(rmk::color::green);
win.fill(triangle);
```

![semi-transparent triangle](assets/graphics4.png)

You can change the transparency mode via the `blendMode` method of the `Window` class, which can take
five distinct values:

```cpp
namespace window {

enum class blendmode : u8 {
    none,
    normal,
    add,
    mod,
    mul
};

}
```

- `none`   : disable transparency on the window
- `normal` : default transparency mode
- `add`    : additive mode with the background color
- `mod`    : modulate mode with the background color
- `mul`    : multiply mode with the background color

example:

```cpp
triangle.color({255, 0, 0, 128});
win.blendMode(rmk::window::blendmode::add);

win.clear(rmk::color::green);
win.fill(triangle);
```

![additive semi-transparent triangle](assets/graphics5.png)

---

## Shape types

**RE:MAKE 2D** offers several type aliases and specialized types for shapes:

```cpp
// Alias
using Line      = Shape<2>;  // line segment
using Diamond   = Shape<4>;  // diamond shape
using Hexagon  = Shape<6>;   // hexagon
using Ellipse   = Shape<36>; // ellipse approximation

// Derived types
class Point     : public Shape<1>;  // single point
class Triangle  : public Shape<3>;  // triangle
class Rectangle : public Shape<4>;  // axis-aligned rectangle (optimized build)
class Square    : public Rectangle; // uniform rectangle
class Circle    : public Ellipse;   // circle (w == h enforced)
```

!!! info
    For the `Square` and `Circle` types, only the `transform` method is overridden to take just the width into account.
    The constructors of the `Square` and `Circle` types take an `f32` rather than a `Dim2d` in their constructor.

---

## Property

| Type | Copiable | Movable | Bases and Traits |
|---|---|---|---|
| Geometry | Yes | Yes | Followable and Printable |
| Shape | Yes | Yes | Geometry |
| Shape derived | Yes | Yes | Geometry |

---

[:octicons-arrow-left-24: Previous chapter](loop.md){ .md-button }
[Next chapter :octicons-arrow-right-24:](viewport.md){ .md-button .md-button--primary }

---

## Reading the points

```cpp
const std::array<Vec2d, PointCount>& points(void) const noexcept; // every vertex of the shape
```
