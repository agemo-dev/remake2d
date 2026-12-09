#ifndef REMAKE2D_CONFIG_SCRIPT_
#define REMAKE2D_CONFIG_SCRIPT_

// #define SOL_DEFAULT_AUTOMAGICAL_USERTYPES 0

#include <remake2d/sol2/sol.hpp>
#include <remake2d/config/export.hpp>

namespace rmk {

class RMK_SCRIPT_HIDDEN SolStateConfig {

private:
    SolStateConfig(void);
    SolStateConfig(SolStateConfig&&)                    = default;
    SolStateConfig(const SolStateConfig&)               = delete;
    SolStateConfig& operator=(SolStateConfig&&)         = default;
    SolStateConfig& operator=(const SolStateConfig&)    = delete;

public:
    RMK_SCRIPT_HIDDEN static void initLua(void) noexcept;

    RMK_SCRIPT_HIDDEN static void initLuaMap(void)     noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaType(void)    noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaTime(void)    noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaTrait(void)   noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaAsset(void)   noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaEntity(void)  noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaSignal(void)  noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaGraphic(void) noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaTracker(void) noexcept;

    RMK_SCRIPT_HIDDEN static void initLuaEvent(sol::table&)     noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaGlobal(sol::table&)    noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaUtility(sol::table&)   noexcept;
    RMK_SCRIPT_HIDDEN static void initLuaSingleton(sol::table&) noexcept;

};

} // namespace rmk

#endif