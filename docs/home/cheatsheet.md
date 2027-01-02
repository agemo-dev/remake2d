# Cheat Sheet

---

This page lists every **public class** and their methods in **RE:MAKE 2D**.

!!! info
    **Private** engine-internal classes and methods are not listed here.

---

## Numeric types

```cpp
using byte = std::uint8_t;
using rune = std::uint16_t;

using i8  = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using ptrdiff = std::ptrdiff_t;
using addr    = std::uintptr_t;
using usize   = std::size_t;

using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using imax = std::intmax_t;
using umax = std::uintmax_t;

using ileast8  = std::int_least8_t;
using ileast16 = std::int_least16_t;
using ileast32 = std::int_least32_t;
using ileast64 = std::int_least64_t;

using ifast8  = std::int_fast8_t;
using ifast16 = std::int_fast16_t;
using ifast32 = std::int_fast32_t;
using ifast64 = std::int_fast64_t;

using uleast8  = std::uint_least8_t;
using uleast16 = std::uint_least16_t;
using uleast32 = std::uint_least32_t;
using uleast64 = std::uint_least64_t;

using ufast8  = std::uint_fast8_t;
using ufast16 = std::uint_fast16_t;
using ufast32 = std::uint_fast32_t;
using ufast64 = std::uint_fast64_t;

using f32  = float;
using f64  = double;
using fmax = long double;
```

---

## Vector & dimension

### `Unit2d<T>` trait (inherited by all 2d types)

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
template<typename S> explicit operator S (void) const noexcept; // explicit conversion to another 2d type

constexpr auto operator<=>(const Unit2d&) const noexcept = default; // full comparison support
```

### Vec2d struct

```cpp
// Vec2d
constexpr Vec2d(f32 XY);        // construct with same value for both axes
constexpr Vec2d(f32 X, f32 Y);  // construct from X and Y

auto operator<=>(const Vec2d&) const noexcept = default; // full comparison
```

### Dim2d struct

```cpp
// Dim2d
constexpr Dim2d(f32 WH);        // construct with same value for both axes
constexpr Dim2d(f32 W, f32 H);  // construct from width and height

auto operator<=>(const Dim2d&) const noexcept = default; // full comparison
```

### Fact2d struct

```cpp
constexpr Fact2d(f32 XY);        // construct with same value for both factors
constexpr Fact2d(f32 X, f32 Y);  // construct from X and Y factors

auto operator<=>(const Fact2d&) const noexcept = default; // full comparison
```

### Grid2d struct

```cpp
constexpr Grid2d(usize XY);         // construct with same value for both axes
constexpr Grid2d(usize X, usize Y); // construct from X and Y

auto operator<=>(const Grid2d&) const noexcept = default; // full comparison
```

---

## Area

```cpp
Area(i32 x, i32 y, i32 w, i32 h); // construct from position and size
Area(const Vec2d& pos, const Dim2d& size); // construct from position + dimension

Vec2d pos(void)    const noexcept; // get area upper-left position
Dim2d size(void)   const noexcept; // get area size
Vec2d center(void) const noexcept; // get area center

// compare dimension only
bool operator<(const Area&)  const noexcept;
bool operator>(const Area&)  const noexcept;
bool operator==(const Area&) const noexcept;
bool operator<=(const Area&) const noexcept;
bool operator>=(const Area&) const noexcept;

Area operator+(const Area&, const Area&) noexcept; // addition
Area operator-(const Area&, const Area&) noexcept; // subtraction
Area operator*(const Area&, const Area&) noexcept; // multiplication
Area operator/(const Area&, const Area&) noexcept; // division
Area operator%(const Area&, const Area&) noexcept; // modulo
```

---

## Colors

### Color struct

```cpp
Color(byte R, byte G, byte B, byte A = 255); // construct from RGBA components
auto operator<=>(const Color&) const noexcept = default; // full comparison support

// Free operators
Color operator+(const Color&, const Color&) noexcept; // component-wise addition (clamped)
Color operator-(const Color&, const Color&) noexcept; // component-wise subtraction (clamped)
Color operator%(const Color&, const Color&) noexcept; // component-wise average
```

### Global colors

```cpp
namespace color {

inline constexpr Color red       = { 255, 0,   0,   255 };
inline constexpr Color green     = {   0, 230, 50,  255 };
inline constexpr Color blue      = {   0, 0,   255, 255 };
inline constexpr Color skyblue   = {   0, 191, 255, 255 };
inline constexpr Color purple    = { 138, 43,  226, 255 };
inline constexpr Color orange    = { 249, 115,  22, 255 };
inline constexpr Color yellow    = { 255, 215, 0,   255 };
inline constexpr Color gray      = { 128, 128, 128, 255 };
inline constexpr Color gold      = { 255, 203,   0, 255 };
inline constexpr Color darkblue  = {   0, 80,  180, 255 };
inline constexpr Color darkgreen = {   0, 120,  50, 255 };
inline constexpr Color lime      = {   0, 255,   0, 255 };
inline constexpr Color silver    = { 192, 192, 192, 255 };
inline constexpr Color maroon    = { 128, 0,   0,   255 };
inline constexpr Color pink      = { 255, 0,   128, 255 };
inline constexpr Color fuchsia   = { 255, 0,   255, 255 };
inline constexpr Color aqua      = {   0, 255, 255, 255 };
inline constexpr Color raywhite  = { 245, 245, 245, 255 };
inline constexpr Color cyan      = {   6, 182, 212, 255 };
inline constexpr Color emerald   = {   5, 150, 105, 255 };
inline constexpr Color teal      = {  13, 148, 136, 255 };
inline constexpr Color amber     = { 217, 119,   6, 255 };
inline constexpr Color indigo    = {  79,  70, 229, 255 };
inline constexpr Color black     = {   0, 0,   0,   255 };
inline constexpr Color white     = { 255, 255, 255, 255 };

} // namespace color
```

### HSL struct

```cpp
HSL(f32 hue, f32 saturation, f32 luminosity); // construct from HSL components
auto operator<=>(const HSL&) const noexcept = default;   // full comparison support
// Color and HSL convert into each other implicitly
```

---

## Smart view types

### SmartContainerView (base class)

```cpp
template<typename DataType, typename ViewType, typename... OwnerTypes> class SmartContainerView;

// public iterator aliases
using const_iterator         = typename ViewType::iterator;
using iterator               = const_iterator;
using const_reverse_iterator = typename ViewType::reverse_iterator;
using reverse_iterator       = const_reverse_iterator;

inline ViewType        view (void) const noexcept; // get the underlying view
inline const DataType *data (void) const noexcept; // get raw pointer to the container data

