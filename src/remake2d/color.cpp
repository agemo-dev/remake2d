#include <remake2d/color.hpp>
#include <remake2d/utility.hpp>

#include <SDL2/SDL.h>

namespace rmk {

Color::operator HSL (void) const noexcept { return color::RGBToHSL(*this); }
Color::operator SDL_Color (void) const noexcept { return SDL_Color{ r, g, b, a }; }

HSL::operator Color (void) const noexcept { return color::HSLToRGB(*this); }

} // namespace rmk