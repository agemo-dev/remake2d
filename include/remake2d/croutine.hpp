#ifndef REMAKE2D_CROUTINE_
#define REMAKE2D_CROUTINE_

#include <remake2d/numeric.hpp>
#include <remake2d/error.hpp>
#include <remake2d/lock.hpp>
#include <remake2d/system.hpp>

#include <condition_variable>
#include <functional>
#include <coroutine>
#include <algorithm>
#include <concepts>
#include <atomic>
#include <utility>
#include <memory>
#include <thread>
#include <mutex>
#include <vector>
#include <queue>

#define rmk_pause()     co_yield rmk::_pause_t{}
#define rmk_await(coro) co_await (coro)

namespace rmk {

inline std::atomic<u64> _thread_id_counter{0};
inline std::atomic<u64> _croutine_id_counter{0};

constexpr u32 CROUTINE_PER_THREAD = 15;

namespace croutine {
enum class priority : u8 {
    engine,
    heavy,
    user
};
} // namespace croutine

struct _pause_t {};

class CroutinePool;
class CroutineBase;

struct Task {

public:
    struct promise_type {
        void unhandled_exception(void);
        void return_void(void)                     noexcept;
        Task get_return_object(void)               noexcept;
        std::suspend_always final_suspend(void)    noexcept;
        std::suspend_always initial_suspend(void)  noexcept;
        std::suspend_always yield_value(_pause_t)  noexcept;
    };

public:
    std::coroutine_handle<promise_type> handle;

public:
    Task(Task&&) noexcept;
    explicit Task(std::coroutine_handle<promise_type>) noexcept;

public:
    Task(const Task&)            = delete;
    Task& operator=(const Task&) = delete;

public:
    bool await_ready(void)                          const noexcept;
    void await_resume(void)                         const noexcept;
    bool await_suspend(std::coroutine_handle<>)           noexcept;

public:
    ~Task(void);
};

struct _CroutineState;

struct _CroutineEntry {
    std::coroutine_handle<>         handle{};
    CroutineBase*                   owner{nullptr};
    std::shared_ptr<_CroutineState> state{};
    croutine::priority              priority{croutine::priority::user};
};

enum class _croutine_step : u8 { idle, queued, running, awaiting };

// Shared by a Croutine and the workers so neither one can free it under the other's feet.
// `step` says who owns the coroutine frame : only whoever moved it to `running` may resume it.
struct _CroutineState {
    // declared before `task` so it is destroyed after it : the frame refers to the lambda captures
    std::shared_ptr<void>       closure;
    Task                        task;
    std::atomic<_croutine_step> step{_croutine_step::idle};
    std::atomic<bool>           stopped{false};
    std::atomic<u64>            worker{0};
    std::mutex                  mtx;
    bool                        finished{false};
    std::vector<_CroutineEntry> waiters;

    _CroutineState(std::shared_ptr<void> fn, Task&& t) noexcept : closure(std::move(fn)), task(std::move(t)) {}

    bool advance(_croutine_step from, _croutine_step to) noexcept { return step.compare_exchange_strong(from, to); }
    bool busy(void) const noexcept {
        const _croutine_step s = step.load();
        return s == _croutine_step::queued || s == _croutine_step::running;
    }

    void finish(void)  noexcept;
    void cancel(void)  noexcept;
    void release(void) noexcept;
};

class CroutineBase {
public:
    croutine::priority      m_priority{croutine::priority::user};
    virtual void resume(void)        noexcept = 0;
    virtual void stop(void)          noexcept = 0;
    virtual void wait(void)          noexcept = 0;
    virtual bool isRunning(void)     noexcept = 0;
    virtual u64  ID(void)      const noexcept = 0;
    virtual u64  majorID(void) const noexcept = 0;

public:
    virtual ~CroutineBase(void) = default;
};

bool _parkCurrent(_CroutineState&, std::coroutine_handle<>) noexcept;

CroutineBase* self(void) noexcept;

class ThreadWorker {

private:
	// m_thread must remain the last member declared here.
	// Members are destroyed in the reverse order of their declaration:
	// by placing it last, it is destroyed first, which guarantees
	// that the thread is stopped/joined before m_mtx/m_cv/m_queue are destroyed.
    std::queue<_CroutineEntry>   m_queue;
    std::mutex                   m_mtx;
    std::condition_variable_any  m_cv;
    bool                         m_running{true};
    u64                          m_id{_thread_id_counter += 1};
    std::atomic<u32>             m_count{0};
    std::jthread                 m_thread;

public:
    ThreadWorker(void);
    ThreadWorker(const ThreadWorker&)            = delete;
    ThreadWorker& operator=(const ThreadWorker&) = delete;