inline usize size    (void) const noexcept; // get container size
inline bool empty    (void) const noexcept; // check if container is empty
inline bool acquired (void) const noexcept; // check if data has been acquired

inline operator ViewType (void) const noexcept; // implicit conversion to view type

// standard iterator methods
iterator               begin   (void) const noexcept;
iterator               end     (void) const noexcept;
const_iterator         cbegin  (void) const noexcept;
const_iterator         cend    (void) const noexcept;
reverse_iterator       rbegin  (void) const noexcept;
reverse_iterator       rend    (void) const noexcept;
const_reverse_iterator crbegin (void) const noexcept;
const_reverse_iterator crend   (void) const noexcept;
```

### SmartStringView

```cpp
template<IsBasicString T> SmartStringView(T&&);

std::string string (void) const; // make a string from the viewed data

// full comparison support (from view type)
bool operator==(const SmartStringView& other) const noexcept;
auto operator<=>(const SmartStringView& other) const noexcept;
```

### SmartArrayView

```cpp
// public type aliases
using ConstType = const Data;
using MutType   = std::remove_const_t<Data>;

SmartArrayView(std::initializer_list<Data>);
template<typename T> requires IsBasicContainer<Data, T> SmartArrayView(T&&);

std::vector<MutType> vector (void) const; // make a vector from the viewed data
```

### Type aliases

```cpp
using ssv    = SmartStringView;
using String = std::string;

template<typename T> using sav      = SmartArrayView<T>;
template<typename T> using Span     = std::span<T>;
template<typename T> using InitList = std::initializer_list<T>;
```

---

## Geometry & Shape

### Geometry (abstract class)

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

### `Shape<usize PointCount>`

```cpp
Shape(const Vec2d& center, const Dim2d& size); // construct a regular polygon
// All Geometry methods above are implemented here.
```

### Custom Shapes & Shape alias

```cpp
using Line      = Shape<2>;   // line segment
using Diamond   = Shape<4>;   // diamond shape
using Hexagon   = Shape<6>;   // hexagon
using Ellipse   = Shape<36>;  // ellipse approximation

class Point     : public Shape<1>;  // single point
class Triangle  : public Shape<3>;  // triangle
class Rectangle : public Shape<4>;  // axis-aligned rectangle (optimized build)
class Square    : public Rectangle; // uniform rectangle
class Circle    : public Ellipse;   // circle (w == h enforced)
```

---

## Window

### Window class

```cpp
Window(ssv title, Vec2d pos = rmk::window::pos::undefined, Dim2d size = rmk::window::size::hd);   // create a new window

u32      ID(void) const noexcept;           // get the unique window identifier
Vec2d    pos(void) const noexcept;          // get window position (upper-left corner)
Dim2d    size(void) const noexcept;         // get window dimensions
Vec2d    center(void) const noexcept;       // get window center coordinates
Area     area(void) const noexcept;         // get window area

void     move(Vec2d) noexcept;              // move window to a new position
void     resize(Dim2d) noexcept;            // resize window
void     minSize(Dim2d) noexcept;           // set minimum window size
void     maxSize(Dim2d) noexcept;           // set maximum window size
void     rename(ssv) noexcept;              // change window title
void     icon(ssv);                         // set window icon from an image file

void     resizable(bool) noexcept;          // allow or forbid user resizing
void     fullScreen(bool) noexcept;         // toggle fullscreen mode
void     border(bool) noexcept;             // show or hide window decorations
void     close(void) noexcept;              // close and destroy the window

bool     resizable(void) const noexcept;    // check if window is resizable
bool     opened(void) const noexcept;       // check if window is still open
bool     focused(void) const noexcept;      // check if window has input focus
bool     hovered(void) const noexcept;      // check if window has hovered by mouse

std::string title(void) noexcept;           // get current window title
void     blendMode(window::blendmode) noexcept; // set window blend mode

void     present(void);                      // present current frame
void     screenshot(ssv path);               // take a screenshot of current frame (.png)
void     clear(Color = rmk::color::black) noexcept; // clear window with a solid color

void     draw(const Printable&) noexcept; // draw a printable object
void     fill(const Printable&) noexcept; // draw filled a printable object

void     connectViewport(Viewport&)    noexcept;  // register viewport
void     disconnectViewport(Viewport&) noexcept;  // unregister viewport
```

### Viewport class

```cpp
Window::Viewport(void);
explicit Window::Viewport(const Area& zone); // create a viewport

Camera& camera(void)             noexcept; // get viewport camera
void area(const Area&)           noexcept; // set viewport area
Area area(void)            const noexcept; // get viewport area
const Camera& camera(void) const noexcept; // get const viewport camera

void clear(Color = rmk::color::black) noexcept;   // clear viewport with solid color
void draw(const Printable&) noexcept; // draw a drawable object on viewport
void fill(const Printable&) noexcept; // draw filled a fillable object on viewport
```

### Printable trait

```cpp
mutable bool filled{false}; // check if filled
mutable bool drawn{false};  // check if drawn

mutable bool overridden{false}; // check if inheriting from parent attributes

mutable bool is_fill_dirty{true}; // check if fill cache needs to be updated (can be manually set)
mutable bool is_draw_dirty{true}; // check if draw cache needs to be updated (can be manually set)

void  color(Color) noexcept;       // set print color
void  layer(i16)   noexcept;       // set print layer
Color color(void)  const noexcept; // get print color
i16   layer(void)  const noexcept; // get print layer

void from(const Printable& main) const noexcept; // inherit from parent attributes (ignored if overridden is true)
virtual void draw(const Printable& main) const noexcept {}; // customize draw method
virtual void fill(const Printable& main) const noexcept {}; // customize fill method
```

### Global variables and enum

```cpp
namespace window {

namespace pos {
inline constexpr Vec2d centered  = { -1 };
inline constexpr Vec2d undefined = { -2 };
} //namespace pos

namespace size {
inline constexpr Dim2d svga   = { 800,  600  };
inline constexpr Dim2d vga    = { 640,  480  };
inline constexpr Dim2d hd     = { 1280, 720  };
inline constexpr Dim2d fullhd = { 1920, 1080 };
inline constexpr Dim2d qhd    = { 2560, 1440 };
inline constexpr Dim2d uhd    = { 3840, 2160 };
} //namespace size

enum class blendmode : u8 {
    none,
    normal,
    add,
    mod,
    mul
};

} //namespace window
```

---

## MainRenderLoop class (singleton loop)

```cpp
void execute(Window& win, const std::function<void(void)>& body) noexcept; // loop while window is open
void execute(const std::function<bool(void)>& cond, const std::function<void(void)>& body) noexcept; // loop with custom condition

