#!/bin/sh

# Fetches LST's dependencies and builds PortAudio for the Xcode project.
# Run this once before opening LST.xcodeproj. It needs CMake (cmake.org).

set -e
cd "$(dirname "$0")"

# Xcode treats a missing versions.txt as "run this script", so remove it until
# this run succeeds.
rm -f build/xcode-dependencies/versions.txt

# CMake is often installed outside PATH.
PATH="$PATH:/Applications/CMake.app/Contents/bin:/opt/homebrew/bin:/usr/local/bin:/opt/local/bin"

if ! command -v cmake > /dev/null
then
    echo "CMake not found. Install it from cmake.org, then run this again." >&2
    exit 1
fi

# CMake downloads and builds the dependencies, without LST, in
# build/xcode-dependencies. Xcode's Release builds cover both Apple Silicon and Intel.
cmake -S . -B build/xcode-dependencies -DLST_DEPENDENCIES_ONLY=ON -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build/xcode-dependencies --parallel

# Xcode reads the headers from build/xcode-dependencies/include and libportaudio.a
# from build/xcode-dependencies/lib. Old WAV++ headers are removed first, in case a
# newer version dropped some.
rm -rf build/xcode-dependencies/include/wav-plus-plus
cmake --install build/xcode-dependencies --prefix build/xcode-dependencies

# Xcode compares these pinned URLs with CMakeLists.txt's to tell whether this
# script needs running again. Keep this command in step with Xcode's check.
grep -o 'https://[^ ]*\.tar\.gz' CMakeLists.txt > build/xcode-dependencies/versions.txt
