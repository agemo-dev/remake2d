#include <remake2d/data.hpp>
#include <remake2d/error.hpp>
#include <remake2d/script.hpp>
#include <remake2d/utility.hpp>

#include <format>
#include <filesystem>
#include <vector>
#include <string>
#include <cstdlib>
#include <sstream>
#include <iostream>
#include <string_view>


using rmk::RunTimeError, rmk::nil;

#define REMAKE2D_CLI_VERSION_MAJOR 0
#define REMAKE2D_CLI_VERSION_MINOR 1
#define REMAKE2D_CLI_VERSION_PATCH 0

rmk_defineErrorType(BadArgumentError, RunTimeError);


namespace error {
constexpr const char * bad_arg_count        = "too many arguments given";
constexpr const char * prefix_path_no_found = "no path exist from";
constexpr const char * no_reference_found   = "no reference found for";
} // namespace error

constexpr const char * PREFIX_FILE_PATH = "CLI/prefixes";

[[nodiscard]] std::string myVersion (void) {
    std::ostringstream oss;
    oss << REMAKE2D_CLI_VERSION_MAJOR << "."
        << REMAKE2D_CLI_VERSION_MINOR << "."
        << REMAKE2D_CLI_VERSION_PATCH;
    return oss.str();
}

void printHelp (void) {
    std::cout <<
R"(
RE:MAKE-CLI for RE:MAKE 2D
==========================

rmk runs a Lua script with the RE:MAKE 2D engine,
without having to write a C++ program first.

USAGE
  rmk <script>      Run a script
  rmk <option>      Run one of the options below
  rmk               Show this help

OPTIONS
  -h, --help        Show this help and exit
  -v, --version     Show the versions and exit
  -p, --prefix      Add a prefix : -p <path> or -p=<path>
  -l, --list        List all registered prefixes
  -r, --reset       Delete all prefixes

HOW <script> IS RESOLVED
  rmk tries these names, in order, and runs the first one that exists:
    1. <script>           (exactly as typed)
    2. <script>.rmk
    3. <script>.lua

  If a prefix is set:
    4. <prefix>/<script>
    5. <prefix>/<script>.rmk
    6. <prefix>/<script>.lua

EXAMPLES
  rmk game              Runs "game", "game.rmk" or "game.lua"
  rmk scripts/main.lua  Runs that exact file
  rmk -v                Prints the versions
  rmk -p my/root        Add a new prefix

LINKS
  GitHub : https://github.com/agemo-dev/remake2d/
  Docs   : https://agemo-dev.github.io/remake2d/
)"
    << std::flush;
}

void printVersion (void) {
    std::cout << "RE:MAKE 2D     : " << rmk::currentVersion() << '\n'
              << "RE:MAKE-SCRIPT : " << rmk::script.version() << '\n'
              << "RE:MAKE-CLI    : " << myVersion()
              << std::endl;
}

[[nodiscard]] std::string foundFile (std::string_view path) {
    std::string p(path);

    return rmk::file::jump({
        p,
        p + ".rmk",
        p + ".lua"
    });
}

[[nodiscard]] std::string homeDirectory (void) {
    #ifdef _WIN32
        char * home = nullptr;
        size_t len = 0;
        if (_dupenv_s(&home, &len, "USERPROFILE") == 0 && home != nullptr) {
            std::string path(home);
            free(home);
            return path;
        }
    #else
        const char * home = std::getenv("HOME");
        if (home != nullptr) return std::string(home);
    #endif

    return std::string("");
}

[[nodiscard]] std::string resolvePrefix (std::string_view raw) {
    std::string text(raw);
    if (text == "~" || text.starts_with("~/")) text = homeDirectory() + text.substr(1);

    std::filesystem::path path(text);
    if (path.is_relative() && !std::filesystem::is_directory(path)) path = std::filesystem::path(homeDirectory()) / path;

    std::error_code ec;
    const std::filesystem::path full = std::filesystem::absolute(path, ec);
    return (ec ? path : full.lexically_normal()).string();
}

[[nodiscard]] bool parsePrefix (std::string_view arg, rmk::DataFile& prefixes) {
    rmk::usize eq = arg.find('=');

    if (eq != std::string_view::npos && (arg.substr(0, eq) == "--prefix" || arg.substr(0, eq) == "-p")) {
        const std::string pfx = resolvePrefix(arg.substr(eq + 1));

        rmk_dynamicAssertIf((!std::filesystem::is_directory(pfx)), BadArgumentError, std::format("{} {}", error::prefix_path_no_found, pfx));
        std::vector<rmk::Data> items;

        if (prefixes.exist()) {
            rmk::Data data;
            prefixes.load(data);
            const auto* existing = std::get_if<std::vector<rmk::Data>>(&data.value);
            rmk_dynamicAssertIf(!existing, BadArgumentError, "the prefix file is corrupted, run : rmk --reset");
            items.assign(existing->begin(), existing->end());
        }

        items.emplace_back(pfx);

        rmk::Data data(items);
        prefixes.save(data);

        return true;
    }

    return false;
}

void printPrefix (rmk::DataFile& prefixes) {

    if (!prefixes.exist()) {
        std::cout << "no prefix set" << std::endl;
    } else {
        rmk::Data data;
        prefixes.load(data);
        const std::vector<rmk::Data>& opts = data;
        for (const auto& opt : opts) {
            std::string p = opt;
            std::cout << p << std::endl;
        }
    }
}

[[nodiscard]] bool parseOption (std::string_view arg, rmk::DataFile& prefixes) {

    bool parsed = true;

         if (arg == "--help"    || arg == "-h") printHelp();
    else if (arg == "--version" || arg == "-v") printVersion();
    else if (arg == "--reset"   || arg == "-r") prefixes.remove();
    else if (arg == "--list"    || arg == "-l") printPrefix(prefixes);
    else parsed = false;

    return parsed ? parsed : parsePrefix(arg, prefixes);
}

void parseArg (std::string_view arg) {

    std::string root = rmk::data.root();
    rmk::data.root(homeDirectory() + "/.remakeCLI/" + root);
    rmk::DataFile prefixes(PREFIX_FILE_PATH);

    rmk::data.root(root);
    if (parseOption(arg, prefixes)) return;

    std::string found = foundFile(arg);

    if (found == nil && prefixes.exist()) {
        rmk::Data data;
        prefixes.load(data);
        const std::vector<rmk::Data>& opts = data;

        for (const auto& opt : opts) {
            std::string p = opt;
            found = foundFile(p + "/" + std::string(arg));
            if (found != nil) break;
        }
    }

    rmk_dynamicAssertIf(found == nil, BadArgumentError, std::format("{} '{}'", error::no_reference_found, arg));

    const std::filesystem::path script = std::filesystem::absolute(found);
    std::filesystem::current_path(script.parent_path());

    rmk::Script code(script.string());
    code.update();
}

int main (int argc, char ** argv) {
    std::vector<const char *> args(argv, argv + argc);

    switch (args.size()) {
        case 1:
            printHelp();
            break;

        case 2:
            parseArg(args.at(1));
            break;

        case 3:
            if (std::string_view(args.at(1)) == "-p" || std::string_view(args.at(1)) == "--prefix") {
                parseArg(std::string("--prefix=") + args.at(2));
                break;
            }
            [[fallthrough]];

        default:
            rmk_dynamicAssert(BadArgumentError, error::bad_arg_count);
            break;
    }

    return rmk::success;
}