#include <remake2d/shape.hpp>
#include <remake2d/utility.hpp>

#include <algorithm>

namespace rmk {

Geometry::Geometry(const Vec2d& pos, const Dim2d& dim) : m_center(pos), m_size(dim.abs().max(1)) {}

void Geometry::fill(const Printable& main) const noexcept {
    _spliceFill(main, [this] {
        if (_fill_cache_.empty()) _fill_cache_.emplace_back();
        auto& batch = _fill_cache_.front();
        batch.vertices.clear();
        batch.vertices.reserve((pointCount() - 2) * 3);
        _writeVertices(batch, color());

        is_fill_dirty = false;
    });
}

void Geometry::draw(const Printable& main) const noexcept {
    _spliceDraw(main, [this] {
        if (_draw_cache_.empty()) _draw_cache_.emplace_back();
        auto& pack = _draw_cache_.front();
        pack.color = color();
        pack.points.assign(data(), data() + pointCount());
        pack.points.push_back(pack.points.front());

        is_draw_dirty = false;
    });
}

template<> Point Geometry::as(void) const noexcept {
    return Point(m_center);
}

template<> Circle Geometry::as(void) const noexcept {
    return Circle(m_center, m_size.w);
}

template<> Square Geometry::as(void) const noexcept {
    return Square(m_center, m_size.w);
}

Point::Point(const Vec2d& pos) : Shape<1>(pos, 1) {
    _build();
}

void Point::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {
    Shape<1>::transform(delta, angle * 0 * scaling.x, 1);
}

void Point::_build(void) noexcept {
    m_points[0] = m_center;
}

Circle::Circle(const Vec2d& pos, f32 diameter) : Shape<36>(pos, diameter) {}

void Circle::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {
    Ellipse::transform(delta, angle, scaling.x);
}


Triangle::Triangle(const Vec2d& pos, const Dim2d& dim) : Shape<3>(pos, dim) {
    rotate(static_cast<f32>(- pi / 2));
}

Rectangle::Rectangle(const Vec2d& pos, const Dim2d& dim) : Shape<4>(pos, dim) {
    _build();
}

void Rectangle::_build(void) noexcept {
    Dim2d delta = m_size / 2.0f;

    m_points[0] = {m_center.x - delta.w, m_center.y - delta.h};
    m_points[1] = {m_center.x + delta.w, m_center.y - delta.h};
    m_points[2] = {m_center.x + delta.w, m_center.y + delta.h};
    m_points[3] = {m_center.x - delta.w, m_center.y + delta.h};

    _dirty();
}


Square::Square(const Vec2d& pos, f32 dim) : Rectangle(pos, dim) {}

void Square::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {
    Rectangle::transform(delta, angle, scaling.x);
}

} // namespace rmk