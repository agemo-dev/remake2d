#include <remake2d/camera.hpp>
#include <remake2d/shape.hpp>

#include <utility>
#include <algorithm>
#include <cmath>

namespace rmk {

Camera::Camera(void) {
    _wire();
}

Camera::Camera(const Vec2d& pos, const Dim2d& dim, const Dim2d& bounds)
    : m_center(pos), m_size(dim), m_limit(bounds), m_ghost(pos), m_last_point(pos) {
    _wire();
}

Camera::Camera(const Camera& other)
    : Trackable(other)
    , m_tracker(other.m_tracker)
    , m_center(other.m_center)
    , m_size(other.m_size)
    , m_limit(other.m_limit)
    , m_offset(other.m_offset)
    , m_ghost(other.m_ghost)
    , m_last_point(other.m_last_point)
    , m_zoom(other.m_zoom)
    , m_smoothing(other.m_smoothing)
{
    onMove = other.onMove;
    _wire();
}

Camera& Camera::operator=(const Camera& other) {
    if (this != &other) {
        m_tracker    = other.m_tracker;
        m_center     = other.m_center;
        m_size       = other.m_size;
        m_limit      = other.m_limit;
        m_offset     = other.m_offset;
        m_ghost      = other.m_ghost;
        m_last_point = other.m_last_point;
        m_zoom       = other.m_zoom;
        m_smoothing  = other.m_smoothing;
        onMove       = other.onMove;
        _bindSelf();
    }
    return *this;
}

void Camera::_bindSelf(void) {
    Tracker<Camera> track = tracker();
    onMove.bind([track](void) mutable { return track && track->_hasMove(); });
}

void Camera::_wire(void) {
    _bindSelf();
    Tracker<Camera> track = tracker();
    onMove._joinInternal([track](void) mutable { if (track) track->_offset();  });
    onMove._joinInternal([track](void) mutable { if (track) track->_replace(); });
}

void Camera::_clamp(Vec2d& point) const noexcept {
    if (m_limit != nil) {
        auto [ hw , hh ] = m_size / (2.0f * m_zoom);
        point.x = std::clamp(point.x, hw, std::max(hw, m_limit.w - hw));
        point.y = std::clamp(point.y, hh, std::max(hh, m_limit.h - hh));
    }
}

void Camera::move(const Vec2d& pos) noexcept {
    m_center = pos;
    m_ghost  = pos;
    _clamp(m_center);
    _clamp(m_ghost);
}

void Camera::limit(const Dim2d& bounds) noexcept {
    m_limit = bounds;
    _clamp(m_center);
    _clamp(m_ghost);
}

void Camera::resize(const Dim2d& dim) noexcept {
    m_size = dim;
}

void Camera::scale(const Fact2d& scaling) noexcept {
    m_size *= (Dim2d) scaling;
}

void Camera::translate(const Vec2d& dist) noexcept {
    m_center += dist;
    m_ghost  += dist;
    _clamp(m_center);
    _clamp(m_ghost);
}

void Camera::smoothing(f32 s) noexcept {
    m_smoothing = std::clamp(s, 0.0f, 1.0f);
}

f32 Camera::smoothing(void) const noexcept {
    return m_smoothing;
}

void Camera::zoom(f32 z) noexcept {
    m_zoom = std::max(z, 0.1f);
}

f32 Camera::zoom(void) const noexcept {
    return m_zoom;
}

Dim2d Camera::size(void) const noexcept {
    return m_size;
}

Vec2d Camera::center(void) const noexcept {
    return m_center;
}

Dim2d Camera::limit(void) const noexcept {
    return m_limit;
}

Vec2d Camera::offset(void) const noexcept {
    return m_offset;
}

void Camera::follow(const Followable& obj) noexcept {
    const Tracker<Followable> target = obj.tracker();
    if (m_tracker == target) return;

    m_tracker    = target;
    m_last_point = obj.center();
    m_offset     = {0};
    if (m_smoothing <= 0.0f) {
        m_ghost = m_last_point;
        _clamp(m_ghost);
    }
}

void Camera::unfollow(void) noexcept {
    m_tracker = Tracker<Followable>();
}

Vec2d Camera::viewCenter(void) const noexcept {
    return m_ghost;
}

Vec2d Camera::followedPoint(void) const noexcept {
    return m_tracker.locate() ? m_tracker->center() : nil;
}

bool Camera::_hasMove(void) const noexcept {
    if (!m_tracker) return false;
    const Vec2d followed = m_tracker->center();
    if (followed != m_last_point) return true;
    if (m_smoothing <= 0.0f) return false;

    Vec2d target = followed;
    _clamp(target);
    return std::abs(target.x - m_ghost.x) > 0.5f || std::abs(target.y - m_ghost.y) > 0.5f;
}

void Camera::_offset(void) noexcept {
    if (!m_tracker) return;
    const Vec2d followed = m_tracker->center();
    const Vec2d previous = m_ghost;

    if (m_smoothing > 0.0f) {
        const f32 t = 1.0f - std::exp(-(f32)delta.tick() / (0.5f * m_smoothing));
        m_ghost.x += (followed.x - m_ghost.x) * t;
        m_ghost.y += (followed.y - m_ghost.y) * t;
    } else {
        m_ghost = followed;
    }

    _clamp(m_ghost);
    m_offset = m_ghost - previous;
}

void Camera::_replace(void) noexcept {
    if(m_tracker) m_last_point = m_tracker->center();
}

}//namespace rmk