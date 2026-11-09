# The test program. The tests themselves live in headers, so only these three files
# are compiled.
add_executable (tests
    tests.cpp
    TestLog.cpp
    helper_functions.cpp
)

# Listed so IDEs show the test headers.
file (GLOB_RECURSE LST_TEST_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp")
target_sources (tests PRIVATE ${LST_TEST_HEADERS})
source_group (TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${LST_TEST_HEADERS})

target_link_libraries (tests PRIVATE LST)
target_compile_options (tests PRIVATE ${LST_WARNINGS})
set_target_properties (tests PROPERTIES CXX_EXTENSIONS OFF)

add_test (NAME tests COMMAND tests)
