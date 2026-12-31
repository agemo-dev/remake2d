#include <remake2d/parallax.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/vector.hpp>
#include <remake2d/camera.hpp>
#include <remake2d/window.hpp>
#include <remake2d/time.hpp>

#include <cmath>
#include <utility>
#include <algorithm>

namespace rmk {

Parallax::Parallax(const Vec2d& pos, const Dim2d& dim, sav<Sprite> sprites, sav<u8> quotients)
    : m_size(dim), m_center(pos) {

    m_speed_quotients = quotients.vector();
    std::vector<Sprite> list = sprites.vector();
    u32 sprite_count  = (u32)list.size();

    if (m_speed_quotients.size() > sprite_count && sprite_count > 1) {
        u32 n = sprite_count;
        std::vector<u8> temp;
        temp.reserve(n);
        for (u32 i = 0; i < n; i++) {
            u32 idx = i * ((u32)m_speed_quotients.size() - 1) / (n - 1);
            temp.emplace_back(m_speed_quotients[idx]);
        }
        m_speed_quotients = std::move(temp);
    }

    if (m_speed_quotients.empty()) m_speed_quotients.push_back(0);
    m_parse = std::max<u32>(1, sprite_count / (u32)m_speed_quotients.size());

    m_layers.reserve(sprite_count);
    for (u32 i = 0; i < sprite_count; ++i) {
        u32 q     = std::min<u32>(i / m_parse, (u32)m_speed_quotients.size() - 1);
        f32 speed = 1.0f - (m_speed_quotients[q] / 100.0f);

        Sprite a = std::move(list[i]);
        a.resize(m_size);
        a.move(m_center);

        Sprite b = a;
        b.move({ m_center.x - m_size.w, m_center.y });

        m_layers.push_back(Layer{ std::move(a), std::move(b), speed, {0.0f, 0.0f} });
    }

    parallax._registerParallax(this);
}

Parallax::Parallax(const Parallax& other)
    : Printable(other)
    , Trackable(other)
    , m_layers(other.m_layers)
    , m_speed_quotients(other.m_speed_quotients)
    , m_velocity(other.m_velocity)
    , m_size(other.m_size)
    , m_center(other.m_center)
    , m_parse(other.m_parse)
    , m_sync_cam(other.m_sync_cam)
    , m_cam_point(other.m_cam_point)
{
    parallax._registerParallax(this);
}

Parallax::Parallax(Parallax&& other) noexcept
    : Printable(std::move(other))
    , Trackable(std::move(other))
    , m_layers(std::move(other.m_layers))
    , m_speed_quotients(std::move(other.m_speed_quotients))
    , m_velocity(other.m_velocity)
    , m_size(other.m_size)
    , m_center(other.m_center)
    , m_parse(other.m_parse)
    , m_sync_cam(other.m_sync_cam)
    , m_cam_point(other.m_cam_point)
{
    parallax._registerParallax(this);
}

Parallax& Parallax::operator=(const Parallax& other) {
    if (this != &other) {
        Printable::operator=(other);
        Trackable::operator=(other);
        m_layers          = other.m_layers;
        m_speed_quotients = other.m_speed_quotients;
        m_velocity        = other.m_velocity;
        m_size            = other.m_size;
        m_center          = other.m_center;
        m_parse           = other.m_parse;
        m_sync_cam        = other.m_sync_cam;
        m_cam_point       = other.m_cam_point;
        parallax._registerParallax(this);
    }
    return *this;
}

Parallax& Parallax::operator=(Parallax&& other) noexcept {
    if (this != &other) {
        parallax._unregisterParallax(this);
        Printable::operator=(std::move(other));
        Trackable::operator=(std::move(other));
        m_layers          = std::move(other.m_layers);
        m_speed_quotients = std::move(other.m_speed_quotients);
        m_velocity        = other.m_velocity;
        m_size            = other.m_size;
        m_center          = other.m_center;
        m_parse           = other.m_parse;
        m_sync_cam        = other.m_sync_cam;
        m_cam_point       = other.m_cam_point;
        parallax._registerParallax(this);
    }
    return *this;
}

void Parallax::velocity(const Vec2d& v) noexcept {
    m_velocity = v;
}

Vec2d Parallax::velocity(void) const noexcept {
    return m_velocity;
}

void Parallax::move(const Vec2d& pos) noexcept {
    transform(pos - m_center, {1});
}

void Parallax::resize(const Dim2d& dim) noexcept {
    transform({0}, (Fact2d)(dim / m_size));
}

void Parallax::translate(const Vec2d& delta) noexcept {
    transform(delta, {1});
}

void Parallax::scale(const Fact2d& scaling) noexcept {
    transform({0}, scaling);
}

Vec2d Parallax::center(void) const noexcept {
    return m_center;
}

Dim2d Parallax::size(void) const noexcept {
    return m_size;
}

void Parallax::linkCamera(const Camera& cam) noexcept {
    m_sync_cam  = cam.tracker();
    m_cam_point = cam.viewCenter();
}

// Places the two sprites of a layer from its accumulated offset. The offset is wrapped
// on x, so scrolling is endless in both directions: sprite_a sits at the offset and
// sprite_b one width behind it, together they always cover the whole area.
void Parallax::_tile(Layer& strip) const noexcept {
    f32 w = strip.sprite_a.size().w;

    if (w > 0.0f) {
        strip.offset.x = std::fmod(strip.offset.x, w);
        if (strip.offset.x < 0.0f) strip.offset.x += w;
    }

    Vec2d pos_a = { m_center.x + strip.offset.x, m_center.y + strip.offset.y };
    strip.sprite_a.move(pos_a);
    strip.sprite_b.move({ pos_a.x - w, pos_a.y });
}

void Parallax::update(void) noexcept {

    const f32 dt = (f32)delta.tick();
    Vec2d shift{ m_velocity.x * dt, m_velocity.y * dt };

    if (m_sync_cam) {
        const Vec2d point = m_sync_cam->viewCenter();
        shift.x += point.x - m_cam_point.x;
        shift.y += point.y - m_cam_point.y;
        m_cam_point = point;
    }

    for (auto& layer : m_layers) {

        layer.offset.x += shift.x * layer.speed;
        layer.offset.y += shift.y * layer.speed;

        _tile(layer);
    }

    is_fill_dirty = true;
    is_draw_dirty = true;
}

void Parallax::fill(const Printable& main) const noexcept {

    from(main);

    for (auto& layer : m_layers) {
        layer.sprite_a.fill(main);
        layer.sprite_b.fill(main);
    }

    is_fill_dirty = false;
    filled        = true;
}

void Parallax::draw(const Printable& main) const noexcept {

    from(main);

    for (auto& layer : m_layers) {
        layer.sprite_a.draw(main);
        layer.sprite_b.draw(main);
    }

    is_draw_dirty = false;
    drawn         = true;
}

void Parallax::transform(const Vec2d& delta, const Fact2d& scaling) noexcept {
    m_center     += delta;
    const Fact2d limit{ m_size.w > 0.0f ? 1.0f / m_size.w : 0.0f, m_size.h > 0.0f ? 1.0f / m_size.h : 0.0f };
    m_size       *= (Dim2d) scaling.abs().max(limit);

    for (auto& l : m_layers) {
        l.sprite_a.transform(delta, 0, scaling);
        l.sprite_b.transform(delta, 0, scaling);
        _tile(l);
    }
}

Parallax::~Parallax(void) {
    parallax._unregisterParallax(this);
}

void ParallaxManager::update(void) {
    for (auto& para : m_parallaxs) if (para) para->update();
}

ParallaxManager& ParallaxManager::getInstance(void) noexcept {
    static ParallaxManager instance;
    return instance;
}

void ParallaxManager::_registerParallax(const Parallax * para) noexcept {
    auto t  = para->tracker();
    auto it = std::find(m_parallaxs.begin(), m_parallaxs.end(), t);
    if (it == m_parallaxs.end()) m_parallaxs.push_back(t);
}

void ParallaxManager::_unregisterParallax(const Parallax * para) noexcept {
    auto it = std::find(m_parallaxs.begin(), m_parallaxs.end(), para->tracker());
    if (it != m_parallaxs.end()) m_parallaxs.erase(it);
}

} //namespace rmk