---
description: RE:MAKE 2D is a simple, expressive and complete C++20 2D game engine, with Lua scripting and Box2D physics.
---

# RE:MAKE 2D

![logo](assets/logo.png)

**A simple, expressive, and complete C++20 2D engine.**

---

<div class="grid cards" markdown>

- :material-code-braces:  Intuitive API

    ---

    An object-oriented API designed to be readable and pleasant to use,
    combination of **performance** and **simplicity** .

- :material-script-text:  Lua Scripting

    ---

    Native Lua integration via **sol2** with hot-reload,
    allowing you to modify your game's behavior **without recompiling**.

- :material-vector-square:  Built-in Physics

    ---

    Powered by **Box2D v3** — static and dynamic bodies,
    collisions, and ready-to-use physics signals.

- :material-content-save:  JSON Save System

    ---

    Simple save system with `rmk::DataFile` .
    implement `rmk::Savable` trait for save **your own types**.

</div>

---

## Quick Start

### On C++

```cpp
#include <remake2d/all/bases.hpp>

int main (void) {
    rmk::Window win;
    rmk::Circle circle(win.center(), 400);

    circle.color(rmk::color::cyan);

    rmk::loop.execute(win, [&]() {
        win.fill(circle);
    });
    rmk::loop.update();
}
```

### On Lua

```Lua
local win = rmk.Window()
local circle = rmk.Circle(win:center(), 400)

circle:color(rmk.color.cyan)

rmk.loop:execute(win, function()
    win:fill(circle)
end)

rmk.loop:update()
```

[GitHub :octicons-mark-github-24:](https://github.com/agemo-dev/remake2d){ .md-button }
[Get started :octicons-arrow-right-24:](home/about.md){ .md-button .md-button--primary }

---

!!! info
    **RE:MAKE 2D** is currently at **0.4.0 version (beta)**.
    The engine is functional but may contain bugs.
    Feel free to report an issue.