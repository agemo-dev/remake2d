cmake_minimum_required(VERSION 3.22)
project(
    remakeCLI
    VERSION 0.1.0
    LANGUAGES CXX
    DESCRIPTION "An interpreter to run RE:MAKE 2D Lua scripts"
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

string(APPEND CMAKE_CXX_FLAGS_RELEASE " -O2 -DNDEBUG")
string(APPEND CMAKE_CXX_FLAGS_RELWITHDEBINFO " -O2 -g -DNDEBUG")

if(PROJECT_IS_TOP_LEVEL)
    if(MSVC)
        string(APPEND CMAKE_CXX_FLAGS_DEBUG " /W4 /Zi /WX")
        string(APPEND CMAKE_CXX_FLAGS_RELWITHDEBINFO " /Zi")
    else()
        string(APPEND CMAKE_CXX_FLAGS_DEBUG " -Wall -Wextra -Werror -g")
        string(APPEND CMAKE_CXX_FLAGS_RELEASE " -s")
    endif()
endif()

include(GNUInstallDirs)

if(EXISTS "/data/data/com.termux" AND CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/data/data/com.termux/files/usr" CACHE PATH "Install prefix" FORCE)
endif()

add_executable(rmk ${CMAKE_CURRENT_SOURCE_DIR}/src/remake2d/main.cpp)

target_link_libraries(rmk PRIVATE remake2d remakeScript)

install(
    TARGETS rmk RUNTIME
    DESTINATION ${CMAKE_INSTALL_BINDIR}
)