void update(void) noexcept;            // start the main loop (blocking)
void clear(void)             noexcept; // forget the stored loop condition and body (a running loop is not interrupted)
void interrupt(void)         noexcept; // end the running loop after the current frame, without waiting for its condition (no effect if not running)
void add(Tracker<Updatable>) noexcept; // register an object updated once per frame, before windows are cleared and the body runs
bool isRunning(void) const noexcept;   // check if loop is active
```

---

## Cameras & Followable objects

### Camera class

```cpp
Camera(void);  // default camera
Camera(const Vec2d& center, const Dim2d& size, const Dim2d& limit = nil); // camera with bounds

void  move(const Vec2d&)   noexcept;   // set the camera's center directly
void  resize(const Dim2d&) noexcept;   // change the camera's size
void  limit(const Dim2d&)  noexcept;   // change the world boundaries
void  zoom(f32)            noexcept;   // set the zoom factor
void  smoothing(f32)       noexcept;   // set how smoothly the camera catches up to what it follows

f32   zoom(void)       const noexcept; // get zoom
Dim2d size(void)       const noexcept; // get viewport size
Vec2d center(void)     const noexcept; // get camera position
Vec2d viewCenter(void) const noexcept; // get the smoothed point the view is centered on (trails the followed point, clamped by limit)
Dim2d limit(void)      const noexcept; // get world boundaries
Vec2d offset(void)     const noexcept; // get last frame offset
f32   smoothing(void)  const noexcept; // get smoothing factor

Vec2d followedPoint(void) const noexcept; // get tracked point
void follow(const Followable&)  noexcept; // start tracking an object
void unfollow(void)             noexcept; // stop tracking, hold position

Signal<> onMove;  // emitted when camera moves
```

### Followable trait

```cpp
virtual Vec2d center(void) const noexcept = 0;
```

---

## Textures

### TextureBase (abstract class)

```cpp
virtual void          move(const Vec2d&) noexcept = 0;                      // move texture (absolute move)
virtual void          rotate(f32) noexcept = 0;                             // rotate texture (radians)
virtual void          scale(const Fact2d&) noexcept = 0;                    // scale texture
virtual void          resize(const Dim2d&) noexcept = 0;                    // resize texture
virtual void          translate(const Vec2d&) noexcept = 0;                 // translate texture (relative move)
virtual void          transform(const Vec2d&, f32, const Fact2d&) noexcept = 0; // translate + rotate + scale
virtual Vec2d         center(void) const noexcept = 0;                      // get center position
virtual Dim2d         size(void) const noexcept = 0;                        // get current size
virtual Dim2d         realSize(void) const noexcept = 0;                    // get original image size
virtual void          unclip(void) noexcept = 0;                            // remove clipping rectangle
virtual void          clip(Area clip_area) noexcept = 0;                    // set clipping area
virtual bool          hasIntersected(const Geometry&) const noexcept = 0;   // collision test
virtual bool          hasIntersected(const TextureBase&) const noexcept;    // collision test (texture vs texture)
virtual Area          clip(void) const noexcept = 0;                        // get current clip area
virtual const Geometry& shape(void) const noexcept = 0;                     // get bounding shape
```

### `Texture<T>` class

```cpp
Texture(ssv path, const S& shape); // load texture from file for a given shape
// All TextureBase methods above are implemented here.
```

### Texture alias

```cpp
template<typename S> using Image = Texture<S>;
using Sprite = Texture<Rectangle>;
```

### Custom Textures

#### Texts

##### Text class

```cpp
Text(ssv font_name, Vec2d pos); // create text at position using a loaded font

void anchorX(anchor::x) noexcept;      // set horizontal anchor (left, center, right)
void anchorY(anchor::y) noexcept;      // set vertical anchor (top, middle, bottom)
std::string text(void) const noexcept; // get current text content

void write(ssv);   // set text content
void append(ssv);  // append text to current content
void append(fmt);  // append a formatting token (see below)
void clear(void);  // clear text content

void maxLength(u16) noexcept;         // set max wrap length (pixels)
u16  maxLength(void) const noexcept;  // get max wrap length
```

##### Token enum

```cpp
// fmt tokens usable with Text::append(fmt)
enum fmt : u8 {
    nl,     // insert a newline
    tab,    // insert a tab (4 spaces)
    endl,   // mark next append() as a fresh write (erase current content first)
    flush   // clear the text immediately
};
```
##### Stream operators

```cpp
// Stream-style operators (remake2d/stream.hpp)
Text& operator<<(Text&, Text&)     noexcept; // append another Text's content
Text& operator<<(Text&, ssv)       noexcept; // append a string
Text& operator<<(Text&, fmt)       noexcept; // append a fmt token
template<IsBasicType T> Text& operator<<(Text&, const T&) noexcept; // append any basic/arithmetic type (stringified)
```

##### FontManager class (singleton font)

```cpp
void load(ssv tag, ssv path, u8 size); // load a font from file
```

#### Animation class

```cpp
Animation(ssv path, const Rectangle& shape,
          u8 total_clips, Dim2d clip_size,
          Vec2d start_pos = {0,0}, u8 spacing = 0); // create sprite sheet animation

void play(i8 loop = 0, u8 fps = 12); // start animation (0=once, -1=infinite, n=n times)
void pause(void)  noexcept;          // pause animation
void resume(void) noexcept;          // resume animation
void stop(void)   noexcept;          // stop and reset to first frame

bool paused(void) noexcept;          // check if animation is paused
bool isPlaying(void) noexcept;       // check if animation is playing

Signal<> onRepeat; // emit when animation remaining
Signal<> onFinish; // emit when animation ended (in last remaining)
```

---

## Physics

### PhysicManager class (singleton `physics`)

```cpp
f32   gravitationalConstant(void) const noexcept;  // get gravity
void  gravitationalConstant(f32) noexcept;         // set gravity
f32   pixelsPerMeter(void) const noexcept;         // get pixel-to-meter ratio
void  pixelsPerMeter(f32) noexcept;                // set pixel-to-meter ratio
Area  world(void) const noexcept;                  // get world boundaries
void  world(const Area&) noexcept;                 // set world boundaries (creates boundary walls)
void  remove(PhysicBody&);                         // remove a body from the simulation

std::vector<Tracker<PhysicBody>>&  bodies(void)   const noexcept; // all physics bodies
std::vector<Tracker<StaticBody>>&  statics(void)  const noexcept; // static bodies only
std::vector<Tracker<DynamicBody>>& dynamics(void) const noexcept; // dynamic bodies only
```

### PhysicBody (base class)

```cpp
void        tag(ssv) noexcept;          // set identifying tag
std::string tag(void) const noexcept;   // get tag
u64         ID(void) const noexcept;    // get unique body ID

