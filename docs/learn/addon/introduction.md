# Add-ons

The engine does one job: making your game run. Everything which is nice to have, but not needed by every game, lives next to it as an
**add-on**. That way you only pay for what you actually use.

An add-on is a small project of its own, built on top of RE:MAKE 2D. It has its own version and can have its own licence. You'll find them
all in the `addon/` folder of the repository.

| Add-on | What it brings | CMake option |
|---|---|---|
| **RE:MAKE-SCRIPT** | write your game in Lua and reload it without recompiling | `BUILD_REMAKE_SCRIPT` |
| **RE:MAKE-CLI** | the `rmk` command, which runs a Lua script straight from the terminal | `BUILD_REMAKE_CLI` |

---

## They're optional

Add-ons are built by default, and you can switch any of them off when you configure the engine:

```bash
cmake .. -DBUILD_REMAKE_SCRIPT=OFF -DBUILD_REMAKE_CLI=OFF
```

!!! note
    `rmk` runs Lua scripts, so it needs RE:MAKE-SCRIPT. If you turn the script add-on off, turn the CLI off too.

---

## Using one in your project

Building an add-on doesn't force it into your game. You ask for it with `COMPONENTS`:

```cmake
find_package(remake2d REQUIRED)                        # the engine alone
find_package(remake2d REQUIRED COMPONENTS Script)      # the engine and RE:MAKE-SCRIPT
find_package(remake2d REQUIRED COMPONENTS All)         # every add-on which was built

target_link_libraries(your_project PRIVATE remake2d::remake2d)
```

RE:MAKE-CLI is a program, not a library, so there's nothing to link: once installed, just type `rmk`.

---

[Next: RE:MAKE-SCRIPT :octicons-arrow-right-24:](script/script.md){ .md-button .md-button--primary }