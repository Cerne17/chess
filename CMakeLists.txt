cmake_minimum_required(VERSION 3.24)
project(chess LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(raylib)

add_executable(chess src/main.cpp src/board.cpp)
target_link_libraries(chess PRIVATE raylib)
add_custom_command(TARGET chess POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:chess>/assets)
target_compile_definitions(chess PRIVATE ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")
