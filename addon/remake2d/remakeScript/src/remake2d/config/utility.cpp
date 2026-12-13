#include <remake2d/script.hpp>
#include <remake2d/math.hpp>
#include <remake2d/time.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaUtility(sol::table& rmk) noexcept {

    rmk["currentVersion"] = &currentVersion;

    rmk["pi"] = pi;

    rmk["angle"].get_or_create<sol::table>();
    rmk["angle"]["degToRad"] = &angle::degToRad;
    rmk["angle"]["radToDeg"] = &angle::radToDeg;

    rmk["color"].get_or_create<sol::table>();
    rmk["color"]["RGBToHSL"] = &color::RGBToHSL;
    rmk["color"]["HSLToRGB"] = &color::HSLToRGB;

    rmk["level"].get_or_create<sol::table>();
    rmk["level"]["ground"] = &level::ground;
    rmk["level"]["world"]  = &level::world;
    rmk["level"]["sky"]    = &level::sky;
    rmk["level"]["ui"]     = &level::ui;
    rmk["level"]["log"]    = &level::log;

    rmk["physic"].get_or_create<sol::table>();
    rmk["physic"]["pixelToMeter"] = sol::overload(
        [](f32 pixels) { return physic::pixelToMeter(pixels); },
        [](const Vec2d& pixels) { return physic::pixelToMeter(pixels); },
        [](const Dim2d& pixels) { return physic::pixelToMeter(pixels); }
    );

    rmk["physic"]["meterToPixel"] = sol::overload(
        [](f32 meters) { return physic::meterToPixel(meters); },
        [](const Vec2d& meters) { return physic::meterToPixel(meters); },
        [](const Dim2d& meters) { return physic::meterToPixel(meters); }
    );

    rmk["fail"]     = fail;
    rmk["success"]  = success;
    rmk["on"]       = on;
    rmk["off"]      = off;
    rmk["isTrue"]   = isTrue;
    rmk["isFalse"]  = isFalse;

    rmk["file"].get_or_create<sol::table>();
    rmk["file"]["jump"] = [](std::vector<ssv> views) -> std::string {
        return file::jump(views);
    };
    rmk["file"]["createParentPath"] = &file::createParentPath;

    rmk["time"].get_or_create<sol::table>();
    rmk["time"]["delay"] = sol::overload(
        [](fmax s)         { time::delay(s); },
        [](time::Second s) { time::delay(s); }
    );
}

} // namespace rmk