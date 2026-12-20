find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(mpm_tests
    test_math.cpp
    test_transfer.cpp
    test_materials.cpp
)
target_link_libraries(mpm_tests PRIVATE mpm::mpm mpm_warnings GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(mpm_tests)
