#include <remake2d/data.hpp>

#include <utility>
#include <stdio.h>
#include <fstream>

using Json = nlohmann::json;

namespace rmk {

Json Data::_toJson(void) const {
    return std::visit([](const auto& v) -> Json {
        using T = std::decay_t<decltype(v)>;

        if constexpr (std::is_same_v<T, std::map<std::string, Data>>) {
            Json obj;
            for (const auto& [k, d] : v)
                obj[k] = d._toJson();
            return obj;
        }
        else if constexpr (std::is_same_v<T, std::vector<Data>>) {
            Json arr = Json::array();
            for (const auto& d : v) arr.push_back(d._toJson());
            return arr;
        }
        else if constexpr (std::is_same_v<T, Vec2d>) {
            return Json{{"x", v.x}, {"y", v.y}};
        }
        else if constexpr (std::is_same_v<T, Fact2d>) {
            return Json{{"x", v.x}, {"y", v.y}};
        }
        else if constexpr (std::is_same_v<T, Grid2d>) {
            return Json{{"x", v.x}, {"y", v.y}};
        }
        else if constexpr (std::is_same_v<T, Dim2d>) {
            return Json{{"w", v.w}, {"h", v.h}};
        }
        else if constexpr (std::is_same_v<T, Color>) {
            return Json{{"r", v.r}, {"g", v.g}, {"b", v.b}, {"a", v.a}};
        }
        else if constexpr (std::is_same_v<T, Area>) {
            return Json{{"x", v.x}, {"y", v.y}, {"w", v.w}, {"h", v.h}};
        }
        else if constexpr (std::is_same_v<T, Nil>) {
            return Json{};
        }
        else {
            return v;
        }
    }, value);
}

Data Data::_fromJson(const Json& j) {
    if (j.is_object()) {
        const auto numbers = [&j](std::initializer_list<const char*> keys) {
            if (j.size() != keys.size()) return false;
            for (const char* k : keys) {
                if (!j.contains(k) || !j[k].is_number()) return false;
            }
            return true;
        };

        if (numbers({"x", "y"}))
            return Data(Vec2d{j["x"].get<f32>(), j["y"].get<f32>()});
        if (numbers({"w", "h"}))
            return Data(Dim2d{j["w"].get<f32>(), j["h"].get<f32>()});
        if (numbers({"r", "g", "b", "a"}))
            return Data(Color{j["r"].get<byte>(), j["g"].get<byte>(), j["b"].get<byte>(), j["a"].get<byte>()});
        if (numbers({"x", "y", "w", "h"}))
            return Data(Area{j["x"].get<i32>(), j["y"].get<i32>(), j["w"].get<i32>(), j["h"].get<i32>()});

        std::map<std::string, Data> m;
        for (auto& [k, v] : j.items()) m[k] = _fromJson(v);
        return Data(std::move(m));
    }
    if (j.is_array()) {
        std::vector<Data> vec;
        for (const auto& v : j) vec.push_back(_fromJson(v));
        return Data(std::move(vec));
    }
    if (j.is_string())  return Data(j.get<std::string>());
    if (j.is_boolean())        return Data(j.get<bool>());
    if (j.is_number_float())   return Data(j.get<fmax>());
    if (j.is_number_integer()) return Data(j.get<imax>());

    return Data(0);
}


DataFile::DataFile(ssv file) : m_name(file) {
    if (!data.initialized()) data._init();
    std::filesystem::path p = data.root() + "/json";
    p /= std::string(file) + ".json";

    file::createParentPath(p.string());

    m_path = p.string();
}

bool DataFile::exist(void) const noexcept {
    return std::filesystem::exists(m_path);
}

void DataFile::remove(void) noexcept {
    std::error_code ec;
    std::filesystem::remove(m_path, ec);
}

std::string DataFile::path(void) const noexcept {
    return m_path;
}

std::string DataFile::name(void) const noexcept {
    return m_name;
}

SaveManager& SaveManager::getInstance(void) noexcept {
    static SaveManager instance;
    return instance;
}

void SaveManager::root(ssv folder) noexcept {
    m_root = std::string(folder);
    if (m_initialized) std::filesystem::create_directories(m_root);
}

std::string SaveManager::root(void) const noexcept {
    return m_root;
}

bool SaveManager::initialized(void) const noexcept {
    return m_initialized;
}

void DataFile::save(const Data& dat) {
    Json j = dat._toJson();
    std::ofstream file(m_path);
    file << j.dump(4);
}

static Json _parseFile(const std::string& path) {
    std::ifstream file(path);
    Json j = Json::parse(file, nullptr, false);
    rmk_dynamicAssertIf(j.is_discarded(), rmk::DataError, error::data::corrupted_file);
    return j;
}

void DataFile::load(Data& dat) {
    if (!std::filesystem::exists(m_path)) {
        rmk_dynamicAssert(rmk::DataError, error::data::file_not_found);
    }
    dat = Data::_fromJson(_parseFile(m_path));
}

void DataFile::save(const Savable& obj) {
    Data d = obj.sdata();
    Json j = d._toJson();
    std::ofstream file(m_path);
    file << j.dump(4);
}

void DataFile::load(Savable& obj) {
    if (!std::filesystem::exists(m_path)) {
        rmk_dynamicAssert(rmk::DataError, error::data::file_not_found);
    }
    Data d = Data::_fromJson(_parseFile(m_path));
    obj.ldata(d);
}

void SaveManager::_init(void) {
    std::error_code ec;
    std::filesystem::create_directories(m_root, ec);

    if (ec) rmk_dynamicAssert(DataError, std::string(error::data::directory_no_create) + " : " + ec.message());
    m_initialized = true;
}

} // namespace rmk