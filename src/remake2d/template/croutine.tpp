#ifndef REMAKE2D_CROUTINE_TPP_
#define REMAKE2D_CROUTINE_TPP_

namespace rmk {

template<typename Derived>
CroutineImpl<Derived>::CroutineImpl(void) {
    Derived::_construct();
}

template<typename Derived>
void CroutineImpl<Derived>::resume(void) noexcept {
    if (!m_state || m_state->stopped.load() || !m_state->advance(_croutine_step::idle, _croutine_step::queued)) return;

    if (m_state->task.handle.done()) {
        m_state->step.store(_croutine_step::idle);
        return;
    }
    croutinePool.start();
    croutinePool.submit(_makeEntry(), m_priority);
}

template<typename Derived>
void CroutineImpl<Derived>::stop(void) noexcept {
    if (m_state) m_state->cancel();
}

template<typename Derived>
void CroutineImpl<Derived>::wait(void) noexcept {
    if (!m_state || self() == this) return;
    while (m_state->busy()) std::this_thread::yield();
}

template<typename Derived>
bool CroutineImpl<Derived>::isRunning(void) noexcept { return m_state && !m_state->stopped.load() && m_state->busy(); }

template<typename Derived>
u64 CroutineImpl<Derived>::ID(void) const noexcept { return m_coro_id; }

template<typename Derived>
u64 CroutineImpl<Derived>::majorID(void) const noexcept { return m_state ? m_state->worker.load() : 0; }

template<typename Derived>
void CroutineImpl<Derived>::priority(croutine::priority p) noexcept { m_priority = p; }

template<typename Derived>
auto CroutineImpl<Derived>::operator co_await(void) noexcept {
    struct Awaiter {
        CroutineImpl& coro;
        bool await_ready(void) noexcept {
            return !coro.m_state || coro.m_state->stopped.load(); // a finished task is refused by _parkCurrent
        }
        bool await_suspend(std::coroutine_handle<> h) noexcept { return _parkCurrent(*coro.m_state, h); }
        void await_resume(void) noexcept {}
    };
    return Awaiter{*this};
}

template<typename Derived>
CroutineImpl<Derived>::~CroutineImpl(void) {
    if (m_state) {
        stop();
        if (self() != this) {
            wait();
            m_state->release();
        }
    }
    Derived::_destruct();
}

template<typename Derived>
_CroutineEntry CroutineImpl<Derived>::_makeEntry(void) noexcept {
    return { m_state->task.handle, this, m_state, m_priority };
}

template<typename Derived>
void CroutineImpl<Derived>::_start(std::shared_ptr<void> closure, Task&& task) {
    if (m_state) {
        m_state->cancel();
        if (self() != this) {
            wait();
            m_state->release();
        }
    }
    m_state = std::make_shared<_CroutineState>(std::move(closure), std::move(task));
    m_state->step.store(_croutine_step::queued);
    croutinePool.start();
    croutinePool.submit(_makeEntry(), m_priority);
}


template<typename... Args>
void Croutine<Args...>::_construct(void) { rmk::system._init(); }

template<typename... Args>
void Croutine<Args...>::_destruct(void) { rmk::system._quit(); }

template<typename... Args>
template<typename F>
void Croutine<Args...>::load(F&& newFunc) {
    this->m_function = std::make_shared<FuncType>(std::forward<F>(newFunc));
}

template<typename... Args>
void Croutine<Args...>::run(Args... args) {
    if (!m_function || !*m_function) {
        rmk_dynamicAssert(CroutineError, error::croutine::any_function_linked);
    }
    this->_start(m_function, (*m_function)(std::forward<Args>(args)...));
}


inline void Croutine<>::_construct(void) { rmk::system._init(); }
inline void Croutine<>::_destruct(void)  { rmk::system._quit(); }

template<typename F>
void Croutine<>::load(F&& newFunc) {
    m_function = std::make_shared<FuncType>(std::forward<F>(newFunc));
}

inline void Croutine<>::run(void) {
    if (!m_function || !*m_function) {
        rmk_dynamicAssert(CroutineError, error::croutine::any_function_linked);
    }
    _start(m_function, (*m_function)());
}


template<typename F>
void _EngineCroutine::load(F&& newFunc) {
    m_function = std::make_shared<FuncType>(std::forward<F>(newFunc));
}

inline void _EngineCroutine::run(void) {
    if (!m_function || !*m_function) {
        rmk_dynamicAssert(CroutineError, error::croutine::any_function_linked);
    }
    _start(m_function, (*m_function)());
}

} // namespace rmk

#endif