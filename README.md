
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

### Make

### Xcode

## License
See LICENSE.TXT

[PortAudio]: https://www.portaudio.com/
[WAV++]: https://github.com/gitelope/WAV-plus-plus/
