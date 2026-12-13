# Texture

Drawing a shape's outline only goes so far; sooner or later a game needs actual images on screen, whether it's a sprite, a background, or a UI element.

---

## Overview

Textures are represented by `Texture<S>`, contained in the header **"remake2d/texture.hpp"**. It loads an image from disk and maps it onto a `Geometry`,
following the contour of that shape rather than a plain rectangle. `TextureBase` is the abstract interface shared by every texture type, including
`Text` and `Animation`.

```cpp
template<IsShape S> class Texture;
```

`S` can be any convex type satisfying `IsShape` (`Rectangle`, `Circle`, etc.).
The image is stretched over the bounding box of the shape, and only the part lying inside the shape's points is drawn.
The shape is triangulated as a fan from its first point, so it must be **convex**.

`Image<S>` is a simple alias of `Texture<S>`.

!!! info
    `Sprite` is the most common case: a small class derived from `Texture<Rectangle>`, with a constructor dedicated to rectangles. It is **not** a separate
    texture system ; it behaves exactly like any other `Texture<S>`, just permanently locked to a rectangular shape.

---

## Methods

`Texture<S>` inherits from the `TextureBase` class and implements all these virtual methods:

```cpp
// Common methods
void flipX(bool) noexcept; // flip the image horizontally
void flipY(bool) noexcept; // flip the image vertically

bool isFlippedX(void) const noexcept; // check if flipped horizontally
bool isFlippedY(void) const noexcept; // check if flipped vertically

bool hasIntersected(const TextureBase&) const noexcept; // collision test

// Virtual methods
virtual void move(const Vec2d&)     noexcept = 0; // translate the texture
virtual void rotate(f32)            noexcept = 0; // rotate the texture (radians)
virtual void scale(const Fact2d&)   noexcept = 0; // scale the texture
virtual void resize(const Dim2d&)   noexcept = 0; // resize the texture
virtual void transform(const Vec2d&, f32, const Fact2d&) noexcept = 0; // move + rotate + scale

virtual Vec2d center(void)   const noexcept = 0; // get center position
virtual Dim2d size(void)     const noexcept = 0; // get current size
virtual Dim2d realSize(void) const noexcept = 0; // get original image size
virtual const Geometry& shape(void) const noexcept = 0; // get display shape

virtual void unclip(void)             noexcept = 0; // remove the clip zone
virtual void clip(const Area&)        noexcept = 0; // restrict drawing to a sub-region of the image
virtual bool clipped(void)      const noexcept = 0; // check if has a clip zone
virtual Area clip(void)         const noexcept = 0; // get clip area

virtual bool hasIntersected(const Geometry&) const noexcept = 0; // collision test
```

---

## Usage

### Loading a sprite

The most common texture is a `Sprite`, derived from `Texture<Rectangle>`, taking a path and a `Rectangle` describing its position and size:

```cpp
Sprite(ssv path, const Rectangle&);
```

```cpp
rmk::Sprite player("player.png", rmk::Rectangle( {400, 300}, {64, 64} ));
```

### Loading a shaped texture

Any other shape works the same way, just constructed directly through `Texture<S>` instead of the `Sprite` class:

```cpp
Texture(ssv path, const S& shape);
```

```cpp
rmk::Shape<5> pentagon({400, 300}, {150, 150});
rmk::Texture<rmk::Shape<5>> gem("gem.png", pentagon);
```

### Drawing and filling a texture

Drawing and filling works identically regardless of `S` ; `Window::draw/fill` doesn't need to know or care what shape underlies the texture, since it always
renders the triangulated, UV-mapped vertices produced by that shape:

```cpp
// In render loop
win.draw(gem);
win.fill(player);
```

`draw` draws the **outline** and `fill` prints the full image.

```cpp
#include <remake2d/window.hpp>
#include <remake2d/loop.hpp>
#include <remake2d/texture.hpp>

int main(void) {
    rmk::Window win;
    rmk::Sprite player("player.png", {win.center(), {64, 64}});

    rmk::loop.execute(win, [&](void) {
        win.fill(player);
    });

    rmk::loop.update();
}
```

### Tinting and transparency

Tint and opacity are driven by the `Color` set with `TextureBase::color`. The color is **multiplied** with the pixels of the image: white leaves the image
unchanged, and any other color removes part of it (a red tint keeps only the red channel of the image):

```cpp
player.color(rmk::color::red); // tinted red
win.fill(player);

player.color({255, 255, 255, 128}); // half transparent
win.fill(player);
```

This applies the same way whether the texture is a `Sprite` or any other shaped `Texture<S>`.

!!! info
    Transparency needs an image with an alpha channel (a PNG, for example). An image without one may stay fully opaque.

