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
template <typename T> struct lua_type_of<rmk::SmartArrayView<T>> : std::integral_constant<type, type::table> {};

namespace stack {

template <> struct unqualified_getter<rmk::SmartStringView> {
    static rmk::SmartStringView get(lua_State* L, int index, record& tracking) {
        return rmk::SmartStringView(unqualified_getter<std::string_view>{}.get(L, index, tracking));
    }
};

template <> struct unqualified_pusher<rmk::SmartStringView> {
    static int push(lua_State* L, const rmk::SmartStringView& v) {
        auto sv = v.view();
        lua_pushlstring(L, sv.data(), sv.size());
        return 1;
    }
};

template<typename T>
struct unqualified_getter<rmk::SmartArrayView<T>> {
    static rmk::SmartArrayView<T> get(lua_State* L, int index, record& tracking) {
        return rmk::SmartArrayView<T>(unqualified_getter<std::vector<std::remove_const_t<T>>>{}.get(L, index, tracking));
    }
};

template<typename T>
struct unqualified_pusher<rmk::SmartArrayView<T>> {
    static int push(lua_State* L, const rmk::SmartArrayView<T>& view) {
        return stack::push(L, as_table(view.vector()));
    }
};

} // namespace stack
} // namespace sol

#endif