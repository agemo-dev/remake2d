#include <remake2d/system.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/error.hpp>
#include <remake2d/sound.hpp>
#include <remake2d/event.hpp>
#include <remake2d/config/sdl.hpp>

#include <cmath>
#include <mutex>
#include <atomic>
#include <chrono>
#include <time.h>
#include <sstream>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>


namespace rmk {

bool System::Setup::scalingMode(ssv mode) {
    #ifdef SDL_HINT_RENDER_SCALE_QUALITY
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    return sdl.setHint(SDL_HINT_RENDER_SCALE_QUALITY, mode);
    #else
    (void) mode;
    return false;
    #endif
}

bool System::Setup::backend(ssv bcknd) {
    #ifdef SDL_HINT_RENDER_DRIVER
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    return sdl.setHint(SDL_HINT_RENDER_DRIVER, bcknd);
    #else
    (void) bcknd;
    return false;
    #endif
}

bool System::Setup::audioMode(ssv mode) {
    #ifdef SDL_HINT_AUDIO_RESAMPLING_MODE
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    return sdl.setHint(SDL_HINT_AUDIO_RESAMPLING_MODE, mode);
    #else
    (void) mode;
    return false;
    #endif
}

bool System::Setup::audioCategory(ssv category) {
    #ifdef SDL_HINT_AUDIO_CATEGORY
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    return sdl.setHint(SDL_HINT_AUDIO_CATEGORY, category);
    #else
    (void) category;
    return false;
    #endif
}

bool System::Setup::mouseRelativeMode(ssv mode) {
    #ifdef SDL_HINT_MOUSE_RELATIVE_MODE_WARP
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    return sdl.setHint(SDL_HINT_MOUSE_RELATIVE_MODE_WARP, mode);
    #else
    (void) mode;
    return false;
    #endif
}

bool System::Setup::mobileOrientation(sav<ssv> orients) {
    #ifdef SDL_HINT_ORIENTATION
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    std::string flags;
    for(const auto& e : orients) flags += std::string(e) + " ";
    return sdl.setHint(SDL_HINT_ORIENTATION, flags);
    #else
    (void) orients;
    return false;
    #endif
}


void System::Setup::allocateChannels(u16 channels) {
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    system.m_channel_count = std::clamp(channels, (u16)channel::min, (u16)channel::max);
}

bool System::Toggle::vsync(bool statut) {
    #ifdef SDL_HINT_RENDER_VSYNC
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    std::string s = std::to_string((int)statut);
    return sdl.setHint(SDL_HINT_RENDER_VSYNC, s);
    #else
    (void) statut;
    return false;
    #endif
}

bool System::Toggle::blockOnPause(bool statut) {
    #ifdef SDL_HINT_ANDROID_BLOCK_ON_PAUSE
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    std::string s = std::to_string((int)statut);
    return sdl.setHint(SDL_HINT_ANDROID_BLOCK_ON_PAUSE, s);
    #else
    (void) statut;
    return false;
    #endif
}

bool System::Toggle::hideHomeIndicator(bool statut) {
    #ifdef SDL_HINT_IOS_HIDE_HOME_INDICATOR
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    std::string s = std::to_string((int)statut);
    return sdl.setHint(SDL_HINT_IOS_HIDE_HOME_INDICATOR, s);
    #else
    (void) statut;
    return false;
    #endif
}

void System::Toggle::relativeMouseMode(bool statut) {
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    system.m_relative_mouse_mode = statut;
}

bool System::Toggle::materialAcceleration(bool statut) {
    #ifdef SDL_HINT_FRAMEBUFFER_ACCELERATION
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    std::string s = std::to_string((int)statut);
    return sdl.setHint(SDL_HINT_FRAMEBUFFER_ACCELERATION, s);
    #else
    (void) statut;
    return false;
    #endif
}

void System::Toggle::gameController(bool statut) {
    #if defined(SDL_INIT_JOYSTICK) && defined(SDL_INIT_GAMECONTROLLER) && defined(SDL_INIT_HAPTIC)
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    system.m_game_controller = statut;
    #else
    (void) statut;
    #endif
}

bool System::Toggle::accelerometerAsJoystick(bool statut) {
    #ifdef SDL_HINT_ACCELEROMETER_AS_JOYSTICK
    if(system.m_is_init.load(std::memory_order_relaxed)) rmk_dynamicAssert(rmk::SystemError, error::system::bad_call);
    std::string s = std::to_string((int)statut);
    return sdl.setHint(SDL_HINT_ACCELEROMETER_AS_JOYSTICK, s);
    #else
    (void) statut;
    return false;
    #endif
}

u32 System::Info::ramMB(void) {
    return (u32)SDL_GetSystemRAM();
}

u8 System::Info::cpuCount(void) {
    return (u8)SDL_GetCPUCount();
}

std::string System::Info::platform(void) {
    return std::string(SDL_GetPlatform());
}

u8 System::Info::displayCount(void) {
    return (u8)SDL_GetNumVideoDisplays();
}

u16 System::Info::channelCount(void) {
    return (u16)system.m_channel_count;
}

Dim2d System::Info::screenSize(u8 screen) {
    SDL_DisplayMode mode;
    SDL_GetCurrentDisplayMode(screen, &mode);
    return { (f32)mode.w, (f32)mode.h };
}

Date System::Info::currentDay(void) {
    auto now = std::chrono::system_clock::now();
    auto ymd = std::chrono::year_month_day{
        std::chrono::floor<std::chrono::days>(now)
    };
     return Date{
        (u8)(unsigned)ymd.day(),
        (u8)(unsigned)ymd.month(),
        (i32)(int)ymd.year()
     };
 }

