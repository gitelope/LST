#!/bin/sh

# Fetches LST's dependencies and builds PortAudio for the Xcode project.
# Run this once before opening LST.xcodeproj. It needs CMake (cmake.org).

set -e
cd "$(dirname "$0")"

# Xcode treats a missing versions.txt as "run this script", so remove it until
# this run succeeds.
rm -f dependencies/versions.txt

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

# Xcode finds every dependency's headers in dependencies/include and libraries in
# dependencies/lib. WAV++ has no install step, so its headers are copied.
cmake --install dependencies/build/portaudio --prefix dependencies
rm -rf dependencies/include/wav-plus-plus
cp -R dependencies/source/WAV-plus-plus/include/wav-plus-plus dependencies/include/

# Xcode compares these pinned URLs with CMakeLists.txt's to tell whether this
# script needs running again. Keep this command in step with Xcode's check.
grep -o 'https://[^ ]*\.tar\.gz' CMakeLists.txt > dependencies/versions.txt
