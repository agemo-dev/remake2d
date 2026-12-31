#ifndef REMAKE2D_DATA_
#define REMAKE2D_DATA_

#include <remake2d/area.hpp>
#include <remake2d/span.hpp>
#include <remake2d/error.hpp>
#include <remake2d/color.hpp>
#include <remake2d/vector.hpp>
#include <remake2d/string.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/concept.hpp>
#include <remake2d/json/json.hpp>
#include <remake2d/private/struct.hpp>

#include <map>
#include <list>
#include <span>
#include <vector>
#include <cmath>
#include <limits>
#include <optional>
#include <type_traits>
#include <initializer_list>
#include <string>
#include <variant>
#include <utility>
#include <algorithm>
#include <filesystem>


namespace rmk {

inline static constexpr const char *DATA_DEFAULT_ROOT = "data/remake2d/";

struct Data {

public:
    using Value = std::variant<
        Nil,
        byte,
        rune,
        imax,
        fmax,
        bool,
        Vec2d,
        Fact2d,
        Grid2d,
        Dim2d,
        Color,
        Area,
        std::string,
        std::vector<Data>,
        std::map<std::string, Data>
    >;

public:
    Value value;

private:
    template<typename T, typename V> struct _Holds;
    template<typename T, typename... A> struct _Holds<T, std::variant<A...>> : std::bool_constant<(std::is_same_v<T, A> || ...)> {};

public:
    Data(void)                  : value(0) {}
    Data(Nil v)                 : value(v) {}
    Data(byte v)                : value(v) {}
    Data(rune v)                : value(v) {}
    Data(imax v)                : value(v) {}
    Data(fmax v)                : value(v) {}
    Data(bool v)                : value(v) {}
    Data(Vec2d v)               : value(v) {}
    Data(Fact2d v)              : value(v) {}
    Data(Grid2d v)              : value(v) {}
    Data(Dim2d v)               : value(v) {}
    Data(Color v)               : value(v) {}
    Data(Area v)                : value(v) {}
    Data(int v)                 : value((imax)v) {}
    Data(unsigned int v)        : value((imax)v) {}
    Data(std::vector<Data> v)   : value(std::move(v))         {}
    Data(ssv v)                 : value(std::string(v))       {}
    Data(std::map<std::string, Data> v) : value(std::move(v)) {}

    Data(sav<std::pair<std::string, Data>> items)
        : value(std::map<std::string, Data>(items.begin(), items.end())) {}

public:
    static Data map(sav<std::pair<std::string, Data>> items) {
        return Data(items);
    }

    static Data list(sav<Data> items) {
        return Data(std::vector<Data>(items.begin(), items.end()));
    }

public:
    const Data& operator[](ssv key) const {
        const auto* m = std::get_if<std::map<std::string, Data>>(&value);
        rmk_dynamicAssertIf(!m, DataError, error::data::invalid_type);
        auto it = m->find(std::string(key));
        rmk_dynamicAssertIf(it == m->end(), DataError, error::data::invalid_field);
        return it->second;
    }

    const Data& operator[](const char* key) const {
        return (*this)[ssv(key)];
    }

    const Data& operator[](usize idx) const {
        const auto* v = std::get_if<std::vector<Data>>(&value);
        rmk_dynamicAssertIf(!v, DataError, error::data::invalid_type);
        rmk_dynamicAssertIf(idx >= v->size(), DataError, error::data::invalid_field);
        return (*v)[idx];
    }

    template<typename T>
    std::optional<T> _as(void) const {
        if constexpr (_Holds<T, Value>::value) {
            if (const T* v = std::get_if<T>(&value)) return *v;
        }
        if constexpr (std::is_arithmetic_v<T> && !std::is_same_v<T, bool>) {
            return std::visit([](const auto& v) -> std::optional<T> {
                using V = std::decay_t<decltype(v)>;
                if constexpr (std::is_arithmetic_v<V> && !std::is_same_v<V, bool>) {
                    if constexpr (std::is_integral_v<T>) {
                        const fmax x = (fmax)v;
                        if (x != std::floor(x) || x < (fmax)std::numeric_limits<T>::lowest()
                                               || x > (fmax)std::numeric_limits<T>::max()) return std::nullopt;
                    }
                    return (T)v;
                } else {
                    return std::nullopt;
                }
            }, value);
        } else if constexpr (std::is_same_v<T, Fact2d> || std::is_same_v<T, Grid2d>) {
            const Vec2d* v = std::get_if<Vec2d>(&value);
            if (v && (std::is_same_v<T, Fact2d> || (v->x >= 0 && v->y >= 0)))
                return T((decltype(T::x))v->x, (decltype(T::y))v->y);
        }
        return std::nullopt;
    }

    template<typename T>
    T get(ssv key) const {
        const std::optional<T> v = (*this)[key]._as<T>();
        if (!v) throw DataError(error::data::invalid_type);
        return *v;
    }

    template<typename T>
    operator T () const {
        const std::optional<T> v = _as<T>();
        rmk_dynamicAssertIf(!v, DataError, error::data::invalid_type);
        return *v;
    }

    nlohmann::json _toJson(void) const;
    static Data _fromJson(const nlohmann::json&);
};


class Savable {

public:
    virtual Data    sdata(void) const  = 0;
    virtual void    ldata(const Data&) = 0;

public:
    rmk_heritableBaseClass(Savable);
};


class SaveManager;

class DataFile {

private:
    std::string    m_name;
    std::string    m_path;

public:
    explicit DataFile(ssv);

    DataFile(const DataFile&)            = default;
    DataFile(DataFile&&)                 = default;
    DataFile& operator=(DataFile&&)      = default;
    DataFile& operator=(const DataFile&) = default;

    void load(Data&);
    void save(const Data&);
    void load(Savable&);
    void save(const Savable&);

    void remove(void)            noexcept;
    bool exist(void)       const noexcept;
    std::string path(void) const noexcept;
    std::string name(void) const noexcept;

private:
    template<IsSavable T> friend rmk::DataFile& operator>>(rmk::DataFile&, T&);
    template<IsSavable T> friend rmk::DataFile& operator<<(rmk::DataFile&, const T&);
};


class SaveManager {

private:
    bool               m_initialized{false};
    std::string        m_root{DATA_DEFAULT_ROOT};

private:
    SaveManager(void) = default;
    SaveManager(const SaveManager&)            = delete;
    SaveManager& operator=(const SaveManager&) = delete;

public:
    std::string root(void)          const noexcept;
    bool initialized(void)          const noexcept;
    void root(ssv)                        noexcept;
    static SaveManager& getInstance(void) noexcept;

private:
    void _init(void);

private:
    friend class DataFile;
};

inline SaveManager& data = SaveManager::getInstance();

} // namespace rmk
#endif