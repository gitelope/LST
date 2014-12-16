
#include "Audio.h"
#include "SoundSource.h"

static double MASTER_GAIN;

/// Wraps PortAudio.

/// Hooks up an appropriate SoundSource to the Pa callback for realtime sound production and audition.

Audio::Audio(){}
PaError Audio::Initialize(int numChannels){
    mError = Pa_Initialize();
    if( mError != paNoError ){
        HandleError();
        return mError;
    }
    SetOutputParameters(numChannels);
    return mError;
}
PaError Audio::OpenStream(int sampleRate, int framesPerBuffer,
                          std::shared_ptr<SoundSource> & interleavingSoundSource, double masterGain){
    MASTER_GAIN = masterGain;
    
    mError = Pa_OpenStream(
                           &mStream, NULL /* no input */, &mOutputParameters,
                           sampleRate, framesPerBuffer,
                           paNoFlag/*paClipOff*/ /*try paNoFlag instead*/,
                           audioCallback,
                           //passing raw SoundSource *
                           &(*interleavingSoundSource));
    
    if( mError != paNoError ){ HandleError(); return mError;}
    
    RegisterStreamFinishedCallback();
    
    if( mError != paNoError ){ HandleError(); return mError; }
    
    return mError; //should equal 0 (paNoError) at this point
}
PaError Audio::RunStreamForDuration(int seconds){
    
    //Start stream
    mError = Pa_StartStream( mStream );
    if( mError != paNoError ){ HandleError(); return mError;}
    
    //Wait for pre-specified run duration
    Pa_Sleep( seconds * 1000 );
    
    //Stop the stream
    mError = Pa_StopStream( mStream );
    if( mError != paNoError ){ HandleError(); return mError;}
    
    //Close the stream
    mError = Pa_CloseStream( mStream );
    if( mError != paNoError ){ HandleError(); return mError;}
    
    Pa_Terminate();
    
    return mError;
}

int Audio::audioCallback( const void *inputBuffer, void *outputBuffer,
                         unsigned long framesPerBuffer,
                         const PaStreamCallbackTimeInfo* timeInfo,
                         PaStreamCallbackFlags statusFlags,
                         void * interleavingSoundSource ){
    
    //to avoid compiler warnings:
    (void) timeInfo; (void) statusFlags; (void) inputBuffer;
    
    //this should be an interleaved buffer
    auto soundSource = static_cast<SoundSource *>(interleavingSoundSource);
    
    //the vector is totalChannels * FramesPerBuffer in length
    std::vector<double> interleavedBuffer(soundSource->fillBuffer(framesPerBuffer));
    
    //Do not try changing this to double
    //unless sound is loud, angry, speaker-hating, ear-destroying, static.
    //Be ready to mute.
    
    float * out = (float *)outputBuffer;
    
    for (auto & current : interleavedBuffer) {
        *out++ = MASTER_GAIN * current;
    }
    
    soundSource->ResetVisitedStatus();
    return paContinue;
}
void Audio::HandleError() const{
    Pa_Terminate();
    fprintf( stderr, "An error occured while using the portaudio stream\n" );
    fprintf( stderr, "Error number: %d\n", mError );
    fprintf( stderr, "Error message: %s\n", Pa_GetErrorText( mError ) );
}
void Audio::SetOutputParameters(int numChannels){
    mOutputParameters.device = Pa_GetDefaultOutputDevice(); /* default output device */
    mOutputParameters.channelCount = numChannels;       /* n-channel output */
    mOutputParameters.sampleFormat = paFloat32; /* 32 bit floating point output */
    mOutputParameters.suggestedLatency = Pa_GetDeviceInfo( mOutputParameters.device )->defaultLowOutputLatency;
    mOutputParameters.hostApiSpecificStreamInfo = NULL;
}

void Audio::StreamFinished( void* userData ){
    //printf( "Stream Completed: %s\n", data->getMessage() );
}
void Audio::RegisterStreamFinishedCallback(){
    //Register stream finished callback.
    mError = Pa_SetStreamFinishedCallback( mStream, &StreamFinished );
}