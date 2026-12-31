#ifndef REMAKE2D_SCRIPT_TPP_
#define REMAKE2D_SCRIPT_TPP_

namespace rmk {

namespace type {

template<typename T>
concept _HasAddition  = requires(const T& a, const T& b) { { a + b } -> std::same_as<T>; };

template<typename T>
concept _HasSubtraction    = requires(const T& a, const T& b) { { a - b } -> std::same_as<T>; };

template<typename T>
concept _HasMultiplication = requires(const T& a, const T& b) { { a * b } -> std::same_as<T>; };

template<typename T>
concept _HasDivision  = requires(const T& a, const T& b) { { a / b } -> std::same_as<T>; };

template<typename T>
concept _HasModulus   = requires(const T& a, const T& b) { { a % b } -> std::same_as<T>; };

template<typename T>
concept _HasEqual     = requires(const T& a, const T& b) { { a == b } -> std::convertible_to<bool>; };

template<typename T>
concept _HasLess      = requires(const T& a, const T& b) { { a < b } -> std::convertible_to<bool>; };

template<typename T>
concept _HasLessEqual = requires(const T& a, const T& b) { { a <= b } -> std::convertible_to<bool>; };

template<typename T>
concept _HasSize = requires (const T& a) { { a.size() } -> std::convertible_to<usize>; };

template<typename T>
concept _HasOS = requires(std::ostream& os, const T& a) { { os << a } -> std::convertible_to<std::ostream&>; };

} // namespace type

namespace detail {
    template<typename F> struct LuaGuard;

    template<typename R, typename... A>
    struct LuaGuard<std::function<R(A...)>> {
        static std::function<R(A...)> wrap(sol::protected_function f) {
            auto cb = std::make_shared<LuaCallback>(std::move(f));

            return [cb](A... args) -> R {
                if (!luaAlive) {
                    if constexpr (std::is_void_v<R>) return;
                    else return R{};
                }

                sol::protected_function call(cb->fn);
                sol::protected_function_result result = call(args...);
                if (!result.valid()) {
                    const sol::error e = result;
                    rmk_dynamicAssert(rmk::ScriptError, e.what());
                }
                if constexpr (!std::is_void_v<R>) return result.template get<R>();
            };
        }
    };

    template<typename T, typename M> struct RebindMember { using type = M; };

    template<typename T, typename R, typename C, typename... A>
    struct RebindMember<T, R (C::*)(A...)>                { using type = R (T::*)(A...); };
    template<typename T, typename R, typename C, typename... A>
    struct RebindMember<T, R (C::*)(A...) noexcept>       { using type = R (T::*)(A...) noexcept; };
    template<typename T, typename R, typename C, typename... A>
    struct RebindMember<T, R (C::*)(A...) const>          { using type = R (T::*)(A...) const; };
    template<typename T, typename R, typename C, typename... A>
    struct RebindMember<T, R (C::*)(A...) const noexcept> { using type = R (T::*)(A...) const noexcept; };

