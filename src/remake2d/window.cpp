#include <remake2d/data.hpp>
#include <remake2d/error.hpp>
#include <remake2d/event.hpp>
#include <remake2d/window.hpp>
#include <remake2d/physic.hpp>
#include <remake2d/camera.hpp>
#include <remake2d/utility.hpp>

#include <map>
#include <string>
#include <cstddef>
#include <stdlib.h>
#include <algorithm>
#include <filesystem>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

namespace rmk {

Window::Viewport::Viewport(const Area& z) : m_zone(z), m_camera(z.center(), z.size()) {}

Camera& Window::Viewport::camera(void) noexcept {
    return m_camera;
}

void Window::Viewport::area(const Area& zone) noexcept {
    m_zone = zone;
    m_camera.resize(zone.size());
}

Area Window::Viewport::area(void) const noexcept {
    return m_zone;
}

const Camera& Window::Viewport::camera(void) const noexcept {
    return m_camera;
}

void Window::Viewport::clear(Color tint) noexcept {
    if (m_window.locate()) m_clear_color = tint;
}

void Window::Viewport::draw(const Printable& obj) noexcept {
    Window* win = m_window.locate();
    if (!win) return;
    Window::_testLayer(obj.layer(), m_used_layers, m_active_layers);
    xwindow._setLastDrawnWindow(win);
    Window::_pushDraw(obj._draw_(), obj.layer(), m_camera, m_zone.size(), m_draw_layers);
}

void Window::Viewport::fill(const Printable& obj) noexcept {
    Window* win = m_window.locate();
    if (!win) return;
    Window::_testLayer(obj.layer(), m_used_layers, m_active_layers);
    xwindow._setLastDrawnWindow(win);
    Window::_bindFillCache(obj, win->m_window_id);
    Window::_pushFill(obj._fill_(), obj.layer(), m_camera, m_zone.size(), m_fill_layers);
}

void Window::Viewport::_present(SDL_Renderer* renderer) noexcept {
    Area a = m_zone;
    std::stack<Area> stack;
    Window::_applyViewport(renderer, stack, &a);

    if (m_clear_color) {
        SDL_BlendMode blend = SDL_BLENDMODE_BLEND;
        SDL_GetRenderDrawBlendMode(renderer, &blend);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(renderer, m_clear_color->r, m_clear_color->g, m_clear_color->b, m_clear_color->a);
        const SDL_Rect zone{ 0, 0, (int)m_zone.w, (int)m_zone.h };
        SDL_RenderFillRect(renderer, &zone);
        SDL_SetRenderDrawBlendMode(renderer, blend);
        m_clear_color.reset();
    }

    for (auto layer : m_active_layers) Window::_flushLayer(renderer, layer, m_draw_layers, m_fill_layers, m_merge_buffer);

    m_used_layers.reset();
    m_active_layers.clear();

    Window::_restoreViewport(renderer, stack);
}

Window::Window(void) : Window("RE:MAKE 2D") {}
Window::Window(ssv label, Vec2d position, Dim2d dim)
    : m_size(dim), m_title(label), m_camera((Vec2d)(dim / 2), dim) {
    int x, y;

    rmk::system._init();
    xwindow._init();

    switch((i32)position.x) {
        case -1: position = { (f32)SDL_WINDOWPOS_CENTERED  }; break;
        case -2: position = { (f32)SDL_WINDOWPOS_UNDEFINED }; break;
        default: break;
    }

    m_window = SDL_CreateWindow(label.string().c_str(), (int)position.x, (int)position.y, (int)dim.w, (int)dim.h, SDL_WINDOW_SHOWN);
    rmk_dynamicAssertIf(!m_window, rmk::WindowError, (std::string(error::window::window_no_create) + " : " + SDL_GetError()));

    m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE);
    rmk_dynamicAssertIf(!m_renderer, rmk::WindowError, (std::string(error::window::renderer_no_create) + " : " + SDL_GetError()));

    SDL_GetWindowPosition(m_window, &x, &y);
    m_pos = { (f32)x, (f32)y };

    m_window_id = (u32)SDL_GetWindowID(m_window);
    SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);

    _newCenter();
    xwindow._registerWindow(this);
}

