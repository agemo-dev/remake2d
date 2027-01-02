#include <remake2d/loop.hpp>
#include <remake2d/time.hpp>
#include <remake2d/color.hpp>
#include <remake2d/event.hpp>
#include <remake2d/window.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/parallax.hpp>
#include <remake2d/config/config.hpp>

#include <algorithm>
#include <functional>

namespace rmk {

void MainRenderLoop::update(void) noexcept {
    m_is_running = true;

    auto cond = m_condition;
    auto exec = m_execute;

    if(!cond || !exec) return;

    while (cond() && !m_must_interrupt) {
        for (auto& update : m_updatables) if (update) update->update();
        for (auto& win : xwindow.m_windows) win->clear();
        exec();
        for (auto& win : xwindow.m_windows) win->present();
    }

    event.onQuit.emit();
    m_is_running = false;
}

void MainRenderLoop::add(Tracker<Updatable> obj) noexcept {
    m_updatables.push_back(obj);
}

void MainRenderLoop::clear(void) noexcept {
    m_condition = nullptr;
    m_execute   = nullptr;
}

void MainRenderLoop::interrupt(void) noexcept {
    m_must_interrupt = true;
}

void MainRenderLoop::execute(Window& win, const std::function<void(void)>& body) noexcept {
    const auto func = [&win](void) { return win.opened(); };
    m_condition = func;
    m_execute   = body;
    config::loop::init();
}

void MainRenderLoop::execute(const std::function<bool(void)>& condition, const std::function<void(void)>& body) noexcept {
    m_condition = condition;
    m_execute   = body;
    config::loop::init();
}

bool MainRenderLoop::isRunning(void) const noexcept {
    return m_is_running;
}

MainRenderLoop& MainRenderLoop::getInstance(void) {
    static MainRenderLoop instance;
    return instance;
}

} // namespace rmk