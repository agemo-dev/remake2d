# Numeric Types

---

## Overview

**RE:MAKE 2D** offers a wide variety of numeric types available in the
header **"remake2d/numeric.hpp"**. These support all the mathematical operations
and are organized as follows:

```cpp
using byte = std::uint8_t;
using rune = std::uint16_t;

using i8  = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using ptrdiff = std::ptrdiff_t;
using addr    = std::uintptr_t;
using usize   = std::size_t;

using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using imax = std::intmax_t;
using umax = std::uintmax_t;

using ileast8  = std::int_least8_t;
using ileast16 = std::int_least16_t;
using ileast32 = std::int_least32_t;
using ileast64 = std::int_least64_t;

using ifast8  = std::int_fast8_t;
using ifast16 = std::int_fast16_t;
using ifast32 = std::int_fast32_t;
using ifast64 = std::int_fast64_t;

using uleast8  = std::uint_least8_t;
using uleast16 = std::uint_least16_t;
using uleast32 = std::uint_least32_t;
using uleast64 = std::uint_least64_t;

using ufast8  = std::uint_fast8_t;
using ufast16 = std::uint_fast16_t;
using ufast32 = std::uint_fast32_t;
using ufast64 = std::uint_fast64_t;

using f32  = float;
using f64  = double;
using fmax = long double;
```
---

## Usage

```cpp
#include <remake2d/numeric.hpp>

int main(void) {

    rmk::i32 signed_integer          = 42000; // stored on 32 bits
    rmk::u64 unsigned_long_integer   = 200;   // stored on 64 bits
    rmk::ifast32 fast_integer        = 2300;  // stored on 32 bits with fast access

    rmk::byte byt   = 100;      // stored on 8 bits, equivalent to a char
    rmk::rune run   = 50000;    // stored on 16 bits
    rmk::f32 flt    = 25.4f;    // stored on 32 bits
    rmk::f64 dbl    = 45.03005; // stored on 64 bits

}
```

!!! info
    The `byte` and `rune` types are equivalent to `u8` and `u16`.

!!! warning
    The `f32` and `f64` types are mostly stored on **32 and 64 bits**, but
    this may vary in rare cases.

---

## Type category

| Category | Type |
|---|---|
|Signed integers | `i8`, `i16`, `i32`, `i64`, `imax` |
|Signed least integers | `ileast8`, `ileast16`, `ileast32`, `ileast64` |
|Unsigned integers | `byte`, `rune`, `u8`, `u16`, `u32`, `u64`, `umax` |
|Unsigned least integers | `uleast8`, `uleast16`, `uleast32`, `uleast64` |
|Signed fast integers | `ifast8`, `ifast16`, `ifast32`, `ifast64` |
|Unsigned fast integers | `ufast8`, `ufast16`, `ufast32`, `ufast64` |
|Floating-point | `f32`, `f64`, `fmax` |
|Pointers and size | `usize`, `ptrdiff`, `addr` |

---

[:octicons-arrow-left-24: Previous chapter](../introduction/install.md){ .md-button }
[Next chapter :octicons-arrow-right-24:](vector.md){ .md-button .md-button--primary }