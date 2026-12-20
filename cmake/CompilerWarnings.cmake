# Interface target carrying the project's warning flags.
# Link it PRIVATE so warnings never leak to consumers.
add_library(mpm_warnings INTERFACE)

if(MSVC)
    target_compile_options(mpm_warnings INTERFACE /W4 /permissive-)
else()
    target_compile_options(mpm_warnings INTERFACE
        -Wall -Wextra -Wpedantic
        -Wshadow -Wconversion -Wsign-conversion
        -Wnon-virtual-dtor -Wold-style-cast -Woverloaded-virtual
        -Wnull-dereference -Wdouble-promotion)
endif()
