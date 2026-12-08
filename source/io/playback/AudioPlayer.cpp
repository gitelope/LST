// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/Buffer.hpp>
#include <LST/GraphManager.hpp>
#include <LST/io/playback/AudioPlayer.hpp>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <stdexcept>


namespace lst
{

AudioPlayer::AudioPlayer (int channels, double sampleRate_, int framesPerBuffer_)
:sampleRate (sampleRate_)
,framesPerBuffer (framesPerBuffer_)
{
    assert (channels > 0);
    assert (framesPerBuffer > 0);
    Initialize();
    SetOutputParameters (channels);
}

void AudioPlayer::Play (GraphManager & graphManager, double masterGain, double durationInSeconds)
{
    OpenStream (graphManager, masterGain);
    RegisterStreamFinishedCallback();
    StartStream();
    // Sleep for run duration.
    Pa_Sleep (static_cast<long> (std::ceil (durationInSeconds * 1000)));
    StopStream();
    TerminateStream();
}

void AudioPlayer::Initialize()
{
    PaError error = Pa_Initialize();
    if (error != paNoError)
    {
        DisplayError (error);
        throw std::runtime_error ("AudioPlayer failed to initialize portaudio.");
    }
    /*
    auto defaultOutputDevice = Pa_GetDefaultOutputDevice();
    PaDeviceInfo const * outputDeviceInfo = Pa_GetDeviceInfo(defaultOutputDevice);
    std::cout << "\tPlayback with " << outputDeviceInfo->name << ".\n" << std::endl;
    */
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
        DisplayError (error);
        throw std::runtime_error ("AudioPlayer failed to open portaudio stream.");
    }
}
void AudioPlayer::StartStream()
{
    PaError error = Pa_StartStream (stream);
    if (error != paNoError)
    {
        DisplayError (error);
        throw std::runtime_error ("AudioPlayer failed to start portaudio stream.");
    }
}
void AudioPlayer::StopStream()
{
    PaError error = Pa_StopStream (stream);
    if (error != paNoError)
    {
        DisplayError (error);
        throw std::runtime_error ("AudioPlayer failed to stop portaudio stream.");
    }
}
void AudioPlayer::CloseStream()
{
    PaError error = Pa_CloseStream (stream);

    if (error != paNoError)
    {
        DisplayError (error);
        throw std::runtime_error ("AudioPlayer failed to close portaudio stream.");
    }
}

void AudioPlayer::TerminateStream()
{
    PaError error = Pa_Terminate();

    if (error != paNoError)
    {
        DisplayError (error);
        throw std::runtime_error ("AudioPlayer failed to terminate portaudio stream.");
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
void AudioPlayer::DisplayError (PaError error) const
{
    Pa_Terminate();
    std::fprintf (stderr, "An error occured while using the portaudio stream\n");
    std::fprintf (stderr, "Error number: %d\n", error);
    std::fprintf (stderr, "Error message: %s\n", Pa_GetErrorText (error));
}
void AudioPlayer::SetOutputParameters (int numChannels)
{
    outputParameters.device = Pa_GetDefaultOutputDevice(); /* default output device */
    if (outputParameters.device == paNoDevice)
    {
        Pa_Terminate();
        throw std::runtime_error ("AudioPlayer found no audio output device.");
    }
    outputParameters.channelCount = numChannels;       /* n-channel output */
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
        DisplayError (error);
        throw std::runtime_error ("AudioPlayer failed to register stream finished callback with portaudio.");
    }
}

} // namespace lst