 Clock System::Info::currentTime(void) {
    auto now  = std::chrono::system_clock::now();
    auto secs = std::chrono::floor<std::chrono::seconds>(now);
    std::time_t t = std::chrono::system_clock::to_time_t(secs);
    std::tm tm{};
    #ifdef _WIN32
    localtime_s(&tm, &t);
    #else
    localtime_r(&t, &tm);
    #endif
    return Clock{
        (u8)tm.tm_hour,
        (u8)tm.tm_min,
        (u8)tm.tm_sec
     };
}

System &System::getInstance(void) noexcept {
    (void) FontManager::getInstance();
    (void) EventManager::getInstance();
    static System sys;
    return sys;
}

void System::init(void) {
    std::lock_guard<std::mutex> lock(m_mutex);
    if(m_is_init.load(std::memory_order_relaxed)) return;

    config::system::initSDL();

    #if defined(SDL_INIT_JOYSTICK) && defined(SDL_INIT_GAMECONTROLLER) && defined(SDL_INIT_HAPTIC)
    if (m_game_controller) SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER | SDL_INIT_HAPTIC);
    #endif

    toggle.vsync(true);
    SDL_SetRelativeMouseMode(m_relative_mouse_mode ? SDL_TRUE : SDL_FALSE);

    m_channel_count = m_channel_count ? m_channel_count : (u16)channel::mid;
    Mix_AllocateChannels((int)m_channel_count);

    m_is_init.store(true, std::memory_order_relaxed);
}

void System::_init(void) {
    m_instance.fetch_add(1);
    init();
}

bool System::isInit(void) {
    return m_is_init.load(std::memory_order_relaxed);
}

void System::_quit(void) {
    m_instance.fetch_sub(1);
    quit();
}

void System::quit(void) {
    if (!m_is_init.load(std::memory_order_relaxed) || m_instance) return;

    // outside the lock : a step still running may need it to finish
    croutinePool.stopAll();

    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_is_init.load(std::memory_order_relaxed) || m_instance) return;

    font._release();
    event._closeControllers();

    Mix_CloseAudio();
    IMG_Quit();
    TTF_Quit();
    Mix_Quit();
    SDL_Quit();

    m_is_init.store(false, std::memory_order_relaxed);
}

} // namespace rmk