Window::Window(Window&& other) noexcept
    : Trackable(std::move(other))
    , m_window_id(other.m_window_id)
    , m_window(other.m_window)
    , m_renderer(other.m_renderer)
    , m_is_open(other.m_is_open)
    , m_pos(other.m_pos)
    , m_size(other.m_size)
    , m_center(other.m_center)
    , m_title(std::move(other.m_title))
    , m_camera(std::move(other.m_camera))
    , m_used_layers(other.m_used_layers)
    , m_active_layers(std::move(other.m_active_layers))
    , m_draw_layers(std::move(other.m_draw_layers))
    , m_fill_layers(std::move(other.m_fill_layers))
    , m_merge_buffer(std::move(other.m_merge_buffer))
    , m_viewports(std::move(other.m_viewports))
{
    other.m_window   = nullptr;
    other.m_renderer = nullptr;
    other.m_is_open  = false;
    other.m_window_id = 0;

    rmk::system._init();
    relocate();
}

Window& Window::operator=(Window&& other) noexcept {
    if (this != &other) {
        close();

        Trackable::operator=(std::move(other));

        m_window_id         = other.m_window_id;
        m_window            = other.m_window;
        m_renderer          = other.m_renderer;
        m_is_open           = other.m_is_open;
        m_pos               = other.m_pos;
        m_size              = other.m_size;
        m_center            = other.m_center;
        m_title             = std::move(other.m_title);
        m_camera            = std::move(other.m_camera);
        m_used_layers       = other.m_used_layers;
        m_active_layers     = std::move(other.m_active_layers);
        m_draw_layers       = std::move(other.m_draw_layers);
        m_fill_layers       = std::move(other.m_fill_layers);
        m_merge_buffer      = std::move(other.m_merge_buffer);
        m_viewports         = std::move(other.m_viewports);

        other.m_window   = nullptr;
        other.m_renderer = nullptr;
        other.m_is_open  = false;
        other.m_window_id = 0;

        relocate();
    }
    return *this;
}

u32 Window::ID(void) const noexcept {
    return m_window_id;
}

Vec2d Window::pos(void) const noexcept {
    return m_pos;
}

Dim2d Window::size(void) const noexcept {
    return m_size;
}

Vec2d Window::center(void) const noexcept {
    return m_center;
}

Area Window::area(void) const noexcept {
    return Area(Vec2d(0), m_size);
}

void Window::move(Vec2d position) noexcept {
    m_pos = position;
    _newCenter();
    SDL_SetWindowPosition(m_window, (int)position.x, (int)position.y);
}

void Window::resize(Dim2d dim) noexcept {
    m_size = dim;
    m_camera.resize(dim);
    _newCenter();
    SDL_SetWindowSize(m_window, (int)dim.w, (int)dim.h);
}

void Window::minSize(Dim2d dim) noexcept {
    SDL_SetWindowMinimumSize(m_window, (int)dim.w, (int)dim.h);
}

void Window::maxSize(Dim2d dim) noexcept {
    SDL_SetWindowMaximumSize(m_window, (int)dim.w, (int)dim.h);
}

void Window::rename(ssv label) noexcept {
    m_title = label;
    SDL_SetWindowTitle(m_window, m_title.c_str());
}

void Window::icon(ssv path) {
    SDL_Surface* surface = IMG_Load(std::string(path).c_str());
    rmk_dynamicAssertIf(!surface, rmk::TextureError, (std::string(error::texture::texture_no_load) + " : " + IMG_GetError()));
    SDL_SetWindowIcon(m_window, surface);
    SDL_FreeSurface(surface);
}

void Window::blendMode(window::blendmode mode) noexcept {
    SDL_BlendMode bm;
    switch (mode) {
        case window::blendmode::normal:
            bm = SDL_BLENDMODE_BLEND;
            break;
        case window::blendmode::add:
            bm = SDL_BLENDMODE_ADD;
            break;
        case window::blendmode::mod:
            bm = SDL_BLENDMODE_MOD;
            break;
        case window::blendmode::mul:
            bm = SDL_BLENDMODE_MUL;
            break;
        case window::blendmode::none:
        default:
            bm = SDL_BLENDMODE_NONE;
            break;
    }
    SDL_SetRenderDrawBlendMode(m_renderer, bm);
}

void Window::resizable(bool stat) noexcept {
    SDL_SetWindowResizable(m_window, stat ? SDL_TRUE : SDL_FALSE);
}