void        isSolid(bool) noexcept;                  // set solid or sensor
bool        isSolid(void) const noexcept;            // check if solid

void        move(const Vec2d&) noexcept;             // move body (absolute move)
void        rotate(f32) noexcept;                    // rotate body
void        resize(const Dim2d&) noexcept;           // resize body
void        scale(const Fact2d&) noexcept;           // scale body
void        translate(const Vec2d&) noexcept;        // translate body (relative move)
void        transform(const Vec2d&, f32, const Fact2d&) noexcept; // translate + rotate + scale

Vec2d       center(void) const noexcept;    // get center position
Dim2d       size(void) const noexcept;      // get size

void        focusAnimation(ssv);            // focus an animation
Animation&  animation(ssv);                 // get animation by name (use focused animation by default)
void        linkAnimation(ssv, const Animation&); // attach an animation (first animation is automatically focused)

// Parameter : Tracker<PhysicBody> self, Tracker<PhysicBody> other
_PhysicSignal<Tracker<PhysicBody>, Tracker<PhysicBody>> onContact;       // emitted on contact persist
_PhysicSignal<Tracker<PhysicBody>, Tracker<PhysicBody>> onContactStart;  // emitted on contact begin
_PhysicSignal<Tracker<PhysicBody>, Tracker<PhysicBody>> onContactEnd;    // emitted on contact end
```

### StaticBody class

```cpp
explicit StaticBody(const Geometry& shape); // create and register a static physics body
```

### DynamicBody class

```cpp
explicit DynamicBody(const Geometry& shape); // create and register a dynamic physics body

void mass(f32) noexcept;                    // set mass (kg)
f32  mass(void) const noexcept;             // get mass (kg)

void density(f32) noexcept;                 // set density (kg/m², independent of size)
f32  density(void) const noexcept;          // get density (kg/m²)

void bounce(f32) noexcept;                  // set restitution (0.0 – 1.0)
f32  bounce(void) const noexcept;           // get restitution

void bounceThreshold(f32) noexcept;         // set minimum velocity for bounce
f32  bounceThreshold(void) const noexcept;  // get bounce threshold

void infiniteBounce(bool) noexcept;         // enable or disable perfect bouncing
bool infiniteBounce(void) const noexcept;   // check whether perfect bouncing is enabled

void fixedRotation(bool) noexcept;          // enable or disable angular velocity
bool fixedRotation(void) const noexcept;    // check whether angular velocity is enabled

void friction(f32) noexcept;                // set friction coefficient
f32  friction(void) const noexcept;         // get friction coefficient

void gravity(bool) noexcept;                // enable or disable gravity
bool gravity(void) const noexcept;          // check whether gravity is enabled

void isBullet(bool) noexcept;               // enable bullet (CCD) mode for fast objects
bool isBullet(void) const noexcept;         // check whether bullet mode is enabled

void warp(const Area&) noexcept;            // set screen-wrapping area
Area warp(void) const noexcept;             // get screen-wrapping area

void limit(const Area&) noexcept;           // set movement boundaries
Area limit(void) const noexcept;            // get movement boundaries

void velocity(const Vec2d&) noexcept;       // set linear velocity
Vec2d velocity(void) const noexcept;        // get linear velocity

void jump(f32) noexcept;                    // apply an upward impulse
void push(const Vec2d&) noexcept;           // apply a continuous force

// Parameter: Tracker<DynamicBody> self
_PhysicSignal<Tracker<DynamicBody>> onMove;         // emitted while moving
_PhysicSignal<Tracker<DynamicBody>> onMoveUp;       // emitted while moving upward
_PhysicSignal<Tracker<DynamicBody>> onMoveDown;     // emitted while moving downward
_PhysicSignal<Tracker<DynamicBody>> onMoveLeft;     // emitted while moving left
_PhysicSignal<Tracker<DynamicBody>> onMoveRight;    // emitted while moving right
```

---

## Delta time & Chronometer

### Chronometer class

```cpp
void start(void) noexcept;   // start or restart the chronometer
void stop(void) noexcept;    // stop and record final time
void pause(void) noexcept;   // pause without resetting
void resume(void) noexcept;  // resume after pause
void reset(void) noexcept;   // reset all values to zero
template <typename D = time::Second>
fmax elapsedTime(void) noexcept; // get elapsed time in chosen unit
```

### DeltaTime class (singleton delta)

```cpp
fmax tick(void) const noexcept;    // delta time of current frame (seconds)
fmax clock(void) const noexcept;   // get cumulated delta time since first frame (seconds)
fmax FPS(void) const noexcept;     // current frames per second
fmax maxFPS(void) const noexcept;  // get frame rate cap
void maxFPS(fmax) noexcept;        // set frame rate cap (clamped 30–1440)
void update(void);                 // advance delta and dispatch signals (called by loop)
```

---

## Timers

### Time unit

```cpp
namespace time {

using Nanosecond  = std::chrono::duration<fmax, std::nano>;
using Microsecond = std::chrono::duration<fmax, std::micro>;
using Millisecond = std::chrono::duration<fmax, std::milli>;
using Second      = std::chrono::duration<fmax, std::ratio<1>>;
using Minute      = std::chrono::duration<fmax, std::ratio<60>>;
using Hour        = std::chrono::duration<fmax, std::ratio<3600>>;
using Day         = std::chrono::duration<fmax, std::ratio<86400>>;
using Week        = std::chrono::duration<fmax, std::ratio<604800>>;
using Month       = std::chrono::duration<fmax, std::ratio<2629800>>;   // 30.44 days
using Year        = std::chrono::duration<fmax, std::ratio<31557600>>;  // 365.25 days

void delay(time::Second) noexcept; // sleep for any time
} // namespace time
```

### Timer class

```cpp
Timer(void);
Timer(fmax limit);
Timer(time::Second limit);

void limit(fmax) noexcept;             // set limit (seconds)
void limit(time::Second) noexcept;     // set limit
fmax limit(void) const noexcept;       // get limit

void start(void) noexcept;    // start / restart the timer
void stop(void) noexcept;     // stop and reset
void pause(void) noexcept;    // pause without resetting
void resume(void) noexcept;   // resume after pause
void repeat(bool) noexcept;   // auto-restart on timeout

bool active(void)      const noexcept; // check if currently running
bool elapsed(void)     const noexcept; // check if timeout occurred
fmax elapsedTime(void) const noexcept; // current elapsed time

