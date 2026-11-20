#ifndef REMAKE2D_VERSION_
#define REMAKE2D_VERSION_

#define REMAKE2D_VERSION_MAJOR 0
#define REMAKE2D_VERSION_MINOR 4
#define REMAKE2D_VERSION_PATCH 0

namespace rmk {

enum class version : u8 {
    major = REMAKE2D_VERSION_MAJOR,
    minor = REMAKE2D_VERSION_MINOR,
    patch = REMAKE2D_VERSION_PATCH
};

} // namespace rmk

#endif