void Window::fullScreen(bool stat) noexcept {
    SDL_SetWindowFullscreen(m_window, stat ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
}

void Window::border(bool stat) noexcept {
    SDL_SetWindowBordered(m_window, stat ? SDL_TRUE : SDL_FALSE);
}

void Window::present(void) noexcept {
    for (auto layer : m_active_layers) _flushLayer(m_renderer, layer, m_draw_layers, m_fill_layers, m_merge_buffer);

    m_used_layers.reset();
    m_active_layers.clear();

    for (auto& t : m_viewports) {
        Viewport* vp = t.locate();
        if (vp) vp->_present(m_renderer);
    }

    SDL_RenderPresent(m_renderer);
}

Camera& Window::camera(void) noexcept {
    return m_camera;
}

const Camera& Window::camera(void) const noexcept {
    return m_camera;
}

void Window::draw(const Printable& obj) noexcept {
    _testLayer(obj.layer(), m_used_layers, m_active_layers);
    xwindow._setLastDrawnWindow(this);
    _pushDraw(obj._draw_(), obj.layer(), m_camera, m_size, m_draw_layers);
}

void Window::fill(const Printable& obj) noexcept {
    _testLayer(obj.layer(), m_used_layers, m_active_layers);
    xwindow._setLastDrawnWindow(this);
    _bindFillCache(obj, m_window_id);
    _pushFill(obj._fill_(), obj.layer(), m_camera, m_size, m_fill_layers);
}

bool Window::_isUI(i16 layer) noexcept {
    return layer >= (i16) layer::ui;
}

usize Window::_normalise(i16 layer) noexcept {
    return (usize)(layer - (i16)layer::min);
}

void Window::_bindFillCache(const Printable& obj, u32 windowID) noexcept {
    if (obj._fill_window_ == windowID) return;
    obj._fill_window_ = windowID;
    obj.is_fill_dirty = true;
}

void Window::_testLayer(i16 layer, UsedLayers& used, ActiveLayers& active) {

    rmk_dynamicAssertIf((layer < (i16)layer::min || layer > (i16)layer::max), rmk::SceneError, error::scene::layer_is_overlimits);

    if (used.test(_normalise(layer))) return;

    active.pushAndSort(layer);
    used.set(_normalise(layer));
}

void Window::_pushDraw(const std::vector<DrawPack>& pack, i16 layer, const Camera& cam, Dim2d bounds, DrawLayers& layers) noexcept {
    f32   zoom   = cam.zoom();
    Vec2d origin = cam.viewCenter() - (Vec2d)(cam.size()) / (2.0f * zoom);

    auto& dst = layers[_normalise(layer)];

    DrawPack segment;
    f32 minx = 0, miny = 0, maxx = 0, maxy = 0;
    bool first = true;

    auto flushSegment = [&](const Color& tint) {
        if (!segment.points.empty() && !(maxx < 0 || maxy < 0 || minx > bounds.w || miny > bounds.h)) {
            segment.color = tint;
            dst.push_back(segment);
            dst.back().points.push_back(contour::breaker());
        }
        segment.points.clear();
        first = true;
    };

    for (const auto& dp : pack) {
        for (auto p : dp.points) {
            if (contour::isBreak(p)) { flushSegment(dp.color); continue; }
            if (!_isUI(layer)) p = (p - origin) * zoom;
            segment.points.push_back(p);
            if (first) { minx = maxx = p.x; miny = maxy = p.y; first = false; }
            else {
                minx = std::min(minx, p.x); maxx = std::max(maxx, p.x);
                miny = std::min(miny, p.y); maxy = std::max(maxy, p.y);
            }
        }
        flushSegment(dp.color);
    }
}

void Window::_pushFill(const std::vector<VertexBatch>& batches, i16 layer, const Camera& cam, Dim2d bounds, FillLayers& layers) noexcept {
    f32   zoom   = cam.zoom();
    Vec2d origin = cam.viewCenter() - (Vec2d)(cam.size()) / (2.0f * zoom);
    bool  isUi   = _isUI(layer);

    auto& dst = layers[_normalise(layer)];

    for (const auto& batch : batches) {
        if (batch.vertices.empty()) continue;

        f32 minx = 0, miny = 0, maxx = 0, maxy = 0;
        bool first = true;
        for (const auto& v : batch.vertices) {
            f32 tx = isUi ? v.x : (v.x - origin.x) * zoom;
            f32 ty = isUi ? v.y : (v.y - origin.y) * zoom;
            if (first) { minx = maxx = tx; miny = maxy = ty; first = false; }
            else {
                minx = std::min(minx, tx); maxx = std::max(maxx, tx);
                miny = std::min(miny, ty); maxy = std::max(maxy, ty);
            }
        }
        if (maxx < 0 || maxy < 0 || minx > bounds.w || miny > bounds.h) continue;

        VertexBatch transformed;
        transformed.texture = batch.texture;
        transformed.vertices.resize(batch.vertices.size());
        for (usize i = 0; i < batch.vertices.size(); i++) {
            const auto& v = batch.vertices[i];
            auto& tv = transformed.vertices[i];
            tv = v;
            if (!isUi) {
                tv.x = (v.x - origin.x) * zoom;
                tv.y = (v.y - origin.y) * zoom;
            }
        }
        dst.push_back(std::move(transformed));
    }
}

void Window::_flushLayer(SDL_Renderer* renderer, i16 layer, DrawLayers& drawLayers, FillLayers& fillLayers, std::vector<Vertex>& mergeBuffer) noexcept {
    auto& dr = drawLayers[_normalise(layer)];
    auto& fl = fillLayers[_normalise(layer)];

    if (!dr.empty()) {
        static_assert(sizeof(Vec2d) == sizeof(SDL_FPoint), "Vec2d/SDL_FPoint layout mismatch");

        for (const auto& dp : dr) {
            SDL_SetRenderDrawColor(renderer, dp.color.r, dp.color.g, dp.color.b, dp.color.a);

            const SDL_FPoint* base = reinterpret_cast<const SDL_FPoint*>(dp.points.data());
            usize start = 0;

            for (usize i = 0; i < dp.points.size(); i++) {
                if (contour::isBreak(dp.points[i])) {
                    usize count = i - start;
                    if (count >= 2) SDL_RenderDrawLinesF(renderer, base + start, (int)count);
                    start = i + 1;
                }
            }
            usize count = dp.points.size() - start;
            if (count >= 2) SDL_RenderDrawLinesF(renderer, base + start, (int)count);
        }

        dr.clear();
    }

    if (!fl.empty()) {

        mergeBuffer.clear();
        SDL_Texture* currentTex = fl.front().texture;

        auto flushMerged = [&](void) {
            if (mergeBuffer.empty()) return;

            if constexpr (sizeof(Vertex) == sizeof(SDL_Vertex)
                       && offsetof(Vertex, x)     == offsetof(SDL_Vertex, position)
                       && offsetof(Vertex, color) == offsetof(SDL_Vertex, color)
                       && offsetof(Vertex, u)     == offsetof(SDL_Vertex, tex_coord)) {
                const SDL_Vertex* sdlVerts = reinterpret_cast<const SDL_Vertex*>(mergeBuffer.data());
                SDL_RenderGeometry(renderer, currentTex, sdlVerts, (int)mergeBuffer.size(), nullptr, 0);
            } else {
                std::vector<SDL_Vertex> tmpVerts;
                tmpVerts.reserve(mergeBuffer.size());
                for (const auto& v : mergeBuffer) {
                    tmpVerts.push_back(SDL_Vertex{ { v.x, v.y }, SDL_Color{ v.color.r, v.color.g, v.color.b, v.color.a }, SDL_FPoint{ v.u, v.v } });
                }
                SDL_RenderGeometry(renderer, currentTex, tmpVerts.data(), (int)tmpVerts.size(), nullptr, 0);
            }

            mergeBuffer.clear();
        };

        for (const auto& batch : fl) {
            if (batch.texture != currentTex) {
                flushMerged();
                currentTex = batch.texture;
            }
            mergeBuffer.insert(mergeBuffer.end(), batch.vertices.begin(), batch.vertices.end());
        }
        flushMerged();

        fl.clear();
    }
}

void Window::screenshot(ssv path) noexcept {
    int w = 0, h = 0;
    SDL_GetRendererOutputSize(m_renderer, &w, &h);
    if (w <= 0 || h <= 0) return;

    std::filesystem::path p = data.root() + "/screenshot";
    p /= std::string(path) + ".png";

    file::createParentPath(p.string());

    SDL_Surface* surf = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGBA32);
    if (!surf) return;

    if (SDL_RenderReadPixels(m_renderer, nullptr, SDL_PIXELFORMAT_RGBA32, surf->pixels, surf->pitch) == 0) {
        IMG_SavePNG(surf, p.string().c_str());
    }

    SDL_FreeSurface(surf);
}

