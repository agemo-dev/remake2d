cmake_minimum_required(VERSION 3.22)

project(
    remake2d
    VERSION 0.4.0
    DESCRIPTION "A cross-platform 2D game engine"
    LANGUAGES CXX C
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(GNUInstallDirs)

set(CMAKE_SKIP_BUILD_RPATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

if(APPLE)
    set(CMAKE_INSTALL_RPATH "@loader_path" "@loader_path/../${CMAKE_INSTALL_LIBDIR}")
elseif(UNIX)
    set(CMAKE_INSTALL_RPATH "$ORIGIN" "$ORIGIN/../${CMAKE_INSTALL_LIBDIR}")
endif()

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the build type" FORCE)
endif()

string(APPEND CMAKE_CXX_FLAGS_RELEASE " -O2 -DNDEBUG")
string(APPEND CMAKE_CXX_FLAGS_RELWITHDEBINFO " -O2 -g -DNDEBUG")

if(PROJECT_IS_TOP_LEVEL)
    if(MSVC)
        string(APPEND CMAKE_CXX_FLAGS_RELWITHDEBINFO " /Zi")
    else()
        string(APPEND CMAKE_CXX_FLAGS_RELEASE " -s")
    endif()
endif()

option(USE_NATIVE_OPT      "Enable -march=native optimizations" OFF)
option(BUILD_SHARED_LIBS   "Build shared libraries"              ON)
option(BUILD_REMAKE_SCRIPT "Build add-on remakeScript"           ON)
option(BUILD_REMAKE_CLI    "Build add-on remakeCLI"              ON)

if(USE_NATIVE_OPT)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -march=native")
endif()

if(EXISTS "/data/data/com.termux")
    set(TERMUX_BUILD ON)
    set(CMAKE_SYSTEM_NAME Linux CACHE STRING "termux detected — System name changed" FORCE)
    if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
        set(CMAKE_INSTALL_PREFIX "/data/data/com.termux/files/usr" CACHE PATH "Install prefix" FORCE)
    endif()
else()
    set(TERMUX_BUILD OFF)
endif()

include(FetchContent)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

if(TERMUX_BUILD)
    find_package(SDL2 QUIET)

    if(NOT SDL2_FOUND)
        execute_process(
            COMMAND pkg install -y x11-repo
            RESULT_VARIABLE TERMUX_INSTALL_RES
        )
        if(NOT TERMUX_INSTALL_RES EQUAL 0)
            message(FATAL_ERROR "pkg install failed")
        endif()

        execute_process(
            COMMAND pkg install -y libsdl2 libsdl2-ttf libsdl2-image libsdl2-mixer
            RESULT_VARIABLE TERMUX_INSTALL_RES
        )
        if(NOT TERMUX_INSTALL_RES EQUAL 0)
            message(FATAL_ERROR "pkg install failed")
        endif()
    endif()

    find_package(SDL2       REQUIRED)
    find_package(SDL2_ttf   REQUIRED)
    find_package(SDL2_image REQUIRED)
    find_package(SDL2_mixer REQUIRED)

else()
    set(USER_BUILD_SHARED_LIBS ${BUILD_SHARED_LIBS})
    set(BUILD_SHARED_LIBS OFF)

    if(USER_BUILD_SHARED_LIBS)
        set(SDL2_DISABLE_INSTALL   ON   CACHE BOOL "" FORCE)
        set(SDL2IMAGE_INSTALL      OFF  CACHE BOOL "" FORCE)
        set(SDL2MIXER_INSTALL      OFF  CACHE BOOL "" FORCE)
        set(SDL2TTF_INSTALL        OFF  CACHE BOOL "" FORCE)
    else()
        set(SDL2_DISABLE_INSTALL   OFF  CACHE BOOL "" FORCE)
        set(SDL2IMAGE_INSTALL      ON   CACHE BOOL "" FORCE)
        set(SDL2MIXER_INSTALL      ON   CACHE BOOL "" FORCE)
        set(SDL2TTF_INSTALL        ON   CACHE BOOL "" FORCE)
    endif()

    set(SDL2IMAGE_VENDORED ON CACHE BOOL "" FORCE)
    set(SDL2MIXER_VENDORED ON CACHE BOOL "" FORCE)
    set(SDL2TTF_VENDORED   ON CACHE BOOL "" FORCE)

    set(SDL2IMAGE_DEPS_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_DEPS_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL2TTF_DEPS_SHARED   OFF CACHE BOOL "" FORCE)

    set(SDL2MIXER_WAV    ON  CACHE BOOL "" FORCE)
    set(SDL2MIXER_MP3    ON  CACHE BOOL "" FORCE)
    set(SDL2MIXER_FLAC   ON  CACHE BOOL "" FORCE)

    set(SDL2MIXER_OPUS   OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_MOD    OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_MIDI   OFF CACHE BOOL "" FORCE)

    set(SDL2IMAGE_PNG    ON  CACHE BOOL "" FORCE)
    set(SDL2IMAGE_JPG    ON  CACHE BOOL "" FORCE)
    set(SDL2IMAGE_WEBP   ON  CACHE BOOL "" FORCE)
    set(SDL2IMAGE_TGA    ON  CACHE BOOL "" FORCE)
    set(SDL2IMAGE_BMP    ON  CACHE BOOL "" FORCE)

    set(SDL2IMAGE_AVIF   OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_GIF    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_LBM    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_PCX    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_PNM    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_SVG    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_TIF    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_XCF    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_XPM    OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_XV     OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_QOI    OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-2.30.11
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )

    FetchContent_Declare(
        SDL2_image
        GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
        GIT_TAG release-2.8.6
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )

    FetchContent_Declare(
        SDL2_mixer
        GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
        GIT_TAG release-2.8.2
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )

    FetchContent_Declare(
        SDL2_ttf
        GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
        GIT_TAG release-2.24.0
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )

    FetchContent_MakeAvailable(SDL2 SDL2_image SDL2_mixer SDL2_ttf)

    set(BUILD_SHARED_LIBS ${USER_BUILD_SHARED_LIBS})

    if(NOT TARGET SDL2::SDL2)
        if(TARGET SDL2)
            add_library(SDL2::SDL2 ALIAS SDL2)
        elseif(TARGET SDL2-static)
            add_library(SDL2::SDL2 ALIAS SDL2-static)
        endif()
    endif()

    if(NOT TARGET SDL2_image::SDL2_image AND TARGET SDL2_image)
        add_library(SDL2_image::SDL2_image ALIAS SDL2_image)
    endif()

    if(NOT TARGET SDL2_mixer::SDL2_mixer AND TARGET SDL2_mixer)
        add_library(SDL2_mixer::SDL2_mixer ALIAS SDL2_mixer)
    endif()

    if(NOT TARGET SDL2_ttf::SDL2_ttf AND TARGET SDL2_ttf)
        add_library(SDL2_ttf::SDL2_ttf ALIAS SDL2_ttf)
    endif()

    set(SDL2_SHIM_DIR ${CMAKE_BINARY_DIR}/sdl2_include_shim)
    file(MAKE_DIRECTORY ${SDL2_SHIM_DIR}/SDL2)

    function(remake2d_shim_header SRC_DIR HEADER_NAME)
        file(GLOB_RECURSE FOUND "${SRC_DIR}/${HEADER_NAME}")
        if(FOUND)
            list(GET FOUND 0 HDR_PATH)
            set(DEST ${SDL2_SHIM_DIR}/SDL2/${HEADER_NAME})
            if(NOT EXISTS ${DEST})
                file(COPY_FILE ${HDR_PATH} ${DEST})
            endif()
        else()
            message(WARNING "remake2d: ${HEADER_NAME} not found under ${SRC_DIR}")
        endif()
    endfunction()

    remake2d_shim_header(${sdl2_ttf_SOURCE_DIR}   SDL_ttf.h)
    remake2d_shim_header(${sdl2_image_SOURCE_DIR} SDL_image.h)
    remake2d_shim_header(${sdl2_mixer_SOURCE_DIR} SDL_mixer.h)

    file(GLOB SHIM_CHECK "${SDL2_SHIM_DIR}/SDL2/*.h")
    list(LENGTH SHIM_CHECK SHIM_CHECK_COUNT)
    message(STATUS "SDL2 shim headers copied: ${SHIM_CHECK_COUNT}")
endif()

if(TERMUX_BUILD)
    file(READ ${CMAKE_CURRENT_SOURCE_DIR}/external/remake2d/box2d/src/core.h B2_CORE_CONTENT)
    string(REPLACE "#error Unsupported CPU"
        "#define B2_CPU_ARM"
        B2_CORE_CONTENT "${B2_CORE_CONTENT}")
    file(WRITE ${CMAKE_CURRENT_SOURCE_DIR}/external/remake2d/box2d/src/core.h "${B2_CORE_CONTENT}")

    file(READ ${CMAKE_CURRENT_SOURCE_DIR}/external/remake2d/box2d/src/allocate.c B2_ALLOC_CONTENT)
    string(REPLACE
        "void* ptr = aligned_alloc( B2_ALIGNMENT, size32 );"
        "void* ptr = NULL; posix_memalign(&ptr, B2_ALIGNMENT, size32);"
        B2_ALLOC_CONTENT "${B2_ALLOC_CONTENT}")
    file(WRITE ${CMAKE_CURRENT_SOURCE_DIR}/external/remake2d/box2d/src/allocate.c "${B2_ALLOC_CONTENT}")
endif()

set(BOX2D_BUILD_TESTBED    OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(external/remake2d/box2d)


file(GLOB_RECURSE REMAKE2D_SRC CONFIGURE_DEPENDS src/remake2d/*.cpp)

if(BUILD_SHARED_LIBS)
    add_library(
        remake2d SHARED
        ${REMAKE2D_SRC}
        $<TARGET_OBJECTS:box2d>
    )
else()
    add_library(
        remake2d STATIC
        ${REMAKE2D_SRC}
        $<TARGET_OBJECTS:box2d>
    )
endif()

target_include_directories(
    remake2d
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/external>
        $<BUILD_INTERFACE:$<$<NOT:$<BOOL:${TERMUX_BUILD}>>:${SDL2_SHIM_DIR}>>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(BUILD_SHARED_LIBS AND MSVC)
  set_target_properties(remake2d PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

if(WIN32)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(remake2d PRIVATE -Wa,-mbig-obj)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(remake2d PRIVATE /bigobj)
    endif()
endif()

target_compile_definitions(
    remake2d
    PUBLIC
        SDL_MAIN_HANDLED
)

if (BUILD_SHARED_LIBS)
    target_link_libraries(
        remake2d
        PRIVATE
            $<BUILD_INTERFACE:SDL2::SDL2>
            $<BUILD_INTERFACE:SDL2_ttf::SDL2_ttf>
            $<BUILD_INTERFACE:SDL2_image::SDL2_image>
            $<BUILD_INTERFACE:SDL2_mixer::SDL2_mixer>
            $<$<CXX_COMPILER_ID:GNU>:atomic>
            ${CMAKE_DL_LIBS}
    )
else()
    target_link_libraries(
        remake2d
        PRIVATE
            SDL2::SDL2
            SDL2_ttf::SDL2_ttf
            SDL2_image::SDL2_image
            SDL2_mixer::SDL2_mixer
            $<$<CXX_COMPILER_ID:GNU>:atomic>
            ${CMAKE_DL_LIBS}
    )
endif()

if((WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR (UNIX AND NOT APPLE))
    target_link_options(remake2d PRIVATE "-Wl,--exclude-libs,ALL")
endif()

if(BUILD_REMAKE_SCRIPT)
    add_subdirectory(addon/remake2d/remakeScript)
endif()

if(BUILD_REMAKE_CLI)
    add_subdirectory(addon/remake2d/remakeCLI)
endif()

if(PROJECT_IS_TOP_LEVEL)
    foreach(RMK_TARGET remake2d remakeScript rmk)
        if(TARGET ${RMK_TARGET})
            if(MSVC)
                target_compile_options(${RMK_TARGET} PRIVATE "$<$<CONFIG:Debug>:/W4;/wd4459;/WX>")
            else()
                target_compile_options(${RMK_TARGET} PRIVATE "$<$<CONFIG:Debug>:-Wall;-Wextra;-Werror>")
            endif()
        endif()
    endforeach()
endif()

include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/remake2dConfig.cmake.in
    ${CMAKE_BINARY_DIR}/remake2dConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/remake2d
)

install(TARGETS remake2d
    EXPORT remake2dTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT remake2dTargets
    FILE remake2dTargets.cmake
    NAMESPACE remake2d::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/remake2d
)

install(
    FILES
        ${CMAKE_BINARY_DIR}/remake2dConfig.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/remake2d
)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/remake2d
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/external/remake2d/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/remake2d
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
    PATTERN "*.c" EXCLUDE
    PATTERN "*.cpp" EXCLUDE
)

install(
    DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/remake2d/template
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/remake2d
    FILES_MATCHING PATTERN "*.tpp"
)