_TimerSignal<> onTimeout; // emitted once when the timer elapses
```

---

## Date & Clock

### Date class

```cpp
Date();                           // empty date
Date(u8 day, u8 month, i32 year); // construct a date
u8   day(void) const noexcept;    // get day
u8   month(void) const noexcept;  // get month
i32  year(void) const noexcept;   // get year
char slice(void) const noexcept;  // get current separator character
void day(u8) noexcept;            // set day
void month(u8) noexcept;          // set month
void year(i32) noexcept;          // set year
void format(const ssv& fmt);      // set display format (e.g. "day/month/year")
void date(const ssv& str);        // parse a date string
std::string date(void) const;                 // format date to string
bool dayIs(const Date& other) const noexcept; // compare with another date
// Operators ==, !=, <, >, <=, >=
```

### Clock

```cpp
Clock();                               // midnight
Clock(u8 hour, u8 minute, u8 second); // construct a time
u8   hour(void) const noexcept;       // get hour
u8   minute(void) const noexcept;     // get minute
u8   second(void) const noexcept;     // get second
char slice(void) const noexcept;      // get current separator
void hour(const u8&) noexcept;        // set hour
void minute(const u8&) noexcept;      // set minute
void second(const u8&) noexcept;      // set second
void format(const ssv& fmt);          // set display format (e.g. "hour:minute:second")
void time(const ssv& str);            // parse a time string
std::string time(void) const;         // format time to string
bool timeIs(const Clock& other) const noexcept; // compare with another time
// Operators ==, !=, <, >, <=, >=
```

---

## Signal

```cpp
// Type alias
using FunctionPointer = void (*)(Args...);
using Function        = std::function<void(Args...)>;
using Condition       = std::function<bool(void)>;

// Connection management
void connect(FunctionPointer);         // connect a free function (persistent)
void disconnect(FunctionPointer);      // disconnect a free function
void connectOnce(FunctionPointer);     // connect a free function (one shot)
void connectPriority(FunctionPointer); // connect a free function with priority

void join(Function);                   // move-connect a std::function (persistent)
void joinOnce(Function);               // move-connect a std::function (one shot)
void joinPriority(Function);           // move-connect with priority execution order

void enablePriority(FunctionPointer);   // promote a normal function to priority
void disablePriority(FunctionPointer);  // demote a priority function to normal

// Emission
void emit(Args... args);                // manually trigger all connected callbacks

// Automatic emission (condition-based)
void bind(Condition cond, Args... defaultArgs);        // emit every frame while condition is true
void bindRising(Condition cond, Args... defaultArgs);  // emit once when condition becomes true
void bindFalling(Condition cond, Args... defaultArgs); // emit once when condition becomes false
void bindChange(Condition cond, Args... defaultArgs);  // emit on every condition change

// Lifecycle
void  start(void);          // activate the signal
void  stop(void);           // deactivate the signal
usize count(void) const;    // number of connected slots
void  reserve(usize size);  // pre-allocate internal storage
```

---

## EventManager class (singleton `event`)

```cpp
void poll(void);                  // process all pending events (non-blocking)
void wait(void);                  // wait indefinitely for an event
void wait(time::Second);          // wait for an event with timeout
void textInput(bool);              // Enable/disable text read mode
bool textInput(void);             // check text read mode stat
```

### Keyboard

```cpp
_EventSignal<> onPressA, onPressB, ..., onPressZ;          // key pressed (keycode)
_EventSignal<> onPress0, ..., onPress9;                    // number keys pressed
_EventSignal<> onPressSpace, onPressEnter, onPressEscape;  // special keys pressed
_EventSignal<> onPressBackspace, onPressTab, onPressCapsLock;
_EventSignal<> onPressDelete, onPressInsert, onPressHome;
_EventSignal<> onPressEnd, onPressPageUp, onPressPageDown;
_EventSignal<> onPressLeft, onPressRight, onPressUp, onPressDown; // arrow keys
_EventSignal<> onPressShift, onPressLShift, onPressRShift;        // shift keys
_EventSignal<> onPressCtrl, onPressLCtrl, onPressRCtrl;           // control keys
_EventSignal<> onPressAlt, onPressLAlt, onPressRAlt;              // alt keys
_EventSignal<> onPressAny;                                        // any key pressed
_EventSignal<> onPressF1 .. onPressF12;                           // function keys

// Equivalent onRelease* events for key releases
// Equivalent onPressScan*, onReleaseScan* events (scancode-based, layout-independent)
```

### Text input

```cpp
_EventSignal<std::string> onTextInput;   // UTF-8 text input
_EventSignal<std::string> onTextEdit;    // composition / IME editing
```

### Mouse

```cpp
_EventSignal<Vec2d> onMouseMove;                     // mouse position
_EventSignal<Vec2d> onMouseRawMove;                  // relative mouse motion
_EventSignal<Vec2d> onLeftDown, onLeftUp;            // left button
_EventSignal<Vec2d> onRightDown, onRightUp;          // right button
_EventSignal<Vec2d> onMiddleDown, onMiddleUp;        // middle button
_EventSignal<Vec2d> onDoubleClick;                   // double click
_EventSignal<Vec2d> onWheel;                         // mouse wheel (x, y)
```

### Gamepad

```cpp
// i32 : controller ID
_EventSignal<i32> onPressACtrl, onPressBCtrl, onPressXCtrl, onPressYCtrl;
_EventSignal<i32> onPressStart, onPressSelect;
_EventSignal<i32> onPressLShoulder, onPressRShoulder;
_EventSignal<i32> onPressDpadLeft, onPressDpadRight, onPressDpadUp, onPressDpadDown;
_EventSignal<i32> onPressLStick, onPressRStick;