bool Window::resizable(void) const noexcept {
    return (SDL_GetWindowFlags(m_window) & SDL_WINDOW_RESIZABLE) != 0;
}

std::string Window::title(void) noexcept {
    return m_title;
}

bool Window::opened(void) const noexcept {
    return m_is_open;
}

bool Window::hovered(void) const noexcept {
    return (SDL_GetWindowFlags(m_window) & SDL_WINDOW_MOUSE_FOCUS) != 0;
}

bool Window::focused(void) const noexcept {
    return (SDL_GetWindowFlags(m_window) & SDL_WINDOW_INPUT_FOCUS) != 0;
}

void Window::close(void) noexcept {
    if(m_renderer) SDL_DestroyRenderer(m_renderer);
    if(m_window)   SDL_DestroyWindow(m_window);
    m_window   = nullptr;
    m_renderer = nullptr;
    m_is_open  = false;
    xwindow._unregisterWindow(this);
}

Window::~Window(void) {
    close();
    rmk::system._quit();
}

void Window::connectViewport(Viewport& v) noexcept {
    v.m_window = tracker();
    auto track = v.tracker();
    for (auto& t : m_viewports) if (t == track) return;
    m_viewports.push_back(track);
}

void Window::disconnectViewport(Viewport& v) noexcept {
    auto track = v.tracker();
    auto it = std::find(m_viewports.begin(), m_viewports.end(), track);
    if (it != m_viewports.end()) m_viewports.erase(it);
    v.m_window = nil;
}

