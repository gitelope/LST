#!/bin/sh

# Fetches LST's dependencies and builds PortAudio for the Xcode project.
# Run this once before opening LST.xcodeproj. It needs CMake (cmake.org).

set -e
cd "$(dirname "$0")"

# CMake is often installed outside PATH.
PATH="$PATH:/Applications/CMake.app/Contents/bin:/opt/homebrew/bin:/usr/local/bin:/opt/local/bin"

if ! command -v cmake > /dev/null
then
    echo "CMake not found. Install it from cmake.org, then run this again." >&2
    exit 1
fi

# Xcode's Release builds cover both Apple Silicon and Intel.
cmake -S . -B build/cmake -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build/cmake --target portaudio_static
cmake --install dependencies/portaudio/build --prefix dependencies/portaudio/install