// Equivalent onRelease* events
// i16 : axis value
_EventSignal<i32, i16> onAxisLeftX, onAxisLeftY;       // left stick
_EventSignal<i32, i16> onAxisRightX, onAxisRightY;     // right stick
_EventSignal<i32, i16> onAxisLTrigger, onAxisRTrigger; // triggers
_EventSignal<i32> onControllerAdded;                   // controller plugged in
_EventSignal<i32> onControllerRemoved;                 // controller unplugged
```

### Touch

```cpp
// Vec2d : click position
_EventSignal<Vec2d> onFingerDown;     // finger touched screen
_EventSignal<Vec2d> onFingerUp;       // finger lifted
_EventSignal<Vec2d> onFingerMove;     // finger moved
_EventSignal<Vec2d> onMultiGesture;   // multi-touch gesture
```


### Mouse and Touch (mobile / mouse compatibility)

```cpp
// Vec2d : click position
_EventSignal<Vec2d> onPointerUp;    // left button or finger up
_EventSignal<Vec2d> onPointerDown;  // left button or finger down
```

### Window events

```cpp
// u32 : window ID
_EventSignal<u32>        onWindowClose;        // window close requested
_EventSignal<u32>        onWindowMinimized;    // window minimized
_EventSignal<u32>        onWindowMaximized;    // window maximized
_EventSignal<u32>        onWindowRestored;     // window restored
_EventSignal<u32>        onWindowShown;        // window shown
_EventSignal<u32>        onWindowHidden;       // window hidden
_EventSignal<u32>        onWindowExposed;      // window exposed
_EventSignal<u32>        onWindowFocusGained;  // window gained focus
_EventSignal<u32>        onWindowFocusLost;    // window lost focus
_EventSignal<u32>        onWindowMouseEnter;   // mouse entered window
_EventSignal<u32>        onWindowMouseLeave;   // mouse left window
_EventSignal<u32, Dim2d> onWindowResized;      // window resized
_EventSignal<u32, Vec2d> onWindowMoved;        // window moved
```

### Application

```cpp
_EventSignal<>            onQuit;             // application quit requested
_EventSignal<std::string> onDropFile;         // file dropped onto window
_EventSignal<>            onClipboardUpdate;  // clipboard changed
_EventSignal<>            onAppForeground;    // app entering foreground
_EventSignal<>            onAppBackground;    // app entering background
_EventSignal<>            onAppLowMemory;     // low memory warning
_EventSignal<>            onLocaleChanged;    // system locale changed
_EventSignal<>            onDisplayChanged;   // display configuration changed
_EventSignal<>            onRenderReset;      // render device reset
_EventSignal<>            onEventNone;        // no event occurred (idle)
```

---

## Sounds

### Sound (abstract class)

```cpp
i8 playFor(void) const noexcept; // remaining loops
u8 volume(void)  const noexcept; // current volume

virtual void play(i8 = 0) = 0;                // start playback (0=once, -1=infinite, n=n times)
virtual void stop(void) = 0;                  // stop playback
virtual void pause(void) = 0;                 // pause playback
virtual void resume(void) = 0;                // resume playback
virtual void volume(u8) noexcept = 0;         // set volume (1–128)

Signal<> onRepeat; // emit when sound remaining
Signal<> onFinish; // emit when sound ended (in last remaining)
```

### Music class

```cpp
Music(ssv path, u8 volume = 64);    // load music file
void play(i8 loop = 0) override;    // start music
void stop(void) override;           // stop music
void pause(void) override;          // pause music
void resume(void) override;         // resume music
void volume(u8) noexcept override;  // set music volume
```

### SFX class

```cpp
SFX(ssv path, u8 volume = 64);     // load sound effect file
void play(i8 loop = 0) override;   // play sound
void stop(void) override;          // stop sound on current channel
void stopAll(void);                // stop all channels playing this SFX
void pause(void) override;         // pause sound
void resume(void) override;        // resume sound
void volume(u8) noexcept override; // set sound volume
```

---

## TileMaps

### TileMapData struct

```cpp
Vec2d  center;
Dim2d  size;
Grid2d cut;
Dim2d  clip_size;
Vec2d  clip_start;
Vec2d  margin;

TileMapData (Vec2d center, Dim2d size, Grid2d cut, Dim2d clip_size, Vec2d clip_start = 0, Vec2d margin = 0);
```

### TileMap class

```cpp
TileMap(ssv tileset_path, TileMapData data); // create tile map

using TileID       = u32;                          // tile identifier type
using TileTemplate = std::vector<TileID>;          // tile layout type

Vec2d  center(void)    const noexcept;             // get map position
Dim2d  size(void)      const noexcept;             // get map size
Dim2d  clip(void)      const noexcept;             // get tile clip size
Grid2d cut(void)       const noexcept;             // get grid dimensions
TileMapData data(void) const noexcept;             // get all grid data

void rotate(f32)             noexcept;            // rotate map
void move(const Vec2d&)      noexcept;            // move map (absolute move)
void scale(const Fact2d&)    noexcept;            // scale map
void resize(const Dim2d&)    noexcept;            // resize map
void translate(const Vec2d&) noexcept;            // translate map (relative move)
void transform(const Vec2d&, f32, const Fact2d&) noexcept; // translate + rotate + scale

void   tag(ssv, TileID);              // assign a tag to a tile ID
void   counterStart(i16) noexcept;    // set starting tile ID offset

void   load(TileTemplate);            // load tile layout
void   build(void) noexcept;          // build physics and animations

void        applyPhysic(TileID);      // apply physics to a tile type
void        applyPhysic(ssv);         // apply physics to a tagged tile type
PhysicBody& body(TileID);             // get physics body by tile ID
PhysicBody& body(ssv);                // get physics body by tag

u32  tileCount(void) const noexcept;        // total number of tiles
u32  tileCount(TileID) const noexcept;      // count of a specific tile type
```

---

## TileGrid

```cpp
TileGrid(const Vec2d& center, const Dim2d& size, const Grid2d& cut); // create a grid

void move(const Vec2d&)   noexcept;     // move grid center
void cut(const Grid2d&)   noexcept;     // change grid divisions
void resize(const Dim2d&) noexcept;     // resize grid
void scale(const Fact2d&)  noexcept;    // scale grid
void translate(const Vec2d&) noexcept;  // translate grid (relative move)
void transform(const Vec2d&, const Fact2d&) noexcept; // translate + scale

usize   count(void)         const noexcept;   // total number of cells
Dim2d   size(void)          const noexcept;   // grid size
Grid2d  cut(void)           const noexcept;   // current grid divisions
Vec2d   center(void)        const noexcept;   // grid center
Area    cell(const Grid2d&) const noexcept;   // get a specific cell area by (col, row)


std::vector<Area>& cells(void)             noexcept; // get all cell areas
const std::vector<Area>& cells(void) const noexcept; // get all cell areas (const)
```

---

## Parallax

```cpp
Parallax(const Vec2d& center, const Dim2d& size, sav<Sprite> sprites, sav<u8> quotients); // create parallax background

void scale(const Fact2d&)   noexcept;  // scale background
void move(const Vec2d&)     noexcept;  // move background
void resize(const Dim2d&)   noexcept;  // resize background
void translate(const Vec2d&) noexcept; // translate background (relative move)
void transform(const Vec2d&, const Fact2d&) noexcept; // translate + scale

void  velocity(const Vec2d&) noexcept;  // set scroll speed
Vec2d velocity(void)   const noexcept;  // get scroll speed
Dim2d size(void)       const noexcept;  // get size
Vec2d center(void)     const noexcept;  // get center
void  linkCamera(const Camera&) noexcept; // scroll with a camera's movement
```

---

## Save system

### Data class

```cpp
using Value = std::variant<
    Nil,
    byte,
    rune,
    imax,
    fmax,
    bool,
    Vec2d,
    Fact2d,
    Grid2d,
    Dim2d,
    Color,
    Area,
    std::string,
    std::vector<Data>,
    std::map<std::string, Data>
