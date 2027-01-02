#ifndef REMAKE2D_ESIGNAL_
#define REMAKE2D_ESIGNAL_

namespace rmk {

template<typename... Args>
class _EngineSignal : public Signal<Args...> {

protected:
    _EngineSignal(void) { this->m_keep_latest = false; }
    _EngineSignal(const _EngineSignal&)                = default;
    _EngineSignal(_EngineSignal&&) noexcept            = default;
    _EngineSignal& operator=(const _EngineSignal&)     = default;
    _EngineSignal& operator=(_EngineSignal&&) noexcept = default;
    using Signal<Args...>::Signal;
    using Signal<Args...>::operator=;

protected:
    void _evaluate(Args...)  override;
    void _refreshState(void) override;

public:
    virtual ~_EngineSignal(void);
};

template<typename... Args>
class _TimerSignal : public _EngineSignal<Args...> {

private:
    _TimerSignal(void) = default;
    using _EngineSignal<Args...>::_EngineSignal;
    using _EngineSignal<Args...>::operator=;

    friend class Timer;
    friend class TimerManager;
    friend class SignalManager;
    friend class DeltaThreadConnector;
    template<typename...> friend class Croutine;
};

namespace esignal {

enum class codetype : u8 {
    key,
    scan,
    button
};

} // namespace esignal

template<typename... Args>
class _EventSignal : public _EngineSignal<Args...> {

private:
    IVector<i32, 2>    m_codes{};
    esignal::codetype  m_type{esignal::codetype::key};

private:
    _EventSignal(void) = default;
    using _EngineSignal<Args...>::_EngineSignal;
    using _EngineSignal<Args...>::operator=;

public:
    bool active(void) const noexcept;

private:
    void _coalesce(void)   noexcept;
    void _setButton(i32)   noexcept;
    void _setKeycode(i32)  noexcept;
    void _setScancode(i32) noexcept;
    void _setKeycode(std::initializer_list<i32>)  noexcept;
    void _setScancode(std::initializer_list<i32>) noexcept;

    friend class EventManager;
    friend class SignalManager;
    friend class DeltaThreadConnector;
    template<typename...> friend class Croutine;
};

template<typename... Args>
class _PhysicSignal : public _EngineSignal<Args...> {

private:
    _PhysicSignal(void) = default;
    using _EngineSignal<Args...>::_EngineSignal;
    using _EngineSignal<Args...>::operator=;

private:
    friend class PhysicBody;
    friend class DynamicBody;
    friend class SignalManager;
    friend class PhysicManager;
    friend class DeltaThreadConnector;
    template<typename...> friend class Croutine;
};

} // namespace rmk

#include <remake2d/template/private/esignal.tpp>

#endif