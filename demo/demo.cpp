
#include <iostream>
using std::cout;
using std::endl;

#include <string>
#include <memory>

#include "Source.h"

#include "Audio.h"

#include "Adder.h"
#include "Constant.h"

#include "WritableTable.h"
#include "LookupTable.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "Loscil.h"
#include "Loscil2.h"

#include "WaveformGenerator.h"
#include "WhiteNoise.h"

#include "HighpassFilter.h"
#include "LowpassFilter.h"

#include "Delay.h"
#include "MultiTapDelay.h"
#include "DelayTap.h"
#include "VariableDelayTap.h"

#include "Multiplier.h"
#include "MonoToStereo.h"
#include "Mixer.h"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

int runLoopingDemo();
int runFMdemo();
int runNoiseDemo();
int runAMdemo();
int runDelayDemo();
int runMultiTapDelayDemo();
int runChorusDemo();

int main(){
    //runLoopingDemo();
    //runFMdemo();
    //runNoiseDemo();
    //runAMdemo(); //is this actually tremolo instead?
    //runDelayDemo();
    //runMultiTapDelayDemo();
    runChorusDemo();
    return 0;
}

int runChorusDemo(){
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 60, masterGain = 0.95;
    const double delayLineLengthInSeconds = 1; //second
    const double delayLineLengthInSamples = delayLineLengthInSeconds * sampleRate;
    
    cout << "delay line length = " << delayLineLengthInSeconds << " seconds" << endl;
    cout <<  "= " << delayLineLengthInSamples << " samples" << endl << endl;
    
    //sampling with TabPlay
    auto sample =
    std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    //true for looping, false for a one-shot
    SharedSource looper
    = std::make_shared<TabPlay>(framesPerBuffer,sample,true);
    
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSource(looper);
    
    //length in samples = delayLineLength seconds * sampleRate samples/seconds
    multiTapDelay->ReportDelayTapInSamples(delayLineLengthInSamples);
    
    auto mixer
    = std::make_shared<Mixer>(framesPerBuffer);
    
    const size_t tableSize = 4096;
    const double chorusDepth = 0.95; //fraction of delay line length in samples / 2
    const double timeDepth = chorusDepth * delayLineLengthInSeconds/2.;
    
    cout << "timeDepth: " << timeDepth << endl;
    
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = std::shared_ptr<LookupTable>(sineTableTemp);
    
    //auto tapTimeModulator = std::shared_ptr<Loscil>();
    
    const double frequency = 5;
    
    SharedSource tapModulator
    = std::make_shared<Loscil>(timeDepth,frequency,sampleRate,framesPerBuffer,sineTable);
    
    SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(delayLineLengthInSeconds/2.,framesPerBuffer);
    
    SharedSource tapTimeInSeconds = std::make_shared<Adder>(baseTapLengthInSeconds,tapModulator,framesPerBuffer);
    
    /*
    for(int i=0; i<1000; i++){
        const auto out = tapTimeInSeconds->out();
        tapModulator->ResetVisitedStatus();
        for(auto eachValue : out){
            std::cout << eachValue << "\n";
        }
    }
    std::cout << std::endl;
     */
    
    SharedSource tap
    = std::make_shared<VariableDelayTap>(multiTapDelay,
                                         tapTimeInSeconds,
                                         framesPerBuffer,
                                         sampleRate);
    mixer->AddSource(tap,0.5);
     
    auto mixerBase
    = SharedSource(mixer);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(mixerBase,framesPerBuffer);
    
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
int runMultiTapDelayDemo(){
    static const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    static const float duration = 4, masterGain = 0.95;
    
    //sampling with TabPlay
    auto second =
    std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
    
    //true for looping, false for a one-shot
    SharedSource oneShot
    = std::make_shared<TabPlay>(framesPerBuffer,second,true);
    
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSource(oneShot);
    multiTapDelay->ReportDelayTapInSamples(44100);//set to 1 at construction
    
    SharedSource tap
    = std::make_shared<DelayTap>(multiTapDelay,0.0,framesPerBuffer,sampleRate);
    SharedSource tap2
    = std::make_shared<DelayTap>(multiTapDelay,0.2,framesPerBuffer,sampleRate);
    SharedSource tap3
    = std::make_shared<DelayTap>(multiTapDelay,0.4,framesPerBuffer,sampleRate);
    
    auto mixer
    = std::make_shared<Mixer>(framesPerBuffer);
    
    mixer->AddSource(tap,1.0);
    mixer->AddSource(tap2,0.2);
    mixer->AddSource(tap3,0.2);
    
    auto mixerBase
    = SharedSource(mixer);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(mixerBase,framesPerBuffer);
    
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
    
    SharedSource oneShot
    = std::make_shared<TabPlay>(framesPerBuffer,beat,false); //true for looping, false for a one-shot
    
    SharedSource monoToStereo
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
    auto sineTable = std::shared_ptr<LookupTable>(sineTableTemp);
    
    SharedSource carrierFrequency
    = std::make_shared<Constant>(330.0,framesPerBuffer);
    
    float amp = 1.0, modulationFrequency = 110, depth =340.0;
    
    SharedSource modulator
    = std::make_shared<Loscil>(depth,modulationFrequency,sampleRate,framesPerBuffer,sineTable);
    
    SharedSource modulatedFrequency
    = std::make_shared<Adder>(carrierFrequency,modulator,framesPerBuffer);
    
    SharedSource fm
    = std::make_shared<Loscil2>(amp,modulatedFrequency,sampleRate,framesPerBuffer,sineTable);
    
    SharedSource monoToStereo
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
    SharedSource whiteNoise
    = std::make_shared<WhiteNoise>(framesPerBuffer);
    
    const double cutoffFrequency = 1000;
    
    SharedSource lowpassedWhiteNoise
    = std::make_shared<LowpassFilter>(cutoffFrequency,0.9,sampleRate,framesPerBuffer,whiteNoise);
    
    SharedSource monoToStereo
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
    SharedSource whiteNoise
    = std::make_shared<WhiteNoise>(framesPerBuffer);
    
    //Tables can be shared by Loscils
    
    //sine table
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = std::shared_ptr<LookupTable>(sineTableTemp);
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = std::shared_ptr<LookupTable>(cosineTableTemp);
    
    //tone
    SharedSource tone
    = std::make_shared<Loscil>(0.5,330,sampleRate,framesPerBuffer,cosineTable);
    
    //vibrato
    SharedSource envelope
    = std::make_shared<Loscil>(0.5,1.0,sampleRate,framesPerBuffer,sineTable);
    
    SharedSource offset
    = std::make_shared<Constant>(0.5,framesPerBuffer);
    
    SharedSource offsetEnvelope
    = std::make_shared<Adder>(envelope,offset,framesPerBuffer);
    
    //taking the address of a stack allocated, but don't worry, it's ok here.
    SharedSource am
    = std::make_shared<Multiplier>(tone,offsetEnvelope,framesPerBuffer);
    
    SharedSource monoToStereo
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
    
    auto beat =
    std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    SharedSource oneShot
    = std::make_shared<TabPlay>(framesPerBuffer,beat,true);
    
    float delayTime = 0.6; //sec
    int maxDelayInSamples = 88500;
    
    SharedSource delayed
    = std::make_shared<Delay>(delayTime,maxDelayInSamples,framesPerBuffer,sampleRate,oneShot);
    
    SharedSource mix
    = std::make_shared<Adder>(oneShot,delayed,framesPerBuffer);
    
    SharedSource monoToStereo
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
