#ifndef REMAKE2D_TEXTURE_
#define REMAKE2D_TEXTURE_

#include <remake2d/shape.hpp>
#include <remake2d/error.hpp>
#include <remake2d/color.hpp>
#include <remake2d/system.hpp>
#include <remake2d/signal.hpp>
#include <remake2d/window.hpp>
#include <remake2d/string.hpp>
#include <remake2d/concept.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/config/sdl.hpp>
#include <remake2d/private/update.hpp>
#include <remake2d/config/resource.hpp>

#include <map>
#include <cstdio>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <filesystem>

namespace rmk {

class Window;


class TextureBase : public Printable, public Trackable {

protected:
    bool           m_flip_x{false};
    bool           m_flip_y{false};
    mutable bool   m_use_clip{false};
    mutable bool   m_verts_dirty{true};

public:
    TextureBase(void)                            = default;
    TextureBase(TextureBase&&)                   = default;
    TextureBase(const TextureBase&)              = default;
    TextureBase& operator=(TextureBase&&)        = default;
    TextureBase& operator=(const TextureBase&)   = default;

protected:
    virtual void _computeUVs(void)                           const noexcept = 0;
    virtual SDL_Texture* _ownerTexture(SDL_Renderer*)        const noexcept = 0;
    virtual void _applyColor(SDL_Renderer*, const Color&)    const noexcept = 0;
    virtual void _calculateVertices(const Tracker<Window>&)  const noexcept = 0;

public:
    virtual void rotate(f32)                                    noexcept = 0;
    virtual void move(const Vec2d&)                             noexcept = 0;
    virtual void scale(const Fact2d&)                           noexcept = 0;
    virtual void resize(const Dim2d&)                           noexcept = 0;
    virtual void translate(const Vec2d&)                        noexcept = 0;
    virtual void transform(const Vec2d&, f32, const Fact2d&)    noexcept = 0;

    virtual Vec2d center(void)          const noexcept = 0;
    virtual Dim2d size(void)            const noexcept = 0;
    virtual Dim2d realSize(void)        const noexcept = 0;
    virtual const Geometry& shape(void) const noexcept = 0;

    virtual void unclip(void)             noexcept = 0;
    virtual void clip(const Area&)        noexcept = 0;
    virtual bool clipped(void)      const noexcept = 0;
    virtual Area clip(void)         const noexcept = 0;

    virtual bool hasIntersected(const Geometry&)    const noexcept = 0;
    virtual bool hasIntersected(const TextureBase&) const noexcept;

public:
    void flipX(bool) noexcept;
    void flipY(bool) noexcept;

