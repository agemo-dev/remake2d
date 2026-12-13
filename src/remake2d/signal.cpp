#include <remake2d/signal.hpp>

#include <algorithm>

namespace rmk {

void SignalBase::_expire(void) noexcept {
    std::lock_guard lock(signalManager.m_run_mtx);
    Trackable::operator=(Trackable());
}

std::unique_lock<std::recursive_mutex> SignalBase::_runLock(void) const {
    return std::unique_lock<std::recursive_mutex>(signalManager.m_run_mtx);
}

SignalManager::SignalManager(void) {
    m_routine_user.priority(croutine::priority::engine);
}

SignalManager& SignalManager::getInstance(void) {
    static SignalManager instance;
    return instance;
}

void SignalManager::_add(ListPtr& list, SignalBase& sig) {
    std::lock_guard lock(m_list_mtx);
    auto copy = std::make_shared<TrackerList>(*list);
    copy->emplace_back(sig.tracker());
    list = std::move(copy);
}

void SignalManager::_purge(ListPtr& list) {
    std::lock_guard lock(m_list_mtx);
    auto copy = std::make_shared<TrackerList>(*list);
    std::erase_if(*copy, [](const Tracker<SignalBase>& tracker) { return !tracker; });
    list = std::move(copy);
}

void SignalManager::_runAll(ListPtr& list, void (SignalBase::*step)(void)) {
    ListPtr snapshot;
    {
        std::lock_guard lock(m_list_mtx);
        snapshot = list;
    }

    bool expired = false;
    {
        std::lock_guard lock(m_run_mtx);
        for (Tracker<SignalBase> tracker : *snapshot) {
            if (SignalBase* sig = tracker.locate()) (sig->*step)();
            else expired = true;
        }
    }

    if (expired) _purge(list);
}

Task SignalManager::_runUser(void) {
    while (true) {
        _runAll(m_user_list, &SignalBase::_poll);
        rmk_pause();
    }
}

void SignalManager::dispatch(void) {
    _runAll(m_dispatch_list, &SignalBase::_dispatch);
}

void SignalManager::registerUser(SignalBase& sig) {
    _add(m_user_list, sig);

    bool expected = false;
    if (m_started_user.compare_exchange_strong(expected, true)) {
        m_routine_user.load(std::function<Task()>([this]() -> Task { return _runUser(); }));
        m_routine_user.run();
    }
}

void SignalManager::registerDispatchOnly(SignalBase& sig) {
    _add(m_dispatch_list, sig);
}

} //namespace rmk