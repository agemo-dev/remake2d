#ifndef REMAKE2D_CLOCK_
#define REMAKE2D_CLOCK_

#include <remake2d/numeric.hpp>
#include <remake2d/string.hpp>
#include <remake2d/error.hpp>

#include <map>
#include <array>
#include <vector>
#include <string>

namespace rmk {

class Date {

private:
    u8              m_day{1};
    u8              m_month{1};
    i32             m_year{2000};
    char            m_separator{'-'};
    std::string     m_format{"year-month-day"};

private:
    inline static constexpr const char m_date_separators[] = { '-', '/', ' ', '.', '\0' };

    inline static const std::map<std::string, u8> m_month_map = {
        {"01",u8{1}},{"02",u8{2}},{"03",u8{3}},{"04",u8{4}},{"05",u8{5}},{"06",u8{6}},
        {"07",u8{7}},{"08",u8{8}},{"09",u8{9}},{"10",u8{10}},{"11",u8{11}},{"12",u8{12}},
        {"1",u8{1}},{"2",u8{2}},{"3",u8{3}},{"4",u8{4}},{"5",u8{5}},{"6",u8{6}},
        {"7",u8{7}},{"8",u8{8}},{"9",u8{9}},

        {"january",u8{1}},{"february",u8{2}},{"march",u8{3}},{"april",u8{4}},
        {"may",u8{5}},{"june",u8{6}},{"july",u8{7}},{"august",u8{8}},
        {"september",u8{9}},{"october",u8{10}},{"november",u8{11}},{"december",u8{12}},

        {"jan",u8{1}},{"feb",u8{2}},{"mar",u8{3}},{"apr",u8{4}},
        {"jun",u8{6}},{"jul",u8{7}},{"aug",u8{8}},
        {"sep",u8{9}},{"oct",u8{10}},{"nov",u8{11}},{"dec",u8{12}}
    };

    inline static const std::map<u8, std::string> m_month_full = {
        {u8{1},"January"},{u8{2},"February"},{u8{3},"March"},{u8{4},"April"},
        {u8{5},"May"},{u8{6},"June"},{u8{7},"July"},{u8{8},"August"},
        {u8{9},"September"},{u8{10},"October"},{u8{11},"November"},{u8{12},"December"}
    };

    inline static const std::map<u8, std::string> m_month_abbr = {
        {u8{1},"Jan"},{u8{2},"Feb"},{u8{3},"Mar"},{u8{4},"Apr"},
        {u8{5},"May"},{u8{6},"Jun"},{u8{7},"Jul"},{u8{8},"Aug"},
        {u8{9},"Sep"},{u8{10},"Oct"},{u8{11},"Nov"},{u8{12},"Dec"}
    };

public:
    Date(u8, u8,i32);
    Date(void)                      = default;
    Date(Date&&)                    = default;
    Date(const Date&)               = default;
    Date& operator=(Date&&)         = default;
    Date& operator=(const Date&)    = default;

public:
    u8   day(void)   const noexcept;
    u8   month(void) const noexcept;
    i32  year(void)  const noexcept;
    char slice(void) const noexcept;

    void day(u8 d)   noexcept;
    void month(u8 m) noexcept;
    void year(i32 y) noexcept;

    void format(const ssv&);

    void date(const ssv&);
    std::string date(void) const;
    bool dayIs(const Date&) const noexcept;

private:
    static char _deduceSeparator(const ssv&) noexcept;
    static std::vector<std::string> _split(const std::string&, char);
    static std::vector<std::string> _parseOrder(const std::string&, char);
    static u8 _parse_month(std::string);
};


class Clock {

private:
    u8              m_hour{0};
    u8              m_minute{0};
    u8              m_second{0};
    char            m_separator{':'};
    std::string     m_format{"hour:minute:second"};

private:
    inline static constexpr const char m_clock_separators[] = { ':', '-', '*', '\0' };

public:
    Clock(u8, u8, u8);
    Clock(void)                     = default;
    Clock(Clock&&)                  = default;
    Clock& operator=(Clock&&)       = default;
    Clock(const Clock& other)       = default;
    Clock& operator=(const Clock&)  = default;

public:
    u8   hour(void)   const noexcept;
    u8   minute(void) const noexcept;
    u8   second(void) const noexcept;
    char slice(void)  const noexcept;

    void hour(const u8&)   noexcept;
    void minute(const u8&) noexcept;
    void second(const u8&) noexcept;

    void time(const ssv&);
    void format(const ssv&);

    std::string time(void) const;
    bool timeIs(const Clock&) const noexcept;

private:
    static char _deduceSeparator(const ssv&) noexcept;
    static std::vector<std::string> _split(const std::string&, char);
    static std::vector<std::string> _parseOrder(const std::string&, char);
};

} // namespace rmk
#endif