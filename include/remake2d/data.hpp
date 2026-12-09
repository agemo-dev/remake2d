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

    Data(sav<std::pair<std::string, Data>> list)
        : value(std::map<std::string, Data>(list.begin(), list.end())) {}

public:
    static Data map(sav<std::pair<std::string, Data>> list) {
        return Data(list);
    }

    static Data list(sav<Data> items) {
        return Data(std::vector<Data>(items.begin(), items.end()));
    }

public:
    const Data& operator[](ssv key) const {
        const auto& m = std::get<std::map<std::string, Data>>(value);
        auto it = m.find(std::string(key));
        rmk_dynamicAssertIf(it == m.end(), DataError, error::data::invalid_field);
        return it->second;
    }

    const Data& operator[](const char* key) const {
        return (*this)[ssv(key)];
    }

    const Data& operator[](usize idx) const {
        const auto& v = std::get<std::vector<Data>>(value);
        rmk_dynamicAssertIf(idx >= v.size(), DataError, error::data::invalid_field);
        return v[idx];
    }

    template<typename T>
    T get(ssv key) const {
        const Data& d = (*this)[key];
        if (!std::holds_alternative<T>(d.value)) throw DataError(error::data::invalid_type);
        return std::get<T>(d.value);
    }

    template<typename T>
    operator T () const {
        rmk_dynamicAssertIf(!std::holds_alternative<T>(value), DataError, error::data::invalid_type);
        return std::get<T>(value);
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