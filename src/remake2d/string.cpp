#include <remake2d/string.hpp>

namespace rmk {

std::string SmartStringView::string (void) const noexcept {
    return std::string(view());
}

} // namespace rmk