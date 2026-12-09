#include <remake2d/script.hpp>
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

    /*
    script._registerEngineType<time::Second, time::Second(), time::Second(fmax)>("time::Second", [](SolState::Type& ut){
        ut["count"] = &time::Second::count;
    });
    script._registerEngineType<time::Nanosecond, time::Nanosecond(), time::Nanosecond(fmax)>("time::Nanosecond", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Microsecond, time::Microsecond(), time::Microsecond(fmax)>("time::Microsecond", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Millisecond, time::Millisecond(), time::Millisecond(fmax)>("time::Millisecond", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Minute, time::Minute(), time::Minute(fmax)>("time::Minute", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Hour, time::Hour(), time::Hour(fmax)>("time::Hour", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Day, time::Day(), time::Day(fmax)>("time::Day", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Week, time::Week(), time::Week(fmax)>("time::Week", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Month, time::Month(), time::Month(fmax)>("time::Month", nullptr, rmk::type::base<time::Second>);
    script._registerEngineType<time::Year, time::Year(), time::Year(fmax)>("time::Year", nullptr, rmk::type::base<time::Second>);
    */
}

} // namespace rmk