#include <remake2d/vector.hpp>

#include <SDL2/SDL.h>

namespace rmk {

Vec2d::operator  Fact2d(void)     const noexcept { return Fact2d{ x , y }; }
Vec2d::operator  Grid2d(void)     const noexcept { return Grid2d{ (usize)x , (usize)y }; }
Vec2d::operator  SDL_FPoint(void) const noexcept { return SDL_FPoint{ x, y }; }
Fact2d::operator SDL_FPoint(void) const noexcept { return SDL_FPoint{ x, y }; }
Grid2d::operator SDL_Point(void)  const noexcept { return SDL_Point{ (int)x, (int)y }; }

Fact2d Fact2d::absolute(void) const noexcept {
    return {
        std::abs(x),
        std::abs(y)
    };
}

Fact2d Fact2d::epsilon(void) const noexcept {
    return {
        x < 1e-4f ? x > -1e-4f && x < 0.f ? -1e-4f : 1e-4f : x,
        y < 1e-4f ? y > -1e-4f && y < 0.f ? -1e-4f : 1e-4f : y
    };
}

} // namespace rmk