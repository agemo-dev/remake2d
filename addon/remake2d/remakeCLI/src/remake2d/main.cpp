#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <string_view>
#include <format>

#include <remake2d/error.hpp>
#include <remake2d/script.hpp>
#include <remake2d/utility.hpp>

using rmk::RunTimeError;

#define REMAKE2D_CLI_VERSION_MAJOR 0
#define REMAKE2D_CLI_VERSION_MINOR 1
#define REMAKE2D_CLI_VERSION_PATCH 0

rmk_defineErrorType(BadArgumentError, RunTimeError);

std::string myVersion (void) {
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
  rmk <option>      Show this help

OPTIONS
  -h, --help        Show this help and exit
  -v, --version     Show the versions and exit

HOW <script> IS RESOLVED
  rmk tries these names, in order, and runs the first one that exists:
    1. <script>           (exactly as typed)
    2. <script>.rmk
    3. <script>.lua

EXAMPLES
  rmk game              Runs "game", "game.rmk" or "game.lua"
  rmk scripts/main.lua  Runs that exact file
  rmk -v                Prints the versions

LINKS
  GitHub : https://github.com/agemo-dev/remake2d/
  Docs   : https://agemo-dev.github.io/remake2d/
)";
}

void printVersion (void) {
    std::cout << "RE:MAKE 2D     : " << rmk::currentVersion()  << std::endl;
    std::cout << "RE:MAKE-SCRIPT : " << rmk::script.version()  << std::endl;
    std::cout << "RE:MAKE-CLI    : " << myVersion()            << std::endl;
}

std::string foundFile (std::string_view path) {
    std::string p(path);

    return rmk::file::jump({
        p,
        p + ".rmk",
        p + ".lua"
    });
}

void parseArg (std::string_view arg) {

    if (arg == "--help" || arg == "-h") {
        printHelp();
    } else if (arg == "--version" || arg == "-v") {
        printVersion();
    } else {

        std::string found = foundFile(arg);

        if (found == rmk::nil) {
            rmk_dynamicAssert(BadArgumentError,
                std::format("no file found for '{}' (tried '{}', '{}.rmk', '{}.lua')",
                            arg, arg, arg, arg));
        }

        rmk::Script code(found);
        code.update();
    }
}

int main (int argc, char **argv) {
    std::vector<char*> args(argv, argv + argc);

    switch (args.size()) {
        case 1:
            printHelp();
            break;

        case 2:
            parseArg(args.at(1));
            break;

        default:
            rmk_dynamicAssert(BadArgumentError,
                "too many arguments (usage: rmk <script> | rmk <option>)");
            break;
    }

    return rmk::success;
}