void Window::_newCenter(void) noexcept {
    m_center = { m_size.w / 2, m_size.h / 2 };
}

void Window::_applyViewport(SDL_Renderer* renderer, std::stack<Area>& stack, const Area* vp) noexcept {
    SDL_Rect c{};
    SDL_RenderGetViewport(renderer, &c);
    Area rect (c.x, c.y, c.w, c.h);
    stack.push(rect);
    if (vp) {
        SDL_Rect v = *vp;
        SDL_RenderSetViewport(renderer, &v);
    }
}

void Window::_restoreViewport(SDL_Renderer* renderer, std::stack<Area>& stack) noexcept {
    if (stack.empty()) return;
    Area previous = stack.top();
    stack.pop();

    if (previous.x == 0 && previous.y == 0 && previous.w == 0 && previous.h == 0) {
        SDL_RenderSetViewport(renderer, nullptr);
    } else {
        SDL_Rect p{ (int)previous.x, (int)previous.y, (int)previous.w, (int)previous.h };
        SDL_RenderSetViewport(renderer, &p);
    }
}

void Window::clear(Color tint) noexcept {
    SDL_SetRenderDrawColor(m_renderer, tint.r, tint.g, tint.b, tint.a);
    SDL_RenderClear(m_renderer);
}

XWindow& XWindow::getInstance(void) noexcept {
    static XWindow instance;
    return instance;
 }

void XWindow::_registerWindow(Window* win) noexcept {
    for (auto& t : m_windows) if (t.locate() == win) return;
    auto track = win->tracker();
    m_windows.push_back(track);
}

void XWindow::_unregisterWindow(Window* win) noexcept {
    auto it = std::find_if(m_windows.begin(), m_windows.end(),
        [win](Tracker<Window>& t) { return t.locate() == win; });
    if (it != m_windows.end()) m_windows.erase(it);
    if (m_last_drawn_window.locate() == win) m_last_drawn_window = nil;
}

void XWindow::_setLastDrawnWindow(Window* win) noexcept {
    m_last_drawn_window = win->tracker();
}

void XWindow::_init(void) noexcept {

    if (m_is_init) return;

    event.onWindowClose.joinPriority([&] (u32 id) {
        for (auto& t : m_windows) {
            Window* w = t.locate();
            if (w && w->m_window_id == id) { w->close(); return; }
        }
    });
    event.onWindowMoved.joinPriority([this] (u32 id, Vec2d pos) {
        for (auto& t : m_windows) {
            Window* w = t.locate();
            if (w && w->m_window_id == id) {
                w->m_pos = pos;
                w->_newCenter();
                return;
            }
        }
    });
    event.onWindowResized.joinPriority([this] (u32 id, Dim2d size) {
        for (auto& t : m_windows) {
            Window* w = t.locate();
            if (w && w->m_window_id == id) {
                w->m_size = size;
                w->m_camera.resize(size);
                w->_newCenter();
                return;
            }
        }
    });

    m_is_init = true;
}

const Tracker<Window>& XWindow::lastDrawnWindow(void) const noexcept {
    return m_last_drawn_window;
}

} // namespace rmk