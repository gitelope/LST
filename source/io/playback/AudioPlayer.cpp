// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/Buffer.hpp>
#include <LST/GraphManager.hpp>
#include <LST/io/playback/AudioPlayer.hpp>
#include <portaudio.h>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <string>


namespace lst
{

namespace
{

// Closes the stream however Play() ends, including when it throws.
struct StreamGuard
{
    PaStream * stream;
    ~StreamGuard() {Pa_CloseStream (stream);}
};

void ThrowError (std::string const & message, PaError error)
{
    throw std::runtime_error (message + " " + Pa_GetErrorText (error));
}

void Initialize()
{
    PaError error = Pa_Initialize();
    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to initialize portaudio.", error);
    }
}

// Passed to audioCallback as a void *.
struct CallbackData
{
    GraphManager & graphManager; // expected to produce an interleaved buffer
    double masterGain;
};

int audioCallback (const void * /*inputBuffer*/,
                   void * outputBuffer,
                   unsigned long /*framesPerBuffer*/,
                   const PaStreamCallbackTimeInfo * /*timeInfo*/,
                   PaStreamCallbackFlags /*statusFlags*/,
                   void * callbackData)
{
    auto const & data = *static_cast<CallbackData *> (callbackData);

    // the vector is totalChannels * FramesPerBuffer in length
    Buffer const & interleavedBuffer = data.graphManager.out();

    // !!! Do not try changing this to double !!!
    // Bad sounds will likely result.
    float * out = static_cast<float *>(outputBuffer);

    for (auto & current : interleavedBuffer)
    {
        *out++ = static_cast<float> (data.masterGain * current);
    }

    return paContinue;
}

PaStreamParameters GetOutputParameters (int channels)
{
    PaStreamParameters outputParameters {};
    outputParameters.device = Pa_GetDefaultOutputDevice(); /* default output device */
    if (outputParameters.device == paNoDevice)
    {
        throw std::runtime_error ("AudioPlayer found no audio output device.");
    }
    outputParameters.channelCount = channels;
    outputParameters.sampleFormat = paFloat32; /* 32-bit floating point output */
    outputParameters.suggestedLatency = Pa_GetDeviceInfo (outputParameters.device)->defaultLowOutputLatency;
    outputParameters.hostApiSpecificStreamInfo = nullptr;
    return outputParameters;
}

PaStream * OpenStream (int channels, double sampleRate, int framesPerBuffer, CallbackData & callbackData)
{
    const PaStreamParameters outputParameters = GetOutputParameters (channels);
    PaStream * stream = nullptr;

    PaError error = Pa_OpenStream (&stream,
                                   nullptr /* no input */,
                                   &outputParameters,
                                   sampleRate,
                                   static_cast<unsigned long> (framesPerBuffer),
                                   paNoFlag /*was paClipOff*/,
                                   audioCallback,
                                   &callbackData);

    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to open portaudio stream.", error);
    }
    return stream;
}
void StartStream (PaStream * stream)
{
    PaError error = Pa_StartStream (stream);
    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to start portaudio stream.", error);
    }
}
void StopStream (PaStream * stream)
{
    PaError error = Pa_StopStream (stream);
    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to stop portaudio stream.", error);
    }
}

} // namespace

AudioPlayer::AudioPlayer (int channels_, double sampleRate_, int framesPerBuffer_)
:channels (channels_)
,sampleRate (sampleRate_)
,framesPerBuffer (framesPerBuffer_)
{
    assert (channels > 0);
    assert (framesPerBuffer > 0);
    Initialize();
}

void AudioPlayer::Play (GraphManager & graphManager, double masterGain, double durationInSeconds)
{
    CallbackData callbackData {graphManager, masterGain};
    PaStream * stream = OpenStream (channels, sampleRate, framesPerBuffer, callbackData);
    const StreamGuard streamGuard {stream}; // stream closes when guard is destroyed
    StartStream (stream);
    // Sleep for run duration.
    Pa_Sleep (static_cast<long> (std::ceil (durationInSeconds * 1000)));
    StopStream (stream);
}

AudioPlayer::~AudioPlayer()
{
    Pa_Terminate();
}

} // namespace lst
