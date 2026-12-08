// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_AudioPlayer_hpp
#define LST_AudioPlayer_hpp

#include <portaudio.h>
#include <cstddef>
#include <string>
#include <utility>

/// Uses portaudio to play sound in realtime.

namespace lst
{

class GraphManager;
class Source;

class AudioPlayer
{

public:

    AudioPlayer (int channels, double sampleRate, int framesPerBuffer);

    ~AudioPlayer();

    // Not copyable: each player starts portaudio once and shuts it down once.
    // A copy would attempt to shut it down without having started it.
    AudioPlayer (AudioPlayer const &) = delete;
    AudioPlayer & operator= (AudioPlayer const &) = delete;

    // may throw std::runtime_error if there are problems with portaudio
    void Play (GraphManager & graphManager, double masterGain, double durationInSeconds);

private:

    void Initialize();
    void SetOutputParameters();
    void OpenStream (GraphManager & graphManager, double masterGain);
    void RegisterStreamFinishedCallback();
    void StartStream();
    void StopStream();

    static int audioCallback (const void * inputBuffer,
                              void * outputBuffer,
                              unsigned long framesPerBuffer,
                              const PaStreamCallbackTimeInfo * timeInfo,
                              PaStreamCallbackFlags statusFlags,
                              void * userData);

    static void StreamFinished (void * userData);
    void ThrowError (std::string const & message, PaError) const;

    int channels;
    double sampleRate;
    int framesPerBuffer;
    PaStreamParameters outputParameters;
    PaStream * stream;

    // userData for audio callback: a pair (audio root + master gain)
    std::pair<GraphManager *, double> userData;
    // (use std::tuple if 3 or more parameters needed)
};

} // namespace lst

#endif
