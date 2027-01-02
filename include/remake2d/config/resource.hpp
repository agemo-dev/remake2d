#ifndef REMAKE2D_RESSOURCE_
#define REMAKE2D_RESSOURCE_

#include <memory>

#include <remake2d/system.hpp>
#include <remake2d/config/sdl.hpp>
#include <remake2d/config/forward.hpp>

namespace rmk {

inline void _resourceFreeSurface(SDL_Surface* s)  { sdl.freeSurface(s); }
inline void _resourceFreeChunk(Mix_Chunk* c)      { sdl.freeChunk(c);   }
inline void _resourceFreeMusic(Mix_Music* m)      { sdl.freeMusic(m);   }

template<typename T, void(*F)(T*)> struct Resource {
private:
    rmk_systemGuard;
    std::shared_ptr<T> m_data;

public:
    Resource(T*);
    Resource(void) = default;

    T*   get(void) const noexcept        { return m_data.get(); }
    T*   operator->(void) const noexcept { return m_data.get(); }
    explicit operator bool(void) const noexcept { return m_data != nullptr; }

    void reset(T* = nullptr);
};

using Surface = Resource<SDL_Surface, _resourceFreeSurface>;
using CHK     = Resource<Mix_Chunk,   _resourceFreeChunk>;
using MUS     = Resource<Mix_Music,   _resourceFreeMusic>;

} // namespace rmk

#endif

#include <remake2d/template/config/resource.tpp>
