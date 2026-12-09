#include <remake2d/config/script.hpp>
#include <remake2d/script.hpp>

namespace rmk {

void SolStateConfig::initLua(void) noexcept {
    auto& table = script.m_table;

    SolStateConfig::initLuaTrait();
    SolStateConfig::initLuaTracker();
    SolStateConfig::initLuaSignal();

    SolStateConfig::initLuaType();
    SolStateConfig::initLuaGraphic();
    SolStateConfig::initLuaTime();
    SolStateConfig::initLuaAsset();
    SolStateConfig::initLuaEntity();
    SolStateConfig::initLuaMap();

    SolStateConfig::initLuaEvent(table);
    SolStateConfig::initLuaGlobal(table);
    SolStateConfig::initLuaUtility(table);
    SolStateConfig::initLuaSingleton(table);

    script.m_is_init = true;
}

} // namespace rmk