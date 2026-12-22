#include <remake2d/script.hpp>
#include <remake2d/all/bases.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaGraphic (void) noexcept {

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
        ut["opened"]             = &Window::opened;
        ut["focused"]            = &Window::focused;
        ut["hovered"]            = &Window::hovered;
        ut["present"]            = &Window::present;
        ut["minSize"]            = &Window::minSize;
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
        Camera(const Vec2d&, const Dim2d&),
        Camera(const Vec2d&, const Dim2d&, const Dim2d&)
    >("Camera", [](SolState::Type& ut) {
        ut["move"]      = &Camera::move;
        ut["scale"]     = &Camera::scale;
        ut["resize"]    = &Camera::resize;
        ut["translate"] = &Camera::translate;
        ut["zoom"]      = sol::overload(
            [](Camera& self) { return self.zoom(); },
            [](Camera& self, f32 z) { self.zoom(z); }
        );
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

    script._registerEngineType<Scene, Scene()>("Scene", [](SolState::Type& ut) {
        ut["update"]          = &Scene::update;
        ut["execute"]         = &Scene::execute;
        ut["add"]             = sol::overload(
            [](Scene& s, Actor& a)        { s.add(a); },
            [](Scene& s, Actor& a, i16 l) { s.add(a, l); },
            [](Scene& s, const Scene::Frame& f)        { s.add(f); },
            [](Scene& s, const Scene::Frame& f, i16 l) { s.add(f, l); }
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
}

} // namespace rmk