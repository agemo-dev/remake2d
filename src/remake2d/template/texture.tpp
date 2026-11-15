#ifndef REMAKE2D_TEXTURE_TPP_
#define REMAKE2D_TEXTURE_TPP_

#include <remake2d/window.hpp>

namespace rmk {

template<IsShape S>
Texture<S>::Texture(ssv path, const S& shape) : m_shape(shape) {
    m_surface.data  = sdl.load(path);

    if (!m_surface.data) rmk_dynamicAssert(rmk::TextureError, (std::string(error::texture::surface_no_load) + " : " + sdl.getImageError()));

    m_shape.m_is_changed = true;
    m_real_size = { (f32)sdl.surfaceWidth(m_surface.data), (f32)sdl.surfaceHeight(m_surface.data) };

    for(auto& win : xwindow.m_windows) {
        TextureData td;
        td.texture = sdl.createTextureFromSurface(win->m_renderer, m_surface.data);
        if (!td.texture) rmk_dynamicAssert(rmk::TextureError, (std::string(error::texture::texture_no_load) + " : " + sdl.getError()));
        m_textures[win->m_renderer] = td;
    }

    _dirty(true);
    _computeUVs();
}

template<IsShape S>
Texture<S>::Texture(const Texture<S>& other) {
    this->_copy(other);
}

template<IsShape S>
Texture<S>& Texture<S>::operator=(const Texture<S>& other) {
    if (this != &other) this->_copy(other);
    return *this;
}

template<IsShape S>
void Texture<S>::move(const Vec2d& center) noexcept {
    m_shape.move(center);
    _dirty(true);
}

template<IsShape S>
void Texture<S>::translate(const Vec2d& delta) noexcept {
    m_shape.translate(delta);
    _dirty(true);
}

template<IsShape S>
void Texture<S>::rotate(f32 angle) noexcept {
    m_shape.rotate(angle);
    _dirty(true);
}

template<IsShape S>
void Texture<S>::scale(const Fact2d& scaling) noexcept {
    m_shape.scale(scaling);
    _dirty(true);
}

template<IsShape S>
void Texture<S>::resize(const Dim2d& size) noexcept {
    m_shape.resize(size);
    _dirty(true);
}

template<IsShape S>
void Texture<S>::transform(const Vec2d& center, f32 angle, const Fact2d& scaling) noexcept {
    m_shape.transform(center, angle, scaling);
    _dirty(true);
}


template<IsShape S>
const Geometry& Texture<S>::shape(void) const noexcept {
    return m_shape;
}

template<IsShape S>
Vec2d Texture<S>::center(void) const noexcept {
    return m_shape.center();
}

template<IsShape S>
Dim2d Texture<S>::size(void) const noexcept {
    return m_shape.size();
}

template<IsShape S>
Dim2d Texture<S>::realSize(void) const noexcept {
    return m_real_size;
}

template<IsShape S>
void Texture<S>::_applyColor(SDL_Renderer* renderer, const Color& color) const noexcept {
    auto it = m_textures.find(renderer);
    if (it == m_textures.end()) return;
    if (it->second.current_color == color) return;
    sdl.setTextureColorMod(it->second.texture, color.r, color.g, color.b);
    sdl.setTextureAlphaMod(it->second.texture, color.a);
    it->second.current_color = color;
}

template<IsShape S>
void Texture<S>::clip(const Area& area) noexcept {
    m_clip_pos  = area.pos();
    m_clip_size = area.size();

    if (m_clip_size > 0) {
        m_srcrect  = area;
        m_use_clip = true;
    } else {
        unclip();
    }

    _dirty(true);
}

template<IsShape S>
Area Texture<S>::clip(void) const noexcept {
    return m_srcrect;
}

template<IsShape S>
bool Texture<S>::clipped(void) const noexcept {
    return m_use_clip;
}

template<IsShape S>
void Texture<S>::unclip(void) noexcept {
    m_clip_pos  = {0};
    m_clip_size = {0};
    m_use_clip  = false;

    _dirty(true);
}

template<IsShape S>
bool Texture<S>::hasIntersected(const Geometry& other) const noexcept {
    return m_shape.hasIntersected(other);
}

template<IsShape S>
void Texture<S>::_copy(const Texture<S>& other) noexcept {
    if (this == &other) return;
    this->m_surface    = other.m_surface;
    this->m_shape      = other.m_shape;
    this->m_clip_pos   = other.m_clip_pos;
    this->m_clip_size  = other.m_clip_size;
    this->m_real_size  = other.m_real_size;
    this->m_use_clip   = other.m_use_clip;
    this->m_srcrect    = other.m_srcrect;
    this->m_uvs        = other.m_uvs;
    this->m_flip_x     = other.m_flip_x;
    this->m_flip_y     = other.m_flip_y;

    for (auto& [renderer, _] : other.m_textures) {
        TextureData td;
        td.texture = sdl.createTextureFromSurface(renderer, this->m_surface.data);
        td.current_color = rmk::color::white;
        this->m_textures[renderer] = td;
    }
    this->_dirty(true);
}

template<IsShape S>
void Texture<S>::_calculateVertices(const Tracker<Window>& win) const noexcept {
    if (!m_verts_dirty) return;

    if (m_uvs.size() != m_shape.pointCount()) _computeUVs();
    if (m_uvs.empty()) return;

    const Vec2d* pts = m_shape.data();
    u8 n = m_shape.pointCount();

    auto [ uMin , vMin ]     = Vec2d(0);
    auto [ uRange , vRange ] = m_real_size;

    if (m_use_clip) {
        uMin   = m_clip_pos.x;   vMin   = m_clip_pos.y;
        uRange = m_clip_size.w;  vRange = m_clip_size.h;
    }

    if (_fill_cache_.empty()) _fill_cache_.emplace_back();
    auto& batch    = _fill_cache_.front();
    batch.texture  = _ownerTexture(win->renderer());
    batch.vertices.clear();
    batch.vertices.reserve((n - 2) * 3);

    for (usize i = 0; i + 2 < n; i++) {
        for (usize k : { (usize)(0), (usize)(i+1), (usize)(i+2) }) {
            f32 uu = m_flip_x ? 1.0f - m_uvs[k].x : m_uvs[k].x;
            f32 t  = m_flip_y ? 1.0f - m_uvs[k].y : m_uvs[k].y;
            batch.vertices.push_back(Vertex{
                pts[k].x, pts[k].y,
                rmk::color::white,
                (uMin + uu * uRange) / m_real_size.w,
                (vMin + t  * vRange) / m_real_size.h
            });
        }
    }

    m_verts_dirty = false;
}

template<IsShape S>
void Texture<S>::_computeUVs(void) const noexcept {
    const Vec2d* pts = m_shape.data();
    u8 n = m_shape.pointCount();

    auto [ minX , minY ] = pts[0];
    auto [ maxX , maxY ] = pts[0];

    for (u8 i = 1; i < n; i++) {
        minX = std::min(minX, pts[i].x); maxX = std::max(maxX, pts[i].x);
        minY = std::min(minY, pts[i].y); maxY = std::max(maxY, pts[i].y);
    }

    f32 w = maxX - minX, h = maxY - minY;
    if (w == 0.0f || h == 0.0f) return;

    m_uvs.resize(n);
    for (u8 i = 0; i < n; i++) {
        m_uvs[i] = {
            (pts[i].x - minX) / w,
            (pts[i].y - minY) / h
        };
    }
}

template<IsShape S>
SDL_Texture* Texture<S>::_ownerTexture(SDL_Renderer* renderer) const noexcept {
    auto it = m_textures.find(renderer);
    if (it != m_textures.end()) return it->second.texture;

    TextureData td;
    td.texture = sdl.createTextureFromSurface(renderer, m_surface.data);
    if (!td.texture) {
        rmk_dynamicAssert(rmk::TextureError, (std::string(error::texture::texture_no_load) + " : " + sdl.getError()));
    }
    m_textures[renderer] = td;

    return td.texture;
}

template<IsShape S>
Texture<S>::~Texture(void) {
    for (auto& [_, data] : m_textures) {
        if (data.texture) sdl.destroyTexture(data.texture);
    }
    m_textures.clear();
}

} // namespace rmk
#endif