>;

Value value;

Data(byte);
Data(rune);
Data(int);
Data(imax);
Data(fmax);
Data(bool);
Data(Vec2d);
Data(Fact2d);
Data(Grid2d);
Data(Dim2d);
Data(Color);
Data(Area);
Data(ssv);
Data(std::vector<Data>);
Data(std::map<std::string, Data>);

static Data list(sav<Data>);                              // create list
static Data map(sav<std::pair<const std::string, Data>>); // create map

const Data& operator[](ssv key) const;     // access map field by key
const Data& operator[](usize idx) const;   // access list element by index

template<typename T> T get(ssv key) const;    // typed field access
template<typename T> operator T(void) const;  // implicit conversion
```

### Savable trait

```cpp
virtual Data sdata(void) const  = 0;  // serialize to Data
virtual void ldata(const Data&) = 0;  // load from Data
```

### DataFile

```cpp
DataFile(ssv name);           // open or create a data file
void save(const Data&);       // save raw Data
void load(Data&);             // load raw Data
void save(const Savable&);    // save a savable object
void load(Savable&);          // load into a savable object

void        remove(void)      noexcept;    // delete the file
bool        exist(void) const noexcept;    // check if file exists
std::string path(void)  const noexcept;    // get full file path
std::string name(void)  const noexcept;    // get file name

template<IsSavable T> friend DataFile& operator<<(DataFile&, const T&); // stream-save a savable object
template<IsSavable T> friend DataFile& operator>>(DataFile&, T&);       // stream-load a savable object
```

### SaveManager (singleton data)

```cpp
void        root(ssv) noexcept;         // set root directory
std::string root(void) const noexcept;  // get root directory

bool        initialized(void) const noexcept; // check if initialized
```

---

## Scene & Actor

### Actor class

```cpp
virtual void update(void) = 0;     // update logic (override in derived)

void addChild(Actor&)      noexcept;  // add child
void removeChild(Actor&)   noexcept;  // remove child

UnsafeTracker<Actor>& parent(void)             noexcept; // get current parent (mutable)
const UnsafeTracker<Actor>& parent(void) const noexcept; // get current parent (constant)

std::vector<UnsafeTracker<Actor>>& children(void)             noexcept; // get all children (mutable)
const std::vector<UnsafeTracker<Actor>>& children(void) const noexcept; // get all children (constant)

void active(bool)       noexcept; // enable/disable active
bool active(void) const noexcept; // check if is active
```

### `PhysicActor<P>` class (inherit from Actor)

```cpp
PhysicActor(const Geometry&); // create actor with physics body
P body; // public physics body member

virtual void update(void) override {}; // update logic (override in derived)

using StaticActor  = PhysicActor<StaticBody>;
using DynamicActor = PhysicActor<DynamicBody>;
```

### Scene class

```cpp
void execute(const Frame&);               // set main update function
void add(Actor&, i16 layer = 0);          // add actor to a layer
void add(const Frame&, i16 layer = 0);    // add function to a layer
void remove(Actor&);                      // remove actor from scene
void update(void) const;                  // run one frame
void active(bool)       noexcept;         // enable/disable active
bool active(void) const noexcept;         // check if is active
void setActorActive(Actor&, bool);        // enable/disable a specific actor
void setLayerActive(i16 layer, bool);     // enable/disable all actors on a layer
```

### Act class

```cpp
void add(ssv name, Scene&);               // register a scene
void link(ssv name, sav<ssv> scenes);     // group scenes under a tag
void focus(ssv);                          // activate a scene or link
void update(ssv) const;                   // update a specific scene or link
void update(void) const;                  // update focused scene(s)
void updates(void) const;                 // update all scenes

Tracker<Scene>       scene(ssv);          // get scene by tag
const Tracker<Scene> scene(ssv) const;    // get scene by tag (const)
```

---

## C-Routine

### `Croutine<Args...>` class

```cpp
template<typename F> void load(F&& function);  // attach a coroutine function
void run(Args... args);                        // start with arguments
void run(void);                                // start without arguments (Croutine<> only)
void resume(void) noexcept;                    // resume after pause
void stop(void) noexcept;                      // stop permanently
void wait(void) noexcept;                      // block caller until coroutine finishes
bool isRunning(void) noexcept;                 // check if currently running
u64  ID(void) const noexcept;                  // get coroutine ID
u64  majorID(void) const noexcept;             // get worker thread ID
void priority(croutine::priority) noexcept;    // set scheduling priority (engine, heavy, user)
auto operator co_await(void) noexcept;         // await completion from another coroutine
```

### Priority enum

```cpp
namespace croutine {
enum class priority : u8 {
    engine, // For internal engine C-Routines (not to be used by users)
    heavy,  // For heavy user tasks (loading assets, build map, ...)
    user    // For basic uses
};
} // namespace croutine
```

### Macros helpers

```cpp
rmk_pause();            // yield execution back to the scheduler
rmk_await(coro);        // await another croutine
rmk_lockedPause(lock);  // yield while releasing a PauseGuard lock
```

### Lock (coroutine-safe locks)

#### PauseGuard

```cpp
explicit PauseGuard(std::mutex&); // lock mutex on construction
void unlock(void) noexcept;       // manually unlock
void relock(void) noexcept;       // manually re-lock
```

#### SharedPause

```cpp
explicit SharedPause(std::shared_mutex&); // shared lock on construction
void unlock(void) noexcept;               // manually unlock
void relock(void) noexcept;               // manually re-lock
```

#### Macro helper

```cpp
rmk_lockedPause(lock); // release lock, yield, re-acquire on resume
```

---

## Random class (singleton random)

```cpp
u32  seed(void) noexcept;        // get current seed
void seed(u32)  noexcept;        // set seed

u32  randSeed(void) noexcept;    // generate a hardware random seed
void rollSeed(void) noexcept;    // generate and apply a new random seed

template<IsBasicType T = i32> T rand(const T& min, const T& max) noexcept;      // random integer/float
template<> Vec2d  rand<Vec2d>(const Vec2d& min, const Vec2d& max) noexcept;     // random vector
template<> Fact2d rand<Fact2d>(const Fact2d& min, const Fact2d& max) noexcept;  // random vector
template<> Grid2d rand<Grid2d>(const Grid2d& min, const Grid2d& max) noexcept;  // random vector
template<> Dim2d  rand<Dim2d>(const Dim2d& min, const Dim2d& max) noexcept;     // random dimensions
template<> Color  rand<Color>(const Color& min, const Color& max) noexcept;     // random color in HSL range

Color mixColor(f32 saturation = 1.0f, f32 lightness = 0.5f) noexcept;   // random vivid color (HSL)

