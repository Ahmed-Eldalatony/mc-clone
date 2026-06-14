cmake_minimum_required(VERSION 3.16)
project(mc-clone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB QUIET raylib)

add_executable(mc-clone
    src/main.cpp
    src/block.cpp
    src/chunk.cpp
    src/noise.cpp
    src/player.cpp
    src/raycast.cpp
    src/texture.cpp
    src/world.cpp
)

if (RAYLIB_FOUND)
    target_include_directories(mc-clone PRIVATE ${RAYLIB_INCLUDE_DIRS})
    target_link_libraries(mc-clone PRIVATE ${RAYLIB_LIBRARIES})
    target_compile_options(mc-clone PRIVATE ${RAYLIB_CFLAGS})
else()
    find_library(RAYLIB_LIB NAMES raylib REQUIRED)
    target_link_libraries(mc-clone PRIVATE ${RAYLIB_LIB})
endif()
target_include_directories(mc-clone PRIVATE ${CMAKE_SOURCE_DIR}/src)