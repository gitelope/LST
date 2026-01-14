
# LST - Lightweight Sound Toolkit

An audio framework inspired by the [Pure Data] language, designed to allow for the easy construction and processing of arbitrarily complicated audio graphs by plugging together generators and processors (implementing the `Source` interface) and leaving the process scheduling to a `GraphManager` which can optionally divide the workload into an arbitrary number of concurrent tasks. (Mention compatability with [JUCE] plugin development.)

plugnplay setup, no need to handle transport or scheduling manually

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
* [WAV++][WAV++] (??? license) to read in sound files.

Both the Xcode project and the Make system's `common.mk` assume PortAudio has been installed in the default Macports locations: the library in `/opt/local/lib` and the public header in  `/opt/local/include`. Adjust the library and header search paths if installed elsewhere.

WAV++ is header-only and assumed to be located inside the LST root directory. (consider submodule).

## Building

### Make

### Xcode

## License
See LICENSE.TXT

[Pure Data]: https://puredata.info/
[PortAudio]: https://www.portaudio.com/
[WAV++]: https://github.com/gitelope/wav-plus-plus/
[JUCE]: https://juce.com/