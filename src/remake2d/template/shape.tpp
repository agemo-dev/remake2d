#ifndef REMAKE2D_SHAPE_TPP_
#define REMAKE2D_SHAPE_TPP_

#include <remake2d/math.hpp>

namespace rmk{

template<IsShape S> S Geometry::as(void) const noexcept {
    return S(m_center, m_size);
}

template<usize PointCount> requires IsValidPointCount<PointCount>
Shape<PointCount>::Shape(const Vec2d& pos,const Dim2d& dim) : Geometry(pos, dim)  {
    _build();
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::_writeVertices(VertexBatch& b, Color c) const noexcept {
    for (usize i = 0; i + 2 < PointCount; i++) {
        b.vertices.push_back(Vertex{ m_points[0].x,   m_points[0].y,   c });
        b.vertices.push_back(Vertex{ m_points[i+1].x, m_points[i+1].y, c });
        b.vertices.push_back(Vertex{ m_points[i+2].x, m_points[i+2].y, c });
    }
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::_dirty(void) noexcept {
    is_draw_dirty  = true;
    is_fill_dirty  = true;
}

template<usize PointCount> requires IsValidPointCount<PointCount>
Vec2d Shape<PointCount>::center(void) const noexcept {
    return m_center;
}

template<usize PointCount> requires IsValidPointCount<PointCount>
Dim2d Shape<PointCount>::size(void) const noexcept {
    return m_size;
}

template<usize PointCount> requires IsValidPointCount<PointCount>
u8 Shape<PointCount>::pointCount(void) const noexcept {
    return PointCount;
}

template<usize PointCount> requires IsValidPointCount<PointCount>
const Vec2d* Shape<PointCount>::data(void) const noexcept {
    return m_points.data();
}

template<usize PointCount> requires IsValidPointCount<PointCount>
const std::array<Vec2d, PointCount>& Shape<PointCount>::points(void) const noexcept {
    return m_points;
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::move(const Vec2d& pos) noexcept {
    transform(pos - m_center, 0, {1});
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::rotate(f32 angle) noexcept {
    transform({0}, angle, {1});
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::scale(const Fact2d& scaling) noexcept {
    transform({0}, 0, scaling);
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::translate(const Vec2d& delta) noexcept {
    transform(delta, 0, {1});
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::resize(const Dim2d& dim) noexcept {
    transform({0}, 0, (Fact2d)(dim / m_size));
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {

    f32 cosA = std::cos(angle);
    f32 sinA = std::sin(angle);

    // sanitize scaling
    // fact * size >= 1px <=> fact >= 1px / size
    const Fact2d limit{ m_size.w > 0.0f ? 1.0f / m_size.w : 0.0f, m_size.h > 0.0f ? 1.0f / m_size.h : 0.0f };
    Fact2d clrscl = scaling.abs().max(limit);

    for(auto& p : m_points) {
        // translation
        auto [x, y] = p - m_center;

        // scaling
        x *= clrscl.x;
        y *= clrscl.y;

        // rotation
        Vec2d rotation = {
            x * cosA - y * sinA,
            x * sinA + y * cosA
        };

        // transformation
        p = m_center + rotation + delta;
    }

    m_center += delta;
    m_size   *= (Dim2d)clrscl;

	_dirty();
}

template<usize PointCount> requires IsValidPointCount<PointCount>
bool Shape<PointCount>::hasIntersected(const Geometry& other) const noexcept {

    // first step : bounding box test
    auto getBounds = [](const Vec2d pts[], u8 n) -> std::array<f32, 4> {
        f32 minX = INFINITY,  minY = INFINITY;
        f32 maxX = -INFINITY, maxY = -INFINITY;
        for(usize i = 0; i < n; i++) {
            minX = std::min(minX, pts[i].x);
            maxX = std::max(maxX, pts[i].x);
            minY = std::min(minY, pts[i].y);
            maxY = std::max(maxY, pts[i].y);
        }
        return { minX, maxX, minY, maxY };
    };

    auto [minAx, maxAx, minAy, maxAy] = getBounds(data(), PointCount);
    auto [minBx, maxBx, minBy, maxBy] = getBounds(other.data(), other.pointCount());

    if(maxAx < minBx || maxBx < minAx || maxAy < minBy || maxBy < minAy) return false;

    // second step : checking axes
    auto checkAxes = [](const Vec2d A[], const u8& n1, const Vec2d B[], const u8& n2) {
        for(usize i = 0; i < n1; i++) {
            Vec2d edge = A[(i + 1) % n1] - A[i];
            Vec2d axis = { -edge.y, edge.x };

            f32 minA = INFINITY, maxA = -INFINITY;
            for(usize j = 0; j < n1; j++) {
                f32 proj = A[j].x * axis.x + A[j].y * axis.y;
                minA = std::min(minA, proj);
                maxA = std::max(maxA, proj);
            }

            f32 minB = INFINITY, maxB = -INFINITY;
            for(usize j = 0; j < n2; j++) {
                f32 proj = B[j].x * axis.x + B[j].y * axis.y;
                minB = std::min(minB, proj);
                maxB = std::max(maxB, proj);
            }
            if(maxA < minB || maxB < minA) return false;
        }
        return true;
    };

    return checkAxes(data(), PointCount, other.data(), other.pointCount()) && checkAxes(other.data(), other.pointCount(), data(), PointCount);
}

template<usize PointCount> requires IsValidPointCount<PointCount>
void Shape<PointCount>::_build(void) noexcept {

    for(u16 i = 0; i < PointCount; i++) {
        f32 angle = 2.0f * (f32)(pi) * i / PointCount;

        f32 cosA = std::cos(angle);
        f32 sinA = std::sin(angle);

        m_points[i] = {
            m_center.x + m_size.w / 2.0f * cosA,
            m_center.y + m_size.h / 2.0f * sinA
        };
    }

    _dirty();
}

}//namespace rmk
#endif