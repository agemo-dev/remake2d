#ifndef REMAKE2D_DRAW_
#define REMAKE2D_DRAW_

#include <remake2d/color.hpp>
#include <remake2d/vector.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/private/point.hpp>
#include <remake2d/config/forward.hpp>
#include <remake2d/private/struct.hpp>
#include <remake2d/private/ivector.hpp>

#include <algorithm>
#include <utility>
#include <vector>

namespace rmk {

struct Vertex {
    f32   x{0.0f}, y{0.0f};
    Color color{color::white};
    f32   u{0.0f}, v{0.0f};

public:
    inline constexpr Vertex(f32 X, f32 Y, Color C, f32 U = 0, f32 V = 0) : x(X), y(Y), color(C), u(U), v(V) {}

public:
    operator SDL_Vertex(void) const;

public:
    rmk_baseClass(Vertex);
};

struct VertexBatch {
public:
    SDL_Texture*         texture{nullptr};
    std::vector<Vertex>  vertices{};
};

struct DrawPack {
public:
    Color  color{color::white};
    std::vector<Vec2d> points{};
};

namespace contour {
Vec2d        breaker(void)    noexcept;
bool         isBreak(Vec2d)   noexcept;
} // namespace contour

class Printable {

// general part
private:
    mutable i16    m_layer{0};
    mutable Color  m_color{color::white};

public:
    void  color(Color)      noexcept;
    Color color(void) const noexcept;

public:
    void  layer(i16)        noexcept;
    i16   layer(void) const noexcept;

public:
    void from(const Printable&) const noexcept;

protected:
    void _inheritData(Color, i16) const noexcept;

public:
    // Identity of this object as a composite "main", used by a child's
    // reparent check (see Area::draw/fill): the object's own address,
    // stable for as long as it's alive at this location, and distinct
    // from any other object's
    usize _mainId(void) const noexcept { return (usize)this; }

// Draw part
public:
    mutable i32   _draw_id_{-1};
    mutable usize _main_id_{0};
    mutable u32   _draw_deep_{0};
    mutable u32   _last_point_count_{0};
    mutable u32   _current_point_count_{0};

public:
    mutable bool  drawn{false};
    mutable bool  is_draw_dirty{true};

public:
    mutable std::vector<DrawPack> _draw_cache_;

public:
    virtual void draw(const Printable&) const noexcept {};

public:
    const std::vector<DrawPack>& _draw_(void) const;

// Fill part
public:
    mutable i32   _fill_id_{-1};
    mutable u32   _fill_deep_{0};
    mutable usize _main_fill_id_{0};
    mutable u32   _fill_window_{0};
    mutable u32   _last_vertex_count_{0};
    mutable u32   _current_vertex_count_{0};

public:
    mutable bool filled{false};
    mutable bool is_fill_dirty{true};

public:
    mutable bool overridden {false};

public:
    mutable std::vector<VertexBatch> _fill_cache_;

public:
    const std::vector<VertexBatch>& _fill_(void) const;

public:
    virtual void fill(const Printable&) const noexcept {};

protected:
    template<typename Rebuild> void _spliceDraw(const Printable&, Rebuild&&) const;
    template<typename Rebuild> void _spliceFill(const Printable&, Rebuild&&) const;

private:
    template<typename Pack>
    struct _Splice {
        std::vector<Pack>& cache;
        std::vector<Pack>& target;
        i32&               id;
        usize&             owner;
        u32&               deep;
        u32&               last;
        u32&               current;
        bool&              dirty;
        bool&              flag;
        bool&              targetFlag;
    };

    template<typename Pack, typename Rebuild>
    void _splice(const Printable&, const _Splice<Pack>&, Rebuild&&) const;

public:
    rmk_heritableBaseClass(Printable);
};

template<typename Rebuild>
void Printable::_spliceDraw(const Printable& main, Rebuild&& rebuild) const {
    _splice(main, _Splice<DrawPack>{ _draw_cache_, main._draw_cache_, _draw_id_, _main_id_, main._draw_deep_,
            _last_point_count_, _current_point_count_, is_draw_dirty, drawn, main.drawn }, std::forward<Rebuild>(rebuild));
}

template<typename Rebuild>
void Printable::_spliceFill(const Printable& main, Rebuild&& rebuild) const {
    _splice(main, _Splice<VertexBatch>{ _fill_cache_, main._fill_cache_, _fill_id_, _main_fill_id_, main._fill_deep_,
            _last_vertex_count_, _current_vertex_count_, is_fill_dirty, filled, main.filled }, std::forward<Rebuild>(rebuild));
}

template<typename Pack, typename Rebuild>
void Printable::_splice(const Printable& main, const _Splice<Pack>& s, Rebuild&& rebuild) const {
    const bool toRoot = (&main == this);

    // Self is clean AND (we're our own root, or we already hold a stable slot in main) : nothing
    // to regenerate and nothing to re-splice. This is the case that makes the whole mechanism cheap.
    // deep still has to advance past our untouched slot so whoever is called after us lands right.
    // A main mismatch must go through the full path below to insert into that main for the first time.
    if (!s.dirty && (toRoot || (s.id >= 0 && s.owner == main._mainId()))) {
        s.deep += s.last;
        return;
    }

    const u32  at    = s.deep;
    const bool first = s.id < 0 || s.owner != main._mainId();

    if (!toRoot) {
        s.targetFlag = true;
        _inheritData(main.color(), main.layer());

        if (s.owner != main._mainId()) {
            s.owner = main._mainId();
            s.id    = -1;
            s.last  = 0;
        }
        // Gap in front of us = earlier siblings vanished since last frame. The running counter only
        // advances for siblings that actually ran, so if it's now behind where we last recorded
        // ourselves, that difference IS their stale data sitting right before our slot.
        if (!first && at < (u32)s.id) s.target.erase(s.target.begin() + at, s.target.begin() + s.id);
    }

    if (s.dirty) rebuild();
    s.current = (u32)s.cache.size();

    if (!toRoot) {
        if (first) {
            s.target.insert(s.target.begin() + at, s.cache.begin(), s.cache.end());
        } else {
            const u32 overlap = std::min(s.last, s.current);
            std::copy(s.cache.begin(), s.cache.begin() + overlap, s.target.begin() + at);

            if (s.last < s.current) s.target.insert(s.target.begin() + at + s.last, s.cache.begin() + s.last, s.cache.end());
            else if (s.last > s.current) s.target.erase(s.target.begin() + at + s.current, s.target.begin() + at + s.last);
        }
        s.id = (i32)at;
    }

    // Runs for toRoot too : main's deep must reflect the running total so _draw_()/_fill_()
    // can trim any leftover stale tail at the end.
    s.last = s.current;
    s.deep = (toRoot ? 0 : at) + s.current;
    s.flag = true;
}

} // namespace rmk

#endif