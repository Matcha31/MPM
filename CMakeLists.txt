cmake_minimum_required(VERSION 3.24)

project(MPM
    VERSION 0.1.0
    DESCRIPTION "Material Point Method playground: jelly, sand, snow, metal..."
    LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(MPM_BUILD_APP     "Build the mpm command-line app"   ON)
option(MPM_BUILD_TESTS   "Build the unit tests"              ON)
option(MPM_ENABLE_OPENMP "Parallelise the solver with OpenMP" ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)

# ---------------------------------------------------------------------------
# Targets
# ---------------------------------------------------------------------------
add_subdirectory(src)

if(MPM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
