#ifndef REMAKE2D_TILEMAP_
#define REMAKE2D_TILEMAP_

#include <remake2d/vector.hpp>
#include <remake2d/string.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/concept.hpp>
#include <remake2d/private/draw.hpp>
#include <remake2d/private/struct.hpp>
#include <remake2d/config/forward.hpp>

#include <map>
#include <vector>
#include <string>
#include <memory>
#include <future>
#include <utility>
#include <algorithm>

namespace rmk {

struct TileMapData {

public:
    Vec2d  center{0};
    Dim2d  size{0};
    Grid2d cut{0};
    Dim2d  clip_size{0};
    Vec2d  clip_start{0};
    Vec2d  margin{0};

public:
    rmk_baseClass(TileMapData);

public:
    TileMapData(Vec2d c, Dim2d s, Grid2d ct, Dim2d csize, Vec2d cstart = 0, Vec2d marg = 0)
        : center(c), size(s), cut(ct), clip_size(csize), clip_start(cstart), margin(marg) {}
};

class TileMap : public Printable {

public:
    static constexpr u32 NO_BODY_SLOT   = ~0u;
    static constexpr u32 NO_SPRITE_SLOT = ~0u;

public:
    using TileID       = u32;
    using TileTemplate = std::vector<TileID>;
    using ClipMap      = std::map<TileID, Vec2d>;
    using CountMap     = std::map<TileID, u32>;
    using PhysicMap    = std::map<TileID, StaticBody>;
    using BodyList     = std::map<TileID, std::vector<StaticBody>>;
    using TagMap       = std::map<std::string, TileID>;

private:
    TileTemplate              m_template;
    TileMapData               m_data;
    ClipMap                   m_clip_positions;
    CountMap                  m_id_count;
    PhysicMap                 m_template_physic;
    mutable BodyList          m_bodies;
    std::vector<u32>          m_body_slot;
    TagMap                    m_tags;
    i16                       m_counter_start{0};
    bool                      m_is_built{false};
    std::string               m_path;
    Dim2d                     m_image_size{0};
    std::vector<Sprite>       m_tileset;
    std::vector<u32>          m_sprite_slot;
    mutable std::future<void> m_build_future;

public:
    TileMap(TileMap&&) noexcept;
    TileMap& operator=(TileMap&&) noexcept;
    TileMap(ssv, TileMapData);

public:
    TileMap(void)                          = delete;
    TileMap(const TileMap&)                = delete;
    TileMap& operator=(const TileMap&)     = delete;

public:
    Dim2d  clip(void)      const noexcept;
    Dim2d  size(void)      const noexcept;
    Vec2d  center(void)    const noexcept;
    Grid2d cut(void)       const noexcept;
    u32  tileCount(void)   const noexcept;
    u32  tileCount(TileID) const noexcept;
    TileMapData data(void) const noexcept;

public:
    void  rotate(f32)              noexcept;
    void  move(const Vec2d&)       noexcept;
    void  scale(const Fact2d&)     noexcept;
    void  resize(const Dim2d&)     noexcept;
    void  translate(const Vec2d&)  noexcept;
    void  transform(const Vec2d&, f32, const Fact2d&) noexcept;

    void tag(ssv, TileID);
    void counterStart(i16) noexcept;

public:
    void load(TileTemplate);
    void build(void) noexcept;

public:
    void applyPhysic(TileID);
    void applyPhysic(ssv);

    PhysicBody& body(TileID);
    PhysicBody& body(ssv);

private:
    void _buildSprites(void);
    void _applyAttributes(void)      noexcept;
    void _buildClipPositions(void)   noexcept;
    Vec2d _tilePos(usize)      const noexcept;
    void _waitBuild(void)      const noexcept;
    StaticBody* _bodyAt(usize) const noexcept;

public:
    void draw(const Printable&) const noexcept override;
    void fill(const Printable&) const noexcept override;

public:
    ~TileMap(void);

public:
    friend class Window;
};

} // namespace rmk

#endif