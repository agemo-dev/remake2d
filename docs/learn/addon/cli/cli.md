# RE:MAKE-CLI

Sometimes you just want to try an idea. No C++ project, no CMake, only a Lua file and a window on screen: that's exactly what `rmk` is for.
It comes with the engine (`BUILD_REMAKE_CLI`, on by default) and is installed next to it.

```bash
rmk game              # runs "game", "game.rmk" or "game.lua"
rmk scripts/main.lua  # runs that exact file
```

---

## Options

| Option | What it does |
|---|---|
| `-h`, `--help` | shows the help |
| `-v`, `--version` | shows the engine, script and CLI versions |
| `-p <path>`, `--prefix=<path>` | remembers a folder to look for scripts in |
| `-l`, `--list` | lists your prefixes |
| `-r`, `--reset` | forgets every prefix |

---

## Prefixes

Tired of typing long paths? Register your scripts folder once and call them by name from anywhere:

```bash
rmk -p ~/games

# finds ~/games/snake.lua
rmk snake
```

Absolute paths and `~/` both work. A relative path is searched from the current folder first, then from your home folder.

---

[:octicons-arrow-left-24: Previous chapter](../script/lua.md){ .md-button }