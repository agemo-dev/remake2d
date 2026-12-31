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
    if (!m_started) return 0.0;

    const t_point end = m_stopped ? m_end_point
                      : m_paused  ? m_pause_point
                      : std::chrono::steady_clock::now();

    const fmax total = static_cast<fmax>(std::chrono::duration_cast<D>(end - m_start_point).count());
    return total - static_cast<fmax>(std::chrono::duration_cast<D>(time::Millisecond(m_pause_time)).count());
}

} //namespace rmk

#endif