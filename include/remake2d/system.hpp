#ifndef REMAKE2D_SYSTEM_
#define REMAKE2D_SYSTEM_

#include <mutex>
#include <remake2d/span.hpp>
#include <remake2d/clock.hpp>
#include <remake2d/vector.hpp>
#include <remake2d/string.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/config/config.hpp>

#include <span>
#include <mutex>
#include <string>
#include <atomic>
#include <stdlib.h>
#include <algorithm>

#ifdef _MSC_VER
    #define rmk_systemGuard [[msvc::no_unique_address]] rmk::SystemGuard m_system_guard
#else
    #define rmk_systemGuard [[no_unique_address]] rmk::SystemGuard m_system_guard
#endif

namespace rmk {

class Date;
class Clock;

class System {

public:
    struct Info {

    public:
        Info(void)                   = default;
        Info(Info&&)                 = delete;
        Info(const Info&)            = delete;
        Info& operator=(Info&&)      = delete;
        Info& operator=(const Info&) = delete;

    public:
        u32 ramMB(void);
        u8 cpuCount(void);
        u8 displayCount(void);
        u16 channelCount(void);
        Date  currentDay(void);
        Clock currentTime(void);
        Dim2d screenSize(u8 = 0);
        std::string platform(void);
    };

    struct Setup {

    public:
        Setup(void)                    = default;
        Setup(Setup&&)                 = delete;
        Setup(const Setup&)            = delete;
        Setup& operator=(Setup&&)      = delete;
        Setup& operator=(const Setup&) = delete;

    public:
        void allocateChannels(u16);
        bool backend(ssv);
        bool audioMode(ssv);
        bool scalingMode(ssv);
        bool audioCategory(ssv);
        bool mouseRelativeMode(ssv);
        bool mobileOrientation(sav<ssv>);
    };

    struct Toggle {

    public:
        Toggle(void)                     = default;
        Toggle(Toggle&&)                 = delete;
        Toggle(const Toggle&)            = delete;
        Toggle& operator=(Toggle&&)      = delete;
        Toggle& operator=(const Toggle&) = delete;

    public:
        bool vsync(bool);
        bool blockOnPause(bool);
        void gameController(bool);
        bool hideHomeIndicator(bool);
        void relativeMouseMode(bool);
        bool materialAcceleration(bool);
        bool accelerometerAsJoystick(bool);
    };

public:
    Setup  setup;
    Toggle toggle;
    Info   info;

private:
    std::mutex        m_mutex;
	std::atomic<u32>  m_instance{0};
    std::atomic<bool> m_is_init{false};
    u32               m_channel_count{0};
    bool              m_relative_mouse_mode{false};
    bool              m_game_controller{false};

private:
    System(void)                        = default;
    System(System&&)                    = delete;
    System(const System &)              = delete;
    System &operator=(System&&)         = delete;
    System &operator=(const System &)   = delete;

public:
    void init(void);
	void quit(void);
    bool isInit(void);

public:
    static System &getInstance(void) noexcept;

private:
    void _init(void);
    void _quit(void);

public:
    ~System(void) = default;

public:
    friend struct Setup;
    friend struct Toggle;
    friend struct Info;
    friend class SFX;
    friend class SystemGuard;
};

namespace orientation {
inline constexpr const char *normal     = "Portrait";
inline constexpr const char *reverse    = "PortraitUpSideDown";
inline constexpr const char *right      = "LandscapeRight";
inline constexpr const char *left       = "LandscapeLeft";
inline constexpr const char *portrait   = "Portrait PortraitUpSideDown";
inline constexpr const char *landscape  = "LandscapeRight LandscapeLeft";
inline constexpr const char *any        = "Portrait PortraitUpSideDown LandscapeRight LandscapeLeft";
}

namespace scaling {
inline constexpr const char *nearest        = "0";
inline constexpr const char *linear         = "1";
inline constexpr const char *anisotropic    = "2";
}

namespace backend {
inline constexpr const char *opengl     = "opengl";
inline constexpr const char *opengles   = "opengles2";
inline constexpr const char *direct3d   = "direct3D";
inline constexpr const char *vulkan     = "vulkan";
inline constexpr const char *metal      = "metal";
inline constexpr const char *software   = "software";
}

namespace audiomode {
inline constexpr const char *fast       = "fast";
inline constexpr const char *medium     = "medium";
inline constexpr const char *best       = "best";
}

namespace audiocategory {
inline constexpr const char *media  = "media";
inline constexpr const char *voice  = "voice";
inline constexpr const char *alarm  = "alarm";
}

namespace relmode {
inline constexpr const char *raw    = "0";
inline constexpr const char *warp   = "1";
}

enum class channel : u16 {
    min = 32,
    mid = 128,
    max = 256
};

inline System &system = System::getInstance();

class SystemGuard {
public:
    SystemGuard(void)                                   { system._init(); }
    SystemGuard(const SystemGuard&)                     { system._init(); }
    SystemGuard(SystemGuard&&) noexcept                 { system._init(); }
    SystemGuard& operator=(const SystemGuard&) noexcept = default;
    SystemGuard& operator=(SystemGuard&&) noexcept      = default;
    ~SystemGuard(void)                                  { system._quit(); }
};

} // namespace rmk

#endif