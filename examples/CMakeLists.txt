# One program per example_*.cpp. LST_SOUND_FILES_DIR, the absolute path of
# examples/soundFiles, is used by soundFilePath() in helper_functions.cpp, so the
# examples find their sound files from any working directory.
file (GLOB LST_EXAMPLE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/example_*.cpp")

foreach (source IN LISTS LST_EXAMPLE_SOURCES)
    get_filename_component (name "${source}" NAME_WE)
    add_executable (${name} "${source}" helper_functions.cpp)
    target_link_libraries (${name} PRIVATE LST)
    target_compile_options (${name} PRIVATE ${LST_WARNINGS})
    target_compile_definitions (${name} PRIVATE LST_SOUND_FILES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/soundFiles")
    set_target_properties (${name} PROPERTIES
        CXX_EXTENSIONS OFF
        FOLDER examples
    )
endforeach ()
