#ifndef REMAKE2D_ESIGNAL_TPP_
#define REMAKE2D_ESIGNAL_TPP_

namespace rmk {

template<typename... Args>
void _EngineSignal<Args...>::_evaluate(Args... args) {
    if (!this->m_active.load()) return;
    this->_push(std::make_tuple(args...));
}

template<typename... Args>
void _EngineSignal<Args...>::_refreshState(void) {
    bool ready = !this->m_functions.empty();
    this->m_active.store(ready);
    if (ready && !this->m_dispatch_registered) {
        signalManager.registerDispatchOnly(*this);
        this->m_dispatch_registered = true;
    }
}

template<typename... Args>
_EngineSignal<Args...>::~_EngineSignal(void) {
    this->_expire();
}

template<typename... Args>
void _EventSignal<Args...>::_setScancode(i32 sc) noexcept {
    m_codes.push(sc);
    m_type  = esignal::codetype::scan;
}

template<typename... Args>
void _EventSignal<Args...>::_setScancode(std::initializer_list<i32> list) noexcept {
    for (auto sc : list) m_codes.push(sc);
    m_type  = esignal::codetype::scan;
}

template<typename... Args>
void _EventSignal<Args...>::_setKeycode(std::initializer_list<i32> list) noexcept {
    for (auto kc : list) m_codes.push(kc);
    m_type  = esignal::codetype::key;
}

template<typename... Args>
void _EventSignal<Args...>::_setKeycode(i32 key) noexcept {
    m_codes.push(key);
    m_type  = esignal::codetype::key;
}

template<typename... Args>
void _EventSignal<Args...>::_coalesce(void) noexcept {
    this->m_keep_latest = true;
}

template<typename... Args>
void _EventSignal<Args...>::_setButton(i32 b) noexcept {
    m_codes.push(b);
    m_type  = esignal::codetype::button;
}

template<typename... Args>
bool _EventSignal<Args...>::active(void) const noexcept {

    switch (m_type) {

    case esignal::codetype::key:
        for (i32 key : m_codes) if (sdl.keyPressed(sdl.scancodeFromKey(key))) return true;
        break;

    case esignal::codetype::scan:
        for (i32 scan : m_codes) if (sdl.keyPressed(scan)) return true;
        break;

    case esignal::codetype::button:
        for (i32 i = 0; i < sdl.numJoysticks(); i++) {
            i32 id = sdl.joystickInstanceId(i);
            SDL_GameController * ctrl = _getOpenController(id);
            for (i32 button : m_codes) {
                if (ctrl && sdl.controllerButtonPressed(ctrl, button)) {
                    return true;
                }
            }
        }
        break;

    default:
        return false;
        break;
    }

    return false;

}

} // namespace rmk
#endif