// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/Buffer.hpp>
#include <LST/GraphManager.hpp>
#include <LST/io/playback/AudioPlayer.hpp>
#include <cassert>
#include <cmath>
#include <stdexcept>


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
    SetOutputParameters();
    OpenStream (graphManager, masterGain);
    const StreamGuard streamGuard {stream}; // stream closes when guard is destroyed
    RegisterStreamFinishedCallback();
    StartStream();
    // Sleep for run duration.
    Pa_Sleep (static_cast<long> (std::ceil (durationInSeconds * 1000)));
    StopStream();
}

AudioPlayer::~AudioPlayer()
{
    Pa_Terminate();
}

void AudioPlayer::Initialize()
{
    PaError error = Pa_Initialize();
    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to initialize portaudio.", error);
    }
}
void AudioPlayer::OpenStream (GraphManager & interleavingSource, double masterGain)
{
    // bundle master gain and graph manager into a pair
    // to be passed as a void *
    userData = std::make_pair (&interleavingSource,masterGain);

    PaError error = Pa_OpenStream (&stream,
                                   nullptr /* no input */,
                                   &outputParameters,
                                   sampleRate,
                                   static_cast<unsigned long>(framesPerBuffer),
                                   paNoFlag /*was paClipOff*/,
                                   audioCallback,
                                   &userData);

    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to open portaudio stream.", error);
    }
}
void AudioPlayer::StartStream()
{
    PaError error = Pa_StartStream (stream);
    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to start portaudio stream.", error);
    }
}
void AudioPlayer::StopStream()
{
    PaError error = Pa_StopStream (stream);
    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to stop portaudio stream.", error);
    }
}

int AudioPlayer::audioCallback (const void * /*inputBuffer*/,
                                void * outputBuffer,
                                unsigned long /*framesPerBuffer*/,
                                const PaStreamCallbackTimeInfo * /*timeInfo*/,
                                PaStreamCallbackFlags /*statusFlags*/,
                                void * userData)
{
    // cast userData (void * to std::pair<double,GraphManager*>)
    // (double masterGain is one item and GraphManager the other)
    auto userDataWithType = static_cast<std::pair <GraphManager *, double> *> (userData);

    // unpacking user data:
    // 1) audio root (expected to produce an interleaved buffer)
    GraphManager * graphManager = userDataWithType->first;
    assert (graphManager != nullptr);
    // 2) master gain
    const double masterGain = userDataWithType->second;

    // the vector is totalChannels * FramesPerBuffer in length
    Buffer const & interleavedBuffer = graphManager->out();

    // !!! Do not try changing this to double !!!
    // Bad sounds will likely result.
    float * out = static_cast<float *>(outputBuffer);

    for (auto & current : interleavedBuffer)
    {
        *out++ = static_cast<float> (masterGain * current);
    }

    //AudioPlayer::timeInSamples += framesPerBuffer;
    return paContinue;
}

void AudioPlayer::ThrowError (std::string const & message, PaError error) const
{
    throw std::runtime_error (message + " " + Pa_GetErrorText (error));
}

void AudioPlayer::SetOutputParameters()
{
    outputParameters.device = Pa_GetDefaultOutputDevice(); /* default output device */
    if (outputParameters.device == paNoDevice)
    {
        throw std::runtime_error ("AudioPlayer found no audio output device.");
    }
    outputParameters.channelCount = channels;       /* n-channel output */
    outputParameters.sampleFormat = paFloat32; /* 32 bit floating point output */
    outputParameters.suggestedLatency = Pa_GetDeviceInfo (outputParameters.device)->defaultLowOutputLatency;
    outputParameters.hostApiSpecificStreamInfo = nullptr;
}

void AudioPlayer::StreamFinished (void* /*userData*/)
{
    //std::printf( "Stream Completed: %s\n", data->getMessage() );
}
void AudioPlayer::RegisterStreamFinishedCallback()
{
    // Register stream finished callback.
    PaError error = Pa_SetStreamFinishedCallback (stream, &StreamFinished);

    if (error != paNoError)
    {
        ThrowError ("AudioPlayer failed to register stream finished callback with portaudio.", error);
    }
}

} // namespace lst
