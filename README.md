
# LST - Lightweight Sound Toolkit

[![Release](https://img.shields.io/github/v/release/gitelope/LST?sort=semver&color=blue)](https://github.com/gitelope/LST/releases)
[![CI](https://github.com/gitelope/LST/actions/workflows/ci.yml/badge.svg)](https://github.com/gitelope/LST/actions/workflows/ci.yml)

A C++20 audio library for building arbitrarily complicated audio graphs by plugging together generators and processors and leaving the scheduling to a `GraphManager`, which can optionally divide the work among any number of concurrent tasks.

[![License: MIT](https://img.shields.io/badge/License-MIT-blue)](LICENSE.txt)
![Platforms: Linux | macOS | Windows](https://img.shields.io/badge/Platforms-Linux%20%7C%20macOS%20%7C%20Windows-blue)
![Language: C++20](https://img.shields.io/badge/Language-C%2B%2B20-blue)

## Platform Support

### Linux
Something about the Make system.

### macOS
An Xcode project is provided to build a static library and build and run tests and examples.

### Windows
Something about the Make system.

## Dependencies
LST depends upon

* [PortAudio][PortAudio] (MIT License) for real-time playback and
* [WAV++][WAV++] (MIT License) to read and write sound files.

Both the Xcode project and the Make system's `common.mk` assume PortAudio has been installed in the default Macports locations: the library in `/opt/local/lib` and the public header in  `/opt/local/include`. Adjust the library and header search paths if installed elsewhere.

WAV++ is header-only and included as a git submodule at `WAV-plus-plus`, pinned to a release. Clone LST with `git clone --recursive`, or run `git submodule update --init` after cloning.

## Building

### Make

### Xcode

## License
See LICENSE.TXT

[PortAudio]: https://www.portaudio.com/
[WAV++]: https://github.com/gitelope/WAV-plus-plus/