### Clipping a sprite sheet

Clip restricts drawing to a sub-rectangle of the source image, useful for picking a single frame out of a larger sheet without loading separate files:

```cpp
player.clip({ {64, 0}, {64, 64} }); // second frame of a 64x64 sheet
```

`unclip` removes that restriction, going back to drawing the full image. Clipping works on any `Texture<S>`, not just rectangular sprites: the
clipped sub-region of the image is re-mapped across whatever shape `S` is, following that shape's contour exactly as an unclipped texture would.

### Moving and transforming

Move, rotate, scale and resize all behave the same way as on a `Geometry`, and keep the texture's underlying shape and vertices in sync automatically:

```cpp
player.move({450, 300});
player.rotate(0.2f);
player.resize({96, 96});
```

### Collision

`hasIntersected` checks overlap against a `Geometry` or another `TextureBase`, reusing the same separating-axis test as shapes. As noted above,
this test follows the texture's actual shape (a `Sprite`'s rectangle, or a `Texture<S>`'s real contour for any other shape):

```cpp
if (player.hasIntersected(wallSprite)) { /* blocked */ }
if (gem.hasIntersected(playerHitbox))  { /* precise pentagon-shaped pickup */ }
```

---

## Sprite vs Image

This is the part that trips people up: a `Sprite` and an `Image<Shape<5>>` (or any other shape) rely on the **same class template**, `Texture<S>`, just
instantiated with a different `S`. The difference isn't in how the image is loaded or drawn — it's entirely in **which points the image gets mapped onto**.

!!! info
    `Image<S>` is a simple alias of `Texture<S>`.

### Sprite : a rectangle, always

```cpp
class Sprite : public Image<Rectangle> {
public:
    Sprite(ssv, const Rectangle&);
};
```

`Sprite` locks `S` to `Rectangle`. Whatever image you load, it gets stretched across exactly 4 points forming a rectangle. The image's
own content might have transparent corners or an irregular silhouette, but the texture's *shape* (used for triangulation, collision, and rendering
bounds) is always a plain rectangle.

```cpp
rmk::Rectangle rectangle(win.center(), 500);
rmk::Sprite banner("banner.png", rectangle);

// In game loop
win.fill(banner);
```

![sprite rectangle example](assets/texture1.png)

Even if `banner.png` visually contains a diamond or a rounded icon, the underlying geometry driving rendering, rotation, and collision is a
rectangle. This is what you want the majority of the time — UI panels, tile textures, standard character sprites — since most source images are
naturally rectangular anyway.

### Image : any shape, masked by its actual contour

Pass any other shape as `S` and the same image is stretched over **that shape's bounding box**, and only the part of the image inside the shape's contour is
drawn. An `Image<Shape<5>>` (a pentagon) therefore works like a pentagon-shaped window onto the image: rendering **and** collision detection both follow
the five actual vertices of the polygon.

```cpp
rmk::Shape<5> pentagon(win.center(), 500);
rmk::Texture gem("gem.png", pentagon);

// In game loop
win.fill(gem);
```

![texture pentagon example](assets/texture2.png)

Here, `hasIntersected` on `gem` tests against the pentagon's five edges, not a rectangular bounding box — so a click near a corner that falls
outside the pentagon but inside its bounding rectangle correctly registers as a miss. With a `Sprite`, that same click would register as a hit,
since its underlying shape has no corners to speak of beyond the rectangle itself.

The same applies to any other shape alias:

```cpp
rmk::Image<rmk::Circle>    coin("coin.png", rmk::Circle({400, 300}, 64));
rmk::Image<rmk::Hexagon>   tile("hex_tile.png", rmk::Hexagon({400, 300}, {96, 96}));
rmk::Image<rmk::Triangle>  flag("flag.png", rmk::Triangle({400, 300}, {80, 80}));
```

!!! warning
    Choosing a non-rectangular `S` never modifies the source image file. The image is first stretched over the shape's bounding box, then the shape
    **masks** it: the parts of the image outside the contour are simply not drawn. To get a clean result with `gem.png`, draw the pentagon edge to edge in
    the file, so that it lines up with the shape. The transparent pixels of the file stay transparent.

---

## Properties

| Type | Copyable | Movable | Bases and Traits |
|---|---|---|---|
| TextureBase | Yes | Yes | Printable and Trackable |
| `Texture<S>` | Yes | Yes | TextureBase |
| Sprite | Yes | Yes | `Texture<Rectangle>` |

---

[:octicons-arrow-left-24: Previous chapter](../graphics/camera.md){ .md-button }
[Next chapter :octicons-arrow-right-24:](text.md){ .md-button .md-button--primary }