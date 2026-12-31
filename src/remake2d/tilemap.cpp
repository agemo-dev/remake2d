#include <remake2d/tilemap.hpp>
#include <remake2d/camera.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/window.hpp>
#include <remake2d/error.hpp>

#include <filesystem>
#include <utility>
#include <algorithm>
#include <chrono>
#include <string>
#include <cmath>

namespace rmk {

// Size of one cell of the map on screen: total map size divided by the grid (cut).
static Dim2d _cellSize(const TileMapData& d) noexcept {
    if (d.cut.x == 0 || d.cut.y == 0) return d.size;
    return { d.size.w / (f32)d.cut.x, d.size.h / (f32)d.cut.y };
}

TileMap::TileMap(ssv path, TileMapData layout) : m_data(layout), m_path(path) {
    // The tileset image is read once here to know how many tiles it holds per row.
    Sprite probe(m_path, Rectangle(m_data.center, _cellSize(m_data)));
    m_image_size = probe.realSize();
    _buildClipPositions();
}

// Defined here, where StaticBody is a complete type (the header only forward-declares it)
TileMap::TileMap(TileMap&&) noexcept            = default;
TileMap& TileMap::operator=(TileMap&&) noexcept = default;
TileMap::~TileMap(void)                         = default;

// Center of the cell number `idx`. The whole map is centered on m_data.center.
Vec2d TileMap::_tilePos(usize idx) const noexcept {
    Dim2d cell = _cellSize(m_data);
    usize col  = idx % m_data.cut.x;
    usize row  = idx / m_data.cut.x;
    return {
        m_data.center.x - m_data.size.w / 2 + ((f32)col + 0.5f) * cell.w,
        m_data.center.y - m_data.size.h / 2 + ((f32)row + 0.5f) * cell.h
    };
}

void TileMap::_buildSprites(void) {
    m_tileset.clear();
    m_tileset.reserve(m_template.size());
    m_sprite_slot.assign(m_template.size(), NO_SPRITE_SLOT);

    Dim2d cell = _cellSize(m_data);

    for (usize idx = 0; idx < m_template.size(); idx++) {
        auto it = m_clip_positions.find(m_template[idx]);
        if (it == m_clip_positions.end()) continue;

        Vec2d pos = _tilePos(idx);
        if (m_tileset.empty()) {
            m_tileset.emplace_back(m_path, Rectangle(pos, cell));
        } else {
            Sprite copy(m_tileset.front());
            m_tileset.push_back(std::move(copy));
        }

        Sprite& sprite = m_tileset.back();
        sprite.resize(cell);
        sprite.move(pos);
        sprite.clip({it->second, m_data.clip_size});
        m_sprite_slot[idx] = (u32)(m_tileset.size() - 1);
    }
}

void TileMap::_buildClipPositions(void) noexcept {
    m_clip_positions.clear();

    // Number of tiles per row/column of the tileset IMAGE (not of the map).
    f32 step_w = m_data.clip_size.w + m_data.margin.x;
    f32 step_h = m_data.clip_size.h + m_data.margin.y;
    if (step_w <= 0.0f || step_h <= 0.0f) return;

    usize cols = (usize)std::max(0.0f, (m_image_size.w - m_data.clip_start.x + m_data.margin.x) / step_w);
    usize rows = (usize)std::max(0.0f, (m_image_size.h - m_data.clip_start.y + m_data.margin.y) / step_h);

    i16 current_id = m_counter_start;
    for (usize row = 0; row < rows; row++) {
        for (usize col = 0; col < cols; col++) {
            m_clip_positions[current_id] = {
                m_data.clip_start.x + (f32)col * (m_data.clip_size.w + m_data.margin.x),
                m_data.clip_start.y + (f32)row * (m_data.clip_size.h + m_data.margin.y)
            };
            current_id++;
        }
    }
}

void TileMap::counterStart(i16 start) noexcept {
    m_counter_start = start;
    _buildClipPositions();
    if (!m_template.empty()) _buildSprites();
    is_fill_dirty = true;
    is_draw_dirty = true;
}

void TileMap::load(TileTemplate map_template) {
    usize expected = m_data.cut.x * m_data.cut.y;

    rmk_dynamicAssertIf(map_template.size() != expected, rmk::TileMapError, error::tilemap::unexpected_tile_template);

    m_id_count.clear();
    m_template = std::move(map_template);
    for (auto& id : m_template)
        m_id_count[id]++;
    _buildSprites();
    is_fill_dirty = true;
    is_draw_dirty = true;
}

void TileMap::build(void) noexcept {
    _applyAttributes();
    is_fill_dirty = true;
    is_draw_dirty = true;
}

void TileMap::_applyAttributes(void) noexcept {

    m_bodies.clear();
    m_body_slot.assign(m_template.size(), NO_BODY_SLOT);

    for (usize idx = 0; idx < m_template.size(); idx++) {
        TileID id = m_template[idx];
        Vec2d pos = _tilePos(idx);

        if (m_template_physic.count(id)) {
            auto& list = m_bodies[id];
            if (list.empty()) list.reserve(m_id_count[id]);
            const StaticBody& tpl = m_template_physic.at(id);
            list.push_back(tpl);
            list.back().onContactStart = tpl.onContactStart;
            list.back().onContact      = tpl.onContact;
            list.back().onContactEnd   = tpl.onContactEnd;
            list.back().move(pos);
            m_body_slot[idx] = (u32)(list.size() - 1);
        }
    }
}


void TileMap::fill(const Printable& main) const noexcept {
    from(main);

    for (usize idx = 0; idx < m_template.size(); idx++) {
        StaticBody* tile_body = _bodyAt(idx);

        if (tile_body != nullptr && !tile_body->m_animations.empty()) {
            tile_body->animation().fill(main);
        } else if (idx < m_sprite_slot.size() && m_sprite_slot[idx] != NO_SPRITE_SLOT) {
            m_tileset[m_sprite_slot[idx]].fill(main);
        }
    }

    is_fill_dirty = false;
    filled        = true;
}

void TileMap::draw(const Printable& main) const noexcept {
    from(main);

    for (const auto& tile : m_tileset) {
        tile.draw(main);
    }

    is_draw_dirty = false;
    drawn         = true;
}

StaticBody* TileMap::_bodyAt(usize tile_index) const noexcept {
    if (tile_index >= m_body_slot.size()) return nullptr;
    u32 slot = m_body_slot[tile_index];
    if (slot == NO_BODY_SLOT) return nullptr;

    TileID id = m_template[tile_index];
    auto   it = m_bodies.find(id);
    if (it == m_bodies.end() || slot >= it->second.size()) return nullptr;
    return &it->second[slot];
}

void TileMap::applyPhysic(TileID id) {
    auto it = m_clip_positions.find(id);
    rmk_dynamicAssertIf(it == m_clip_positions.end(), rmk::TileMapError, error::tilemap::undefined_id);
    m_template_physic.insert_or_assign(id, StaticBody(Rectangle(m_data.center, _cellSize(m_data)), StaticBody::_Detached{}));
}

void TileMap::applyPhysic(ssv name) {
    std::string t(name);
    auto it = m_tags.find(t);
    rmk_dynamicAssertIf(it == m_tags.end(), rmk::TileMapError, error::tilemap::undefined_tag);

    applyPhysic(it->second);
}

PhysicBody& TileMap::body(TileID id) {
    auto it = m_template_physic.find(id);
    rmk_dynamicAssertIf(it == m_template_physic.end(), rmk::TileMapError, error::tilemap::undefined_id);
    return it->second;
}

PhysicBody& TileMap::body(ssv name) {
    std::string t(name);
    auto it = m_tags.find(t);
    rmk_dynamicAssertIf(it == m_tags.end(), rmk::TileMapError, error::tilemap::undefined_tag);
    return body(it->second);
}

void TileMap::tag(ssv name, TileID id) {
    m_tags[std::string(name)] = id;
}

u32 TileMap::tileCount(void) const noexcept {
    return (u32)m_template.size();
}

u32 TileMap::tileCount(TileID id) const noexcept {
    auto it = m_id_count.find(id);
    if (it == m_id_count.end()) return 0;
    return it->second;
}

Vec2d       TileMap::center(void)  const noexcept { return m_data.center;    }
Dim2d       TileMap::size(void)    const noexcept { return m_data.size;      }
Dim2d       TileMap::clip(void)    const noexcept { return m_data.clip_size; }
Grid2d      TileMap::cut(void)     const noexcept { return m_data.cut;       }
TileMapData TileMap::data(void)    const noexcept { return m_data;           }

void TileMap::move(const Vec2d& pos) noexcept {
    transform(pos - center(), 0, {1});
}

void TileMap::resize(const Dim2d& newSize) noexcept {
    Dim2d current = size();
    transform({0}, 0, (Fact2d)(newSize / current));
}

void TileMap::scale(const Fact2d& scaling) noexcept {
    transform({0}, 0, scaling);
}

void TileMap::translate(const Vec2d& delta) noexcept {
    transform(delta, 0, {1});
}

void TileMap::rotate(f32 angle) noexcept {
    transform({0}, angle, {1});
}

void TileMap::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {

    const Fact2d minimum{ m_data.size.w > 0.0f ? (f32)m_data.cut.x / m_data.size.w : 0.0f,
                          m_data.size.h > 0.0f ? (f32)m_data.cut.y / m_data.size.h : 0.0f };
    Fact2d clrscl = scaling.abs().max(minimum);

    Vec2d oldCenter = m_data.center;
    Vec2d newCenter = oldCenter + delta;

    f32 cosA = std::cos(angle);
    f32 sinA = std::sin(angle);

    auto pivot = [&](const Vec2d& pos) -> Vec2d {
        Vec2d rel = pos - oldCenter;
        rel.x *= clrscl.x;
        rel.y *= clrscl.y;

        Vec2d rotated = {
            rel.x * cosA - rel.y * sinA,
            rel.x * sinA + rel.y * cosA
        };

        return newCenter + rotated;
    };

    m_data.center = newCenter;
    m_data.size  *= clrscl.as<Dim2d>();

    for (usize idx = 0; idx < m_sprite_slot.size(); idx++) {
        if (m_sprite_slot[idx] == NO_SPRITE_SLOT) continue;
        Sprite& sprite = m_tileset[m_sprite_slot[idx]];

        Vec2d target = pivot(sprite.center());
        sprite.transform(target - sprite.center(), angle, clrscl);
    }

    for (auto& [_, bodies] : m_bodies) {
        for (auto& body : bodies) {
            Vec2d target = pivot(body.center());
            body.transform(target - body.center(), angle, clrscl);
        }
    }

    for (auto& [_, tpl] : m_template_physic) {
        Vec2d target = pivot(tpl.center());
        tpl.transform(target - tpl.center(), angle, clrscl);
    }

    is_fill_dirty = true;
    is_draw_dirty = true;
}

} //namespace rmk
