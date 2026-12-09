cmake_minimum_required(VERSION 3.22)
project(
    remakeCLI
    VERSION 0.1.0
    LANGUAGES CXX
    DESCRIPTION "A interpretor for use RE:MAKE 2D on lua"
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)

if(EXISTS "/data/data/com.termux")
    set(CMAKE_INSTALL_PREFIX "/data/data/com.termux/files/usr" CACHE PATH "Install prefix" FORCE)
endif()

add_executable(rmk ${CMAKE_CURRENT_SOURCE_DIR}/src/remake2d/main.cpp)

target_link_libraries(rmk PRIVATE remake2d remakeScript)

install(
    TARGETS rmk RUNTIME
    DESTINATION ${CMAKE_INSTALL_BINDIR}
)