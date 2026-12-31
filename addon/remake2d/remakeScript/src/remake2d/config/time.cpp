#include <remake2d/script.hpp>
#include <remake2d/math.hpp>
#include <remake2d/all/times.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaTime (void) noexcept {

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
        ut["repeat"]      = sol::overload(
            [](Timer& self)         { return self.repeat(); },
            [](Timer& self, bool s) { self.repeat(s); }
        );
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

} // namespace rmk