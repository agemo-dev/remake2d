# Signal

Signals are essential objects for communication between modules, notably for **physics** and **events**, as well as for **timers**.

---

## Overview

Signals are represented by the `Signal` class, contained in the header **"remake2d/signal.hpp"**. They allow calling every **connected** or **joined** function upon **emission**.

```cpp
Signal<Args...> signal; // Args = types of arguments passed to connected functions
```

---

## Methods

The methods of the `Signal` class are the following:

```cpp
// Type alias
using FunctionPointer = void (*)(Args...);
using Function        = std::function<void(Args...)>;
using Condition       = std::function<bool(void)>;

// Connection management
void connect(FunctionPointer);         // connect a free function (persistent)
void disconnect(FunctionPointer);      // disconnect a free function
void connectOnce(FunctionPointer);     // connect a free function (one shot)
void connectPriority(FunctionPointer); // connect a free function with priority

void join(Function);                   // move-connect a std::function (persistent)
void joinOnce(Function);               // move-connect a std::function (one shot)
void joinPriority(Function);           // move-connect with priority execution order

void enablePriority(FunctionPointer);   // promote a normal function to priority
void disablePriority(FunctionPointer);  // demote a priority function to normal

// Emission
void emit(Args... args);                // manually trigger all connected callbacks

// Automatic emission (condition-based)
void bind(Condition cond, Args... defaultArgs);        // emit every frame while condition is true
void bindRising(Condition cond, Args... defaultArgs);  // emit once when condition becomes true
void bindFalling(Condition cond, Args... defaultArgs); // emit once when condition becomes false
void bindChange(Condition cond, Args... defaultArgs);  // emit on every condition change

// Lifecycle
void  start(void);          // activate the signal
void  stop(void);           // deactivate the signal
usize count(void) const;    // number of connected slots
void  reserve(usize size);  // pre-allocate internal storage
```

!!! info
    Priority slots and regular ones are called first. Within the same priority level, execution order follows the order of connection.

---

## Usage

### Manual emission

The simplest use case , connect a function and emit manually:

```cpp
rmk::Signal<f32> onHealthChanged;

onHealthChanged.join([](f32 hp) {
    std::cout << "HP : " << hp << std::endl;
});

onHealthChanged.emit(75.0f);
```

### Automatic emission

Signals can be bound to a condition and emit automatically each frame:

```cpp
void playWarningSound(void) {
    // play sound
}

rmk::Signal<> onLowHealth;

onLowHealth.bind([&]() { return hp < 20.0f; });
onLowHealth.connect(playWarningSound);
```

You can also control the edge detection:

```cpp
onLowHealth.bindRising([&]()  { return hp < 20.0f; }); // fires once when hp drops below 20
onLowHealth.bindFalling([&]() { return hp < 20.0f; }); // fires once when hp goes back above 20
onLowHealth.bindChange([&]()  { return hp < 20.0f; }); // fires on both transitions
```

### Priority

Priority slots are called before regular ones, useful for engine-critical callbacks:

```cpp
onHealthChanged.joinPriority([&](f32 hp) { updateHUD(hp); }); // called first
onHealthChanged.join([&](f32 hp) { checkDeath(hp); });        // called after
```

### One-shot connection

```cpp
onHealthChanged.joinOnce([](f32 hp) {
    std::cout << "First hit at : " << hp << std::endl;
}); // disconnected automatically after first emission
```

---

## Property

| Type | Copiable | Movable | Bases and Traits |
|---|---|---|---|
| SignalBase | Yes | Yes | Trackable |
| Signal | Yes | Yes | SignalBase |

---

[:octicons-arrow-left-24: Previous chapter](error.md){ .md-button }
[Next chapter :octicons-arrow-right-24:](event.md){ .md-button .md-button--primary }