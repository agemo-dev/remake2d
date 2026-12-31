#include <remake2d/croutine.hpp>

namespace rmk {

thread_local std::vector<CroutineBase*> _self_stack;
thread_local const _CroutineEntry*      _current_entry{nullptr};
thread_local bool                       _parked{false};

CroutineBase* self(void) noexcept {
    return _self_stack.empty() ? nullptr : _self_stack.back();
}

bool _parkCurrent(_CroutineState& awaited, std::coroutine_handle<> h) noexcept {
    const _CroutineEntry* current = _current_entry;

    // inside a nested Task, `h` isn't the frame the worker resumed : parking it could leave a dangling frame
    if (!current || current->handle.address() != h.address() || current->state.get() == &awaited) return false;

    std::lock_guard lock(awaited.mtx);
    if (awaited.finished) return false;
    if (current->state && !current->state->advance(_croutine_step::running, _croutine_step::awaiting)) return false;

    awaited.waiters.push_back(*current);
    _parked = true;
    return true;
}

void _CroutineState::finish(void) noexcept {
    std::vector<_CroutineEntry> released;
    {
        std::lock_guard lock(mtx);
        finished = true;
        released.swap(waiters);
    }

    for (_CroutineEntry& entry : released) {
        if (entry.state && !entry.state->advance(_croutine_step::awaiting, _croutine_step::queued)) continue;
        croutinePool.submit(entry, entry.priority);
    }
}

void _CroutineState::cancel(void) noexcept {
    stopped.store(true);
    if (!advance(_croutine_step::queued, _croutine_step::idle)) advance(_croutine_step::awaiting, _croutine_step::idle);
    finish();
}

void _CroutineState::release(void) noexcept {
    if (task.handle) {
        task.handle.destroy();
        task.handle = {};
    }
    closure.reset();
}

Task Task::promise_type::get_return_object(void) noexcept {
    return Task{std::coroutine_handle<Task::promise_type>::from_promise(*this)};
}
std::suspend_always Task::promise_type::initial_suspend(void) noexcept { return {}; }
std::suspend_always Task::promise_type::final_suspend(void)   noexcept { return {}; }
void Task::promise_type::return_void(void) noexcept {}
void Task::promise_type::unhandled_exception(void) { std::terminate(); }
std::suspend_always Task::promise_type::yield_value(_pause_t) noexcept { return {}; }

Task::Task(std::coroutine_handle<Task::promise_type> h) noexcept : handle(h) {}
Task::Task(Task&& o) noexcept : handle(std::exchange(o.handle, {})) {}
Task::~Task(void) { if (handle) handle.destroy(); }

bool Task::await_ready(void) const noexcept {
    // initial_suspend() is suspend_always, so nothing has run yet:
    // never ready on a freshly returned Task. Also treat an empty/
    // finished handle as ready so co_await on it is a no-op instead
    // of resuming a done coroutine.
    return !handle || handle.done();
}

bool Task::await_suspend(std::coroutine_handle<>) noexcept {
    // One step per resume: run the inner Task until it either hits
    // its next suspend point (rmk_pause()/co_yield, or a co_await
    // inside it) or finishes. We do NOT loop to completion . A Task
    // is not required to ever finish (e.g. a while(running) loop
    // driven one tick at a time), so looping here would block
    // forever on exactly that kind of Task. Either way we return
    // false so the awaiting coroutine resumes immediately after this
    // one step, rather than parking on a continuation.
    handle.resume();
    return false;
}

void Task::await_resume(void) const noexcept {}

ThreadWorker::ThreadWorker(void) {
    m_thread = std::jthread([this](std::stop_token token) {
        _loop(token);
    });
}

ThreadWorker::~ThreadWorker(void) {
    {
        std::lock_guard lock(m_mtx);
        m_running = false;
    }
    m_thread.request_stop();
    m_cv.notify_all();
}

void ThreadWorker::submit(_CroutineEntry entry) {
    std::lock_guard lock(m_mtx);
    m_queue.push(std::move(entry));
    m_count.fetch_add(1);
    m_cv.notify_one();
}

void ThreadWorker::stop(void) {
    {
        std::lock_guard lock(m_mtx);
        m_running = false;
    }
    m_cv.notify_all();
    if (m_thread.joinable()) m_thread.join();

    std::queue<_CroutineEntry> dropped;
    {
        std::lock_guard lock(m_mtx);
        dropped.swap(m_queue);
    }
    for (; !dropped.empty(); dropped.pop()) {
        if (auto& state = dropped.front().state) state->advance(_croutine_step::queued, _croutine_step::idle);
    }
    m_count.store(0);
}

bool ThreadWorker::idle(void) {
    std::lock_guard lock(m_mtx);
    return m_queue.empty();
}

u32 ThreadWorker::count(void) const noexcept {
    return m_count.load();
}

u64 ThreadWorker::ID(void) const noexcept {
    return m_id;
}

void ThreadWorker::_run(const _CroutineEntry& entry) {
    _CroutineState* state = entry.state.get();

    if (state && !state->advance(_croutine_step::queued, _croutine_step::running)) return;

    // `stopped` must be checked first : a stopped task may have had its frame released
    if (!(state && state->stopped.load()) && entry.handle && !entry.handle.done()) {
        if (state) state->worker.store(m_id);

        _self_stack.push_back(entry.owner);
        _current_entry = &entry;
        _parked        = false;
        entry.handle.resume();
        _current_entry = nullptr;
        _self_stack.pop_back();

        // parked on a co_await : the task now belongs to whoever completes the awaited one
        if (_parked) return;
        if (state && entry.handle.done()) state->finish();
    }

    if (state) state->step.store(_croutine_step::idle);
}

void ThreadWorker::_loop(std::stop_token token) {
    while (!token.stop_requested()) {
        _CroutineEntry entry{};
        {
            std::unique_lock lock(m_mtx);
            const bool ready = m_cv.wait(lock, token, [this] {
                return !m_queue.empty() || !m_running;
            });
            if (!ready || !m_running || m_queue.empty()) return;
            entry = std::move(m_queue.front());
            m_queue.pop();
        }

        _run(entry);
        m_count.fetch_sub(1);
    }
}


CroutinePool& CroutinePool::getInstance(void) {
    static CroutinePool instance;
    return instance;
}

void CroutinePool::start(void) {
    if (m_is_init.load()) return;

    std::lock_guard lock(m_mtx);
    if (m_is_init.load()) return;

    m_engine   = std::make_unique<ThreadWorker>();
    m_heavy    = std::make_unique<ThreadWorker>();
    m_max_user = std::max(1u, (u32)std::thread::hardware_concurrency());

    u32 initial = std::max(1u, m_max_user / 4u);
    for (u32 i = 0; i < initial; i++) {
        m_user.emplace_back(std::make_unique<ThreadWorker>());
    }

    m_is_init.store(true);
}

void CroutinePool::submit(_CroutineEntry entry, croutine::priority p) {
    std::lock_guard lock(m_mtx);

    if (!m_is_init.load()) {
        if (entry.state) entry.state->advance(_croutine_step::queued, _croutine_step::idle);
        return;
    }

    switch (p) {
        case croutine::priority::engine: m_engine->submit(std::move(entry)); break;
        case croutine::priority::heavy:  m_heavy->submit(std::move(entry));  break;
        case croutine::priority::user:   _submitUser(std::move(entry));      break;
    }
}

void CroutinePool::submitHandle(std::coroutine_handle<> h, CroutineBase* owner) {
    submit({ h, owner, nullptr, owner->m_priority }, owner->m_priority);
}

void CroutinePool::_submitUser(_CroutineEntry entry) {
    ThreadWorker* best = nullptr;
    for (auto& w : m_user) {
        if (w->count() < CROUTINE_PER_THREAD) {
            if (!best || w->count() < best->count())
                best = w.get();
        }
    }

    if (!best && m_user.size() < m_max_user) {
        m_user.emplace_back(std::make_unique<ThreadWorker>());
        best = m_user.back().get();
    }

    if (!best) {
        best = m_user[0].get();
        for (auto& w : m_user)
            if (w->count() < best->count())
                best = w.get();
    }

    best->submit(std::move(entry));
}

void CroutinePool::stopAll(void) {
    std::unique_ptr<ThreadWorker>              engine;
    std::unique_ptr<ThreadWorker>              heavy;
    std::vector<std::unique_ptr<ThreadWorker>> user;
    {
        std::lock_guard lock(m_mtx);
        m_is_init.store(false);
        engine = std::move(m_engine);
        heavy  = std::move(m_heavy);
        user.swap(m_user);
    }

    // joined outside the lock : a step still running may submit a continuation
    if (engine) engine->stop();
    if (heavy)  heavy->stop();
    for (auto& w : user) {
        if (w) w->stop();
    }
}

} // namespace remake2d
