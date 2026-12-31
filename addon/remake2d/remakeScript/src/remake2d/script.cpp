#include <remake2d/script.hpp>
#include <remake2d/loop.hpp>
#include <remake2d/system.hpp>
#include <remake2d/croutine.hpp>
#include <remake2d/signal.hpp>
#include <remake2d/time.hpp>
#include <remake2d/event.hpp>
#include <remake2d/window.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/parallax.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/config/sdl.hpp>

#include <iostream>
#include <sstream>

namespace rmk {

namespace detail {
    bool luaAlive = true;
}

SolState::SolState(void) {
    // built before SolState is complete, so destroyed after the Lua state and the objects it holds
    (void) System::getInstance();
    (void) TimerManager::getInstance();
    (void) DeltaTime::getInstance();
    (void) EventManager::getInstance();
    (void) FontManager::getInstance();
    (void) PhysicManager::getInstance();
    (void) MainRenderLoop::getInstance();
    m_state.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::table, sol::lib::coroutine, sol::lib::package);
    m_table = m_state["rmk"].get_or_create<sol::table>();
}

bool SolState::isLoadedType(ssv name) const noexcept {
    return m_loaded_types.find(std::string(name)) != m_loaded_types.end();
}

std::string SolState::version(void) const noexcept {
    std::ostringstream oss;
    oss << REMAKE2D_SCRIPT_VERSION_MAJOR << "." << REMAKE2D_SCRIPT_VERSION_MINOR << "." << REMAKE2D_SCRIPT_VERSION_PATCH;
    return oss.str();
}

std::string SolState::loadedTypes(void) const noexcept {
    std::string result;
    for (const auto& type : m_loaded_types) {
        if (!result.empty()) result += "\n";
        result += type;
    }
    return result;
}

SolState& SolState::getInstance(void) noexcept {
    static SolState instance;
    return instance;
}

void SolState::_placeInTable(ssv path, SolState::Type ut) noexcept {
    usize sep = path.view().find("::");
    if (sep == std::string_view::npos) return;

    sol::table current = m_state.globals();
    usize      start   = 0;

    while (true) {
        sep = path.view().find("::", start);
        std::string segment = (sep == std::string_view::npos)
            ? std::string(path.view().substr(start))
            : std::string(path.view().substr(start, sep - start));

        if (sep == std::string_view::npos) {
            current[segment] = ut;
            break;
        }

        sol::table next = current[segment].get_or_create<sol::table>();
        current = next;
        start   = sep + 2;
    }

    m_state[std::string(path)] = sol::lua_nil;
}

SolState::~SolState(void) {
    loop.clear();
    detail::luaAlive = false;
}

Script::Script(ssv id) : m_file(id) {

    if (!std::filesystem::exists(m_file)) {
        rmk_dynamicAssert(rmk::ScriptError, std::string(error::script::file_nonexistent) + " : " + std::string(m_file));
    }
    m_env = sol::environment(script.m_state, sol::create, script.m_state.globals());

    m_last_write_time = std::filesystem::last_write_time(m_file);

    Tracker<Script> track = tracker();

    onFileChanged.bindRising([track]() mutable {
        if (!track) return false;

        std::error_code ec;
        auto current = std::filesystem::last_write_time(track->m_file, ec);
        if (ec || current == track->m_last_write_time) return false;   // file momentarily missing, or unchanged

        track->m_last_write_time = current;
        return true;
    });
}

void Script::update(void) {
    if (!script.m_is_init) SolStateConfig::initLua();

    try {
        script.m_state.script_file(m_file, m_env);
    } catch (const sol::error& e) {
        rmk_dynamicAssert(rmk::ScriptError, e.what());
    }
}

} // namespace rmk