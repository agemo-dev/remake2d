#ifndef REMAKE2D_SHAPE_
#define REMAKE2D_SHAPE_

#include <remake2d/area.hpp>
#include <remake2d/vector.hpp>
#include <remake2d/camera.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/concept.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/private/draw.hpp>
#include <remake2d/private/point.hpp>
#include <remake2d/config/forward.hpp>

#include <array>
#include <vector>
#include <algorithm>

namespace rmk {

template<usize Count>
concept IsValidPointCount = (Count > (u8)point::min && Count <= (u8)point::max);

class Geometry : public Followable, public Printable {

protected:
    Vec2d       m_center{0.0f};
    Dim2d       m_size{1.0f};
    bool        m_is_changed{false};

public:
    Geometry(void)                            = default;
    Geometry(const Geometry&)                 = default;
    Geometry(Geometry&&) noexcept             = default;
    Geometry& operator=(const Geometry&)      = default;
    Geometry& operator=(Geometry&&) noexcept  = default;

public:
    Geometry(const Vec2d&, const Dim2d&);

public:
    template<IsShape S> S as(void) const noexcept;

public:
    virtual void rotate(f32)              noexcept = 0;
    virtual void move(const Vec2d&)       noexcept = 0;
    virtual void resize(const Dim2d&)     noexcept = 0;
    virtual void scale(const Fact2d&)     noexcept = 0;
    virtual void translate(const Vec2d&)  noexcept = 0;
    virtual void transform(const Vec2d& , f32, const Fact2d&) noexcept = 0;

    virtual u8 pointCount(void)        const noexcept = 0;
    virtual const Vec2d* data(void)    const noexcept = 0;

    virtual Dim2d size(void)           const noexcept = 0;
    virtual Vec2d center(void)         const noexcept override = 0;

public:
    void draw(const Printable&) const noexcept override;
    void fill(const Printable&) const noexcept override;

public:
    virtual bool hasIntersected(const Geometry&) const noexcept = 0;

protected:
    virtual void _build(void) noexcept = 0;
    virtual void _dirty(void) noexcept = 0;
    virtual void _writeVertices(VertexBatch&, Color) const noexcept = 0;

public:
    virtual ~Geometry(void) = default;

private:
    friend class Window;
    friend class Camera;
    friend class PhysicBody;
    template<IsShape S> friend class Texture;
};


template<usize PointCount> requires IsValidPointCount<PointCount>
class Shape : public Geometry {

protected:
    std::array<Vec2d, PointCount>    m_points;

public:
    Shape(void)                                     = default;
    Shape(const Shape<PointCount>&)                 = default;
    Shape(Shape<PointCount>&&) noexcept             = default;
    Shape& operator=(const Shape<PointCount>&)      = default;
    Shape& operator=(Shape<PointCount>&&) noexcept  = default;

public:
    Shape(const Vec2d&, const Dim2d&);

protected:
    void _dirty(void)         noexcept override;
    virtual void _build(void) noexcept override;
    void _writeVertices(VertexBatch&, Color) const noexcept override;

public:
    void rotate(f32)                                          noexcept override;
    void move(const Vec2d&)                                   noexcept override;
    void scale(const Fact2d&)                                 noexcept override;
    void resize(const Dim2d&)                                 noexcept override;
    void translate(const Vec2d&)                              noexcept override;
    virtual void transform(const Vec2d& , f32, const Fact2d&) noexcept override;

public:
    u8 pointCount(void)       const noexcept override;
    const Vec2d* data(void)   const noexcept override;
    Dim2d size(void)          const noexcept override;
    Vec2d center(void)        const noexcept override;

public:
    const std::array<Vec2d, PointCount>& points(void)  const noexcept;

public:
    virtual bool hasIntersected(const Geometry&) const noexcept override;

public:
    virtual ~Shape(void) = default;

private:
    friend class Window;
    friend class Camera;
    friend class PhysicBody;
    template<IsShape S> friend class Texture;
};


class Point : public Shape<1> {

public:
    Point(void)                       = default;
    Point(Point&&)                    = default;
    Point(const Point&)               = default;
    Point& operator=(Point&&)         = default;
    Point& operator=(const Point&)    = default;

public:
    Point(const Vec2d&);

private:
    void _build(void) noexcept override;

public:
    void transform(const Vec2d& , f32, const Fact2d&)  noexcept override;

public:
    friend class Window;
    friend class Camera;
    friend class PhysicBody;
    template<IsShape S> friend class Texture;
};

class Circle : public Shape<36> {

public:
    Circle(void)                        = default;
    Circle(Circle&&)                    = default;
    Circle(const Circle&)               = default;
    Circle& operator=(Circle&&)         = default;
    Circle& operator=(const Circle&)    = default;

public:
    Circle(const Vec2d&, f32);

public:
    void transform(const Vec2d& , f32, const Fact2d&)  noexcept override;

public:
    friend class Window;
    friend class Camera;
    friend class PhysicBody;
    template<IsShape S> friend class Texture;
};

class Triangle : public Shape<3> {

public:
    Triangle(void)                          = default;
    Triangle(Triangle&&)                    = default;
    Triangle(const Triangle&)               = default;
    Triangle& operator=(Triangle&&)         = default;
    Triangle& operator=(const Triangle&)    = default;

public:
    Triangle(const Vec2d&, const Dim2d&);

public:
    friend class Window;
    friend class Camera;
    friend class PhysicBody;
    template<IsShape S> friend class Texture;
};

class Rectangle : public Shape<4> {

public:
    Rectangle(void)                          = default;
    Rectangle(Rectangle&&)                   = default;
    Rectangle(const Rectangle&)              = default;
    Rectangle& operator=(Rectangle&&)        = default;
    Rectangle& operator=(const Rectangle&)   = default;

public:
    Rectangle(const Vec2d&, const Dim2d&);

private:
    void _build(void) noexcept override;

private:
    friend class Window;
    friend class Camera;
    friend class PhysicBody;
    template<IsShape S> friend class Texture;
};

class Square : public Rectangle {

public:
    Square(void)                        = default;
    Square(Square&&)                    = default;
    Square(const Square&)               = default;
    Square& operator=(Square&&)         = default;
    Square& operator=(const Square&)    = default;

public:
    Square(const Vec2d&, f32);

public:
    void transform(const Vec2d& , f32, const Fact2d&)  noexcept override;

public:
    friend class Window;
    friend class Camera;
    friend class PhysicBody;
    template<IsShape S> friend class Texture;
};


using Line      = Shape<2>;
using Diamond   = Shape<4>;
using Hexagon   = Shape<6>;
using Ellipse   = Shape<36>;

template<> Point  Geometry::as(void) const noexcept;
template<> Circle Geometry::as(void) const noexcept;
template<> Square Geometry::as(void) const noexcept;

}//namespace rmk

#include <remake2d/template/shape.tpp>

#endif