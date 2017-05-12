
#ifndef AUDIO_H
#define AUDIO_H

#include "portaudio.h"
#include <memory>
#include "Source.hpp"

class GraphManager;

//wraps port audio in a class

class Audio{
    
public:
    
    Audio();
    PaError Initialize(int channels);
    PaError OpenStream(int sampleRate, std::size_t framesPerBuffer, GraphManager & interleavingSource, double masterGain);
    PaError RunStreamForDuration(double seconds);
    void Play(GraphManager & interleavingSource, double masterGain, double durationInSeconds, int channels, int sampleRate, std::size_t framesPerBuffer);
    
private:
    
    //is this the audio cb or registering the audio cb?
    static int audioCallback( const void * inputBuffer, void * outputBuffer,
                             unsigned long framesPerBuffer,
                             const PaStreamCallbackTimeInfo * timeInfo,
                             PaStreamCallbackFlags statusFlags,
                             void * userData );
    void SetOutputParameters(int numChannels);
    void RegisterStreamFinishedCallback();
    
    void HandleError() const;
    
    static void StreamFinished( void* userData );
    
    PaStreamParameters mOutputParameters;
    PaStream *mStream;
    PaError mError;
    
    static long long timeInSamples;
};


#endif
