
#include "WhiteNoise.h"
#include <string>
#include "Audio.h"
#include "Constant.h"
#include "Loscil.h"
#include "Loscil2.h"
#include "Adder.h"
#include "LowpassFilter.h"
#include "HighpassFilter.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "Multiplier.h"
#include "MonoToStereo.h"
#include "Delay.h"
#include "MultiTapDelay.h"
#include "DelayTap.h"
#include "Mixer.h"
#include "WritableTable.h"
#include "LookupTable.h"
#include "WaveformGenerator.h"
#include <memory>

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

typedef std::shared_ptr<SoundSource> AudioSource;

int runLoopingDemo();
int runFMdemo();
int runNoiseDemo();
int runAMdemo();
int runDelayDemo();
int runMultiTapDelayDemo();

int main(){
    runLoopingDemo();
    runFMdemo();
    runNoiseDemo();
    runAMdemo(); //is this actually tremolo instead?
    runDelayDemo();
    runMultiTapDelayDemo();
    return 0;
}
int runMultiTapDelayDemo(){
    static const int sampleRate = 44100, channels = 2, framesPerBuffer = 16;
    static const float duration = 4, masterGain = 0.95;
    
    //sampling with TabPlay
    SampleTable beat("rickets_75_mono.wav");
    auto second =
    std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
    
    //true for looping, false for a one-shot
    AudioSource oneShot
    = std::make_shared<TabPlay>(framesPerBuffer,second,true);
    
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSoundSource(oneShot);
    multiTapDelay->ReportDelayTapInSamples(44100);//set to 1 at construction
    
    AudioSource tap
    = std::make_shared<DelayTap>(multiTapDelay,0.0,framesPerBuffer,sampleRate);
    AudioSource tap2
    = std::make_shared<DelayTap>(multiTapDelay,0.2,framesPerBuffer,sampleRate);
    AudioSource tap3
    = std::make_shared<DelayTap>(multiTapDelay,0.4,framesPerBuffer,sampleRate);
    
    auto mixer
    = std::make_shared<Mixer>(framesPerBuffer);
    
    mixer->AddSoundSource(tap,1.0);
    mixer->AddSoundSource(tap2,0.2);
    mixer->AddSoundSource(tap3,0.2);
    
    AudioSource monoToStereo
    = std::make_shared<MonoToStereo>(std::static_pointer_cast<SoundSource>(mixer),framesPerBuffer);
    
    Audio audio;
    int error = 0;
    
    error = audio.Initialize(channels); 
    if(error!=paNoError) return error;
    
    error = audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    if(error!=paNoError) return error;
    
    error = audio.RunStreamForDuration(duration); 
    if(error!=paNoError) return error;
    
    return error;
}
int runLoopingDemo(){
    static const int sampleRate = 44100, framesPerBuffer = 128;
    static const float duration = 4, masterGain = 0.95;
    
    //sampling with TabPlay
    auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    AudioSource oneShot
    = std::make_shared<TabPlay>(framesPerBuffer,beat,false); //true for looping, false for a one-shot
    
    AudioSource monoToStereo
    = std::make_shared<MonoToStereo>(oneShot,framesPerBuffer);
    
    Audio audio;
    int error = 0;
    
    const int channels = 2;
    error = audio.Initialize(channels); 
    if(error!=paNoError) return error;
    
    error = audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    if(error!=paNoError) return error;
    
    error = audio.RunStreamForDuration(duration); 
    if(error!=paNoError) return error;
    
    return error;
}
int runFMdemo(){
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128, tableSize = 400;
    const float duration = 1, masterGain = 0.50;
    
    // simple FM modulation
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = std::static_pointer_cast<LookupTable>(sineTableTemp);
    
    AudioSource carrierFrequency
    = std::make_shared<Constant>(330.0,framesPerBuffer);
    
    float amp = 1.0, modulationFrequency = 110, depth =340.0;
    
    AudioSource modulator
    = std::make_shared<Loscil>(depth,modulationFrequency,sampleRate,framesPerBuffer,sineTable);
    
    AudioSource modulatedFrequency
    = std::make_shared<Adder>(carrierFrequency,modulator,framesPerBuffer);
    
    AudioSource fm
    = std::make_shared<Loscil2>(amp,modulatedFrequency,sampleRate,framesPerBuffer,sineTable);
    
    AudioSource monoToStereo
    = std::make_shared<MonoToStereo>(fm,framesPerBuffer);
    
    Audio audio;
    int error = 0;
    
    error = audio.Initialize(channels); 
    if(error!=paNoError) return error;
    
    error = audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    if(error!=paNoError) return error;
    
    error = audio.RunStreamForDuration(duration); 
    if(error!=paNoError) return error;
    
    return error;
}
int runNoiseDemo(){
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const float duration = 1, masterGain = 0.95;
    
    //mersenne twister white noise
    AudioSource whiteNoise
    = std::make_shared<WhiteNoise>(framesPerBuffer);
    
    double cutoffFrequency = 1000;
    
    //float cutoffFrequency, float gain, float sampleRate, int framesPerBuffer, SoundSource * inputSignal
    
    AudioSource lowpassedWhiteNoise
    = std::make_shared<LowpassFilter>(cutoffFrequency,0.9,sampleRate,framesPerBuffer,whiteNoise);
    
    AudioSource monoToStereo
    = std::make_shared<MonoToStereo>(lowpassedWhiteNoise,framesPerBuffer);
    
    Audio audio;
    int error = 0;
    
    error = audio.Initialize(channels); 
    if(error!=paNoError) return error;
    
    error = audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    if(error!=paNoError) return error;
    
    error = audio.RunStreamForDuration(duration); 
    if(error!=paNoError) return error;
    
    return error;
}
int runAMdemo(){
    const int sampleRate = 44100, channels = 2, 
    framesPerBuffer = 128, tableSize = 400;
    
    const float duration = 2, masterGain = 0.5;   
    
    //mersenne twister white noise
    AudioSource whiteNoise
    = std::make_shared<WhiteNoise>(framesPerBuffer);
    
    //Tables can be shared by Loscils
    
    //sine table
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = std::static_pointer_cast<LookupTable>(sineTableTemp);
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = std::static_pointer_cast<LookupTable>(cosineTableTemp);
    
    //tone
    AudioSource tone
    = std::make_shared<Loscil>(0.5,330,sampleRate,framesPerBuffer,cosineTable);
    
    //vibrato
    AudioSource envelope
    = std::make_shared<Loscil>(0.5,1.0,sampleRate,framesPerBuffer,sineTable);
    
    AudioSource offset
    = std::make_shared<Constant>(0.5,framesPerBuffer);
    
    AudioSource offsetEnvelope
    = std::make_shared<Adder>(envelope,offset,framesPerBuffer);
    
    //taking the address of a stack allocated, but don't worry, it's ok here.
    AudioSource am
    = std::make_shared<Multiplier>(tone,offsetEnvelope,framesPerBuffer);
    
    AudioSource monoToStereo
    = std::make_shared<MonoToStereo>(am,framesPerBuffer);
    
    Audio audio;
    int error = 0;
    error = audio.Initialize(channels); 
    error = audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    error = audio.RunStreamForDuration(duration); 
    
    return error;
}
int runDelayDemo(){
    static const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    static const float duration = 2, masterGain = 0.95;
    
    //run a sample through delay and mix with the original
    
    auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
    AudioSource oneShot
    = std::make_shared<TabPlay>(framesPerBuffer,beat,true);
    
    float delayTime = 0.6; //sec
    int maxDelayInSamples = 88500;
    
    AudioSource delayed
    = std::make_shared<Delay>(delayTime,maxDelayInSamples,framesPerBuffer,sampleRate,oneShot);
    
    AudioSource mix
    = std::make_shared<Adder>(oneShot,delayed,framesPerBuffer);
    
    AudioSource monoToStereo
    = std::make_shared<MonoToStereo>(mix,framesPerBuffer);
    
    Audio audio;
    int error = 0;
    
    error = audio.Initialize(channels); 
    if(error!=paNoError) return error;
    
    error = audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    if(error!=paNoError) return error;
    
    error = audio.RunStreamForDuration(duration); 
    if(error!=paNoError) return error;
    
    return error;
}
