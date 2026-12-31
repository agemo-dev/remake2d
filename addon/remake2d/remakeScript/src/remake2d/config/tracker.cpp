#include <remake2d/script.hpp>
#include <remake2d/time.hpp>
#include <remake2d/sound.hpp>
#include <remake2d/parallax.hpp>
#include <remake2d/camera.hpp>
#include <remake2d/tracker.hpp>
#include <remake2d/all/bases.hpp>
#include <remake2d/all/entities.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaTracker(void) noexcept {

    script._registerEngineType<Tracker<Actor>>              ("Tracker::Actor");
    script._registerEngineType<Tracker<Scene>>              ("Tracker::Scene");
    script._registerEngineType<Tracker<Window>>             ("Tracker::Window");
    script._registerEngineType<Tracker<Camera>>             ("Tracker::Camera");
    script._registerEngineType<Tracker<Updatable>>          ("Tracker::Updatable");
    script._registerEngineType<Tracker<Trackable>>          ("Tracker::Trackable");
    script._registerEngineType<Tracker<Animation>>          ("Tracker::Animation");
    script._registerEngineType<Tracker<Followable>>         ("Tracker::Followable");
    script._registerEngineType<Tracker<PhysicBody>>         ("Tracker::PhysicBody");
    script._registerEngineType<Tracker<StaticBody>>         ("Tracker::StaticBody");
    script._registerEngineType<Tracker<DynamicBody>>        ("Tracker::DynamicBody");
    script._registerEngineType<Tracker<Window::Viewport>>   ("Tracker::Window::Viewport");

    script._registerEngineType<Tracker<Script>>             ("Tracker::Script");
    script._registerEngineType<Tracker<Timer>>              ("Tracker::Timer");
    script._registerEngineType<Tracker<Parallax>>           ("Tracker::Parallax");
    script._registerEngineType<Tracker<Music>>              ("Tracker::Music");
    script._registerEngineType<Tracker<SFX>>                ("Tracker::SFX");

    // Tracker<T> is UnsafeTracker<T> : one usertype, two names
    script.m_state["rmk"]["UnsafeTracker"] = script.m_state["rmk"]["Tracker"].get<sol::table>();
    for (const char* name : { "Actor", "Scene", "Window", "Camera", "Updatable", "Trackable", "Animation", "Followable",
                              "PhysicBody", "StaticBody", "DynamicBody", "Window::Viewport", "Script", "Timer",
                              "Parallax", "Music", "SFX" }) {
        script.m_loaded_types.insert(std::string("rmk::UnsafeTracker::") + name);
    }
}

} // namespace rmk