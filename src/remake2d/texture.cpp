#include <remake2d/concept.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/texture.hpp>
#include <remake2d/window.hpp>
#include <remake2d/color.hpp>
#include <remake2d/time.hpp>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include <cstdio>
#include <memory>
#include <string>
#include <utility>
#include <algorithm>
#include <limits>
#include <filesystem>

namespace rmk {

bool TextureBase::hasIntersected(const TextureBase& other) const noexcept {
    return hasIntersected(other.shape());
}

void TextureBase::flipX(bool stat) noexcept {
    m_flip_x = stat;
    _dirty(true);
}

void TextureBase::flipY(bool stat) noexcept {
    m_flip_y = stat;
    _dirty(true);
}

bool TextureBase::isFlippedX(void) const noexcept {
    return m_flip_x;
}

bool TextureBase::isFlippedY(void) const noexcept {
    return m_flip_y;
}

void TextureBase::draw(const Printable& main) const noexcept {
    _spliceDraw(main, [this] {
        if (_draw_cache_.empty()) _draw_cache_.emplace_back();
        auto& pack    = _draw_cache_.front();
        const auto& s = shape();

        pack.color = color();
        pack.points.clear();
        pack.points.assign(s.data(), s.data() + s.pointCount());

        is_draw_dirty = false;
    });
}

void TextureBase::fill(const Printable& main) const noexcept {
    // win must be checked before anything below touches main's cache or bookkeeping .
    // if it's absent, this call must be a complete no-op, not a partial/incoherent one.
    const auto& win = xwindow.lastDrawnWindow();
    if (!win) return;

    if (_fill_window_ != win->ID()) {
        _fill_window_ = win->ID();
        is_fill_dirty = true;
    }

    _spliceFill(main, [this, &win] {
        _calculateVertices(win);
        is_fill_dirty = false;
    });
}

void TextureBase::_dirty(bool stat) const noexcept {
    is_fill_dirty = stat;
    is_draw_dirty = stat;
}

Sprite::Sprite(ssv path, const Rectangle& bounds) : Texture<Rectangle>(path, bounds) {}

void FontManager::load(ssv tag, ssv path, u8 size) {
    std::string key(tag);
    if (m_fonts.count(key)) return;

    TTF_Font* f = sdl.openFont(path, size);
    if (!f) {
        rmk_dynamicAssert(rmk::TextureError, (std::string(error::texture::font_no_load) + " : " + sdl.getFontError()));
    }

    m_fonts.emplace(key, FontEntry{f});
}

FontManager& FontManager::getInstance(void) {
    static FontManager instance;
    return instance;
}

void FontManager::_release(void) {
    for (auto& pair : m_fonts) sdl.closeFont(pair.second.font);
    m_fonts.clear();
}


Text::Text(ssv font_name, Vec2d pos) : Texture<Rectangle>(Rectangle(pos, 1)), m_font_name(font_name) {
    m_anchor_pos = pos;
    auto it = font.m_fonts.find(m_font_name);
    if (it == font.m_fonts.end()) {
        rmk_dynamicAssert(rmk::TextureError, error::texture::font_nonexistent);
    }
    m_font = it->second.font;
}

void Text::anchorX(anchor::x axis) noexcept { m_anchor_x = axis; }
void Text::anchorY(anchor::y axis) noexcept { m_anchor_y = axis; }

std::string Text::text(void) const noexcept {
    return m_current_text;
}

void Text::write(ssv str) {
    std::string txt(str);
    if (txt == m_current_text && m_surface) return;

    m_current_text = std::move(txt);
    const std::string shown = m_current_text.empty() ? std::string(" ") : m_current_text;

    m_surface = Surface(sdl.renderUTF8BlendedWrapped(m_font, shown, color::white, (u32)m_max_length));
    if (!m_surface) {
        rmk_dynamicAssert(rmk::TextureError, (std::string(error::texture::texture_no_load) + " : " + sdl.getFontError()));
    }

    m_real_size = { (f32)m_surface->w, (f32)m_surface->h };

    auto [ x , y ] = m_anchor_pos;

    switch (m_anchor_x) {
        case anchor::x::left:   x += (f32)m_surface->w / 2.0f; break;
        case anchor::x::center: break;
        case anchor::x::right:  x -= (f32)m_surface->w / 2.0f; break;
    }

    switch (m_anchor_y) {
        case anchor::y::top:    y += (f32)m_surface->h / 2.0f; break;
        case anchor::y::middle: break;
        case anchor::y::bottom: y -= (f32)m_surface->h / 2.0f; break;
    }

    m_shape.move({x, y});
    m_shape.resize({(f32)m_surface->w, (f32)m_surface->h});

    _releaseTextures();

    for (auto& win : xwindow.m_windows) {
        SDL_Texture* tex = sdl.createTextureFromSurface(win->m_renderer, m_surface.get());
        if (tex) {
            TextureData td;
            td.texture = tex;
            m_textures[win->ID()] = td;
        }
    }
    m_use_clip = false;
    m_erase    = false;

    _dirty(true);
}

void Text::append(fmt txt) {
    switch (txt) {

        case fmt::nl :
            append("\n");
            break;

        case fmt::tab :
            append("    ");
            break;

        case fmt::endl :
            m_erase = true;
            break;

        case fmt::flush :
            clear();
            break;
    }
}

void Text::append(ssv str) {
    if (!m_erase) write(m_current_text + std::string(str));
    else          write(str);
}

void Text::clear(void) {
    write("");
}

void Text::maxLength(u16 l) noexcept {
    m_max_length = l;
}

u16 Text::maxLength(void) const noexcept {
    return m_max_length;
}

Text::Text(const Text& other) : Texture<Rectangle>(other) {
    this->_textCopy(other);
}

Text& Text::operator=(const Text& other) {
    if (this != &other) {
        Texture<Rectangle>::operator=(other);
        this->_textCopy(other);
    }
    return *this;
}

void Text::_textCopy(const Text& other) {
    m_font_name     = other.m_font_name;
    m_current_text  = other.m_current_text;
    m_max_length    = other.m_max_length;
    m_anchor_pos    = other.m_anchor_pos;
    m_anchor_x      = other.m_anchor_x;
    m_anchor_y      = other.m_anchor_y;
    m_erase         = other.m_erase;
    m_font          = other.m_font;
}

Animation::Animation(const Animation& other) : Sprite(other) {
    this->_animationCopy(other);
}

Animation& Animation::operator=(const Animation& other) {
    if (this != &other) {
        Sprite::operator=(other);
        this->_animationCopy(other);
    }
    return *this;
}

void Animation::_animationCopy(const Animation& other) noexcept {
    m_spacing          = other.m_spacing;
    m_total_clips      = other.m_total_clips;
    m_clip             = other.m_clip;
    m_start_pos        = other.m_start_pos;
    m_current_clip     = other.m_current_clip;
    m_loops_remaining  = other.m_loops_remaining;
    m_is_playing       = other.m_is_playing;
    m_is_paused        = other.m_is_paused;
    m_timer            = other.m_timer;
    m_clip_duration    = other.m_clip_duration;

    if (m_is_playing) animation._registerAnimation(this);
    else              animation._unregisterAnimation(this);
}

Animation::Animation(ssv path, const Rectangle& bounds, u8 total_clips, Dim2d clip_size, Vec2d start_pos, u8 spacing)
    : Sprite(path, bounds) {
    this->m_start_pos   = start_pos;
    Sprite::clip({ start_pos, clip_size });
    this->m_total_clips = total_clips;
    this->m_spacing     = spacing;
}

void Animation::clip(const Area& zone) noexcept {
    m_start_pos = zone.pos();
    Sprite::clip(zone);
}

// if remaining == -2, infinite loop
void Animation::play(i8 loop, u8 fps) noexcept {
    m_timer            = 0.0;
    m_is_playing       = true;
    m_is_paused        = false;
    m_clip_duration    = fps ? 1.0 / fps : std::numeric_limits<fmax>::infinity();
    m_loops_remaining  = (loop < 0) ? -2 : loop;
    m_current_clip     = 0;
    Sprite::clip({ m_start_pos, m_clip.size() });
    animation._registerAnimation(this);
}

void Animation::_advance(void) {
    if (!m_is_playing || m_is_paused) return;

    bool repeated = false;
    m_timer += delta.tick();

    if (m_timer >= m_clip_duration) {
        m_timer  = 0.0;
        i16 next = (i16)(m_current_clip + 1);

        if (next >= m_total_clips) {
            if (m_loops_remaining == 0) {
                m_is_playing = false;
                animation._unregisterAnimation(this);
                onFinish.emit();
                return;
            }
            if (m_loops_remaining > 0) m_loops_remaining--;
            next     = 0;
            repeated = true;
        }
        m_current_clip = next;
    }

    f32 x = m_start_pos.x + (f32)m_current_clip * (m_clip.w + (f32)m_spacing);
    Sprite::clip({ { x, m_start_pos.y }, m_clip.size() });

    if (repeated) onRepeat.emit();
}

void Animation::pause(void) noexcept {
    if (m_is_playing) {
        m_is_paused  = true;
        m_is_playing = false;
    }
}

void Animation::resume(void) noexcept {
    if (m_is_paused) {
        m_is_paused  = false;
        m_is_playing = true;
    }
}

bool Animation::paused(void) noexcept {
    return m_is_paused;
}

bool Animation::isPlaying(void) noexcept {
    return m_is_playing;
}

void Animation::stop(void) noexcept {
    m_is_playing   = false;
    m_is_paused    = false;
    m_current_clip = 0;
    m_timer        = 0.0;
    Sprite::clip({ m_start_pos, m_clip.size() });
    animation._unregisterAnimation(this);
}

Animation::~Animation(void) {
    animation._unregisterAnimation(this);
}

AnimationManager& AnimationManager::getInstance(void) noexcept {
    static AnimationManager instance;
    return instance;
}

void AnimationManager::_registerAnimation(Animation* a) noexcept {
    auto it = std::find(m_animations.begin(), m_animations.end(), a->tracker());
    if (it == m_animations.end()) m_animations.push_back(a->tracker());
}

void AnimationManager::_unregisterAnimation(Animation* a) noexcept {
    auto it = std::find(m_animations.begin(), m_animations.end(), a->tracker());
    if (it != m_animations.end()) m_animations.erase(it);
}

void AnimationManager::update(void) {
    m_updating = m_animations;
    for (auto& a : m_updating) if (a) a->_advance();
}

} // namespace rmk