    template<typename T, typename M>
    constexpr auto bindTo(M m) { return static_cast<typename RebindMember<T, M>::type>(m); }
}

struct _LuaBinding {
    template<typename T, typename... A>
    static void bind(SolState::Type& ut, void(*)(A...)) {
        const auto add = [&ut](const char* name, signal::edgemode mode) {
            ut[name] = [mode](T& target, sol::protected_function cond, A... args) {
                target._bindMain(detail::LuaGuard<typename T::Condition>::wrap(std::move(cond)), mode, args...);
            };
        };
        add("bind",        signal::edgemode::level);
        add("bindRising",  signal::edgemode::rising);
        add("bindFalling", signal::edgemode::falling);
        add("bindChange",  signal::edgemode::both);
    }
};

template<typename T, typename... Ctors, typename B, typename... Fields>
void SolState::registerType(ssv name, std::function<void(SolState::Type&)> init, B base_tuple, Fields... fields) {
    if (m_loaded_types.find(std::string(name)) != m_loaded_types.end()) {
        rmk_dynamicAssert(rmk::ScriptError, (std::string(error::script::type_already_registered) + " : " + name.data()));
    }

    if constexpr (sizeof...(Ctors) == 0) {
        std::apply([this, &name, &fields...](auto&&... unpacked_args) {
            m_state.new_usertype<T>(name.data(), sol::no_constructor,
                std::forward<decltype(unpacked_args)>(unpacked_args)...,
                std::forward<Fields>(fields)...
            );
        }, std::forward<B>(base_tuple));
    } else {
        std::apply([this, &name, &fields...](auto&&... unpacked_args) {
            m_state.new_usertype<T>(name.data(),
                sol::constructors<Ctors...>(),
                sol::call_constructor, sol::constructors<Ctors...>(),
                std::forward<decltype(unpacked_args)>(unpacked_args)...,
                std::forward<Fields>(fields)...
            );
        }, std::forward<B>(base_tuple));
    }

    SolState::Type ut = m_state[name.data()];
    _placeInTable(name, ut);

    _generateOperator<T>(ut);
    _generateSpecialType<T>(ut);

    if (init) init(ut);

    m_loaded_types.insert(std::string(name));
}

template<typename T>
void SolState::_generateSpecialType(SolState::Type& ut) noexcept {

    if constexpr (IsSignal<T>) {
        using Slot = typename T::Function;
        ut["join"]         = [](T& target, sol::protected_function f) { target.join(detail::LuaGuard<Slot>::wrap(std::move(f))); };
        ut["joinOnce"]     = [](T& target, sol::protected_function f) { target.joinOnce(detail::LuaGuard<Slot>::wrap(std::move(f))); };
        ut["joinPriority"] = [](T& target, sol::protected_function f) { target.joinPriority(detail::LuaGuard<Slot>::wrap(std::move(f))); };
        ut["emit"]         = detail::bindTo<T>(&T::emit);
        _LuaBinding::bind<T>(ut, typename T::FunctionPointer{nullptr});
        ut["start"]       = detail::bindTo<T>(&T::start);
        ut["stop"]        = detail::bindTo<T>(&T::stop);
        ut["count"]       = detail::bindTo<T>(&T::count);
        ut["reserve"]     = detail::bindTo<T>(&T::reserve);
    } else if constexpr (Is2DUnit<T>) {
        ut["min"]   = &T::min;
        ut["max"]   = &T::max;
        ut["clamp"] = &T::clamp;
        ut["abs"]   = &T::abs;
        ut["ceil"]  = &T::ceil;
        ut["swap"]  = &T::swap;
        ut["sign"]  = &T::sign;
        ut["floor"] = &T::floor;
        ut["round"] = &T::round;
    } else if constexpr (IsTracker<T>) {
        ut["locate"] = [](T& self) { return self.locate(); };
    }

}

template<typename T>
void SolState::_generateOperator(SolState::Type& ut) noexcept {

    if constexpr (type::_HasAddition<T>) {
        ut[sol::meta_function::addition] = [](const T& a, const T& b) -> T { return a + b; };
    }
    if constexpr (type::_HasSubtraction<T>) {
        ut[sol::meta_function::subtraction] = [](const T& a, const T& b) -> T { return a - b; };
    }
    if constexpr (type::_HasMultiplication<T>) {
        ut[sol::meta_function::multiplication] = [](const T& a, const T& b) -> T { return a * b; };
    }
    if constexpr (type::_HasDivision<T>) {
        ut[sol::meta_function::division] = [](const T& a, const T& b) -> T { return a / b; };
    }
    if constexpr (type::_HasModulus<T>) {
        ut[sol::meta_function::modulus] = [](const T& a, const T& b) -> T { return a % b; };
    }

    if constexpr (type::_HasEqual<T>) {
        ut[sol::meta_function::equal_to] = [](const T& a, const T& b) -> bool { return a == b; };
    }
    if constexpr (type::_HasLess<T>) {
        ut[sol::meta_function::less_than] = [](const T& a, const T& b) -> bool { return a < b; };
    }
    if constexpr (type::_HasLessEqual<T>) {
        ut[sol::meta_function::less_than_or_equal_to] = [](const T& a, const T& b) -> bool { return a <= b; };
    }

    if constexpr (type::_HasSize<T>) {
        ut[sol::meta_function::length] = [](const T& a) -> usize { return a.size(); };
    }

    if constexpr (type::_HasOS<T>) {
        ut[sol::meta_function::to_string] = [](const T& a) -> std::string {
            std::ostringstream oss;
            oss << a;
            return oss.str();
        };
    }

}

template<typename T, typename... Ctors, typename B, typename... Fields>
void SolState::_registerEngineType(ssv name, std::function<void(SolState::Type&)> init, B base_tuple, Fields... fields) {
    registerType<T, Ctors...>(std::string("rmk::") + std::string(name), init, base_tuple, fields...);
}

template<typename T>
void SolState::loadVar(ssv id, T& data) noexcept {
    m_state[id.data()] = &data;
}

template<typename T>
T Script::get(ssv id) {
    return m_env[id.data()].get<T>();
}

} // namespace rmk
#endif