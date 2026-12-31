#ifndef REMAKE2D_SIGNAL_TPP_
#define REMAKE2D_SIGNAL_TPP_

namespace rmk {

template<typename... Args>
Signal<Args...>::Signal(const Signal& other) : SignalBase(other) {
    *this = other;
}

template<typename... Args>
Signal<Args...>::Signal(Signal&& other) noexcept {
    *this = std::move(other);
}

template<typename... Args>
Signal<Args...>& Signal<Args...>::operator=(const Signal& other) {
    if (this != &other) {
        auto lock = _runLock();
        SignalBase::operator=(other);

        std::erase_if(m_functions, [](const Slot& slot) { return !slot.m_internal; });
        for (const Slot& slot : other.m_functions) {
            if (!slot.m_internal) _insert(Slot{ slot });
        }

        m_condition     = other.m_condition;
        m_default_args  = other.m_default_args;
        m_active        = other.m_active.load();
        m_previous_cond = other.m_previous_cond.load();
        m_edge_mode     = other.m_edge_mode;
        m_keep_latest   = other.m_keep_latest;
        m_main_poll     = other.m_main_poll;

        if (other.m_user_registered && !m_user_registered)         { signalManager.registerUser(*this);         m_user_registered     = true; }
        if (other.m_dispatch_registered && !m_dispatch_registered) { signalManager.registerDispatchOnly(*this); m_dispatch_registered = true; }
    }
    return *this;
}

template<typename... Args>
Signal<Args...>& Signal<Args...>::operator=(Signal&& other) noexcept {
    if (this != &other) {
        auto lock = _runLock();
        SignalBase::operator=(std::move(other));   // releases OUR slot, takes the one of `other` (its trackers now point here)
        m_condition     = std::move(other.m_condition);
        m_functions     = std::move(other.m_functions);
        m_default_args  = std::move(other.m_default_args);
        m_active        = other.m_active.load();
        m_needs_emit    = other.m_needs_emit.load();
        m_previous_cond = other.m_previous_cond.load();
        m_edge_mode     = other.m_edge_mode;
        m_keep_latest   = other.m_keep_latest;
        m_main_poll     = other.m_main_poll;
        {
            std::lock_guard pending(other.m_pending_mtx);
            m_pending = std::move(other.m_pending);
        }
        m_user_registered     = std::exchange(other.m_user_registered, false);
        m_dispatch_registered = std::exchange(other.m_dispatch_registered, false);
    }
    return *this;
}

template<typename... Args>
void Signal<Args...>::_refreshState(void) {
    bool ready = m_condition != nullptr && !m_functions.empty();
    m_active.store(ready, std::memory_order_relaxed);
}

template<typename... Args>
void Signal<Args...>::_insert(Slot&& slot) {
    auto pos = std::find_if(m_functions.begin(), m_functions.end(), [&slot](const Slot& s) {
        return s.m_priority < slot.m_priority;
    });
    m_functions.insert(pos, std::move(slot));
}

template<typename... Args>
void Signal<Args...>::join(Function func) {
    if (!func) rmk_dynamicAssert(rmk::SignalError, error::signal::invalid_slot);
    _insert(Slot{ std::move(func), signal::priority::low });
    _refreshState();
}

template<typename... Args>
void Signal<Args...>::joinOnce(Function func) {
    if (!func) rmk_dynamicAssert(rmk::SignalError, error::signal::invalid_slot);
    _insert(Slot{ std::move(func), signal::priority::medium });
    _refreshState();
}

template<typename... Args>
void Signal<Args...>::joinPriority(Function func) {
    if (!func) rmk_dynamicAssert(rmk::SignalError, error::signal::invalid_slot);
    _insert(Slot{ std::move(func), signal::priority::hight });
    _refreshState();
}

template<typename... Args>
void Signal<Args...>::connect(FunctionPointer func) {
    if (!func) rmk_dynamicAssert(rmk::SignalError, error::signal::invalid_slot);
    _insert(Slot{ func, signal::priority::low });
    _refreshState();
}

template<typename... Args>
void Signal<Args...>::connectOnce(FunctionPointer func) {
    if (!func) rmk_dynamicAssert(rmk::SignalError, error::signal::invalid_slot);
    _insert(Slot{ func, signal::priority::medium });
    _refreshState();
}

template<typename... Args>
void Signal<Args...>::connectPriority(FunctionPointer func) {
    if (!func) rmk_dynamicAssert(rmk::SignalError, error::signal::invalid_slot);
    _insert(Slot{ func, signal::priority::hight });
    _refreshState();
}

// removes the first slot holding this function, whatever its priority
template<typename... Args>
void Signal<Args...>::disconnect(FunctionPointer func) {
    auto it = std::find_if(m_functions.begin(), m_functions.end(), [func](const Slot& slot) {
        auto* ptr = std::get_if<FunctionPointer>(&slot.m_data);
        return ptr && *ptr == func;
    });

    if (it == m_functions.end()) rmk_dynamicAssert(rmk::SignalError, error::signal::function_nonexistent);

    m_functions.erase(it);
    _refreshState();
}

template<typename... Args>
void Signal<Args...>::_retarget(FunctionPointer func, signal::priority from, signal::priority to) {
    auto it = std::find_if(m_functions.begin(), m_functions.end(), [func, from](const Slot& slot) {
        auto* ptr = std::get_if<FunctionPointer>(&slot.m_data);
        return ptr && *ptr == func && slot.m_priority == from;
    });

    if (it == m_functions.end()) rmk_dynamicAssert(rmk::SignalError, error::signal::function_nonexistent);

    Slot slot = std::move(*it);
    m_functions.erase(it);
    slot.m_priority = to;
    _insert(std::move(slot));
}

template<typename... Args>
void Signal<Args...>::enablePriority(FunctionPointer func) {
    _retarget(func, signal::priority::low, signal::priority::hight);
}

template<typename... Args>
void Signal<Args...>::disablePriority(FunctionPointer func) {
    _retarget(func, signal::priority::hight, signal::priority::low);
}

template<typename... Args>
void Signal<Args...>::emit(Args... args) {
    // Work on a snapshot : a slot is free to join, disconnect or even destroy this signal while it runs.
    // Nothing of `this` is touched after the first slot has been called.
    std::vector<Slot> snapshot = m_functions;

    // one-shot slots are consumed BEFORE being called : they cannot fire twice
    bool consumed = std::erase_if(m_functions, [](const Slot& slot) {
        return slot.m_priority == signal::priority::medium;
    }) != 0;

    if (consumed) _refreshState();

    for (const Slot& slot : snapshot) {
        if (auto* fp = std::get_if<FunctionPointer>(&slot.m_data)) (*fp)(args...);
        else std::get<Function>(slot.m_data)(args...);
    }
}

template<typename... Args>
void Signal<Args...>::_joinInternal(Function func) {
    auto pos = std::find_if(m_functions.begin(), m_functions.end(), [](const Slot& slot) { return !slot.m_internal; });
    m_functions.insert(pos, Slot{ std::move(func), signal::priority::hight, true });
    _refreshState();
}

template<typename... Args>
void Signal<Args...>::_setCondition(Condition cond, signal::edgemode mode, bool onMain, Args... defaultArgs) {
    // the engine may be evaluating the previous condition right now (recursive : binding from inside it is fine)
    auto lock = _runLock();

    m_condition    = std::move(cond);
    m_default_args = [defaultArgs...]() {
        return std::make_tuple(defaultArgs...);
    };
    m_edge_mode = mode;
    m_main_poll = onMain;
    m_previous_cond.store(false);
}

template<typename... Args>
void Signal<Args...>::_bind(Condition cond, signal::edgemode mode, Args... defaultArgs) {
    _setCondition(std::move(cond), mode, false, defaultArgs...);
    _refreshState();

    if (!m_user_registered)     { signalManager.registerUser(*this);         m_user_registered     = true; }
    if (!m_dispatch_registered) { signalManager.registerDispatchOnly(*this); m_dispatch_registered = true; }
}

template<typename... Args>
void Signal<Args...>::_bindMain(Condition cond, signal::edgemode mode, Args... defaultArgs) {
    _setCondition(std::move(cond), mode, true, defaultArgs...);
    _refreshState();

    if (!m_dispatch_registered) { signalManager.registerDispatchOnly(*this); m_dispatch_registered = true; }
}

template<typename... Args>
void Signal<Args...>::bind(Condition cond, Args... defaultArgs) {
    _bind(std::move(cond), signal::edgemode::level, defaultArgs...);
}

template<typename... Args>
void Signal<Args...>::bindRising(Condition cond, Args... defaultArgs) {
    _bind(std::move(cond), signal::edgemode::rising, defaultArgs...);
}

template<typename... Args>
void Signal<Args...>::bindFalling(Condition cond, Args... defaultArgs) {
    _bind(std::move(cond), signal::edgemode::falling, defaultArgs...);
}

template<typename... Args>
void Signal<Args...>::bindChange(Condition cond, Args... defaultArgs) {
    _bind(std::move(cond), signal::edgemode::both, defaultArgs...);
}

template<typename... Args>
void Signal<Args...>::start(void) {
    m_active.store(true, std::memory_order_relaxed);
}

template<typename... Args>
void Signal<Args...>::stop(void) {
    m_active.store(false, std::memory_order_relaxed);
}

template<typename... Args>
usize Signal<Args...>::count(void) const {
    return m_functions.size();
}

template<typename... Args>
void Signal<Args...>::reserve(usize size) {
    m_functions.reserve(size);
}

template<typename... Args>
void Signal<Args...>::_evaluate(Args... args) {

    if (!m_active.load()) return;

    bool cond = m_condition && m_condition();
    bool prev = m_previous_cond.load();
    bool should_emit = false;

    switch (m_edge_mode) {
        case signal::edgemode::level:   should_emit = cond; break;
        case signal::edgemode::rising:  should_emit = cond && !prev; break;
        case signal::edgemode::falling: should_emit = !cond && prev; break;
        case signal::edgemode::both:    should_emit = cond != prev; break;
    }
    if (should_emit) _push(std::make_tuple(args...));
    m_previous_cond.store(cond);
}

template<typename... Args>
void Signal<Args...>::_push(std::tuple<Args...>&& args) {
    std::lock_guard lock(m_pending_mtx);
    if (m_keep_latest && !m_pending.empty()) m_pending.back() = std::move(args);
    else                                     m_pending.push_back(std::move(args));
    m_needs_emit.store(true);
}

template<typename... Args>
void Signal<Args...>::_dispatch(void) {
    if (m_main_poll) _check();
    if (!m_needs_emit.load()) return;

    std::vector<std::tuple<Args...>> batch;
    {
        std::lock_guard lock(m_pending_mtx);
        batch.swap(m_pending);
        m_needs_emit.store(false);
    }

    auto alive = this->tracker();
    for (auto& args : batch) {
        // a slot may have destroyed or moved this signal since the previous event
        Signal* sig = alive.template locate<Signal>();
        if (!sig) return;
        std::apply([sig](auto&... a) { sig->emit(a...); }, args);
    }
}

template<typename... Args>
void Signal<Args...>::_poll(void) {
    if (!m_main_poll) _check();
}

template<typename... Args>
void Signal<Args...>::_check(void) {
    std::apply([this](auto&&... args) {
        // qualified : engine signals override _evaluate and would skip the condition
        Signal::_evaluate(std::forward<decltype(args)>(args)...);
    }, m_default_args());
}

template<typename... Args>
Signal<Args...>::~Signal(void) {
    _expire();
}

} // namespace rmk

#endif