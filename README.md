
# LST #

LST (Lightweight Sound Toolkit), inspired by the Pure Data language, was designed to allow for the easy construction and processing of arbitrarily complicated audio graphs by plugging generators and processors together and leaving the process scheduling to a `GraphManager` which can optionally divide the workload into an arbitrary number of concurrent tasks. [Mention compatability with JUCE plugin development.]

## Platform Support

#### macOS
An Xcode project is provided to build a static library and build and run tests and examples.

#### Linux and macOS
Projects can easily incorporate LST by using the source directly.

#### Windows


## Dependencies

LST depends upon
* [PortAudio](https://www.portaudio.com/) (MIT License) for real-time playback and
* [WAV++](https://github.com/gitelope/wav-plus-plus) (??? license) to read in sound files.

The Xcode project assumes they have been installed by Macports in the default location, /opt/local/bin. Change the library and header search paths if you install them elsewhere.

## Building
How to build Make system targets

Xcode project

## License
See LICENCSE.TXT.