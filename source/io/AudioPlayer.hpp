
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

    AudioPlayer (int channels, double sampleRate, int framesPerBuffer);
    // may throw std::runtime_error if there are problems with portaudio
    void Play (GraphManager & interleavingSource, double masterGain, double durationInSeconds);

private:

    void Initialize ();
    void SetOutputParameters (int channels);
    void OpenStream (GraphManager & interleavingSource, double masterGain);
    void RegisterStreamFinishedCallback();
    void StartStream();
    void StopStream();
    void CloseStream();
    void TerminateStream();

    static int audioCallback(
                             const void * inputBuffer,
                             void * outputBuffer,
                             unsigned long framesPerBuffer,
                             const PaStreamCallbackTimeInfo * timeInfo,
                             PaStreamCallbackFlags statusFlags,
                             void * userData
                             );

    static void StreamFinished (void * userData);
    void DisplayError (PaError error) const;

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
