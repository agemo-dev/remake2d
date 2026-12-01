#include <remake2d/all/everything.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {
namespace config {
namespace solstat {

void initLuaClass(void) noexcept {

    script._registerEngineType<Window,
        Window(),
        Window(ssv),
        Window(ssv, Vec2d),
        Window(ssv, Vec2d, Dim2d)
    >("Window", [](SolState::Type& ut) {
        ut["ID"]                 = &Window::ID;
        ut["pos"]                = &Window::pos;
        ut["size"]               = &Window::size;
        ut["center"]             = &Window::center;
        ut["area"]               = &Window::area;
        ut["move"]               = &Window::move;
        ut["resize"]             = &Window::resize;
        ut["rename"]             = &Window::rename;
        ut["close"]              = &Window::close;
        ut["title"]              = &Window::title;
        ut["border"]             = &Window::border;
        ut["isOpen"]             = &Window::isOpen;
        ut["isFocus"]            = &Window::isFocus;
        ut["present"]            = &Window::present;
        ut["maxSize"]            = &Window::maxSize;
        ut["screenshot"]         = &Window::screenshot;
        ut["fullScreen"]         = &Window::fullScreen;
        ut["blendMode"]          = &Window::blendMode;
        ut["icon"]               = &Window::icon;
        ut["draw"]               = &Window::draw;
        ut["fill"]               = &Window::fill;
        ut["connectViewport"]    = &Window::connectViewport;
        ut["disconnectViewport"] = &Window::disconnectViewport;
        ut["camera"]             = [](Window& self) -> Camera& { return self.camera(); };
        ut["clear"] = sol::overload(
            [](Window& self)             { self.clear();  },
            [](Window& self, Color c)    { self.clear(c); }
        );
        ut["resizable"]      = sol::overload(
            [](Window& self)            { return self.resizable(); },
            [](Window& self, bool stat) { self.resizable(stat);    }
        );
    }, type::base<Trackable>);

    rmk::script._registerEngineType<Window::Viewport, Window::Viewport(), Window::Viewport(const Area&)>("Window::Viewport", [](SolState::Type& ut) {
        ut["draw"]   = &Window::Viewport::draw;
        ut["fill"]   = &Window::Viewport::fill;

        ut["area"]   = sol::overload(
            [](Window::Viewport& self)         { return self.area(); },
            [](Window::Viewport& self, Area a) { self.area(a);       }
        );
        ut["camera"] = sol::overload(
            [](Window::Viewport& self) -> Camera& { return self.camera(); },
            [](const Window::Viewport& self) -> const Camera& { return self.camera(); }
        );
        ut["clear"]  = sol::overload(
            [](Window::Viewport& self)          { self.clear(); },
            [](Window::Viewport& self, Color c) { self.clear(c); }
        );
    }, rmk::type::base<Trackable>);

    script._registerEngineType<Camera,
        Camera(),
        Camera(const Vec2d&, const Dim2d&, const Dim2d&)
    >("Camera", [](SolState::Type& ut) {
        ut["move"]      = &Camera::move;
        ut["zoom"]      = sol::overload(
            [](Camera& self) { return self.zoom(); },
            [](Camera& self, f32 z) { self.zoom(z); }
        );
        ut["resize"]    = &Camera::resize;
        ut["limit"]     = sol::overload(
            [](Camera& self) { return self.limit(); },
            [](Camera& self, const Dim2d& l) { self.limit(l); }
        );
        ut["smoothing"] = sol::overload(
            [](Camera& self) { return self.smoothing(); },
            [](Camera& self, f32 s) { self.smoothing(s); }
        );
        ut["size"]          = &Camera::size;
        ut["center"]        = &Camera::center;
        ut["offset"]        = &Camera::offset;
        ut["follow"]        = &Camera::follow;
        ut["unfollow"]      = &Camera::unfollow;
        ut["viewCenter"]    = &Camera::viewCenter;
        ut["followedPoint"] = &Camera::followedPoint;
    }, type::base<Trackable>,
        "onMove" , &Camera::onMove
    );

    script._registerEngineType<Geometry>("Geometry", [](SolState::Type& ut) {
        ut["data"]           = &Geometry::data;
        ut["move"]           = &Geometry::move;
        ut["size"]           = &Geometry::size;
        ut["scale"]          = &Geometry::scale;
        ut["rotate"]         = &Geometry::rotate;
        ut["resize"]         = &Geometry::resize;
        ut["center"]         = &Geometry::center;
        ut["translate"]      = &Geometry::translate;
        ut["transform"]      = &Geometry::transform;
        ut["pointCount"]     = &Geometry::pointCount;
        ut["hasIntersected"] = &Geometry::hasIntersected;
    }, type::base<Followable, Printable, Trackable>);

    script._registerEngineType<Point, Point(), Point(const Vec2d&)>("Point", [](SolState::Type& ut) {
        ut["points"] = &Point::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Line, Line(), Line(const Vec2d&, const Dim2d&)>("Line", [](SolState::Type& ut) {
        ut["points"] = &Line::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Triangle, Triangle(), Triangle(const Vec2d&, const Dim2d&)>("Triangle", [](SolState::Type& ut) {
        ut["points"] = &Triangle::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Rectangle, Rectangle(), Rectangle(const Vec2d&, const Dim2d&)>("Rectangle", [](SolState::Type& ut) {
        ut["points"] = &Rectangle::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Square, Square(), Square(const Vec2d&, f32)>("Square", [](SolState::Type& ut) {
        ut["points"] = &Square::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Circle, Circle(), Circle(const Vec2d&, f32)>("Circle", [](SolState::Type& ut) {
        ut["points"] = &Circle::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Ellipse, Ellipse(), Ellipse(const Vec2d&, const Dim2d&)>("Ellipse", [](SolState::Type& ut) {
        ut["points"] = &Ellipse::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Diamond, Diamond(), Diamond(const Vec2d&, const Dim2d&)>("Diamond", [](SolState::Type& ut) {
        ut["points"] = &Diamond::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<Hexagon, Hexagon(), Hexagon(const Vec2d&, const Dim2d&)>("Hexagon", [](SolState::Type& ut) {
        ut["points"] = &Hexagon::points;
    }, type::base<Geometry, Followable, Printable, Trackable>);

    script._registerEngineType<TextureBase>("TextureBase", [](SolState::Type& ut) {
        ut["move"]       = &TextureBase::move;
        ut["rotate"]     = &TextureBase::rotate;
        ut["resize"]     = &TextureBase::resize;
        ut["scale"]      = &TextureBase::scale;
        ut["translate"]  = &TextureBase::translate;
        ut["clipped"]    = &TextureBase::clipped;
        ut["unclip"]     = &TextureBase::unclip;
        ut["center"]     = &TextureBase::center;
        ut["size"]       = &TextureBase::size;
        ut["realSize"]   = &TextureBase::realSize;
        ut["clip"]       = sol::overload(
            [](TextureBase& self) -> Area  { return self.clip(); },
            [](TextureBase& self, Area& a) { return self.clip(a); }
        );
        ut["hasIntersected"] = sol::overload(
            [](const TextureBase& self, const Geometry& g)    -> bool { return self.hasIntersected(g); },
            [](const TextureBase& self, const TextureBase& o) -> bool { return self.hasIntersected(o); }
        );
    }, type::base<Printable, Trackable>);

    script._registerEngineType<Sprite, Sprite(ssv, Rectangle)>("Sprite", nullptr, type::base<TextureBase, Printable, Trackable>);

    script._registerEngineType<Animation, Animation(ssv, Rectangle, u8, Dim2d, Vec2d, u8)>("Animation", [](SolState::Type& ut) {
        ut["play"]      = sol::overload(
            [](Animation& a)                  { a.play(); },
            [](Animation& a, i8 loop)         { a.play(loop); },
            [](Animation& a, i8 loop, u8 fps) { a.play(loop, fps); }
        );
        ut["pause"]     = &Animation::pause;
        ut["resume"]    = &Animation::resume;
        ut["stop"]      = &Animation::stop;
    }, type::base<Sprite, TextureBase, Printable, Trackable>,
        "onFinish" , &Animation::onFinish,
        "onRepeat" , &Animation::onRepeat
    );

    script._registerEngineType<Text, Text(ssv, Vec2d)>("Text", [](SolState::Type& ut) {
        ut["write"]           = &Text::write;
        ut["append"]       = sol::overload(
            [](Text& self, fmt f)              { self.append(f); },
            [](Text& self, ssv s) { self.append(s); }
        );
        ut["clear"]          = &Text::clear;
        ut["anchorX"]         = &Text::anchorX;
        ut["anchorY"]         = &Text::anchorY;
        ut["text"]            = &Text::text;
        ut["maxLength"]     = sol::overload(
            [](Text& self)        { return self.maxLength(); },
            [](Text& self, u16 l) { self.maxLength(l); }
        );
    }, type::base<TextureBase, Printable, Trackable>);

    script._registerEngineType<TileMapData, TileMapData(), TileMapData(Vec2d, Dim2d, Grid2d, Dim2d), TileMapData(Vec2d, Dim2d, Grid2d, Dim2d, Vec2d), TileMapData(Vec2d, Dim2d, Grid2d, Dim2d, Vec2d, Vec2d)>("TileMapData", nullptr, type::base<>,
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

    script._registerEngineType<Parallax, Parallax(const Vec2d&, const Dim2d&, const std::vector<Sprite>&, const std::vector<u8>&)>("Parallax", [](SolState::Type& ut) {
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
        ut["map"]  = [](std::map<std::string, Data> m)  { return Data(std::move(m)); };
        ut["list"] = [](std::vector<Data> v)            { return Data(std::move(v)); };
    });

    script._registerEngineType<DataFile, DataFile(ssv)>("DataFile", [](SolState::Type& ut) {
        ut["save"]   = sol::overload(
            [](DataFile& df, const Data& d)    { df.save(d); },
            [](DataFile& df, const Savable& d) { df.save(d); }
        );
        ut["load"]   = sol::overload(
            [](DataFile& df, Data& d)    { df.load(d); },
            [](DataFile& df, Savable& d) { df.load(d); }
        );
        ut["path"]   = &DataFile::path;
        ut["name"]   = &DataFile::name;
        ut["exist"]  = &DataFile::exist;
        ut["remove"] = &DataFile::remove;
    });

    script._registerEngineType<Script, Script(ssv)>("Script", [](SolState::Type& ut) {
        ut["update"]    = &Script::update;
        ut["get"]       = [](Script& s, ssv id, sol::this_state ts) -> sol::object {
            sol::state_view lua(ts);
            try {
                return sol::make_object(lua, s.get<sol::object>(id));
            } catch(...) {
                return sol::lua_nil;
            }
        };
    }, type::base<>,
        "onFileChanged" , &Script::onFileChanged
    );

    script._registerEngineType<Scene, Scene()>("Scene", [](SolState::Type& ut) {
        ut["update"]          = &Scene::update;
        ut["execute"]         = &Scene::execute;
        ut["add"]             = sol::overload(
            [](Scene& s, Actor& a, int l) { s.add(a, (i16)l); },
            [](Scene& s, const Scene::Frame& f, int l) { s.add(f, (i16)l); }
        );
        ut["remove"]          = &Scene::remove;
        ut["active"]          = sol::overload(
            [](Scene& s) { return s.active(); },
            [](Scene& s, bool a) { s.active(a); }
        );
        ut["setLayerActive"]  = &Scene::setLayerActive;
        ut["setActorActive"]  = &Scene::setActorActive;
    }, type::base<Trackable>);

    script._registerEngineType<Act, Act()>("Act", [](SolState::Type& ut) {
        ut["add"]    = &Act::add;
        ut["link"]   = [](Act& s, ssv tag, std::vector<ssv> tags) {
            s.link(tag, tags);
        };
        ut["focus"]  = &Act::focus;
        ut["update"] = sol::overload(
            [](Act& a) { a.update(); },
            [](Act& a, ssv tag) { a.update(tag); }
        );
        ut["updates"]   = &Act::updates;
        ut["scene"]     = [](Act& self, ssv s) -> Tracker<Scene> { return self.scene(s); };
    }, type::base<Trackable>);

    script._registerEngineType<Sound>("Sound", [](SolState::Type& ut) {
        ut["play"]     = sol::overload(
            [](Sound& self)         { self.play(); },
            [](Sound& self, i8 l)   { self.play(l); }
        );
        ut["stop"]     = &Sound::stop;
        ut["pause"]    = &Sound::pause;
        ut["resume"]   = &Sound::resume;
        ut["volume"]   = sol::overload(
            [](Sound& self)       { return self.volume(); },
            [](Sound& self, u8 v) { self.volume(v);       }
        );
        ut["playFor"]  = &Sound::playFor;
    }, type::base<Trackable>,
        "onFinish" , &Sound::onFinish,
        "onRepeat" , &Sound::onRepeat
    );

    script._registerEngineType<Music, Music(ssv, u8)>("Music", nullptr, type::base<Sound, Trackable>);

    script._registerEngineType<SFX, SFX(ssv, u8)>("SFX", [](SolState::Type& ut) {
        ut["stopAll"]    = &SFX::stopAll;
    }, type::base<Sound, Trackable>);

    script._registerEngineType<Date, Date(), Date(u8, u8, i32)>("Date", [](SolState::Type& ut) {
        ut["day"]    = sol::overload(
            [](Date& d) { return d.day(); },
            [](Date& d, u8 v) { d.day(v); }
        );
        ut["month"]  = sol::overload(
            [](Date& d) { return d.month(); },
            [](Date& d, u8 v) { d.month(v); }
        );
        ut["year"]   = sol::overload(
            [](Date& d) { return d.year();  },
            [](Date& d, i32 v) { d.year(v); }
        );
        ut["format"] = &Date::format;
        ut["date"]   = sol::overload(
            [](Date& d) { return d.date(); },
            [](Date& d, ssv s) { d.date(s); }
        );
        ut["slice"] = &Date::slice;
        ut["dayIs"] = &Date::dayIs;
    });

    script._registerEngineType<Clock, Clock(), Clock(u8, u8, u8)>("Clock", [](SolState::Type& ut) {
        ut["hour"]   = sol::overload(
            [](Clock& c) { return c.hour(); },
            [](Clock& c, const u8& v) { c.hour(v); }
        );
        ut["minute"] = sol::overload(
            [](Clock& c) { return c.minute(); },
            [](Clock& c, const u8& v) { c.minute(v); }
        );
        ut["second"] = sol::overload(
            [](Clock& c) { return c.second(); },
            [](Clock& c, const u8& v) { c.second(v); }
        );
        ut["format"] = &Clock::format;
        ut["time"]   = sol::overload(
            [](Clock& c) { return c.time(); },
            [](Clock& c, ssv s) { c.time(s); }
        );
        ut["slice"]  = &Clock::slice;
        ut["timeIs"] = &Clock::timeIs;
    });

    script._registerEngineType<Chronometer, Chronometer()>("Chronometer", [](SolState::Type& ut) {
        ut["start"]       = &Chronometer::start;
        ut["pause"]       = &Chronometer::pause;
        ut["resume"]      = &Chronometer::resume;
        ut["stop"]        = &Chronometer::stop;
        ut["reset"]       = &Chronometer::reset;
        ut["elapsedTime"] = [](Chronometer& c) { return c.elapsedTime(); };
    });

    script._registerEngineType<Timer, Timer(), Timer(fmax)>("Timer", [](SolState::Type& ut) {
        ut["start"]       = &Timer::start;
        ut["pause"]       = &Timer::pause;
        ut["resume"]      = &Timer::resume;
        ut["repeat"]      = &Timer::repeat;
        ut["stop"]        = &Timer::stop;
        ut["limit"]       = sol::overload(
            [](Timer& t) { return t.limit(); },
            [](Timer& t, fmax l) { t.limit(l); }
        );
        ut["active"]      = &Timer::active;
        ut["elapsed"]     = &Timer::elapsed;
        ut["elapsedTime"] = &Timer::elapsedTime;
    }, rmk::type::base<Trackable>,
        "onTimeout" , &Timer::onTimeout
    );
}

} // namespace solstat
} // namespace config
} // namespace rmk