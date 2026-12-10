
# LST - Lightweight Sound Toolkit

[![Release](https://img.shields.io/github/v/release/gitelope/LST?sort=semver&color=blue)](https://github.com/gitelope/LST/releases)
[![CI](https://github.com/gitelope/LST/actions/workflows/ci.yml/badge.svg)](https://github.com/gitelope/LST/actions/workflows/ci.yml)

A C++ audio framework for signal processing and synthesis in which render order is handled automatically and graph nodes can be processed in parallel.

[![License: MIT](https://img.shields.io/badge/License-MIT-blue)](LICENSE)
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

## Use

A simple lowpassed white noise example:

```cpp
/* patch white noise into LPF */
WhiteNoise whiteNoise;
ButterworthLowpass lowpassedWhiteNoise (whiteNoise, order, cutoff);

/* upmix mono output to stereo */
MonoToStereo stereoUpmix (lowpassedWhiteNoise);

/* connect audio graph root to GraphManager */
GraphManager graphManager (stereoUpmix);

/* prepare audio graph for use, passing sample rate and buffer size */
graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
```

A few different use cases for the audio output:

```cpp
/* render a block, for example in a plug-in's audio callback;
   for the above audio graph, the output samples will be interleaved stereo */
Buffer const & block = graphManager.out();

/* render a block with multiple tasks in parallel;
   useful for faster offline rendering */
constexpr int numTasks {8};
Buffer const & block = graphManager.out (numTasks);

/* listen with headphones or a pair of speakers */
Play (graphManager, masterGain, duration, channels);

/* render offline to a WAV file with multiple tasks in parallel */
constexpr int numTasks {4};
Record (graphManager, masterGain, normalize, duration, channels, numTasks,
        FileFormat::WAV, FileEncoding::FloatPCM_32, "noise.wav");
```

For a mono signal, just leave out the `MonoToStereo` and connect `lowpassedWhiteNoise` directly to the `GraphManager`.

Parallel rendering, through calling `Record` or `GraphManager::out` with a tasks parameter greater than 1, is for offline work. Each block starts its tasks with `std::async`, which can create threads and allocate memory, so never render in parallel inside a real-time audio callback: simply call `out()` there, which uses one task.

See [more examples](examples).

### In a CMake project

Add to your `CMakeLists.txt`:

```cmake
include (FetchContent)

# replace <release_tag> with a specific LST release, e.g. v0.1.0:
FetchContent_Declare (LST
    URL https://github.com/gitelope/LST/archive/refs/tags/<release_tag>.tar.gz
)
FetchContent_MakeAvailable (LST)

target_link_libraries (your_target PRIVATE LST::LST)
```

On Linux and macOS, configure with `-DCMAKE_BUILD_TYPE=Release`, or LST is built without optimization and with assertions.

### In other projects

[Install](#installing) LST, add its `include` and `lib` folders to your project's search paths, link the LST library, and compile as C++20 or higher.

If you use `Play` or `AudioPlayer`, link PortAudio too. This may require linking additional platform-specific libraries and frameworks. (For example, on macOS, you'll also need to link the CoreAudio, AudioToolbox, AudioUnit, CoreFoundation and CoreServices frameworks.)

## License

LST is released under the [MIT License](LICENSE), as are [WAV++][WAV++] and [PortAudio][PortAudio].

LST includes [Takuya Ooura's FFT][Ooura], which may be used, copied, modified and distributed for any purpose, without fee. See [ooura_readme.txt](source/FFT/ooura_readme.txt).

[PortAudio]: https://www.portaudio.com/
[WAV++]: https://github.com/gitelope/WAV-plus-plus/
[Ooura]: https://www.kurims.kyoto-u.ac.jp/~ooura/fft.html
