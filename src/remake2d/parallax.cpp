#include <remake2d/parallax.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/vector.hpp>
#include <remake2d/camera.hpp>
#include <remake2d/window.hpp>
#include <remake2d/time.hpp>

#include <utility>
#include <algorithm>

namespace rmk {

Parallax::Parallax(const Vec2d& center, const Dim2d& size, const std::vector<Sprite>& sprites, const std::vector<u8>& quotients)
    : m_size(size), m_center(center) {

    m_speed_quotients = std::vector<u8>(quotients.begin(), quotients.end());
    u32 sprite_count  = sprites.size();

    if (m_speed_quotients.size() > sprite_count && sprite_count > 1) {
        u32 n = sprite_count;
        std::vector<u8> temp;
        temp.reserve(n);
        for (u32 i = 0; i < n; i++) {
            u32 idx = i * (m_speed_quotients.size() - 1) / (n - 1);
            temp.emplace_back(m_speed_quotients[idx]);
        }
        m_speed_quotients = std::move(temp);
    }

	if (m_speed_quotients.empty()) m_speed_quotients.push_back(0);
    m_parse = std::max<u32>(1, sprite_count / m_speed_quotients.size());
    m_sprite_list = sprites;

    transform(center, { size.w, size.h });
    parallax._registerParallax(this);
}

void Parallax::velocity(const Vec2d& v) noexcept {
    m_velocity = v;
}

Vec2d Parallax::velocity(void) const noexcept {
    return m_velocity;
}

void Parallax::move(const Vec2d& center) noexcept {
    transform(center - m_center, {1});
}

void Parallax::resize(const Dim2d& size) noexcept {
    transform({0}, { size.w / m_size.w, size.h / m_size.h });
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
    m_sync_cam = cam.tracker();
}

// Places the two sprites of a layer from its accumulated offset. The offset is wrapped
// on x, so scrolling is endless in both directions: sprite_a sits at the offset and
// sprite_b one width behind it, together they always cover the whole area.
void Parallax::_tile(Layer& layer) const noexcept {
    f32 w = layer.sprite_a.size().w;

    if (w > 0.0f) {
        layer.offset.x = std::fmod(layer.offset.x, w);
        if (layer.offset.x < 0.0f) layer.offset.x += w;
    }

    Vec2d pos_a = { m_center.x + layer.offset.x, m_center.y + layer.offset.y };
    layer.sprite_a.move(pos_a);
    layer.sprite_b.move({ pos_a.x - w, pos_a.y });
}

void Parallax::update(void) noexcept {

    Vec2d vel = m_velocity;

    if(m_sync_cam) vel += m_sync_cam->offset() / (f32) delta.tick();

    for (auto& layer : m_layers) {

        layer.offset.x += vel.x * layer.speed * (f32)delta.tick();
        layer.offset.y += vel.y * layer.speed * (f32)delta.tick();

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
    m_center += delta;
    m_size   *= scaling.abs().as<Dim2d>();

    for (auto& sprite : m_sprite_list) sprite.transform(delta, 0, scaling);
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

void ParallaxManager::_registerParallax(const Parallax* para) noexcept {
    m_parallaxs.push_back(para->tracker());
}

void ParallaxManager::_unregisterParallax(const Parallax* para) noexcept {
    auto it = std::find(m_parallaxs.begin(), m_parallaxs.end(), para->tracker());
    if (it != m_parallaxs.end()) m_parallaxs.erase(it);
}

} //namespace rmk