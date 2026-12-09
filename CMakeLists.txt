cmake_minimum_required (VERSION 3.25)   # FetchContent's SYSTEM option needs 3.25

# Must be set before project(). A parent project's setting takes precedence.
set (CMAKE_OSX_DEPLOYMENT_TARGET "15.0" CACHE STRING "Minimum macOS version")

project (LST
    VERSION 0.1.0
    LANGUAGES CXX
)

# Tests and examples default to ON only when LST is the top-level project.
option (LST_BUILD_TESTS    "Build LST tests"    ${PROJECT_IS_TOP_LEVEL})
option (LST_BUILD_EXAMPLES "Build LST examples" ${PROJECT_IS_TOP_LEVEL})
option (LST_ENABLE_PLAYBACK "Build real-time playback (requires PortAudio)" ON)

# Install rules default to ON only when LST is the top-level project, so a project
# that fetches LST doesn't install LST along with itself.
option (LST_INSTALL "Generate LST's install rules" ${PROJECT_IS_TOP_LEVEL})

# setup-xcode.sh turns this on: it needs only the dependencies, for LST.xcodeproj.
option (LST_DEPENDENCIES_ONLY "Fetch and build the dependencies, but not LST" OFF)

# Release unless told otherwise.
get_property (LST_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if (PROJECT_IS_TOP_LEVEL AND NOT LST_MULTI_CONFIG AND NOT CMAKE_BUILD_TYPE)
    set (CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif ()

# Dependencies. A parent project's declaration of the same name takes precedence.
include (FetchContent)

if (POLICY CMP0135)
    cmake_policy (SET CMP0135 NEW)   # Date extracted files by when they were downloaded.
endif ()

# Each dependency is downloaded and built inside the build folder, under _deps.
# SYSTEM keeps LST's warnings out of the dependencies' headers.
FetchContent_Declare (wav_plus_plus
    URL https://github.com/gitelope/WAV-plus-plus/archive/refs/tags/v0.2.1.tar.gz
    SYSTEM
)
FetchContent_MakeAvailable (wav_plus_plus)

if (LST_ENABLE_PLAYBACK AND NOT TARGET PortAudio)
    if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
        # Linux uses the system's PortAudio.
        find_path (LST_PORTAUDIO_INCLUDE_DIR portaudio.h)
        find_library (LST_PORTAUDIO_LIBRARY portaudio)
        if (NOT LST_PORTAUDIO_INCLUDE_DIR OR NOT LST_PORTAUDIO_LIBRARY)
            message (FATAL_ERROR
                "PortAudio not found. Install PortAudio's development package "
                "(portaudio19-dev on Debian and Ubuntu, portaudio-devel on Fedora, "
                "portaudio on Arch), or configure with -DLST_ENABLE_PLAYBACK=OFF.")
        endif ()
        add_library (PortAudio UNKNOWN IMPORTED GLOBAL)
        set_target_properties (PortAudio PROPERTIES
            IMPORTED_LOCATION "${LST_PORTAUDIO_LIBRARY}"
            INTERFACE_INCLUDE_DIRECTORIES "${LST_PORTAUDIO_INCLUDE_DIR}"
        )
    else ()
        # macOS and Windows build a pinned PortAudio as a static library.
        set (PA_BUILD_SHARED_LIBS OFF)

        # JACK support is off by default. PortAudio would otherwise build it in whenever
        # it found a JACK installation, and anything linking PortAudio without CMake would
        # then need to link JACK or fail to build.
        # Use -DPA_USE_JACK=ON to enable.
        set (PA_USE_JACK OFF CACHE BOOL "PortAudio's JACK support")

        # PortAudio is always Release, whatever LST's build type.
        set (LST_BUILD_TYPE "${CMAKE_BUILD_TYPE}")
        set (CMAKE_BUILD_TYPE Release)

        # PortAudio has had no release since v19.7.0 (April 2021). This pins its
        # master branch at commit 1ca0eeed (23 October 2026), on the way to v19.8.
        # Inside another project, keep PortAudio's install rules out of that
        # project's install (EXCLUDE_FROM_ALL needs CMake 3.28).
        set (LST_PORTAUDIO_EXCLUDE "")
        if (NOT PROJECT_IS_TOP_LEVEL AND CMAKE_VERSION VERSION_GREATER_EQUAL 3.28)
            set (LST_PORTAUDIO_EXCLUDE EXCLUDE_FROM_ALL)
        endif ()
        FetchContent_Declare (portaudio
            URL https://github.com/PortAudio/portaudio/archive/1ca0eeedb678c3cca80f3306c474d69a7a4b5278.tar.gz
            SYSTEM
            ${LST_PORTAUDIO_EXCLUDE}
        )
        FetchContent_MakeAvailable (portaudio)

        set (CMAKE_BUILD_TYPE "${LST_BUILD_TYPE}")

        if (APPLE)
            # PortAudio uses Apple APIs that are deprecated but still work.
            target_compile_options (portaudio PRIVATE -Wno-deprecated-declarations)
        endif ()
        add_library (PortAudio ALIAS portaudio)
    endif ()
endif ()

# For the hand-made Xcode project: cmake --install then copies the headers and
# libportaudio.a into a folder Xcode reads. PortAudio installs itself; WAV++ has no
# install rules, so its headers are installed here.
if (LST_DEPENDENCIES_ONLY)
    install (DIRECTORY "${wav_plus_plus_SOURCE_DIR}/include/" DESTINATION include)
    return ()
endif ()

# The LST library. It builds every .cpp file under source/.
file (GLOB_RECURSE LST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")
if (NOT LST_ENABLE_PLAYBACK)
    list (FILTER LST_SOURCES EXCLUDE REGEX "/source/io/playback/")
endif ()

add_library (LST STATIC ${LST_SOURCES})
add_library (LST::LST ALIAS LST)

target_include_directories (LST PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features (LST PUBLIC cxx_std_20)
set_target_properties (LST PROPERTIES CXX_EXTENSIONS OFF)   # -std=c++20, not gnu++20

# Only FileRead.cpp and FileWrite.cpp use WAV++; no LST header includes it.
target_link_libraries (LST PRIVATE wav_plus_plus)

if (LST_ENABLE_PLAYBACK)
    # Only AudioPlayer.cpp uses PortAudio; no LST header includes it.
    target_link_libraries (LST PRIVATE PortAudio)
endif ()

# Warnings for LST's own code, tests and examples; never passed on to projects that
# use LST. Keep in step with WARNING_CFLAGS in the Xcode project.
option (LST_WARNINGS_AS_ERRORS "Treat warnings in LST's own code as errors" OFF)

if (MSVC)
    set (LST_WARNINGS
        /W4
        /permissive-
        /w14062   # an enum value missing from a switch with no default (like -Wswitch)
        /w14061   # an enum value missing from a switch with a default
                  # (with C4062, like -Wswitch-enum)
    )
else ()
    set (LST_WARNINGS
        -Wall
        -Wextra
        -Wpedantic
        -Wsign-compare
        -Wshadow
        -Wreorder
        -Wnarrowing
        -Wconversion
        -Wcast-align
        -Wcast-qual
        -Wold-style-cast
        -Wunused-but-set-variable
        -Wunused-but-set-parameter
        -Wredundant-decls
        -Wzero-as-null-pointer-constant
        -Wuninitialized
        -Wunreachable-code
        -Wundef
        -Wmissing-field-initializers
        -Wtype-limits
        -Wsign-promo
        -Wnon-virtual-dtor
        -Wdouble-promotion
        -Wformat-nonliteral
        -Wredundant-move
        -Wswitch-enum
        -Wdeprecated
    )
    if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        list (APPEND LST_WARNINGS
            -Wimplicit-int-conversion
            -Wimplicit-int-float-conversion
            -Wdocumentation
            -Wmissing-braces
            -Wcomma
            -Wrange-loop-analysis
            -Wconditional-uninitialized
            -Wcovered-switch-default
            -Wshadow-all
        )
    endif ()
endif ()

if (LST_WARNINGS_AS_ERRORS)
    if (MSVC)
        list (APPEND LST_WARNINGS /WX)
    else ()
        list (APPEND LST_WARNINGS -Werror)
    endif ()
endif ()

target_compile_options (LST PRIVATE ${LST_WARNINGS})

if (LST_INSTALL)

    # cmake --install <build folder> --prefix <folder>
    # installs LST's static library in <folder>/lib and its headers in <folder>/include.
    # PortAudio's install rules put libportaudio.a and portaudio.h beside them
    # (except on Linux, which uses the system's PortAudio).

    include (GNUInstallDirs)

    # Static library
    install (TARGETS LST ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

    # Headers
    set (LST_HEADER_PATTERNS FILES_MATCHING PATTERN "*.hpp")
    if (NOT LST_ENABLE_PLAYBACK)
        list (APPEND LST_HEADER_PATTERNS PATTERN playback EXCLUDE)
    endif ()
    install (DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} ${LST_HEADER_PATTERNS})

endif ()

if (LST_BUILD_TESTS)
    enable_testing ()
    add_subdirectory (tests)
endif ()

# Every example plays sound, so examples need playback.
if (LST_BUILD_EXAMPLES AND LST_ENABLE_PLAYBACK)
    add_subdirectory (examples)
elseif (LST_BUILD_EXAMPLES)
    message (STATUS "Skipping LST's examples: they need LST_ENABLE_PLAYBACK.")
endif ()

