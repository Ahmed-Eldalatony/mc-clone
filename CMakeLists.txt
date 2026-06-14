cmake_minimum_required(VERSION 3.16)
project(mc-clone VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib REQUIRED)

add_executable(mc-clone
    src/main.cpp
    src/block.cpp
    src/noise.cpp
    src/chunk.cpp
    src/world.cpp
    src/player.cpp
    src/raycast.cpp
    src/texture.cpp
)

target_link_libraries(mc-clone PRIVATE raylib)
target_include_directories(mc-clone PRIVATE src)
