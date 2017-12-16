
#ifndef LST_AudioPlayer_hpp
#define LST_AudioPlayer_hpp

#include "portaudio.h"
#include <cstddef>
#include <utility>

/// Uses portaudio to play sound. Evolved from portaudio/test/patest_sine.c.

/// Hooks up an appropriate Source to the Pa callback for realtime listening.

namespace lst
{

class GraphManager;
class Source;
    
class AudioPlayer
{
    
public:

    AudioPlayer(unsigned channels, unsigned sampleRate, std::size_t framesPerBuffer);
    // may throw std::runtime_error if there are problems with portaudio
    void Play(GraphManager & interleavingSource, double masterGain, double durationInSeconds);
    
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

    unsigned int sampleRate;
    std::size_t framesPerBuffer;
    PaStreamParameters outputParameters;
    PaStream * stream;
    
    // userData for audio callback: a pair (audio root + master gain)
    std::pair<GraphManager *, double> userData;
    // (use std::tuple if 3 or more parameters needed)
};
    
} // namespace lst

#endif
