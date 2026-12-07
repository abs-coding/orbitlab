cmake_minimum_required(VERSION 3.14)
project(OrbitLab LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler warnings as required by spec
add_compile_options(-Wall -Wextra)

# ── raylib configuration ─────────────────────────────────────────────────────
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

add_subdirectory(external/raylib EXCLUDE_FROM_ALL)

# ── Physics library (never includes raylib) ──────────────────────────────────
add_library(orbit_physics STATIC
    src/physics.cpp
    src/scenario.cpp
)
target_include_directories(orbit_physics PUBLIC ${CMAKE_SOURCE_DIR}/src)

# ── Main executable ──────────────────────────────────────────────────────────
add_executable(orbit_lab
    src/main.cpp
    src/render.cpp
    src/ui.cpp
)

target_link_libraries(orbit_lab PRIVATE orbit_physics raylib)
target_include_directories(orbit_lab PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Copy runtime assets (fonts) into the build directory
file(COPY ${CMAKE_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})

# ── Console physics tests (no window / no raylib) ────────────────────────────
add_executable(test_physics
    tests/test_physics.cpp
)
target_link_libraries(test_physics PRIVATE orbit_physics)
