#ifndef REMAKE2D_TIME_TPP_
#define REMAKE2D_TIME_TPP_

namespace rmk {

template <typename D> fmax ClockBase::count(void) const noexcept {
    auto duration = std::chrono::duration_cast<D>(
        m_end_point - m_start_point
    );
    return duration.count();
}

template <typename D> fmax Chronometer::elapsedTime(void) noexcept {
    if (m_paused && !m_resumed)  _resume();
    if (m_started && !m_stopped) _stop();

    auto duration = std::chrono::duration_cast<D>(
        m_end_point - m_start_point
    );
    fmax c = static_cast<fmax>(duration.count());
    fmax pause = std::chrono::duration_cast<D>(time::Millisecond(m_pause_time)).count();

    c -= pause;
    return c;
}

} //namespace rmk

#endif