#ifndef REMAKE2D_SCRIPT_
#define REMAKE2D_SCRIPT_

#include <remake2d/config/script.hpp>
#include <remake2d/concept.hpp>
#include <remake2d/tracker.hpp>
#include <remake2d/signal.hpp>
#include <remake2d/error.hpp>

#include <set>
#include <atomic>
#include <string>
#include <filesystem>

#define REMAKE2D_SCRIPT_VERSION_MAJOR 0
#define REMAKE2D_SCRIPT_VERSION_MINOR 3
#define REMAKE2D_SCRIPT_VERSION_PATCH 0

namespace sol {
    template <typename T>
    struct unique_usertype_traits<rmk::UnsafeTracker<T>> {
        static const bool value = false;
    };

    template <rmk::IsTrackable T>
    struct unique_usertype_traits<rmk::Tracker<T>> {
        static const bool value = false;
    };
}

namespace rmk {
namespace detail {

extern RMK_SCRIPT_API bool luaAlive;

struct LuaCallback {
    sol::reference fn;

    explicit LuaCallback(sol::protected_function f) : fn(std::move(f)) {}

    LuaCallback(const LuaCallback&)            = delete;
    LuaCallback& operator=(const LuaCallback&) = delete;

    ~LuaCallback() {
        if (!luaAlive) fn.abandon();
    }
};

} // namespace detail

namespace type {

template<typename... Bases> inline constexpr auto base = [] {
    if constexpr (sizeof...(Bases) == 0) {
        return std::tuple<>{};
    } else {
        return std::tuple{
            sol::base_classes_tag{},
            sol::bases<Bases...>()
        };
    }
}();

template <typename... Args> inline auto overload(Args&&... args) {
    return sol::overload(std::forward<Args>(args)...);
}

} // namespace type

class RMK_SCRIPT_API SolState {
public:
    using Type = sol::table;

private:
    sol::state                  m_state;
    sol::table                  m_table;
    bool                        m_is_init{false};
    std::set<std::string>       m_loaded_types;

private:
    SolState(void);
    SolState(SolState&&)                    = default;
    SolState(const SolState&)               = delete;
    SolState& operator=(SolState&&)         = default;
    SolState& operator=(const SolState&)    = delete;

private:
    void _placeInTable(ssv path, SolState::Type ut) noexcept;

public:
    template<typename T, typename... Ctors, typename B = const std::tuple<>, typename... Fields>
    void registerType(ssv, std::function<void(SolState::Type&)> = nullptr, B = rmk::type::base<>, Fields...);
    template<typename T> void loadVar(ssv id, T&) noexcept;

private:
    template<typename T> void _generateOperator(Type&)    noexcept;
    template<typename T> void _generateSpecialType(Type&) noexcept;

private:
    template<typename T, typename... Ctors, typename B = const std::tuple<>, typename... Fields>
    void _registerEngineType(ssv, std::function<void(SolState::Type&)> = nullptr, B = rmk::type::base<>, Fields...);

public:
    std::string version(void)     const noexcept;
    std::string loadedTypes(void) const noexcept;
    bool isLoadedType(ssv)        const noexcept;

public:
    static SolState& getInstance(void) noexcept;

public:
    ~SolState(void);

private:
    friend class Script;
    friend class System;
    friend class SolStateConfig;
};

inline SolState& script = SolState::getInstance();


class RMK_SCRIPT_API Script : public Trackable {

private:
    sol::environment                m_env;
    std::string                     m_file;
    std::filesystem::file_time_type m_last_write_time;

public:
    Signal<> onFileChanged;

public:
    Script(ssv);
    Script(Script&&)                    = default;
    Script(const Script&)               = delete;
    Script& operator=(Script&&)         = default;
    Script& operator=(const Script&)    = delete;

public:
    void update(void);
    template<typename T> T get(ssv);
};

} // namespace rmk

#include <remake2d/template/script.tpp>

#endif