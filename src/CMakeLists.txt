# ---------------------------------------------------------------------------
# mpm: the simulation library (core solver + materials + scenes)
# ---------------------------------------------------------------------------
add_library(mpm STATIC
    core/grid.cpp
    core/simulation.cpp
    materials/fixed_corotated.cpp
    scene/shapes.cpp
    scene/scenes.cpp
)
add_library(mpm::mpm ALIAS mpm)

target_include_directories(mpm PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(mpm PRIVATE mpm_warnings)

if(MPM_ENABLE_OPENMP)
    find_package(OpenMP)
    if(OpenMP_CXX_FOUND)
        target_link_libraries(mpm PUBLIC OpenMP::OpenMP_CXX)
    else()
        message(WARNING "OpenMP not found: building the solver single-threaded")
    endif()
endif()
if(NOT TARGET OpenMP::OpenMP_CXX AND NOT MSVC)
    target_compile_options(mpm PRIVATE -Wno-unknown-pragmas)
endif()

# ---------------------------------------------------------------------------
# mpm_app: command-line runner that renders frames to disk
# ---------------------------------------------------------------------------
if(MPM_BUILD_APP)
    add_executable(mpm_app
        app/main.cpp
        app/image_writer.cpp
    )
    target_link_libraries(mpm_app PRIVATE mpm::mpm mpm_warnings)
endif()
