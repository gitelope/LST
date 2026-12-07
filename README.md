
# LST - Lightweight Sound Toolkit

[![Release](https://img.shields.io/github/v/release/gitelope/LST?sort=semver&color=blue)](https://github.com/gitelope/LST/releases)
[![CI](https://github.com/gitelope/LST/actions/workflows/ci.yml/badge.svg)](https://github.com/gitelope/LST/actions/workflows/ci.yml)

A C++20 audio library for building arbitrarily complicated audio graphs by plugging together generators and processors and leaving the scheduling to a `GraphManager`, which can optionally divide the work among any number of concurrent tasks.

[![License: MIT](https://img.shields.io/badge/License-MIT-blue)](LICENSE.txt)
![Platforms: Linux | macOS | Windows](https://img.shields.io/badge/Platforms-Linux%20%7C%20macOS%20%7C%20Windows-blue)
![Language: C++20](https://img.shields.io/badge/Language-C%2B%2B20-blue)

## Requirements

LST needs CMake 3.25 or higher and a C++20 compiler.

During configuration, CMake downloads [WAV++][WAV++] for all platforms and [PortAudio][PortAudio] on Windows and macOS.

### Linux

GCC 13 or newer, or Clang.

LST uses the system's PortAudio rather than downloading it, so install its development package first (`portaudio19-dev` on Debian and Ubuntu).

### macOS

macOS 15.0 or later, and Clang.

GCC can build LST with playback turned off (`-DLST_ENABLE_PLAYBACK=OFF`).

### Windows

MSVC, Visual Studio 2022 or newer.

## Building

### Linux and macOS

To build the library, tests, and examples (with optimization and no assertions) from the repository root:

```bash
cmake -S . -B build/cmake
cmake --build build/cmake --parallel
```

For a debug build, add `-DCMAKE_BUILD_TYPE=Debug` to the first command.

To run the tests:

```bash
ctest --test-dir build/cmake --output-on-failure
```

### Xcode (macOS)

Alternatively, you can use `LST.xcodeproj`. Before opening it the first time, run `./setup-xcode.sh` to download and build the dependencies. If you update LST and the dependencies' versions have changed, run the script again, and clean the build folder before rebuilding.

### Windows

To build the library, tests, and examples (with optimization and no assertions) from the repository root:

```powershell
cmake -S . -B build/cmake
cmake --build build/cmake --config Release --parallel
```

For a debug build, change `Release` to `Debug`.

To run the tests:

```powershell
ctest --test-dir build/cmake -C Release --output-on-failure
```

(To run the debug build of the tests, change `Release` to `Debug`.)

### Options

Options are set with `-D<option>=ON` or `OFF` when configuring:

- `LST_BUILD_TESTS` - defaults to `ON`
- `LST_BUILD_EXAMPLES` - defaults to `ON`
- `LST_ENABLE_PLAYBACK` - build in real-time playback; `OFF` leaves out PortAudio and skips the examples; defaults to `ON`
- `LST_WARNINGS_AS_ERRORS` - defaults to `OFF`
- `LST_INSTALL` - generate the install rules; defaults to `ON`
- `PA_USE_JACK` - PortAudio's JACK support on macOS and Windows; defaults to `OFF`

When LST is part of another CMake project, the tests, examples, and install rules default to `OFF`.

## Installing

After building, to install LST into a folder of your choice:

```bash
cmake --install build/cmake --prefix <folder>
```

This puts LST's static library in `<folder>/lib` and its headers in `<folder>/include/LST`. You can install LST in a shared location, or locally in a project's folder. (Without `--prefix`, CMake's default install location is used.)

On macOS and Windows, PortAudio's library and headers will be installed beside their LST counterparts. On Linux, the system's PortAudio is used.

## License
See LICENSE.TXT

[PortAudio]: https://www.portaudio.com/
[WAV++]: https://github.com/gitelope/WAV-plus-plus/
