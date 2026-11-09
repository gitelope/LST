# One program per example_*.cpp. The programs land in build/<folder>/examples, the
# depth their sound-file paths (../../../examples/soundFiles/...) expect, so run them
# from there.

# Shared by every example, so compiled once.
add_library (LST_example_helpers STATIC helper_functions.cpp)
target_link_libraries (LST_example_helpers PUBLIC LST)
target_compile_options (LST_example_helpers PRIVATE ${LST_WARNINGS})
set_target_properties (LST_example_helpers PROPERTIES CXX_EXTENSIONS OFF)

file (GLOB LST_EXAMPLE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/example_*.cpp")

foreach (source IN LISTS LST_EXAMPLE_SOURCES)
    get_filename_component (name "${source}" NAME_WE)
    add_executable (${name} "${source}")
    target_link_libraries (${name} PRIVATE LST_example_helpers)
    target_compile_options (${name} PRIVATE ${LST_WARNINGS})
    set_target_properties (${name} PROPERTIES
        CXX_EXTENSIONS OFF
        FOLDER examples
    )
endforeach ()
