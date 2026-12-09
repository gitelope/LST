// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_AudioPlayer_hpp
#define LST_AudioPlayer_hpp

/// Uses portaudio to play sound in realtime.

namespace lst
{

class GraphManager;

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

    int channels;
    double sampleRate;
    int framesPerBuffer;
};

} // namespace lst

#endif
