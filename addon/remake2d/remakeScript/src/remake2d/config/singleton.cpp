#include <remake2d/script.hpp>
#include <remake2d/data.hpp>
#include <remake2d/time.hpp>
#include <remake2d/loop.hpp>
#include <remake2d/window.hpp>
#include <remake2d/system.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/random.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaSingleton(sol::table& rmk) noexcept {

    script._registerEngineType<DeltaTime>("DeltaTime", [](SolState::Type& ut) {
        ut["tick"]   = &DeltaTime::tick;
        ut["clock"]  = &DeltaTime::clock;
        ut["FPS"]    = &DeltaTime::FPS;
        ut["maxFPS"] = sol::overload(
            [](DeltaTime& self)   { return self.maxFPS(); },
            [](DeltaTime& self, fmax v) { self.maxFPS(v); }
        );
    }, rmk::type::base<Updatable, Trackable>);
    rmk["delta"] = &delta;

    script._registerEngineType<PhysicManager>("PhysicManager", [](SolState::Type& ut) {
        ut["world"] = sol::overload(
            [](PhysicManager& self) { return self.world(); },
            [](PhysicManager& self, const Area& a) { self.world(a); }
        );
        ut["gravitationalConstant"] = sol::overload(
            [](PhysicManager& self) { return self.gravitationalConstant(); },
            [](PhysicManager& self, f32 g) { self.gravitationalConstant(g); }
        );
        ut["pixelsPerMeter"] = sol::overload(
            [](PhysicManager& self) { return self.pixelsPerMeter(); },
            [](PhysicManager& self, f32 p) { self.pixelsPerMeter(p); }
        );
        ut["bodies"]   = &PhysicManager::bodies;
        ut["dynamics"] = &PhysicManager::dynamics;
        ut["statics"]  = &PhysicManager::statics;
        ut["remove"]   = &PhysicManager::remove;
        ut["useFixedStep"] = sol::overload(
            [](PhysicManager& self) { return self.useFixedStep(); },
            [](PhysicManager& self, bool s) { self.useFixedStep(s); }
        );
        ut["fixedStep"] = sol::overload(
            [](PhysicManager& self) { return self.fixedStep(); },
            [](PhysicManager& self, f32 s) { self.fixedStep(s); }
        );
    }, rmk::type::base<Updatable, Trackable>);
    rmk["physics"] = &physics;

    script._registerEngineType<Random>("Random", [](SolState::Type& ut) {
        ut["seed"] = sol::overload(
            [](Random& self) { return self.seed(); },
            [](Random& self, u32 s) { self.seed(s); }
        );
        ut["rollSeed"] = &Random::rollSeed;
        ut["randSeed"] = &Random::randSeed;
        ut["chance"]   = &Random::chance;
        ut["dice"]     = &Random::dice;
        ut["rand"] = sol::overload(
            [](Random& self, const Vec2d& min, const Vec2d& max)   { return self.rand(min, max); },
            [](Random& self, const Dim2d& min, const Dim2d& max)   { return self.rand(min, max); },
            [](Random& self, const Grid2d& min, const Grid2d& max) { return self.rand(min, max); },
            [](Random& self, const Fact2d& min, const Fact2d& max) { return self.rand(min, max); },
            [](Random& self, const Color& a,   const Color& b)     { return self.rand(a, b); },
            // last : release builds let a float match an integer overload, so numbers are checked by hand
            [](Random& self, sol::this_state state, const sol::object& a, const sol::object& b) -> sol::object {
                const auto integer = [](const sol::object& o) {
                    lua_State* L = o.lua_state();
                    o.push(L);
                    const bool result = lua_isinteger(L, -1) != 0;
                    lua_pop(L, 1);
                    return result;
                };
                if (a.get_type() != sol::type::number || b.get_type() != sol::type::number)
                    rmk_dynamicAssert(rmk::ScriptError, "random:rand : wrong argument types");
                if (integer(a) && integer(b)) return sol::make_object(state, self.rand(a.as<long long>(), b.as<long long>()));
                return sol::make_object(state, self.rand(a.as<f64>(), b.as<f64>()));
            }
        );
        ut["mixColor"] = sol::overload(
            [](Random& self)               { return self.mixColor(); },
            [](Random& self, f32 s)        { return self.mixColor(s); },
            [](Random& self, f32 s, f32 l) { return self.mixColor(s, l); }
        );
        ut["choice"] = [](Random& self, std::vector<sol::object> vec) -> sol::object {
            return self.choice<sol::object>(vec);
        };
    });
    rmk["random"] = &random;

    script._registerEngineType<SaveManager>("SaveManager", [](SolState::Type& ut) {
        ut["root"] = sol::overload(
            [](SaveManager& self) { return self.root(); },
            [](SaveManager& self, ssv p) { self.root(p); }
        );
        ut["initialized"] = &SaveManager::initialized;
    });
    rmk["data"] = &data;

    script._registerEngineType<SolState>("SolState", [](SolState::Type& ut) {
        ut["version"]      = &SolState::version;
        ut["loadedTypes"]  = &SolState::loadedTypes;
        ut["isLoadedType"] = &SolState::isLoadedType;
    });
    rmk["script"] = &script;

    script._registerEngineType<MainRenderLoop>("MainRenderLoop", [](SolState::Type& ut) {
        ut["add"]       = &MainRenderLoop::add;
        ut["clear"]     = &MainRenderLoop::clear;
        ut["update"]    = &MainRenderLoop::update;
        ut["interrupt"] = &MainRenderLoop::interrupt;
        ut["isRunning"] = &MainRenderLoop::isRunning;
        ut["execute"] = sol::overload(
            [](MainRenderLoop& self, Window& win, sol::protected_function body) {
                self.execute(win, detail::LuaGuard<std::function<void()>>::wrap(std::move(body)));
            },
            [](MainRenderLoop& self, sol::protected_function condition, sol::protected_function body) {
                self.execute(detail::LuaGuard<std::function<bool()>>::wrap(std::move(condition)),
                             detail::LuaGuard<std::function<void()>>::wrap(std::move(body)));
            }
        );
    });
    rmk["loop"] = &rmk::loop;

    script._registerEngineType<FontManager>("FontManager", [](SolState::Type& ut) {
        ut["load"] = &FontManager::load;
    });
    rmk["font"] = &font;

    script._registerEngineType<XWindow>("XWindow", [](SolState::Type& ut) {
        ut["lastDrawnWindow"] = &XWindow::lastDrawnWindow;
    });
    rmk["xwindow"] = &xwindow;

    script._registerEngineType<System>("System", [&](SolState::Type& ut) {
        ut["init"]    = &System::init;
        ut["quit"]    = &System::quit;
        ut["isInit"]  = &System::isInit;
        ut["info"]    = &rmk::system.info;
        ut["toggle"]  = &rmk::system.toggle;
        ut["setup"]   = &rmk::system.setup;
    });
    script._registerEngineType<System::Info>("System::Info", [](SolState::Type& ut) {
        ut["platform"]     = &System::Info::platform;
        ut["cpuCount"]     = &System::Info::cpuCount;
        ut["ramMB"]        = &System::Info::ramMB;
        ut["displayCount"] = &System::Info::displayCount;
        ut["channelCount"] = &System::Info::channelCount;
        ut["currentDay"]   = &System::Info::currentDay;
        ut["currentTime"]  = &System::Info::currentTime;
        ut["screenSize"]   = sol::overload(
            [](System::Info& self)       { return self.screenSize();  },
            [](System::Info& self, u8 s) { return self.screenSize(s); }
        );
    });

    script._registerEngineType<System::Toggle>("System::Toggle", [](SolState::Type& ut) {
        ut["vsync"]                   = &System::Toggle::vsync;
        ut["relativeMouseMode"]       = &System::Toggle::relativeMouseMode;
        ut["gameController"]          = &System::Toggle::gameController;
        ut["blockOnPause"]            = &System::Toggle::blockOnPause;
        ut["hideHomeIndicator"]       = &System::Toggle::hideHomeIndicator;
        ut["materialAcceleration"]    = &System::Toggle::materialAcceleration;
        ut["accelerometerAsJoystick"] = &System::Toggle::accelerometerAsJoystick;
    });

    script._registerEngineType<System::Setup>("System::Setup", [](SolState::Type& ut) {
        ut["backend"]           = &System::Setup::backend;
        ut["scalingMode"]       = &System::Setup::scalingMode;
        ut["allocateChannels"]  = &System::Setup::allocateChannels;
        ut["audioMode"]         = &System::Setup::audioMode;
        ut["audioCategory"]     = &System::Setup::audioCategory;
        ut["mouseRelativeMode"] = &System::Setup::mouseRelativeMode;
        ut["mobileOrientation"] = [](rmk::System::Setup& self, std::vector<ssv> views) {
            self.mobileOrientation(views);
        };
    });

    rmk["system"] = &rmk::system;
}

} // namespace rmk