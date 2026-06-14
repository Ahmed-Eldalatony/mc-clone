cmake_minimum_required(VERSION 3.20)
project(mc-clone C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find raylib
find_package(raylib REQUIRED)

# Source files
set(SOURCES
    src/main.c
    src/block.c
    src/noise.c
    src/chunk.c
    src/world.c
    src/player.c
    src/renderer.c
    src/ui.c
    src/texture_atlas.c
)

# Create executable
add_executable(mc-clone ${SOURCES})

# Link libraries
target_link_libraries(mc-clone raylib)

# Copy assets
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