    void submit(_CroutineEntry);
    void stop(void);
    bool idle(void);
    u32  count(void) const noexcept;
    u64  ID(void)    const noexcept;

private:
    void _loop(std::stop_token);
    void _run(const _CroutineEntry&);

public:
    ~ThreadWorker(void);
};

class CroutinePool {
private:
    mutable std::mutex m_mtx;
    std::atomic<bool>  m_is_init{false};
    u32                m_max_user;

private:
    std::unique_ptr<ThreadWorker>              m_engine;
    std::unique_ptr<ThreadWorker>              m_heavy;
    std::vector<std::unique_ptr<ThreadWorker>> m_user;

private:
    CroutinePool(void)							 = default;
    CroutinePool(const CroutinePool&)            = delete;
    CroutinePool& operator=(const CroutinePool&) = delete;

public:
    static CroutinePool& getInstance(void);

public:
	void start(void);
	void stopAll(void);
    void submit(_CroutineEntry, croutine::priority);
    void submitHandle(std::coroutine_handle<>, CroutineBase*);

private:
    void _submitUser(_CroutineEntry);
};

inline CroutinePool& croutinePool = CroutinePool::getInstance();

template<typename Derived>
class CroutineImpl : public CroutineBase {
protected:
    std::shared_ptr<_CroutineState> m_state{};
    u64                             m_coro_id{_croutine_id_counter += 1};

public:
    CroutineImpl(void);

    void stop(void)          noexcept override;
    void wait(void)          noexcept override;
    void resume(void)        noexcept override;
    bool isRunning(void)     noexcept override;
    u64  ID(void)      const noexcept override;
    u64  majorID(void) const noexcept override;

    void priority(croutine::priority) noexcept;

    auto operator co_await(void) noexcept;

    ~CroutineImpl(void);

protected:
    _CroutineEntry _makeEntry(void) noexcept;
    void           _start(std::shared_ptr<void>, Task&&);
};

template<typename... Args>
class Croutine : public CroutineImpl<Croutine<Args...>> {
    friend class CroutineImpl<Croutine<Args...>>;

private:
    using FuncType = std::function<Task(Args...)>;
    std::shared_ptr<FuncType> m_function;

    static void _construct(void);
    static void _destruct(void);

public:
    Croutine(void) = default;

    template<typename F>
    explicit Croutine(F&& function) : m_function(std::make_shared<FuncType>(std::forward<F>(function))) {}

    Croutine(const Croutine&)            = delete;
    Croutine& operator=(const Croutine&) = delete;
    Croutine(Croutine&&)                 = delete;
    Croutine& operator=(Croutine&&)      = delete;

    void run(Args...);
    template<typename F> void load(F&&);
};

template<>
class Croutine<> : public CroutineImpl<Croutine<>> {
    friend class CroutineImpl<Croutine<>>;

private:
    using FuncType = std::function<Task(void)>;
    std::shared_ptr<FuncType> m_function;

    static void _construct(void);
    static void _destruct(void);

public:
    Croutine(void) = default;

    template<typename F>
    explicit Croutine(F&& function) : m_function(std::make_shared<FuncType>(std::forward<F>(function))) {}

    Croutine(const Croutine&)            = delete;
    Croutine& operator=(const Croutine&) = delete;
    Croutine(Croutine&&)                 = delete;
    Croutine& operator=(Croutine&&)      = delete;

    void run(void);
    template<typename F> void load(F&&);
};

// _EngineCroutine is structurally identical to Croutine<>, for the engine's
// own internal use . The difference is _construct()/_destruct() are no-ops:
// engine-owned coroutines live inside global singletons that are never
// destroyed before late static destruction, so if they counted toward
// System's reference count the same way user coroutines do, System::quit() would
// never trigger early (via the last user resource going out of scope) it would
// always be deferred to late static destruction, which is exactly the unsafe timing
// this reference-counting mechanism exists to avoid.
class _EngineCroutine : public CroutineImpl<_EngineCroutine> {
    friend class CroutineImpl<_EngineCroutine>;

private:
    using FuncType = std::function<Task(void)>;
    std::shared_ptr<FuncType> m_function;

    static void _construct(void) {}
    static void _destruct(void)  {}

public:
    _EngineCroutine(void) = default;

    template<typename F>
    explicit _EngineCroutine(F&& function) : m_function(std::make_shared<FuncType>(std::forward<F>(function))) {}

    _EngineCroutine(const _EngineCroutine&)            = delete;
    _EngineCroutine& operator=(const _EngineCroutine&) = delete;
    _EngineCroutine(_EngineCroutine&&)                 = delete;
    _EngineCroutine& operator=(_EngineCroutine&&)      = delete;

    void run(void);
    template<typename F> void load(F&&);
};

} // namespace rmk

#include <remake2d/template/croutine.tpp>

#endif