    bool isFlippedX(void) const noexcept;
    bool isFlippedY(void) const noexcept;

public:
    void draw(const Printable&) const noexcept override;
    void fill(const Printable&) const noexcept override;

protected:
    void _dirty(bool) const noexcept;

public:
    virtual ~TextureBase(void) = default;

private:
    friend class Window;
};


template<IsShape S> class Texture : public TextureBase {

protected:
    struct TextureData {
        SDL_Texture* texture{nullptr};
        Color        current_color{rmk::color::white};
    };

protected:
    S                                               m_shape;
    Area                                            m_srcrect{0,0,0,0};
    Vec2d                                           m_clip_pos{0};
    Dim2d                                           m_clip_size{0};
    Dim2d                                           m_real_size{0};
    Surface                                         m_surface;
    mutable std::vector<Vec2d>                      m_uvs;
    mutable std::map<SDL_Renderer*, TextureData>    m_textures;

protected:
    Texture(const S& shape) : m_shape(shape) {}

public:
    Texture(ssv, const S&);
    Texture(const Texture&);
    Texture& operator=(const Texture&);

public:
    Texture(Texture&&)               = default;
    Texture& operator=(Texture&&)    = default;

protected:
    void _copy(const Texture<S>&)                          noexcept;
    void _computeUVs(void)                           const noexcept override;
    SDL_Texture* _ownerTexture(SDL_Renderer*)        const noexcept override;
    void _applyColor(SDL_Renderer*, const Color&)    const noexcept override;
    void _calculateVertices(const Tracker<Window>&)  const noexcept override;

public:
    void rotate(f32)                                 noexcept override;
    void move(const Vec2d&)                          noexcept override;
    void scale(const Fact2d&)                        noexcept override;
    void resize(const Dim2d&)                        noexcept override;
    void translate(const Vec2d&)                     noexcept override;
    void transform(const Vec2d&, f32, const Fact2d&) noexcept override;

    Dim2d size(void)             const noexcept override;
    Vec2d center(void)           const noexcept override;
    Dim2d realSize(void)         const noexcept override;
    const Geometry& shape(void)  const noexcept override;

    void unclip(void)           noexcept override;
    void clip(const Area&)      noexcept override;
    Area clip(void)       const noexcept override;
    bool clipped(void)    const noexcept override;

    bool hasIntersected(const Geometry&) const noexcept override;

public:
    virtual ~Texture(void);

    friend class Window;
};


template<IsShape S>
using Image = Texture<S>;


class Sprite : public Image<Rectangle> {

public:
    Sprite(ssv, const Rectangle&);

public:
    ~Sprite (void) override = default;
};


struct GlyphAtlas {

public:
    struct AtlasData {
        SDL_Texture* texture{nullptr};
    };

public:
    i32                                   glyph_height{0};
    i32                                   baseline{0};
    std::map<char, Area>                  glyphs;
    std::map<SDL_Renderer*, AtlasData>    textures;

public:
    GlyphAtlas(void)                            = default;
    GlyphAtlas(const GlyphAtlas&)               = delete;
    GlyphAtlas& operator=(const GlyphAtlas&)    = delete;
    GlyphAtlas(GlyphAtlas&&)                    = default;
    GlyphAtlas& operator=(GlyphAtlas&&)         = default;

public:
    ~GlyphAtlas(void);
};

class FontManager {

private:
    struct FontEntry {
        TTF_Font*   font{nullptr};
        GlyphAtlas  atlas;
    };

private:
    std::map<std::string, FontEntry>    m_fonts;

private:
    FontManager(void)                             = default;
    FontManager(FontManager&&)                    = default;
    FontManager(const FontManager&)               = delete;
    FontManager& operator=(FontManager&&)         = default;
    FontManager& operator=(const FontManager&)    = delete;

public:
    void load(ssv, ssv, u8);
    const GlyphAtlas* atlas(ssv) const noexcept;

public:
    static FontManager& getInstance(void);

private:
    void _buildAtlas(FontEntry&, SDL_Renderer*);

public:
    ~FontManager(void);

private:
    friend class Text;
};


inline FontManager& font = FontManager::getInstance();


namespace anchor {
enum class x : u8 { left, center, right };
enum class y : u8 { top, middle, bottom };
} // namespace anchor

enum fmt : u8 {
    nl,
    tab,
    endl,
    flush
};

class Text : public Texture<Rectangle> {

private:
    TTF_Font*               m_font{nullptr};
    std::string             m_font_name{""};
    std::string             m_current_text{""};
    Vec2d                   m_anchor_pos{0};
    anchor::x               m_anchor_x{anchor::x::left};
    anchor::y               m_anchor_y{anchor::y::top};
    u16                     m_max_lengh{0};
    bool                    m_erase{false};

public:
    Text(const Text&);
    Text& operator=(const Text&);
    Text(ssv, Vec2d);


public:
    Text(Text&&)               = default;
    Text& operator=(Text&&)    = default;

public:
    void anchorX(anchor::x) noexcept;
    void anchorY(anchor::y) noexcept;

public:
    std::string text(void)   const noexcept;

    void clear(void);
    void append(fmt);
    void write(ssv);
    void append(ssv);

public:
    void maxLength(u16)        noexcept;
    u16  maxLength(void) const noexcept;

private:
    void _textCopy(const Text&);
    void _updateWidth(const GlyphAtlas&) noexcept;

public:
    virtual ~Text(void) = default;

private:
    friend class Window;
};

class Animation : public Sprite {

private:
    i8        m_current_clip{0};
    u8        m_loops_remaining{0};
    u8        m_spacing{0};
    u8        m_total_clips{0};
    bool      m_is_playing{false};
    bool      m_is_paused{false};
    fmax      m_timer{0.0};
    fmax      m_clip_duration{0.0};
    Vec2d     m_start_pos{0};
    Dim2d     m_clip_size{0};

public:
    Signal<> onFinish;
    Signal<> onRepeat;

public:
    Animation(const Animation&);
    Animation& operator=(const Animation&);
    Animation(ssv, const Rectangle&, u8, Dim2d, Vec2d = 0, u8 = 0);

public:
    Animation(Animation&&)                = default;
    Animation& operator=(Animation&&)     = default;

private:
    void _advance(void);
    void _animationCopy(const Animation&) noexcept;

public:
    void play(i8 = 0, u8 = 12)    noexcept;
    void pause(void)              noexcept;
    void resume(void)             noexcept;
    void stop(void)               noexcept;

public:
    ~Animation(void) override;

private:
    friend class Window;
    friend class AnimationManager;
};


class AnimationManager : public Updatable {

private:
    std::vector<Tracker<Animation>> m_animations;

private:
    AnimationManager(void)                               = default;
    AnimationManager(const AnimationManager&)            = delete;
    AnimationManager& operator=(const AnimationManager&) = delete;

public:
    void update(void) override;
    static AnimationManager& getInstance(void) noexcept;

private:
    void _registerAnimation(Animation*)   noexcept;
    void _unregisterAnimation(Animation*) noexcept;

private:
    friend class Animation;
};

inline AnimationManager& animation = AnimationManager::getInstance();

}//namespace rmk

#include <remake2d/template/texture.tpp>
#endif