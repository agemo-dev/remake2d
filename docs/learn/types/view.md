# Type view

Type view is an essential feature for parameter management.

---

## Overview

In standard *C++*, there are several ways to represent contiguous data: `const char*` and
`std::string` for string literals, or `std::array` and `std::vector` for generic data.
If we want to write a function that accepts all these types, we might be tempted to write an overload for each case:

```cpp
void foo(const char*);
void foo(std::string);
// ...
```

but it requires implementing one overload per type! Which is itself very rigid if one wants to add a custom type later.

More advanced developers like to use standard view types such as `std::string_view` and `std::span`, but this approach has a constraint:
only **lvalues** can be passed to them.

```cpp
void foo (std::span<int>);

foo ({ 1, 2, 3 }); // error, unexpected rvalue

auto data = { 1, 2, 3 };
foo (data); // Ok
```

This isn't bad in itself, but it becomes boilerplate when you just want to pass a function return value or raw data.
To keep its API simple, *RE:MAKE 2D* offers its own view types: the **smart type views**.

---

## Smart type view

### SmartContainerView

All engine smart type views inherit from the base class `SmartContainerView`. It's a template class
and is reserved for internal use. Maybe it will become a public trait later? But for now, don't use
this to create your own view type!

It provides the following methods:

```cpp
template<typename DataType, typename ViewType, typename... OwnerTypes> class SmartContainerView;

// public iterator aliases
using const_iterator         = typename ViewType::iterator;
using iterator               = const_iterator;
using const_reverse_iterator = typename ViewType::reverse_iterator;
using reverse_iterator       = const_reverse_iterator;

inline ViewType        view (void) const noexcept; // get the underlying view
inline const DataType *data (void) const noexcept; // get raw pointer to the container data

inline usize size    (void) const noexcept; // get container size
inline bool empty    (void) const noexcept; // check if container is empty
inline bool acquired (void) const noexcept; // check if data has been acquired

inline operator ViewType (void) const noexcept; // implicit conversion to view type

// standard iterator methods
iterator               begin   (void) const noexcept;
iterator               end     (void) const noexcept;
const_iterator         cbegin  (void) const noexcept;
const_iterator         cend    (void) const noexcept;
reverse_iterator       rbegin  (void) const noexcept;
reverse_iterator       rend    (void) const noexcept;
const_reverse_iterator crbegin (void) const noexcept;
const_reverse_iterator crend   (void) const noexcept;
```

All its children inherit from these.

### SmartStringView

`SmartStringView` class is the first smart type view of this list. It's contained in the header **"remake2d/string.hpp"**.
Like `std::string_view`, it lets you pass any string literals to a function parameter, including rvalues.
Its constructor and additional methods are:

```cpp
template<IsBasicString T> SmartStringView(T&&);

std::string string (void) const; // make a string from the viewed data

// full comparison support (from view type)
bool operator==(const SmartStringView& other) const noexcept;
auto operator<=>(const SmartStringView& other) const noexcept;
```

From `SmartContainerView`, `ViewType` is `std::string_view` and `DataType` is `char`.

### SmartArrayView

`SmartArrayView` is a second smart type view. It's contained in the header **"remake2d/span.hpp"** and it's an equivalent of `std::span`.
Its internal architecture is more complex than `SmartStringView` but the principle is the same, though `DataType` is variadic:

```cpp
// public type aliases
using ConstType = const Data;
using MutType   = std::remove_const_t<Data>;

SmartArrayView(std::initializer_list<Data>);
template<typename T> requires IsBasicContainer<Data, T> SmartArrayView(T&&);

std::vector<MutType> vector (void) const; // make a vector from the viewed data
```

`ViewType` is `std::span`.


### Type aliases

Some type aliases are also available:

```cpp
// remake2d/string.hpp

using ssv    = SmartStringView;
using String = std::string;

// remake2d/span.hpp

template<typename T> using sav      = SmartArrayView<T>;
template<typename T> using Span     = std::span<T>;
template<typename T> using InitList = std::initializer_list<T>;
```

---

## Usage

For both smart type views, usage is the same:

### With `SmartStringView`

```cpp
void sendMessage(rmk::ssv msg);

std::string message = "hello world!";

sendMessage(message); // lvalue
sendMessage("hello world!"); // lvalue (raw const char * is not a rvalue)
sendMessage(std::string("hello world!")); // rvalue
```

### With `SmartArrayView`

```cpp
void saveID(rmk::sav<int> ids);

int ids [] = { 1, 2, 3 };

saveID(ids); // lvalue
saveID({ 1, 2, 3 }); // rvalue
```

### Combination of the two

```cpp
void sendNames(rmk::sav<rmk::ssv> names);

std::string name1 = "Bob";
std::string name2 = "John";

auto names1 = { "Bob", "John" };
auto names2 = { name1, name2  };

sendNames(names1);
sendNames(names2);
sendNames({ "Bob", "John" });
sendNames({ name1, name2  });
```

It's simpler and more versatile now!

---

[:octicons-arrow-left-24: Previous Chapter](color.md){ .md-button }
[Next Chapter :octicons-arrow-right-24:](trait.md){ .md-button .md-button--primary }