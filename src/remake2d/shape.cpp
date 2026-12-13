#include <remake2d/shape.hpp>
#include <remake2d/utility.hpp>

#include <algorithm>

namespace rmk {

Geometry::Geometry(const Vec2d& center, const Dim2d& size) : m_center(center), m_size(size.abs().max(1)) {}

void Geometry::fill(const Printable& main) const noexcept {
    bool toRoot = (&main == static_cast<const Printable*>(this));

    if (!is_fill_dirty && !toRoot && _fill_id_ >= 0 && _main_fill_id_ == main._mainId()) {
        main._fill_deep_ += _last_vertex_count_;
        return;
    }
    if (!is_fill_dirty && toRoot) {
        main._fill_deep_ += _last_vertex_count_;
        return;
    }

    auto& cache     = _fill_cache_;
    auto& mainCache = main._fill_cache_;

    u32  deep        = main._fill_deep_;
    bool isFirstTime = _fill_id_ < 0 || _main_fill_id_ != main._mainId();

    if (!toRoot) {
        main.filled = true;
        _inheritData(main.color(), main.layer());

        if (_main_fill_id_ != main._mainId()) {
            _main_fill_id_      = main._mainId();
            _fill_id_           = -1;
            _last_vertex_count_ = 0;
        }

        if (!isFirstTime && deep < (u32)_fill_id_) {
            mainCache.erase(mainCache.begin() + deep, mainCache.begin() + _fill_id_);
        }
    }

    if (pointCount() < 3) {
        is_fill_dirty = false;
        return;
    }

    else if (is_fill_dirty) {
        if (cache.empty()) cache.emplace_back();
        auto& batch = cache.front();
        batch.vertices.clear();
        batch.vertices.reserve((pointCount() - 2) * 3);
        _writeVertices(batch, color());

        is_fill_dirty = false;
    }

    _current_vertex_count_ = (u32)cache.size();

    if (!toRoot) {
        if (isFirstTime) {
            mainCache.insert(mainCache.begin() + deep, cache.begin(), cache.end());
        } else {
            u32 overlap = std::min(_last_vertex_count_, _current_vertex_count_);
            std::copy(
                cache.begin(), cache.begin() + overlap,
                mainCache.begin() + deep
            );

            if (_last_vertex_count_ < _current_vertex_count_) {
                mainCache.insert(
                    mainCache.begin() + deep + _last_vertex_count_,
                    cache.begin() + _last_vertex_count_, cache.end()
                );
            } else if (_last_vertex_count_ > _current_vertex_count_) {
                mainCache.erase(
                    mainCache.begin() + deep + _current_vertex_count_,
                    mainCache.begin() + deep + _last_vertex_count_
                );
            }
        }

        _fill_id_ = (i32)deep;
    }

    _last_vertex_count_ = _current_vertex_count_;
    main._fill_deep_    = (toRoot ? 0 : deep) + _current_vertex_count_;

    filled = true;
}

void Geometry::draw(const Printable& main) const noexcept {
    bool toRoot = (&main == static_cast<const Printable*>(this));

    if (!is_draw_dirty && !toRoot && _draw_id_ >= 0 && _main_id_ == main._mainId()) {
        main._draw_deep_ += _last_point_count_;
        return;
    }
    if (!is_draw_dirty && toRoot) {
        main._draw_deep_ += _last_point_count_;
        return;
    }

    auto& cache     = _draw_cache_;
    auto& mainCache = main._draw_cache_;

    u32  deep        = main._draw_deep_;
    bool isFirstTime = _draw_id_ < 0 || _main_id_ != main._mainId();

    if (!toRoot) {
        main.drawn = true;
        _inheritData(main.color(), main.layer());

        if (_main_id_ != main._mainId()) {
            _main_id_          = main._mainId();
            _draw_id_          = -1;
            _last_point_count_ = 0;
        }

        if (!isFirstTime && deep < (u32)_draw_id_) {
            mainCache.erase(mainCache.begin() + deep, mainCache.begin() + _draw_id_);
        }
    }

    if (is_draw_dirty) {
        if (cache.empty()) cache.emplace_back();
        auto& pack = cache.front();
        pack.color = color();
        pack.points.clear();
        pack.points.assign(data(), data() + pointCount());
        pack.points.push_back(pack.points.front());

        is_draw_dirty = false;
    }

    _current_point_count_ = (u32)cache.size();

    if (!toRoot) {
        if (isFirstTime) {
            mainCache.insert(mainCache.begin() + deep, cache.begin(), cache.end());
        } else {
            u32 overlap = std::min(_last_point_count_, _current_point_count_);
            std::copy(
                cache.begin(), cache.begin() + overlap,
                mainCache.begin() + deep
            );

            if (_last_point_count_ < _current_point_count_) {
                mainCache.insert(
                    mainCache.begin() + deep + _last_point_count_,
                    cache.begin() + _last_point_count_, cache.end()
                );
            } else if (_last_point_count_ > _current_point_count_) {
                mainCache.erase(
                    mainCache.begin() + deep + _current_point_count_,
                    mainCache.begin() + deep + _last_point_count_
                );
            }
        }

        _draw_id_ = (i32)deep;
    }

    _last_point_count_ = _current_point_count_;
    main._draw_deep_   = (toRoot ? 0 : deep) + _current_point_count_;

    drawn = true;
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

Circle::Circle(const Vec2d& center, f32 diameter) : Shape<36>(center, diameter) {}

void Circle::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {
    Ellipse::transform(delta, angle, scaling.x);
}


Triangle::Triangle(const Vec2d& center, const Dim2d& size) : Shape<3>(center, size) {
    rotate(- pi / 2);
}

Rectangle::Rectangle(const Vec2d& center, const Dim2d& size) : Shape<4>(center, size) {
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


Square::Square(const Vec2d& center, f32 size) : Rectangle(center, size) {}

void Square::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {
    Rectangle::transform(delta, angle, scaling.x);
}

} // namespace rmk