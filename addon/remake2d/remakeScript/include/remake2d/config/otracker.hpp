#ifndef REMAKE2D_SCRIPT_OTRACKER_
#define REMAKE2D_SCRIPT_OTRACKER_


namespace skip {

template<IsTrackable T> bool operator==(const T& a, const T& b) {

    if constexpr ( requires(const T& a) { { a.operator==(b) } -> std::convertible_to<bool>; } ) {
        return a.operator==(b);
    } else {
        return a.tracker() == b.tracker();
    }

}

} // namespace skip

namespace sol {
template <> struct is_container<rmk::SmartStringView> : std::false_type {};
template <typename T> struct is_container<rmk::SmartArrayView<T>> : std::false_type {};


template <> struct lua_type_of<rmk::SmartStringView> : std::integral_constant<type, type::string> {};

namespace stack {

template <> struct unqualified_getter<rmk::SmartStringView> {
    static rmk::SmartStringView get(lua_State* L, int index, record& tracking) {
        tracking.use(1);
        std::size_t len = 0;
        const char* s   = lua_tolstring(L, index, &len);
        return rmk::SmartStringView(std::string_view(s, len));
    }
};

template <> struct unqualified_pusher<rmk::SmartStringView> {
    static int push(lua_State* L, const rmk::SmartStringView& v) {
        auto sv = v.view();
        lua_pushlstring(L, sv.data(), sv.size());
        return 1;
    }
};

} // namespace stack
} // namespace sol

#endif