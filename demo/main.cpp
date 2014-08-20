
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
    auto second = std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
    
    //true for looping, false for a one-shot
    std::shared_ptr<SoundSource> oneShot
    = std::make_shared<TabPlay>(framesPerBuffer,second,true);
    
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSoundSource(oneShot);
    multiTapDelay->ReportDelayTapInSamples(44100);//set to 1 at construction
    
    DelayTap tap = DelayTap(multiTapDelay,0.0,framesPerBuffer,sampleRate);
    DelayTap tap2 = DelayTap(multiTapDelay,0.2,framesPerBuffer,sampleRate);
    DelayTap tap3 = DelayTap(multiTapDelay,0.4,framesPerBuffer,sampleRate);
    
    //Adder twoTaps(tap,tap2,framesPerBuffer);
    
    Mixer mixer(framesPerBuffer);
    mixer.AddSoundSource(tap,1.0);
    mixer.AddSoundSource(tap2,0.2);
    mixer.AddSoundSource(tap3,0.2);
    
    MonoToStereo monoToStereo = MonoToStereo(&mixer,framesPerBuffer);
    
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
    
    TabPlay oneShot = TabPlay(framesPerBuffer,beat,false); //true for looping, false for a one-shot
    
    MonoToStereo monoToStereo = MonoToStereo(&oneShot,framesPerBuffer);
    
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
    
    Constant Fc = Constant(330.0,framesPerBuffer);
    float amp = 1.0, Fm = 110, depth =340.0;	
    Loscil modulator(depth,Fm,sampleRate,framesPerBuffer,sineTable);
    std::shared_ptr<SoundSource> add = std::make_shared<Adder>(Fc,modulator,framesPerBuffer);
    Loscil2 fm(amp,add,sampleRate,framesPerBuffer,sineTable);
    
    MonoToStereo monoToStereo = MonoToStereo(&fm,framesPerBuffer);
    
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
    WhiteNoise whiteNoise = WhiteNoise(framesPerBuffer);
    
    double cutoffFrequency = 1000;
    
    //float cutoffFrequency, float gain, float sampleRate, int framesPerBuffer, SoundSource * inputSignal
    
    LowpassFilter lowpassedWhiteNoise(cutoffFrequency,0.9,sampleRate,framesPerBuffer,&whiteNoise);
    
    MonoToStereo monoToStereo = MonoToStereo(&lowpassedWhiteNoise,framesPerBuffer);
    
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
    WhiteNoise whiteNoise(framesPerBuffer);
    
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
    Loscil tone(0.5,330,sampleRate,framesPerBuffer,cosineTable);
    
    //vibrato
    Loscil envelope(0.5,1.0,sampleRate,framesPerBuffer,sineTable);
    Constant offset(0.5,framesPerBuffer);
    Adder offsetEnvelope(envelope,offset,framesPerBuffer);
    
    //taking the address of a stack allocated, but don't worry, it's ok here.
    Multiplier am = Multiplier(&tone,&offsetEnvelope,framesPerBuffer);
    
    MonoToStereo monoToStereo = MonoToStereo(&am,framesPerBuffer);
    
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
    TabPlay oneShot = TabPlay(framesPerBuffer,beat,true);
    
    float delayTime = 0.6; //sec
    int maxDelayInSamples = 88500; 
    Delay delayed = Delay(delayTime,maxDelayInSamples,framesPerBuffer,sampleRate,&oneShot);
    Adder mix(oneShot,delayed,framesPerBuffer);
    
    MonoToStereo monoToStereo = MonoToStereo(&mix,framesPerBuffer);
    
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
