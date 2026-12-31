#include <remake2d/script.hpp>
#include <remake2d/time.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/signal.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaSignal(void) noexcept {

    script._registerEngineType<_EventSignal<>>                         ("_EventSignal::void", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<>::active;
    });
    script._registerEngineType<_EventSignal<Vec2d>>                    ("_EventSignal::Vec2d", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<Vec2d>::active;
    });
    script._registerEngineType<_EventSignal<i32>>                      ("_EventSignal::i32", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<i32>::active;
    });
    script._registerEngineType<_EventSignal<i32, i16>>                 ("_EventSignal::i32_i16", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<i32, i16>::active;
    });
    script._registerEngineType<_EventSignal<std::string>>              ("_EventSignal::string", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<std::string>::active;
    });

    script._registerEngineType<_EventSignal<u32>>                      ("_EventSignal::u32", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<u32>::active;
    });
    script._registerEngineType<_EventSignal<u32, Dim2d>>               ("_EventSignal::u32_Dim2d", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<u32, Dim2d>::active;
    });
    script._registerEngineType<_EventSignal<u32, Vec2d>>               ("_EventSignal::u32_Vec2d", [](SolState::Type& ut) {
        ut["active"] = &_EventSignal<u32, Vec2d>::active;
    });

    script._registerEngineType<Signal<>>                               ("Signal::void");
    script._registerEngineType<_PhysicSignal<>>                                        ("_PhysicSignal::void");
    script._registerEngineType<_PhysicSignal<Tracker<DynamicBody>>>                    ("_PhysicSignal::DynamicBody");
    script._registerEngineType<_PhysicSignal<Tracker<PhysicBody>, Tracker<PhysicBody>>>("_PhysicSignal::PhysicBody_PhysicBody");

    script._registerEngineType<_TimerSignal<>>                         ("_TimerSignal");
}

} // namespace rmk