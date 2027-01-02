# Lua Tests

This folder contains scripts that exercise the engine through its Lua binding, mainly to check its visual behavior.

---

## Usage

The simplest way to run them is through the *RE:MAKE-CLI* add-on:

```bash
# From the root of the cloned repository
rmk tests/lua/shape

# Or by setting a prefix first
rmk --prefix=<root>
```

---

## About these tests

They are meant to check the engine's **logic**, not to measure its performance (see profiling for that).

These are **visual** tests, judged by eye when running the script: they don't verify anything automatically, so they aren't run in CI.