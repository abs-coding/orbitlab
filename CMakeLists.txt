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

# ── Main executable ──────────────────────────────────────────────────────────
add_executable(orbit_lab
    src/main.cpp
)

target_link_libraries(orbit_lab PRIVATE raylib)
target_include_directories(orbit_lab PRIVATE ${CMAKE_SOURCE_DIR}/src)
