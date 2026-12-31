#ifndef REMAKE2D_SIGNAL_
#define REMAKE2D_SIGNAL_

#include <remake2d/lock.hpp>
#include <remake2d/error.hpp>
#include <remake2d/tracker.hpp>
#include <remake2d/croutine.hpp>
#include <remake2d/config/sdl.hpp>
#include <remake2d/config/forward.hpp>
#include <remake2d/private/ivector.hpp>

#include <tuple>
#include <mutex>
#include <vector>
#include <atomic>
#include <memory>
#include <variant>
#include <utility>
#include <algorithm>
#include <functional>
#include <initializer_list>


namespace rmk {

SDL_GameController * _getOpenController(i32) noexcept;

namespace signal {

enum class edgemode : u8 {
    level,
    rising,
    falling,
    both
};

enum class priority : u8 {
    low,      // for basic functions
    medium,   // for functions called once
    hight     // for prioritary functions
};

} // namespace signal

class SignalManager;
struct _LuaBinding;

class SignalBase : public Trackable {

protected:
    virtual void _dispatch(void)     = 0;    // emits the pending event       (main thread)
    virtual void _poll(void)         = 0;    // evaluates the bound condition (engine croutine)
    virtual void _refreshState(void) = 0;

protected:
    // Expires every tracker on this signal. Waits for an evaluation / dispatch in progress on another thread ;
    // when called from a slot running on THIS thread it goes through (recursive lock) : no deadlock.
    void _expire(void) noexcept;

    // Held while the engine runs a signal : protects what the engine reads (condition, default arguments).
    std::unique_lock<std::recursive_mutex> _runLock(void) const;

protected:
    skip_FiveRule(SignalBase);

private:
    friend class SignalManager;
    friend class DeltaThreadConnector;
    template<typename...> friend class Croutine;
};

class SignalManager {

private:
    using TrackerList = std::vector<Tracker<SignalBase>>;
    using ListPtr     = std::shared_ptr<const TrackerList>;

private:
    // Immutable lists (copy on write) : a round iterates on a snapshot, without holding m_list_mtx.
    ListPtr              m_user_list     = std::make_shared<const TrackerList>();
    ListPtr              m_dispatch_list = std::make_shared<const TrackerList>();
    mutable std::mutex   m_list_mtx;

    std::recursive_mutex m_run_mtx;

    _EngineCroutine      m_routine_user;
    std::atomic<bool>    m_started_user{false};

private:
    SignalManager(void);
    Task _runUser(void);

    void _purge(ListPtr&);
    void _add(ListPtr&, SignalBase&);
    void _runAll(ListPtr&, void (SignalBase::*)(void));

public:
    void dispatch(void);
    static SignalManager& getInstance(void);

    void registerUser(SignalBase&);
    void registerDispatchOnly(SignalBase&);

public:
    friend class SignalBase;
    friend class DeltaThreadConnector;
};

inline SignalManager& signalManager = SignalManager::getInstance();

template<typename... Args>
class Signal : public SignalBase {

public:
    using FunctionPointer = void (*) (Args...);
    using Function        = std::function<void(Args...)>;
    using Condition       = std::function<bool(void)>;

public:
    struct Slot {
        std::variant<FunctionPointer, Function> m_data;
        signal::priority                        m_priority{signal::priority::low};
        bool                                    m_internal{false};
    };

protected:
    Condition                            m_condition;
    std::vector<Slot>                    m_functions;      // always sorted : hight, then medium, then low (insertion order inside each group)
    std::function<std::tuple<Args...>()> m_default_args;
    std::atomic<bool>                    m_active{false};
    std::atomic<bool>                    m_needs_emit{false};
    std::vector<std::tuple<Args...>>     m_pending;
    std::atomic<bool>                    m_previous_cond{false};
    signal::edgemode                     m_edge_mode{signal::edgemode::level};
    mutable std::mutex                   m_pending_mtx;

    bool                                 m_keep_latest{true};
    bool                                 m_main_poll{false};
    bool                                 m_user_registered{false};
    bool                                 m_dispatch_registered{false};

public:
    Signal(void) = default;

public:
    Signal(const Signal&);
    Signal(Signal&&) noexcept;
    Signal& operator=(const Signal&);
    Signal& operator=(Signal&&) noexcept;

public:
    void join(Function);
    void joinOnce(Function);
    void joinPriority(Function);

    void connect(FunctionPointer);
    void connectOnce(FunctionPointer);
    void connectPriority(FunctionPointer);

    void disconnect(FunctionPointer);
    void enablePriority(FunctionPointer);
    void disablePriority(FunctionPointer);

public:
    void emit(Args...);

public:
    void bind(Condition, Args...);
    void bindRising(Condition, Args...);
    void bindFalling(Condition, Args...);
    void bindChange(Condition, Args...);

public:
    void stop(void);
    void start(void);
    void  reserve(usize);
    usize count(void) const;

protected:
    void _dispatch(void) override;
    void _poll(void) override;
    virtual void _evaluate(Args...);
    virtual void _refreshState(void) override;

    void _insert(Slot&&);
    void _joinInternal(Function);
    void _bind(Condition, signal::edgemode, Args...);
    void _bindMain(Condition, signal::edgemode, Args...);
    void _setCondition(Condition, signal::edgemode, bool, Args...);
    void _check(void);
    void _push(std::tuple<Args...>&&);
    void _retarget(FunctionPointer, signal::priority, signal::priority);

private:
    friend class SignalManager;
    friend class DeltaThreadConnector;
    friend class Camera;
    friend struct _LuaBinding;
    template<typename...> friend class Croutine;

public:
    virtual ~Signal(void);
};

} // namespace rmk

#include <remake2d/private/esignal.hpp>
#include <remake2d/template/signal.tpp>

#endif