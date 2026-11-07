cmake_minimum_required (VERSION 3.21)   # PROJECT_IS_TOP_LEVEL needs 3.21

# Must be set before project(). A parent project's setting takes precedence.
set (CMAKE_OSX_DEPLOYMENT_TARGET "15.6" CACHE STRING "Minimum macOS version")

project (LST
    VERSION 0.1.0
    LANGUAGES CXX
)

# Tests and examples default to ON only when LST is the top-level project.
option (LST_BUILD_TESTS    "Build LST tests"    ${PROJECT_IS_TOP_LEVEL})
option (LST_BUILD_EXAMPLES "Build LST examples" ${PROJECT_IS_TOP_LEVEL})
option (LST_ENABLE_PLAYBACK "Build real-time playback (requires PortAudio)" ON)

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

FetchContent_Declare (wav_plus_plus
    URL https://github.com/gitelope/WAV-plus-plus/archive/refs/tags/v0.2.0.tar.gz
    SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/WAV-plus-plus
)
FetchContent_MakeAvailable (wav_plus_plus)

if (LST_ENABLE_PLAYBACK AND NOT TARGET PortAudio)
    if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
        # Linux uses the system's PortAudio.
        find_package (PkgConfig QUIET)
        if (PkgConfig_FOUND)
            pkg_check_modules (LST_PORTAUDIO QUIET IMPORTED_TARGET GLOBAL portaudio-2.0)
        endif ()
        if (NOT LST_PORTAUDIO_FOUND)
            message (FATAL_ERROR
                "PortAudio not found. Install pkg-config and PortAudio's development "
                "package (portaudio19-dev on Debian and Ubuntu, portaudio-devel on "
                "Fedora), or configure with -DLST_ENABLE_PLAYBACK=OFF.")
        endif ()
        add_library (PortAudio ALIAS PkgConfig::LST_PORTAUDIO)
    else ()
        # macOS and Windows build a pinned PortAudio as a static library.
        # Inside another project, PortAudio doesn't enable C for itself.
        enable_language (C)
        set (PA_BUILD_SHARED OFF CACHE BOOL "Build shared/dynamic library" FORCE)

        # PortAudio is always Release, whatever LST's build type.
        set (LST_BUILD_TYPE "${CMAKE_BUILD_TYPE}")
        set (CMAKE_BUILD_TYPE Release)

        # PortAudio asks for a CMake version too old for CMake 4 to accept.
        set (CMAKE_POLICY_VERSION_MINIMUM 3.5)
        FetchContent_Declare (portaudio
            URL https://github.com/PortAudio/portaudio/archive/refs/tags/v19.7.0.tar.gz
            SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/portaudio
            BINARY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/portaudio/build
        )
        FetchContent_MakeAvailable (portaudio)
        unset (CMAKE_POLICY_VERSION_MINIMUM)

        set (CMAKE_BUILD_TYPE "${LST_BUILD_TYPE}")

        if (APPLE)
            # PortAudio uses Apple APIs that are deprecated but still work.
            target_compile_options (portaudio_static PRIVATE -Wno-deprecated-declarations)
        endif ()
        add_library (PortAudio ALIAS portaudio_static)
    endif ()
endif ()

