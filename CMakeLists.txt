cmake_minimum_required(VERSION 3.16)
project(MinecraftClone VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(mc_clone
    src/main.cpp
    src/block.cpp
    src/chunk.cpp
    src/world.cpp
    src/player.cpp
    src/generator.cpp
    src/renderer.cpp
    src/game.cpp
    src/texture_atlas.cpp
    src/utils.cpp
)

target_link_libraries(mc_clone PRIVATE raylib)

if(APPLE)
    target_link_libraries(mc_clone PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()

set_target_properties(mc_clone PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR}/bin)
