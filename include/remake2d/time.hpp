#ifndef REMAKE2D_TIME_
#define REMAKE2D_TIME_

#include <mutex>
#include <remake2d/signal.hpp>
#include <remake2d/system.hpp>
#include <remake2d/tracker.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/config/forward.hpp>
#include <remake2d/private/update.hpp>

#include <atomic>
#include <chrono>
#include <string>
#include <algorithm>


namespace rmk {

Task _timerCounter(void) noexcept;

namespace time {

using Nanosecond  = std::chrono::duration<fmax, std::nano>;
using Microsecond = std::chrono::duration<fmax, std::micro>;
using Millisecond = std::chrono::duration<fmax, std::milli>;
using Second      = std::chrono::duration<fmax, std::ratio<1>>;
using Minute      = std::chrono::duration<fmax, std::ratio<60>>;
using Hour        = std::chrono::duration<fmax, std::ratio<3600>>;
using Day         = std::chrono::duration<fmax, std::ratio<86400>>;
using Week        = std::chrono::duration<fmax, std::ratio<604800>>;
using Month       = std::chrono::duration<fmax, std::ratio<2629800>>;   // 30.44 days
using Year        = std::chrono::duration<fmax, std::ratio<31557600>>;  // 365.25 days

void delay(fmax)         noexcept;
void delay(time::Second) noexcept;
} // namespace time

class ClockBase {

protected:
  using t_point    = std::chrono::time_point<std::chrono::steady_clock>;
  using t_duration = std::chrono::steady_clock::duration;

  t_point            m_start_point{};
  t_point            m_end_point{};

public:
  template <typename D = time::Second> fmax count(void) const noexcept;

  virtual ~ClockBase(void) = default;
};


class Chronometer : public ClockBase {

private:
    bool        m_resumed{false};
    bool        m_stopped{false};
    bool        m_started{false};
    bool        m_paused{false};
    t_point     m_pause_point{};
    t_point     m_resume_point{};
    fmax        m_pause_time{0.0};

private:
    void _reset(void)              noexcept;
    void _stop(void)               noexcept;
    void _resume(void)             noexcept;
    void _calculatePauseTime(void) noexcept;

public:
  Chronometer(void)                             = default;
  Chronometer(Chronometer&&)                    = default;
  Chronometer(const Chronometer&)               = default;
  Chronometer& operator=(Chronometer&&)         = default;
  Chronometer& operator=(const Chronometer&)    = default;

public:
    void stop(void)     noexcept;
    void start(void)    noexcept;
    void pause(void)    noexcept;
    void reset(void)    noexcept;
    void resume(void)   noexcept;

public:
    template <typename D = time::Second>
    fmax elapsedTime(void) noexcept;
};


class DeltaThreadConnector {

public:
    static DeltaThreadConnector& getInstance(void);

private:
    DeltaThreadConnector(void) = default;
    DeltaThreadConnector(const DeltaThreadConnector&)            = delete;
    DeltaThreadConnector& operator=(const DeltaThreadConnector&) = delete;

private:
    void resumeCroutines(void);

private:
    friend class DeltaTime;
};

inline auto& dlink = DeltaThreadConnector::getInstance();


class DeltaTime : public ClockBase, public Updatable {

private:
    fmax              m_max_fps{120};
    bool              m_first_frame{true};
    std::atomic<fmax> m_frame_time{0.0};
    std::atomic<fmax> m_self_clock{0.0};

private:
    DeltaTime(void);
    DeltaTime(DeltaTime&&)                  = delete;
    DeltaTime(const DeltaTime&)             = delete;
    DeltaTime& operator=(DeltaTime&&)       = delete;
    DeltaTime& operator=(const DeltaTime&)  = delete;

public:
    fmax FPS(void)    const noexcept;
    fmax tick(void)   const noexcept;
    fmax clock(void)  const noexcept;
    fmax maxFPS(void) const noexcept;

public:
    void update(void) override;
    void maxFPS(fmax) noexcept;
    static DeltaTime& getInstance(void);
};

inline DeltaTime& delta = DeltaTime::getInstance();


class Timer : public Trackable {

private:
    rmk_systemGuard;
    std::atomic<fmax>  m_limit{0.0}; // on seconds
    std::atomic<bool>  m_active{false};
    std::atomic<bool>  m_repeat{false};
    std::atomic<bool>  m_elapsed{false};
    std::atomic<bool>  m_paused{false};
    std::atomic<fmax>  m_start_point{0.0};
    std::atomic<fmax>  m_pause_point{0.0};
    std::atomic<fmax>  m_pause_time{0.0};
    std::atomic<fmax>  m_time_point{0.0};

public:
    _TimerSignal<> onTimeout;

public:
    Timer(void);
    Timer(fmax);
    Timer(time::Second);
    Timer(const Timer&);
    Timer(Timer&&) noexcept;
    Timer& operator=(const Timer&);
    Timer& operator=(Timer&&) noexcept;

public:
    void limit(fmax)          noexcept;
    void limit(time::Second)  noexcept;

public:
    void start(void)  noexcept;
    void stop(void)   noexcept;
    void pause(void)  noexcept;
    void resume(void) noexcept;
    void repeat(bool) noexcept;

public:
    fmax limit(void)       const noexcept;
    bool active(void)      const noexcept;
    bool repeat(void)      const noexcept;
    bool elapsed(void)     const noexcept;
    fmax elapsedTime(void) const noexcept;

private:
    void _evaluate (void) noexcept;

public:
    ~Timer(void);

private:
    friend class TimerManager;
    friend Task _timerCounter(void) noexcept;
};

class TimerManager {

private:
    std::atomic<bool>             m_routine_started{false};
    std::atomic<bool>             m_running{true};
    std::mutex                    m_mtx;
    std::vector<Tracker<Timer>>   m_timers;
    _EngineCroutine               m_routine;

private:
    TimerManager(void);
    TimerManager(const TimerManager&)               = delete;
    TimerManager& operator=(const TimerManager&)    = delete;

private:
    void _registerTimer(Timer*)   noexcept;
    void _unregisterTimer(Timer*) noexcept;

public:
    static TimerManager& getInstance(void) noexcept;

public:
    ~TimerManager(void);

private:
    friend class Timer;
    friend class DeltaThreadConnector;
    friend Task _timerCounter(void) noexcept;
};

inline TimerManager& timer = TimerManager::getInstance();

enum class fps : u16 {
    min = 30,
    max = 1440
};

} // namespace rmk

#include <remake2d/template/time.tpp>

#endif