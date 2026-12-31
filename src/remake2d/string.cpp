#include <remake2d/string.hpp>

namespace rmk {

std::string SmartStringView::string (void) const {
    return std::string(view());
}

} // namespace rmk