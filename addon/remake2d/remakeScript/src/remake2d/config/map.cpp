#include <remake2d/script.hpp>
#include <remake2d/data.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/all/maps.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaMap (void) noexcept {

    script._registerEngineType<
        TileMapData,
        TileMapData(),
        TileMapData(Vec2d, Dim2d, Grid2d, Dim2d),
        TileMapData(Vec2d, Dim2d, Grid2d, Dim2d, Vec2d),
        TileMapData(Vec2d, Dim2d, Grid2d, Dim2d, Vec2d, Vec2d)
        >("TileMapData", nullptr, type::base<>,
        "center",     &TileMapData::center,
        "size",       &TileMapData::size,
        "cut",        &TileMapData::cut,
        "clip_size",  &TileMapData::clip_size,
        "clip_start", &TileMapData::clip_start,
        "margin",     &TileMapData::margin
    );

    script._registerEngineType<TileMap, TileMap(ssv, TileMapData)>("TileMap", [](SolState::Type& ut) {
        ut["load"]          = &TileMap::load;
        ut["build"]         = &TileMap::build;
        ut["move"]          = &TileMap::move;
        ut["scale"]         = &TileMap::scale;
        ut["rotate"]        = &TileMap::rotate;
        ut["resize"]        = &TileMap::resize;
        ut["translate"]     = &TileMap::translate;
        ut["transform"]     = &TileMap::transform;
        ut["counterStart"]  = &TileMap::counterStart;
        ut["tag"]           = &TileMap::tag;
        ut["applyPhysic"]   = sol::overload(
            [](TileMap& tm, i16 id)  { tm.applyPhysic(id); },
            [](TileMap& tm, ssv tag) { tm.applyPhysic(tag); }
        );
        ut["body"]          = sol::overload(
            [](TileMap& tm, i16 id)  -> PhysicBody& { return tm.body(id); },
            [](TileMap& tm, ssv tag) -> PhysicBody& { return tm.body(tag); }
        );
        ut["tileCount"]     = sol::overload(
            [](TileMap& tm) { return tm.tileCount(); },
            [](TileMap& tm, TileMap::TileID id) { return tm.tileCount(id); }
        );
        ut["clip"]          = &TileMap::clip;
        ut["center"]        = &TileMap::center;
        ut["size"]          = &TileMap::size;
        ut["cut"]           = &TileMap::cut;
        ut["data"]          = &TileMap::data;
    }, type::base<Printable>);

    script._registerEngineType<TileGrid, TileGrid(const Vec2d&, const Dim2d&, const Grid2d&)>("TileGrid", [](SolState::Type& ut) {
        ut["move"]      = &TileGrid::move;
        ut["scale"]     = &TileGrid::scale;
        ut["resize"]    = &TileGrid::resize;
        ut["translate"] = &TileGrid::translate;
        ut["transform"] = &TileGrid::transform;
        ut["count"]     = &TileGrid::count;
        ut["size"]      = &TileGrid::size;
        ut["center"]    = &TileGrid::center;
        ut["cell"]      = &TileGrid::cell;
        ut["cells"]     = [](TileGrid& self) -> std::vector<Area>& {
            return self.cells();
        };
        ut["cut"]       = sol::overload(
            [](TileGrid& self) { return self.cut(); },
            [](TileGrid& self, const Grid2d& c) { self.cut(c); }
        );
    }, type::base<Printable>);

    script._registerEngineType<Parallax, Parallax(const Vec2d&, const Dim2d&, sav<Sprite>, sav<u8>)>("Parallax", [](SolState::Type& ut) {
        ut["move"]       = &Parallax::move;
        ut["scale"]      = &Parallax::scale;
        ut["resize"]     = &Parallax::resize;
        ut["translate"]  = &Parallax::translate;
        ut["transform"]  = &Parallax::transform;
        ut["velocity"]   = sol::overload(
            [](Parallax& self) { return self.velocity(); },
            [](Parallax& self, const Vec2d& v) { self.velocity(v); }
        );
        ut["center"]     = &Parallax::center;
        ut["size"]       = &Parallax::size;
        ut["update"]     = &Parallax::update;
        ut["linkCamera"] = &Parallax::linkCamera;
    }, type::base<Printable, Trackable>);

    script._registerEngineType<Data,
        Data(),       Data(byte),
        Data(rune),   Data(imax),
        Data(fmax),   Data(bool),
        Data(Vec2d),  Data(Dim2d),
        Data(Grid2d), Data(Fact2d),
        Data(Color),  Data(int),
        Data(Area),   Data(ssv)
    >("Data", [](SolState::Type& ut) {
        ut["get"] = sol::overload(
            [](const Data& d, ssv key)    -> const Data& { return d[key]; },
            [](const Data& d, usize idx)  -> const Data& { return d[idx]; }
        );
        ut["map"]  = [](const std::map<std::string, Data>& m)  { return Data(std::move(m)); };
        ut["list"] = [](const std::vector<Data>& v)            { return Data(std::move(v)); };
    });
}

} // namespace rmk