template<typename T> T choice(const sav<T>&) noexcept; // random element from span
std::string choice(const sav<ssv>&) noexcept;          // random string from span

std::vector<u8> dice(u8 n, u8 faces) noexcept;  // roll n dice with given face count
bool chance(f32 probability) noexcept;          // true with given probability (0.0–1.0)
```

---

## System class (singleton `system`)

```cpp
void init(void);    // initialize SDL and all subsystems (must be called before Window)
bool isInit(void);  // check if system is initialized

struct Info {
    u32         ramMB(void);           // system RAM in megabytes
    u8          cpuCount(void);        // number of logical CPU cores
    std::string platform(void);        // platform name
    u8          displayCount(void);    // number of connected displays
    u16         channelCount(void);    // number of allocated audio channels
    Dim2d       screenSize(u8 = 0);    // resolution of a display
    Date        currentDay(void);      // current system date
    Clock       currentTime(void);     // current system time
};

struct Setup {
    void allocateChannels(u16);       // set number of audio channels
    bool backend(ssv);                // set render backend
    bool audioMode(ssv);              // set audio resampling mode
    bool scalingMode(ssv);            // set render scaling quality
    bool audioCategory(ssv);          // set audio category
    bool mouseRelativeMode(ssv);      // set mouse relative mode
    bool mobileOrientation(sav<ssv>); // set allowed orientations
};

struct Toggle {
    bool vsync(bool);                   // enable/disable vsync
    bool blockOnPause(bool);            // block on pause (Android)
    void gameController(bool);          // enable/disable game controller support
    bool hideHomeIndicator(bool);       // hide home indicator (iOS)
    void relativeMouseMode(bool);       // enable/disable relative mouse mode
    bool materialAcceleration(bool);    // enable/disable framebuffer acceleration
    bool accelerometerAsJoystick(bool); // use accelerometer as joystick
};

Info   info;    // system information
Setup  setup;   // system setup (must be called before init)
Toggle toggle;  // system toggles (must be called before init)
```

---

## Miscellaneous Utilities

### Nil class (singleton nil)

```cpp
constexpr Nil nil; // universal null/zero placeholder for default constructible type
// Operators: all types comparable to nil via == and !=
// (nil == T() evaluates to true)
```

### Enums

```cpp
enum class layer : i16 {
    min   = -50, // minimum layer
    max   = 249, // maximum layer

    size  = 50, // distance between two layers

    ground = min,           // ground layer start
    world  = ground + size, // world layer start
    sky    = world  + size, // sky layer start
    ui     = sky    + size, // ui layer start
    log    = ui     + size, // log layer start

    count = log + size * 2 - 1 // total layers count
};
```

### Helper functions

```cpp
namespace level {
    i16 ground(u8 wall) noexcept; // wall + layer::ground  (background elements)
    i16 world(u8 wall)  noexcept; // wall + layer::world   (game world objects)
    i16 sky(u8 wall)    noexcept; // wall + layer::sky     (foreground effects)
    i16 ui(u8 wall)     noexcept; // wall + layer::ui      (user interface)
    i16 log(u8 wall)    noexcept; // wall + layer::log     (debug overlay)
}

// Angle utilities
namespace angle {
    fmax degToRad(fmax degrees) noexcept;
    fmax radToDeg(fmax radians) noexcept;

    namespace literal {
        fmax operator""_deg(fmax) noexcept; // degrees to radians literal
        fmax operator""_rad(fmax) noexcept; // radians to degrees literal
    }
}

// File utilities
namespace file {
    std::string jump(sav<ssv> paths) noexcept; // return first existing file path
}

// Time literals
namespace time::literal {
    operator""_ns; operator""_us; operator""_ms;
    operator""_s;  operator""_min; operator""_h;
    operator""_d;  operator""_w; operator""_mo; operator""_y;
}

// Physics unit conversion
namespace physic {
    f32   pixelToMeter(f32) noexcept;
    f32   meterToPixel(f32) noexcept;
    Vec2d pixelToMeter(const Vec2d&) noexcept;
    Vec2d meterToPixel(const Vec2d&) noexcept;
    Dim2d pixelToMeter(const Dim2d&) noexcept;
    Dim2d meterToPixel(const Dim2d&) noexcept;
}
```

### Version helpers

```cpp
// version macros
#define REMAKE2D_VERSION_MAJOR 0
#define REMAKE2D_VERSION_MINOR 4
#define REMAKE2D_VERSION_PATCH 0

// version enum
enum class version : u8 {
    major = REMAKE2D_VERSION_MAJOR,
    minor = REMAKE2D_VERSION_MINOR,
    patch = REMAKE2D_VERSION_PATCH
};

// Helper function
std::string currentVersion(void) noexcept; // full current version (x.y.z)
```

### Global variables

```cpp
inline constexpr fmax pi      = 3.14159265358979;
inline constexpr bool on      = true,  off     = false;
inline constexpr bool isTrue  = true,  isFalse = false;
inline constexpr u8   success = 0,     fail    = 1;
```

---

## Add-ons

### Script

#### SolState class (singleton script)

```cpp
template<typename T, typename... Ctors, typename B = const std::tuple<>, typename... Fields>
registerType(ssv name, std::function<void(SolState::Type&)> init = nullptr, B base = rmk::type::base<>, Fields... fields)  // register C++ type to Lua

template<typename T> void loadVar(ssv id, T& data) noexcept; // expose C++ variable to Lua

std::string version(void) const noexcept;     // get current remakeScript version
std::string loadedTypes(void) const noexcept; // list all registered type names
bool        isLoadedType(ssv) const noexcept; // check if a type is registered
```

#### Script class

```cpp
Script(ssv path);                // load a Lua script
void update(void);               // run the script
template<typename T> T get(ssv); // get a Lua variable by name

Signal<> onFileChanged;          // emitted when script file changes on disk
```

#### Version macros

```cpp
#define REMAKE2D_SCRIPT_VERSION_MAJOR 0
#define REMAKE2D_SCRIPT_VERSION_MINOR 3
#define REMAKE2D_SCRIPT_VERSION_PATCH 0
```

#### Global helpers

```cpp
template<typename... Bases> inline constexpr auto base;
template <typename... Args> inline auto overload(Args&&... args);
```

!!! info
    Lua script execution requires the `remakeScript` add-on to be built and linked (`COMPONENTS Script`). See [Installation](../learn/introduction/install.md#components) for details.

---

## RE:MAKE-CLI

```bash
rmk <script>          # run "script", "script.rmk" or "script.lua"
rmk -p <path>         # add a folder to search scripts in
rmk -l | -r | -v | -h # list prefixes, reset them, versions, help
```
