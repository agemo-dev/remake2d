#include <remake2d/script.hpp>
#include <remake2d/data.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/all/maps.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

// same types as the Data constructors, but Lua integers and floats are told apart even in release builds
static Data _toData(const sol::object& value) {
    switch (value.get_type()) {
        case sol::type::boolean: return Data(value.as<bool>());
        case sol::type::string: {
            const std::string str = value.as<std::string>();
            return Data(ssv(str));
        }
        case sol::type::number: {
            lua_State* L = value.lua_state();
            value.push(L);
            const bool integer = lua_isinteger(L, -1) != 0;
            lua_pop(L, 1);
            return integer ? Data((imax)value.as<long long>()) : Data((fmax)value.as<f64>());
        }
        case sol::type::userdata:
            if (value.is<Vec2d>())  return Data(value.as<Vec2d>());
            if (value.is<Dim2d>())  return Data(value.as<Dim2d>());
            if (value.is<Grid2d>()) return Data(value.as<Grid2d>());
            if (value.is<Fact2d>()) return Data(value.as<Fact2d>());
            if (value.is<Color>())  return Data(value.as<Color>());
            if (value.is<Area>())   return Data(value.as<Area>());
            break;
        default: break;
    }
    rmk_dynamicAssert(rmk::ScriptError, "this Lua value can't be stored in a Data");
}

// the stored value as a native Lua value
static sol::object _fromData(sol::state_view lua, const Data& d) {
    return std::visit([&lua](const auto& v) -> sol::object {
        using V = std::decay_t<decltype(v)>;
        if constexpr (std::is_same_v<V, std::map<std::string, Data>>) {
            sol::table t = lua.create_table();
            for (const auto& [k, item] : v) t[k] = item;
            return t;
        } else if constexpr (std::is_same_v<V, std::vector<Data>>) {
            sol::table t = lua.create_table();
            for (usize i = 0; i < v.size(); i++) t[i + 1] = v[i];
            return t;
        } else if constexpr (std::is_same_v<V, Nil>) {
            return sol::make_object(lua, sol::lua_nil);
        } else if constexpr (std::is_same_v<V, imax> || std::is_same_v<V, byte> || std::is_same_v<V, rune>) {
            return sol::make_object(lua, (long long)v);
        } else if constexpr (std::is_same_v<V, fmax>) {
            return sol::make_object(lua, (f64)v);
        } else {
            return sol::make_object(lua, v);
        }
    }, d.value);
}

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

    const auto make = sol::factories([](void) { return Data(); }, [](const sol::object& v) { return _toData(v); });

    script._registerEngineType<Data>("Data", [](SolState::Type& ut) {
        ut["get"] = sol::overload(
            [](const Data& d, ssv key)    -> const Data& { return d[key]; },
            [](const Data& d, usize idx)  -> const Data& { return d[idx]; },
            [](const Data& d, sol::this_state state)     { return _fromData(sol::state_view(state), d); }
        );
        ut["map"]  = [](const std::map<std::string, Data>& m)  { return Data(std::move(m)); };
        ut["list"] = [](const std::vector<Data>& v)            { return Data(std::move(v)); };
    }, type::base<>,
        sol::meta_function::construct, make,
        sol::call_constructor,         make
    );
}

} // namespace rmk