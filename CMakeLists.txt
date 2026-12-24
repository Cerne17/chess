cmake_minimum_required(VERSION 3.25)
project(chess LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CHESS_SANITIZE "Build project code with AddressSanitizer and UBSan" OFF)

# Dependencies ----------------------------------------------------------------
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
# One checkout per tag, outside the build trees: every preset shares it and
# `make clean` does not force a new download.
set(CHESS_RAYLIB_TAG 6.2)
set(CHESS_RAYLIB_DIR ${CMAKE_SOURCE_DIR}/.cache/raylib-${CHESS_RAYLIB_TAG})
if(EXISTS ${CHESS_RAYLIB_DIR}/src/raylib.h)
    # Already downloaded: use it as is instead of cloning over it.
    set(FETCHCONTENT_SOURCE_DIR_RAYLIB ${CHESS_RAYLIB_DIR})
endif()
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG ${CHESS_RAYLIB_TAG}
    GIT_SHALLOW TRUE
    SOURCE_DIR ${CHESS_RAYLIB_DIR}
    SYSTEM)
FetchContent_MakeAvailable(raylib)

# Warnings and sanitizers for project code only (not raylib)
add_library(chess_options INTERFACE)
target_compile_options(chess_options INTERFACE -Wall -Wextra -Wpedantic)
if(CHESS_SANITIZE)
    target_compile_options(chess_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(chess_options INTERFACE -fsanitize=address,undefined)
endif()

# Targets ---------------------------------------------------------------------
# Sources are discovered automatically. CONFIGURE_DEPENDS re-checks the globs on
# every build, so added, removed or renamed files are picked up without a manual
# reconfigure. src/chess/ goes into chess_core, everything else into the game.
file(GLOB_RECURSE CHESS_CORE_SOURCES CONFIGURE_DEPENDS
    src/chess/*.cpp src/chess/*.hpp)
file(GLOB_RECURSE CHESS_APP_SOURCES CONFIGURE_DEPENDS
    src/*.cpp src/*.hpp)
list(REMOVE_ITEM CHESS_APP_SOURCES ${CHESS_CORE_SOURCES})

# Game rules: no raylib dependency, so it can be tested on its own.
add_library(chess_core STATIC ${CHESS_CORE_SOURCES})
target_include_directories(chess_core PUBLIC src)
target_link_libraries(chess_core PRIVATE chess_options)

add_executable(chess ${CHESS_APP_SOURCES})
target_link_libraries(chess PRIVATE chess_core raylib chess_options)
target_compile_definitions(chess PRIVATE ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")

add_custom_target(run
    COMMAND chess
    DEPENDS chess
    USES_TERMINAL)

# Editor support --------------------------------------------------------------
# clangd looks for compile_commands.json at the project root; point it at the
# most recently configured build tree.
file(CREATE_LINK
    ${CMAKE_BINARY_DIR}/compile_commands.json
    ${CMAKE_SOURCE_DIR}/compile_commands.json
    SYMBOLIC)
