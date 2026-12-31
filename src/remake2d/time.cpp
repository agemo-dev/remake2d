#include <remake2d/time.hpp>
#include <remake2d/sound.hpp>
#include <remake2d/error.hpp>
#include <remake2d/system.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/croutine.hpp>

#include <map>
#include <mutex>
#include <atomic>
#include <time.h>
#include <string>
#include <stdio.h>
#include <signal.h>
#include <algorithm>


namespace rmk {

constexpr usize RESERVED_TIMER = 4;

Task _timerCounter(void) noexcept {
    while (timer.m_running.load(std::memory_order_relaxed)) {
        {
            // held during the evaluation so that no timer can be destroyed under our feet
            std::lock_guard lock(timer.m_mtx);
            std::erase_if(timer.m_timers, [](const Tracker<Timer>& t) { return !t; });
            for (auto& t : timer.m_timers) t->_evaluate();
        }
        rmk_pause();
    }
}

namespace time {
void delay(fmax delay) noexcept {
    std::this_thread::sleep_for(time::Second(delay));
}

void delay(time::Second delay) noexcept {
    std::this_thread::sleep_for(delay);
}
} //namespace time

void Chronometer::_calculatePauseTime(void) noexcept {
    auto temp = m_resume_point - m_pause_point;
    fmax time = static_cast<fmax>(
        std::chrono::duration_cast<time::Millisecond>(temp).count()
    );
    m_pause_time = m_pause_time + time;
}

void Chronometer::_reset(void) noexcept {
    m_start_point = t_point{};
    m_end_point   = t_point{};
    m_pause_time  = 0.0;
    m_resumed = false;
    m_stopped = false;
    m_started = false;
    m_paused  = false;
}

void Chronometer::_stop(void) noexcept {
    if (m_stopped) return;
    m_end_point = m_paused ? m_pause_point : std::chrono::steady_clock::now();
    m_stopped   = true;
    m_paused    = false;
}

void Chronometer::_resume(void) noexcept {
    m_resumed = true;
    m_resume_point = std::chrono::steady_clock::now();
    _calculatePauseTime();
}

void Chronometer::start(void) noexcept {
    _reset();
    m_started = true;
    m_start_point = std::chrono::steady_clock::now();
}

void Chronometer::pause(void) noexcept {
    if (!m_started || m_stopped || m_paused) return;
    m_paused = true;
    m_resumed = false;
    m_pause_point = std::chrono::steady_clock::now();
}

void Chronometer::resume(void) noexcept {
    if (!m_paused) return;
    m_paused= false;
    _resume();
}

void Chronometer::stop(void) noexcept {
    if (!m_started) return;
    _stop();
}

void Chronometer::reset(void) noexcept {
    _reset();
}


DeltaThreadConnector& DeltaThreadConnector::getInstance(void) {
    static DeltaThreadConnector instance;
    return instance;
}

void DeltaThreadConnector::resumeCroutines(void) {
    timer.m_routine.resume();
    signalManager.m_routine_user.resume();
}

DeltaTime::DeltaTime(void) {
    m_start_point = std::chrono::steady_clock::now();
}

fmax DeltaTime::tick(void) const noexcept {
    return m_frame_time.load(std::memory_order_relaxed);
}

fmax DeltaTime::clock(void) const noexcept {
    return m_self_clock.load(std::memory_order_relaxed);
}

fmax DeltaTime::FPS(void) const noexcept {
    fmax t = m_frame_time.load(std::memory_order_relaxed);
    if(!t) return 0.0;
    return 1.0 / t;
}

fmax DeltaTime::maxFPS(void) const noexcept {
    return m_max_fps;
}

void DeltaTime::maxFPS(fmax limit) noexcept {
    m_max_fps = limit != nil ? std::clamp(limit, (fmax)fps::min, (fmax)fps::max) : -1;
}

void DeltaTime::update(void) {
    _pollSound();
    signalManager.dispatch();

    auto now = std::chrono::steady_clock::now();

    if (m_first_frame) {
        m_start_point = now;
        m_first_frame = false;
    }

    if (m_max_fps > 0) {
        auto target = m_start_point + time::Nanosecond((i64)(1e9L / m_max_fps));
        if (now < target) {
            std::this_thread::sleep_until(target);
            now = std::chrono::steady_clock::now();
        }
    }
    m_end_point = now;
    fmax seconds = count<time::Second>();
    m_frame_time.store(seconds, std::memory_order_relaxed);
    m_self_clock.fetch_add(seconds, std::memory_order_relaxed);
    m_start_point = now;

    dlink.resumeCroutines();
}

DeltaTime& DeltaTime::getInstance(void) {
    static DeltaTime instance;
    return instance;
}

Timer::Timer(void) : Timer(0.0) {}

Timer::Timer(fmax l) : m_limit(l < 0 ? 0 : l) {
    rmk::system._init();
    timer._registerTimer(this);

    bool expected = false;
    if (timer.m_routine_started.compare_exchange_strong(expected, true)) timer.m_routine.run();
}

Timer::Timer(time::Second l) : Timer(l.count()) {}

Timer::Timer(Timer&& other) noexcept
    : Trackable(std::move(other))
    , m_limit(other.m_limit.load(std::memory_order_relaxed))
    , m_active(other.m_active.load(std::memory_order_relaxed))
    , m_repeat(other.m_repeat.load(std::memory_order_relaxed))
    , m_elapsed(other.m_elapsed.load(std::memory_order_relaxed))
    , m_paused(other.m_paused.load(std::memory_order_relaxed))
    , m_start_point(other.m_start_point.load(std::memory_order_relaxed))
    , m_pause_point(other.m_pause_point.load(std::memory_order_relaxed))
    , m_pause_time(other.m_pause_time.load(std::memory_order_relaxed))
    , onTimeout(std::move(other.onTimeout))
{
    rmk::system._init();
    timer._registerTimer(this);
}

Timer::Timer(const Timer& other)
    : Trackable(other)
    , m_limit(other.m_limit.load(std::memory_order_relaxed))
    , m_active(other.m_active.load(std::memory_order_relaxed))
    , m_repeat(other.m_repeat.load(std::memory_order_relaxed))
    , m_elapsed(other.m_elapsed.load(std::memory_order_relaxed))
    , m_paused(other.m_paused.load(std::memory_order_relaxed))
    , m_start_point(other.m_start_point.load(std::memory_order_relaxed))
    , m_pause_point(other.m_pause_point.load(std::memory_order_relaxed))
    , m_pause_time(other.m_pause_time.load(std::memory_order_relaxed))
    , onTimeout(other.onTimeout)
{
    rmk::system._init();
    timer._registerTimer(this);
}

Timer& Timer::operator=(Timer&& other) noexcept {
    if (this != &other) {
        Trackable::operator=(std::move(other));
        m_limit.store(other.m_limit.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_active.store(other.m_active.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_repeat.store(other.m_repeat.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_elapsed.store(other.m_elapsed.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_paused.store(other.m_paused.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_start_point.store(other.m_start_point.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_pause_point.store(other.m_pause_point.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_pause_time.store(other.m_pause_time.load(std::memory_order_relaxed), std::memory_order_relaxed);
        onTimeout = std::move(other.onTimeout);
        timer._registerTimer(this);
    }
    return *this;
}

Timer& Timer::operator=(const Timer& other) {
    if (this != &other) {
        m_limit.store(other.m_limit.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_active.store(other.m_active.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_repeat.store(other.m_repeat.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_elapsed.store(other.m_elapsed.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_paused.store(other.m_paused.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_start_point.store(other.m_start_point.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_pause_point.store(other.m_pause_point.load(std::memory_order_relaxed), std::memory_order_relaxed);
        m_pause_time.store(other.m_pause_time.load(std::memory_order_relaxed), std::memory_order_relaxed);
        onTimeout = other.onTimeout;
        timer._registerTimer(this);
    }
    return *this;
}

fmax Timer::limit(void) const noexcept {
    return m_limit.load(std::memory_order_relaxed);
}

void Timer::limit(fmax l) noexcept {
    m_limit.store(std::max<fmax>(0, l), std::memory_order_relaxed);
}

void Timer::limit(time::Second l) noexcept {
    m_limit.store(std::max<fmax>(0, l.count()), std::memory_order_relaxed);
}

void Timer::start(void) noexcept {
    std::lock_guard lock(timer.m_mtx);
    m_start_point  .store(delta.clock(), std::memory_order_relaxed);
    m_pause_time   .store(0.0          , std::memory_order_relaxed);
    m_paused       .store(false        , std::memory_order_relaxed);
    m_elapsed      .store(false        , std::memory_order_relaxed);
    m_active       .store(true         , std::memory_order_release);
}

void Timer::stop(void) noexcept {
    std::lock_guard lock(timer.m_mtx);
    m_active.store(false, std::memory_order_relaxed);
    m_paused.store(false, std::memory_order_relaxed);
    m_elapsed.store(false, std::memory_order_relaxed);
}

void Timer::pause(void) noexcept {
    std::lock_guard lock(timer.m_mtx);
    if (!m_active.exchange(false, std::memory_order_relaxed)) return;
    m_pause_point.store(delta.clock(), std::memory_order_relaxed);
    m_paused.store(true, std::memory_order_relaxed);
}

void Timer::resume(void) noexcept {
    std::lock_guard lock(timer.m_mtx);
    if (!m_paused.exchange(false, std::memory_order_relaxed)) return;
    m_pause_time.fetch_add(
        delta.clock() - m_pause_point.load(std::memory_order_relaxed),
        std::memory_order_relaxed
    );
    m_active.store(true, std::memory_order_release);
}

bool Timer::repeat(void) const noexcept {
    return m_repeat.load(std::memory_order_relaxed);
}

void Timer::repeat(bool stat) noexcept {
    m_repeat.store(stat, std::memory_order_relaxed);
}

bool Timer::active(void) const noexcept {
    return m_active.load(std::memory_order_relaxed);
}

bool Timer::elapsed(void) const noexcept {
    return m_elapsed.load(std::memory_order_acquire);
}

fmax Timer::elapsedTime(void) const noexcept {
    const fmax start  = m_start_point.load(std::memory_order_relaxed);
    const fmax paused = m_pause_time.load(std::memory_order_relaxed);

    if (m_paused.load(std::memory_order_relaxed)) return m_pause_point.load(std::memory_order_relaxed) - start - paused;
    if (m_active.load(std::memory_order_acquire) || m_elapsed.load(std::memory_order_acquire))
        return delta.clock() - start - paused;
    return 0.0;
}

void Timer::_evaluate(void) noexcept {
    if (!m_active.load(std::memory_order_acquire)) return;

    const fmax start  = m_start_point.load(std::memory_order_relaxed);
    const fmax paused = m_pause_time.load(std::memory_order_relaxed);
    const fmax limit  = m_limit.load(std::memory_order_relaxed);
    const fmax spent  = delta.clock() - start - paused;

    const bool fired = spent >= limit;
    m_elapsed.store(fired, std::memory_order_release);
    if (!fired) return;

    if (m_repeat.load(std::memory_order_relaxed)) {
        const bool late = spent >= 2 * limit;
        m_start_point.store(late ? delta.clock() : start + paused + limit, std::memory_order_relaxed);
        m_pause_time.store(0.0, std::memory_order_relaxed);
    } else {
        m_active.store(false, std::memory_order_relaxed);
    }

    onTimeout._evaluate();
}

Timer::~Timer(void) {
    timer._unregisterTimer(this);
    rmk::system._quit();
}

TimerManager::TimerManager(void) {
    m_timers.reserve(RESERVED_TIMER);
    m_routine.load(_timerCounter);
}

void TimerManager::_registerTimer(Timer * t) noexcept {
    std::lock_guard<std::mutex> lock(m_mtx);
    auto& vec = m_timers;
    auto it   = std::find(vec.begin(), vec.end(), t->tracker());
    if(it == m_timers.end()) m_timers.push_back(t->tracker());
}

void TimerManager::_unregisterTimer(Timer * t) noexcept {
    std::lock_guard<std::mutex> lock(m_mtx);
    auto& vec = m_timers;
    auto it   = std::find(vec.begin(), vec.end(), t->tracker());
    if(it != vec.end()) vec.erase(it);
}

TimerManager& TimerManager::getInstance(void) noexcept {
    static TimerManager instance;
    return instance;
}

TimerManager::~TimerManager(void) {
    m_running.store(false, std::memory_order_relaxed);
    m_routine.stop();
}

} // namespace rmk