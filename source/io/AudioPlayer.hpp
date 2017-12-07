
#ifndef LST_AudioPlayer_hpp
#define LST_AudioPlayer_hpp

class GraphManager;
#include "portaudio.h"
#include <cstddef>
#include <utility>

/// Uses portaudio to play sound. Evolved from portaudio/test/patest_sine.c.

/// Hooks up an appropriate Source to the Pa callback for realtime listening.

class AudioPlayer {
    
public:

    // may throw std::runtime_error if there are problems with portaudio
    void Play(GraphManager & interleavingSource, double masterGain, double durationInSeconds, int channels, int sampleRate, std::size_t framesPerBuffer);
    
private:
    
    void Initialize(int channels);
    void SetOutputParameters(int channels);
    void OpenStream(int sampleRate, std::size_t framesPerBuffer, GraphManager & interleavingSource, double masterGain);
    void RegisterStreamFinishedCallback();
    void StartStream();
    void StopStream();
    void CloseStream();
    void TerminateStream();

    //is this the audio cb or registering the audio cb?
    static int audioCallback(
                             const void * inputBuffer,
                             void * outputBuffer,
                             unsigned long framesPerBuffer,
                             const PaStreamCallbackTimeInfo * timeInfo,
                             PaStreamCallbackFlags statusFlags,
                             void * userData
                             );
    
    // consider using template instead of void *.
    static void StreamFinished( void * userData );
    void DisplayError(PaError error) const;
    
    PaStreamParameters outputParameters;
    PaStream * stream;
    
    // audio root plus master gain for callback
    // (use std::tuple if 3 or more parameters needed)
    std::pair<GraphManager *, double> userData;
};

#endif
