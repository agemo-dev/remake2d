#include <remake2d/camera.hpp>
#include <remake2d/shape.hpp>

#include <utility>

namespace rmk {

Camera::Camera(void) {
    Tracker<Camera> track = this->tracker();
    onMove.bind([track](void) { return track->_hasMove(); });
    onMove.joinPriority([track](void) mutable { track->_offset();  });
    onMove.joinPriority([track](void) mutable { track->_replace(); });
}

Camera::Camera(const Vec2d& center, const Dim2d& size, const Dim2d& limit)
 :  m_center(center), m_size(size), m_limit(limit), m_ghost(center), m_last_point(center) {
    Tracker<Camera> track = tracker();
    onMove.bind([track](void) { return track->_hasMove(); });
    onMove.joinPriority([track](void) mutable { track->_offset();  });
    onMove.joinPriority([track](void) mutable { track->_replace(); });
 }

void Camera::move(const Vec2d& center) noexcept {
    m_center = center;
    m_ghost  = center;
}

void Camera::limit(const Dim2d& limit) noexcept {
    m_limit = limit;
}

void Camera::resize(const Dim2d& size) noexcept {
    m_size = size;
}

void Camera::scale(const Fact2d& scaling) noexcept {
    m_size *= (Dim2d) scaling;
}

void Camera::translate(const Vec2d& dist) noexcept {
    m_center += dist;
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
    m_tracker = obj.tracker();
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
    if(!m_tracker) return false;
    Vec2d followed = m_tracker->center();
    Vec2d lasted   = m_last_point;

    return followed != lasted;
}

void Camera::_offset(void) noexcept {
    if(!m_tracker) return;
    const Vec2d followed = m_tracker->center();

    if (m_smoothing > 0.0f) {
        Vec2d ghost = m_ghost;
        f32   t     = m_smoothing * (f32) delta.tick();
        ghost.x     = ghost.x + (followed.x - ghost.x) * t;
        ghost.y     = ghost.y + (followed.y - ghost.y) * t;
        m_ghost = ghost;
    } else {
        m_ghost = followed;
    }

    if (m_limit != nil) {
        auto [ hw , hh ] = m_size / (2.0f * m_zoom);
        m_ghost.x = std::clamp(m_ghost.x, hw, std::max(hw, m_limit.w - hw));
        m_ghost.y = std::clamp(m_ghost.y, hh, std::max(hh, m_limit.h - hh));
    }

    m_offset = m_ghost - m_last_point;
}

void Camera::_replace(void) noexcept {
    if(m_tracker) m_last_point = m_tracker->center();
}

}//namespace rmk