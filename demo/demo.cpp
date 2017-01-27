
#include <iostream>
using std::cout;
using std::endl;

#include <string>
#include <memory>
#include <vector>

#include "Source.h"

#include "Audio.h"

#include "Add.h"
#include "Constant.h"

#include "WritableTable.h"
#include "LookupTable.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "TabPlayExperimental.hpp"
#include "LookupOscillator.h"
#include "LookupOscillator2.h"
#include "VariableLookupOscillator.h"

#include "WaveformGenerator.h"
#include "WhiteNoise.h"

#include "HighpassFilter.h"
#include "LowpassFilter.h"
#include "VariableLowpassFilter.h"
#include "VariableHighpassFilter.h"

#include "Delay.h"
#include "MultiTapDelay.h"
#include "DelayTap.h"
#include "VariableDelayTap.h"

#include "CombFilter.h"
#include "AllPass.h"
#include "FDN.h"

#include "Multiply.h"
#include "MonoToStereo.h"
#include "Mixer.h"
#include "VariableMixer.h"

#include "Chorus.h"
#include "QuadChorus.h"

#include "ChorusTap.h"
#include "VariableChorusTap.h"
#include "VariableChorus.h"
#include "VariableQuadChorus.h"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

void DemoLooping();
void DemoTabPlayExperimental();
void DemoFM();
void DemoNoise();
void DemoNoise2();
void DemoNoise3();
void DemoAM();
void DemoDelay();
void DemoMultiTapDelay();
void DemoChorus();
void DemoCombFilter();
void DemoAllPass();
void DemoFiveSeriesAllPasses();
void DemoChorusClass();
void DemoFeedbackDelayNetwork();
void DemoFeedbackDelayNetworkClass();
void DemoQuadChorus();
void DemoQuadChorusWithChorusClass();
void DemoQuadChorusWithQuadChorusClass();
void DemoVariableMixer();
void DemoVariableLookupOscillator();
void DemoChorusTap();
void DemoVariableChorusTap();
void DemoVariableChorus();
void DemoVariableQuadChorus();

int main()
{
    
    //DemoTabPlayExperimental();
    //DemoLooping();
    //DemoFM();
    //DemoNoise();
    //DemoAM();
    DemoDelay();
    //DemoMultiTapDelay();
    //DemoChorus();
    //DemoCombFilter();
    //DemoAllPass();
    //DemoFiveSeriesAllPasses();
    //DemoChorusClass();
    //DemoFeedbackDelayNetwork();
    //DemoFeedbackDelayNetworkClass();
    //DemoQuadChorus();

    //DemoQuadChorusWithChorusClass();
    //DemoQuadChorusWithQuadChorusClass();

    //DemoVariableMixer();
    
    //DemoVariableLookupOscillator();
    
    //DemoChorusTap();
    //DemoVariableChorusTap();
    
    //DemoVariableChorus();
    //DemoVariableQuadChorus();
    
    //DemoNoise();
    //DemoNoise2();
    //DemoNoise3();
    
    return 0;
}
void DemoVariableQuadChorus()
{
    const int channels = 2;
    const double masterGain = 1;
    const double duration = 30; //seconds
    const double sampleRate = 44100;
    const size_t framesPerBuffer = 128;
    
    //chorus parameters
    const double wetDryMix_ = 0.5;
    const double baseDelay_ = 0.01; //0.01; //sec
    const double depth_ = baseDelay_; //100% depth
    //const double rate_ = 0.1; //Hz
    const double rateMin = 0.1, rateMax = 12;
    const double lowestFrequency = rateMin;
    
    auto chorus = std::make_shared<VariableQuadChorus>(lowestFrequency);

    {
        //beat loop
        //sampling with TabPlay
        auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
        
        //true for looping, false for a one-shot
        SharedSource oneShot = std::make_shared<TabPlay>(beat,true);
        chorus->SetInput(oneShot);
    }

//    {
//        //white noise input
//        SharedSource whiteNoise = std::make_shared<WhiteNoise>();
//        const double cutoffFrequency = 2000; //Hz
//        SharedSource lowpassedWhiteNoise
//        = std::make_shared<LowpassFilter>(cutoffFrequency,1.0,whiteNoise);
//        chorus->SetInput(lowpassedWhiteNoise);
//    }

    {
        //set chorus control inputs
        SharedSource wetDryMix = std::make_shared<Constant>(wetDryMix_);
        chorus->SetWetDryMix(wetDryMix);
        
        SharedSource baseDelay = std::make_shared<Constant>(baseDelay_);
        chorus->SetBaseDelay(baseDelay);
        
        SharedSource depth = std::make_shared<Constant>(depth_);
        chorus->SetDepth(depth);
        
        //static rate
        //SharedSource rate = std::make_shared<Constant>(rate_);
        //chorus->SetRate(rate);
        
        //dynamic rate
        const std::size_t tableSize = sampleRate / rateMin;
        auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,sineTableTemp);
        auto sineTable = SharedLookupTable(sineTableTemp);
        
        const double modulatorRate = 1./duration;
        
        SharedSource modulator
        = std::make_shared<LookupOscillator>((rateMax - rateMin)/2., modulatorRate, sineTable);
        
        SharedSource offset
        = std::make_shared<Constant>((rateMax-rateMin)/2. + rateMin);
        
        SharedSource timeVaryingRate
        = std::make_shared<Add>(offset,modulator);
    }

    chorus->RequestDelayLineLength(baseDelay_ + depth_ + framesPerBuffer/sampleRate);

    auto chorusUpcast = SharedSource(chorus);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(chorusUpcast);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoVariableChorus()
{
    const int channels = 2;
    const double masterGain = 1;
    const double duration = 10; //seconds
    const double sampleRate = 44100;
    const size_t framesPerBuffer = 128;
    const auto lowestFrequency = 0.5;

    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    const double cutoffFrequency = 2000;
    SharedSource lowpassedWhiteNoise
    = std::make_shared<LowpassFilter>(cutoffFrequency,1.0,whiteNoise);
    
    auto variableChorus = std::make_shared<VariableChorus>(lowestFrequency);
    variableChorus->SetInput(lowpassedWhiteNoise);
    
    {
        //dry tap
        SharedSource gain = std::make_shared<Constant>(0);
        SharedSource zero = std::make_shared<Constant>(0);
        variableChorus->CreateNewTap(gain, zero, zero, zero);
    }
    {
        //tap 1
        SharedSource gain = std::make_shared<Constant>(0.5);
        const double baseDelayValue = 0.01;
        const double depthValue = baseDelayValue; //100% depth
        SharedSource baseDelay = std::make_shared<Constant>(baseDelayValue);
        SharedSource depth = std::make_shared<Constant>(depthValue);
        const double rateMin = 5, rateMax = 12;
        
        const std::size_t tableSize = sampleRate / rateMin;
        auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,sineTableTemp);
        auto sineTable = SharedLookupTable(sineTableTemp);
        
        const double modulatorRate = 1./duration;
        
        SharedSource modulator
        = std::make_shared<LookupOscillator>((rateMax - rateMin)/2., modulatorRate, sineTable);
        
        SharedSource offset
        = std::make_shared<Constant>((rateMax-rateMin)/2. + rateMin);
        
        SharedSource timeVaryingRate
        = std::make_shared<Add>(offset,modulator);
        
        variableChorus->CreateNewTap(gain, baseDelay, depth, timeVaryingRate);
        
        //set to largest baseDelay * 2
        variableChorus->RequestDelayLineLength(baseDelayValue + depthValue + framesPerBuffer/sampleRate);
    }
    
    auto chorusUpcast = SharedSource(variableChorus);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(chorusUpcast);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoVariableChorusTap()
{
    cout << "VariableChorusTap" << endl;
    const int sampleRate = 44100;
    const size_t framesPerBuffer = 128;
    const int channels = 2;
    const double duration = 60; //seconds
    const double masterGain = 1;
    
    const double baseDelay = 0.05; //seconds
    const double modulationDepth = baseDelay / 2.; //seconds
    const double modFreqMax = 12; //Hz
    const double modFreqMin = 5; //Hz

    SharedSource baseDelaySource = std::make_shared<Constant>(baseDelay); //seconds
    SharedSource modulationDepthSource = std::make_shared<Constant>(modulationDepth);

    const std::size_t tableSize = sampleRate / modFreqMin;
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);
    
    const double modulatorRate = 1./duration;
    
    SharedSource modulator
    = std::make_shared<LookupOscillator>((modFreqMax-modFreqMin)/2.,modulatorRate,sineTable);
    
    SharedSource offset
    = std::make_shared<Constant>((modFreqMax-modFreqMin)/2.+modFreqMin);
    
    SharedSource modulationFrequencySource //which is itself time-varying
    = std::make_shared<Add>(offset,modulator);
    
    auto writableTable = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,writableTable);
    auto waveform = SharedLookupTable(writableTable);

    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    const double cutoffFrequency = 2000;
    
    SharedSource lowpassedWhiteNoise
    = std::make_shared<LowpassFilter>(cutoffFrequency,0.9,whiteNoise);
    
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSource(lowpassedWhiteNoise);
    
    multiTapDelay->ReportDelayTapInSeconds(baseDelay * 2.); //assuming depth = 1
    //multiTapDelay->ReportDelayTapInSeconds(5.);
    
    SharedSource variableChorusTap = std::make_shared<VariableChorusTap>
    (baseDelaySource, modulationDepthSource, modulationFrequencySource, waveform, multiTapDelay);

    SharedSource monoToStereo = std::make_shared<MonoToStereo>(variableChorusTap);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoChorusTap()
{
    cout << "ChorusTap" << endl;
    const int sampleRate = 44100;
    const size_t framesPerBuffer = 128;
    const int channels = 2;
    const double duration = 10; //seconds
    const double masterGain = 1;

    const double modulationFrequency = 5; //Hz
    const double baseDelay = 0.05; //seconds
    const double modulationDepth = baseDelay / 2.; //seconds
    
    std::size_t tableSize = sampleRate / modulationFrequency;
    
    auto writableTable = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,writableTable);
    auto waveform = SharedLookupTable(writableTable);
    
//    //sampling with TabPlay
//    auto second =
//    std::make_shared<SampleTable>("rickets_75_mono.wav");
//    
//    //true for looping, false for a one-shot
//    SharedSource oneShot = std::make_shared<TabPlay>(second,true);
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    const double cutoffFrequency = 2000;
    
    SharedSource lowpassedWhiteNoise
    = std::make_shared<LowpassFilter>(cutoffFrequency,0.9,whiteNoise);
    
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSource(lowpassedWhiteNoise);
    multiTapDelay->ReportDelayTapInSeconds(baseDelay + modulationDepth);
    
    SharedSource chorusTap = std::make_shared<ChorusTap>
    (baseDelay, modulationDepth, modulationFrequency, waveform, multiTapDelay);

    SharedSource monoToStereo = std::make_shared<MonoToStereo>(chorusTap);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
    
}
void DemoVariableLookupOscillator()
{
    const int sampleRate = 48000;
    const size_t framesPerBuffer = 128;
    const int channels = 2;
    const double duration = 8; //seconds
    const double masterGain = 1;
    
    const double gainFrequency = 4./duration;
    
    //change this!!
    const double lowestFrequency = gainFrequency;
    
    const size_t tableSize = sampleRate/lowestFrequency;
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);
    
    //sine table
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);

    
    
    SharedSource gain
    = std::make_shared<LookupOscillator>(1.0,gainFrequency, sineTable);
    
    //don't change this.
    //will go up and down. the first half of a sine period.
    //if you let it go negative, the lookup won't do anything useful. i suppose it's the negative phase incrementing (decrementing)
    
    //could LookupOscialltorV do something useful with negative frequencies?
    //assert(false); //so that I address the above issue.
    
    const double modulationRate = 1./duration;
    
    SharedSource frequency
    = std::make_shared<LookupOscillator>(440.,modulationRate, sineTable);
    
    SharedSource lookupOscillator = std::make_shared<VariableLookupOscillator>(gain,frequency,cosineTable);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(lookupOscillator);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoVariableMixer()
{
    const int sampleRate = 48000;
    const size_t framesPerBuffer = 128;
    const int channels = 2;
    const double duration = 30; //seconds
    const double masterGain = 1;
    const double f = 220; //base audible frequency
    const double f_low = 0.5; //base low frequency. will sound twice as fast as you might think.
    
    const std::vector<double> audibleFrequencies = {f, 5/4.*f, 3/2.*f, 2*f};
    const std::vector<double> lowFrequencies = {f_low, 5/4.*f_low,  3/2.*f_low, 2*f_low};

    const double lowestFrequency = f_low/20.;
    
    const size_t tableSize = sampleRate/lowestFrequency;

    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);
    
    //sine table
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);
    
    auto mixer = std::make_shared<VariableMixer>();
    
    const double gain = 1./audibleFrequencies.size();
    for(size_t i = 0; i < audibleFrequencies.size(); i++)
    {
        SharedSource tone
        = std::make_shared<LookupOscillator>(gain,audibleFrequencies[i],cosineTable);
        SharedSource variableGain
        = std::make_shared<LookupOscillator>(f_low/lowFrequencies[i],lowFrequencies[i],sineTable); // 0 to 1 amplitude. values -1 to 1.
        mixer->AddSource(tone, variableGain);
    }
    
    SharedSource mixerMasterGain
    = std::make_shared<LookupOscillator>(1.0,lowestFrequency,sineTable); // 0 to 1 amplitude. values -1 to 1.
    
    mixer->SetMasterGain(mixerMasterGain);
    
    SharedSource mixerUpcast(mixer);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(mixerUpcast);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoQuadChorusWithChorusClass()
{
    auto sample =
    std::make_shared<SampleTable>("rickets_75_mono.wav");
    const int sampleRate = 44100;
    
    const size_t framesPerBuffer = 128;
    SharedSource looper = std::make_shared<TabPlay>(sample,true); //true for looping
    
    const auto lowestFrequency = 0.5;
    auto chorus = std::make_shared<Chorus>(lowestFrequency);
    chorus->RegisterInput(looper);
    
    const double depth = 0.001; //seconds
    const double baseDelay = 0.01; //seconds
    const double frequency = 1.0;
    assert(depth<=baseDelay);
    
    //gain, baseDelay(s), depth(s), frequency
    chorus->CreateNewTap(0.5, 0, 0, 0);  //dry tap
    
    const double tapGain = 0.5/4.; //assuming 50/50 wet/dry
    const size_t tableSize = 4096;
    
    const std::vector<WaveformGenerator::Shapes> waveShapes =
    {
        WaveformGenerator::Shapes::SINE,
        WaveformGenerator::Shapes::INVERTED_SINE,
        WaveformGenerator::Shapes::COSINE,
        WaveformGenerator::Shapes::INVERTED_COSINE
    };
    
    //chorus taps
    for(WaveformGenerator::Shapes eachWaveShape : waveShapes)
    {
        auto writableTable = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(eachWaveShape, writableTable);
        auto waveform = SharedLookupTable(writableTable);
        chorus->CreateNewTapWithWaveform(tapGain, baseDelay,  depth,  frequency, waveform);
    }

    auto chorusUpcast = SharedSource(chorus);

    SharedSource monoToStereo = std::make_shared<MonoToStereo>(chorusUpcast);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);

    Audio audio;
    const int channels = 2;
    const double masterGain = 1;
    const double duration = 5; //seconds
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoQuadChorusWithQuadChorusClass()
{
    auto sample =
    std::make_shared<SampleTable>("rickets_75_mono.wav");
    const int sampleRate = 44100;
    const size_t framesPerBuffer = 128;
    SharedSource looper = std::make_shared<TabPlay>(sample,true); //true for looping
    
    const auto lowestFrequency = 0.5;
    auto quadChorus = std::make_shared<QuadChorus>(lowestFrequency);
    quadChorus->RegisterInput(looper);
    
    const double depth = 0.001; //seconds
    const double baseDelay = 0.01; //seconds
    const double rate = 1.0; //Hz
    assert(depth<=baseDelay);

    quadChorus->SetDepth(depth);
    quadChorus->SetBaseDelay(baseDelay);
    quadChorus->SetRate(rate);
    quadChorus->SetWetDryMix(0.5);
    
    auto quadChorusUpcast = SharedSource(quadChorus);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(quadChorusUpcast);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    const int channels = 2;
    const double masterGain = 1;
    const double duration = 5; //seconds
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoQuadChorus()
{
    auto sample = std::make_shared<SampleTable>("rickets_75_mono.wav"); const int sampleRate = 44100;
    //auto sample = std::make_shared<SampleTable>("10_A4_long_9.2s_env_1.wav"); const int sampleRate = 48000;
    const int channels = 2, framesPerBuffer = 128;
    const double duration = 10, masterGain = 0.95;

    const size_t tableSize = 4096; //sine table for generating variable tap time

    SharedSource looper = std::make_shared<TabPlay>(sample,true); //true for looping
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSource(looper);

    auto mixer = std::make_shared<Mixer>();

    const double chorusDepth = 0.001; //seconds
    const double baseDelay = 0.010; //seconds
    assert(chorusDepth<=baseDelay);
    SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(baseDelay);

    //what's the correct minimum value for this?
    //some function of chorus depth and buffer size?
    //if the buffer size in seconds is greater than chorusDepth, maybe then it is relevant.
    const double delayLineLengthInSeconds = 2 * baseDelay; //chorusDepth instead of baseDelay
    multiTapDelay->ReportDelayTapInSeconds(delayLineLengthInSeconds);
    const double modulationFrequency = 2.0; //Hz
    const double tapGain = 0.125;
    {
        //0 - dry tap
        
        SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(0); //0 dela for the dry tap
        
        auto writableTable = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,writableTable);
        auto sineTable = SharedLookupTable(writableTable);
        
        SharedSource tapModulator =
        std::make_shared<LookupOscillator>(0,modulationFrequency,sineTable);
        
        SharedSource tapTimeInSeconds =
        std::make_shared<Add>(baseTapLengthInSeconds,tapModulator);
        
        SharedSource tap =
        std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
        mixer->AddSource(tap,0.5);
    }
    {
        //1 - sine tap
        auto writableTable = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,writableTable);
        auto sineTable = SharedLookupTable(writableTable);
        
        SharedSource tapModulator =
        std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sineTable);
        
        SharedSource tapTimeInSeconds =
        std::make_shared<Add>(baseTapLengthInSeconds,tapModulator);
        
        SharedSource tap =
        std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
        mixer->AddSource(tap,tapGain);
    }
    {
        //2 - inverted sine tap
        auto writableTable = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_SINE,writableTable);
        auto invertedSineTable = SharedLookupTable(writableTable);
        
        SharedSource tapModulator =
        std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,invertedSineTable);
        
        SharedSource tapTimeInSeconds =
        std::make_shared<Add>(baseTapLengthInSeconds,tapModulator);
        
        SharedSource tap =
        std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
        mixer->AddSource(tap,tapGain);
    }
    {
        //3 - cosine tap
        auto writableTable = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,writableTable);
        auto cosineTable = SharedLookupTable(writableTable);
        
        SharedSource tapModulator =
        std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,cosineTable);
        
        SharedSource tapTimeInSeconds =
        std::make_shared<Add>(baseTapLengthInSeconds,tapModulator);
        
        SharedSource tap =
        std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
        mixer->AddSource(tap,tapGain);
    }
    {
        //4 - inverted cosine tap
        auto writableTable = std::make_shared<WritableTable>(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,writableTable);
        auto invertedCosineTable = SharedLookupTable(writableTable);
        
        SharedSource tapModulator =
        std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,invertedCosineTable);
        
        SharedSource tapTimeInSeconds =
        std::make_shared<Add>(baseTapLengthInSeconds,tapModulator);
        
        SharedSource tap =
        std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
        mixer->AddSource(tap,tapGain);
    }
    
    //mixer->AddSource(looper,0.2);
    
    auto mixerBase = SharedSource(mixer);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(mixerBase);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoFeedbackDelayNetworkClass()
{
    const double wetDryMix = 0.3;
    const std::vector<double> delayTimes = {0.029,0.037,0.057,0.0051};
    const double feedbackGain = 0.95;
    
    /*
    const double c = 1./delayTimes.size();
    std::vector<std::vector<double>> feedbackMatrix =
    {
        {c, c, c},
        {c, c, c},
        {c, c, c}
    };
    */

    /*
    // a Hadamard matrix (H4)
    const double h = 0.5;
    std::vector<std::vector<double>> feedbackMatrix =
    {
        {h, h, h, h},
        {h,-h, h,-h},
        {h, h,-h,-h},
        {h,-h,-h, h}
    };
    */
    
    //https://ccrma.stanford.edu/~jos/pasp/History_FDNs_Artificial_Reverberation.html
    const double c = 1./sqrt(2.);
    std::vector<std::vector<double>> feedbackMatrix =
    {
        { 0, c, c, 0},
        {-c, 0, 0,-c},
        { c, 0, 0,-c},
        { 0, c,-c, 0}
    };
    
    const double masterGain = 1;
    const double duration = 20; //seconds

    const int sampleRate = 44100;
    const int channels = 2;
    const size_t framesPerBuffer = 128;

    auto sample =
    std::make_shared<SampleTable>("rickets_75_mono.wav");

    SharedSource looper
    = std::make_shared<TabPlay>(sample,true); //true for looping
    
    auto fdn = std::make_shared<FDN>(delayTimes, feedbackGain, feedbackMatrix, wetDryMix, looper);
    
    auto fdnUpcast = SharedSource(fdn);
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(fdnUpcast);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoFeedbackDelayNetwork()
{
    const std::vector<double> feedbackGains = {-0.95,0.95,0.95,-0.95};
    const std::vector<double> delayTimes = {0.029,0.037,0.057,0.0051};
    
    const double masterGain = 1;
    const double duration = 20; //seconds
    
    const int sampleRate = 44100;
    const int channels = 2;
    const size_t framesPerBuffer = 128;
    
    auto sample =
    std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    SharedSource looper
    = std::make_shared<TabPlay>(sample,true); //true for looping

    //construct delays
    auto delays = std::vector<SharedDelay>();
    for(auto const & eachDelayTime : delayTimes)
    {
        delays.push_back(std::make_shared<Delay>(eachDelayTime));
    }

    //create output Mixer
    auto outputMixer = std::make_shared<Mixer>(1./delays.size());

    //connect delays to output Mixer
    for(auto & eachDelay : delays)
    {
        auto delayUpcast = SharedSource(eachDelay);
        outputMixer->AddSource(delayUpcast, 1.);
    }
    
    //create the feedback Mixers. (will function as matrix Mixer.)
    auto feedbackMixers = std::vector<SharedMixer>();
    for(std::size_t i=0; i<feedbackGains.size(); i++)
    {
        feedbackMixers.push_back(std::make_shared<Mixer>(feedbackGains[i]));
    }

    //connect delays to feedback mixers
    for(auto & eachMixer : feedbackMixers)
    {
        for(auto & eachDelay : delays)
        {
            auto delayUpcast = SharedSource(eachDelay);
            eachMixer->AddSource(delayUpcast, 1./delays.size());
        }
    }

    //create Adders
    auto adders = std::vector<SharedAdd>();
    for(auto & eachFeedbackMixer : feedbackMixers)
    {
        auto mixerUpcast = SharedSource(eachFeedbackMixer);
        adders.push_back(std::make_shared<Add>(looper,mixerUpcast));
    }

    //register adders as inputs to the Delays
    for(size_t i=0; i<delays.size(); i++)
    {
        auto adderUpcast = SharedSource(adders.at(i));
        delays.at(i)->SetInput(adderUpcast);
    }

    auto mixerUpcast = SharedSource(outputMixer);
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(mixerUpcast);

    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);

    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoChorusClass()
{
    auto sample =
    std::make_shared<SampleTable>("rickets_75_mono.wav");
    const int sampleRate = 44100;
    
    const size_t framesPerBuffer = 128;
    SharedSource looper = std::make_shared<TabPlay>(sample,true); //true for looping
    
    const auto lowestFrequency = 0.5;
    auto chorus = std::make_shared<Chorus>(lowestFrequency);
    chorus->RegisterInput(looper);
    //                  gain    baseDelay   depth       frequency
    chorus->CreateNewTap(0.5,   0,          0,          0);     //original
    chorus->CreateNewTap(0.25,  0.01,       0.00151,    1.0);   //0.25,0.05,0.001,5
    chorus->CreateNewTap(0.25,  0.006,      0.001,      0.9);   //0.25,0.03,0.001,4.9
    
    auto chorusUpcast = SharedSource(chorus);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(chorusUpcast);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    const int channels = 2;
    const double masterGain = 1;
    const double duration = 10; //seconds
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoChorus()
{
    auto sample = std::make_shared<SampleTable>("rickets_75_mono.wav"); const int sampleRate = 44100;
    //auto sample = std::make_shared<SampleTable>("10_A4_long_9.2s_env_1.wav"); const int sampleRate = 48000;
    const int channels = 2, framesPerBuffer = 128;
    const double duration = 1, masterGain = 0.95;
    
    //const double delayLineLengthInSamples = delayLineLengthInSeconds * sampleRate;
    
    //const double chorusDepth = 0.99; //fraction of delay line length in samples / 2
    
    const size_t tableSize = 4096; //sine table for generating variable tap time
    
    
    SharedSource looper = std::make_shared<TabPlay>(sample,true); //true for looping
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSource(looper);
    
    auto mixer = std::make_shared<Mixer>();
    
    auto writableTable = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,writableTable);
    auto sineTable = SharedLookupTable(writableTable);
    
    {
        const double baseDelay = 0.05; //seconds
        const double chorusDepth = 0.0002; //seconds
        const double delayLineLengthInSeconds = baseDelay * 2; //second
        multiTapDelay->ReportDelayTapInSeconds(delayLineLengthInSeconds);
        assert(chorusDepth<=baseDelay);
        const double modulationFrequency = 4.9; //Hz
    
        SharedSource tapModulator =
        std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sineTable);
    
        SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(baseDelay);
    
        SharedSource tapTimeInSeconds =
        std::make_shared<Add>(baseTapLengthInSeconds,tapModulator);
    
        SharedSource tap =
        std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
        mixer->AddSource(tap,0.25);
    }
    {
        const double baseDelay = 0.03; //seconds
        const double chorusDepth = 0.0002; //seconds
        const double delayLineLengthInSeconds = baseDelay * 2; //second
        multiTapDelay->ReportDelayTapInSeconds(delayLineLengthInSeconds);
        assert(chorusDepth<=baseDelay);
        const double modulationFrequency = 7.5; //Hz
        
        SharedSource tapModulator =
        std::make_shared<LookupOscillator>(chorusDepth,modulationFrequency,sineTable);
        
        SharedSource baseTapLengthInSeconds = std::make_shared<Constant>(baseDelay);
        
        SharedSource tapTimeInSeconds =
        std::make_shared<Add>(baseTapLengthInSeconds,tapModulator);
        
        SharedSource tap =
        std::make_shared<VariableDelayTap>(multiTapDelay, tapTimeInSeconds);
        mixer->AddSource(tap,0.25);
    }
    
    mixer->AddSource(looper,0.5);
     
    auto mixerBase = SharedSource(mixer);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(mixerBase);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoMultiTapDelay()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 4, masterGain = 0.95;
    
    //sampling with TabPlay
    auto second =
    std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
    
    //true for looping, false for a one-shot
    SharedSource oneShot = std::make_shared<TabPlay>(second,true);
    
    auto multiTapDelay = std::make_shared<MultiTapDelay>();
    multiTapDelay->RegisterSource(oneShot);
    multiTapDelay->ReportDelayTapInSeconds(1.);//set to 1 at construction
    
    SharedSource tap = std::make_shared<DelayTap>(multiTapDelay,0.0);
    SharedSource tap2 = std::make_shared<DelayTap>(multiTapDelay,0.2);
    SharedSource tap3 = std::make_shared<DelayTap>(multiTapDelay,0.4);
    
    auto mixer = std::make_shared<Mixer>();
    
    mixer->AddSource(tap,1.0);
    mixer->AddSource(tap2,0.2);
    mixer->AddSource(tap3,0.2);
    
    auto mixerBase = SharedSource(mixer);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(mixerBase);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoLooping()
{
    const int sampleRate = 44100, framesPerBuffer = 128;
    const double duration = 4, masterGain = 0.95;
    
    //sampling with TabPlay
    auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    //true for looping, false for a one-shot
    SharedSource oneShot = std::make_shared<TabPlay>(beat,false);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(oneShot);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    const int channels = 2;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoTabPlayExperimental()
{
    // testing out new TabPlayExperimental with new
    // start and stop times (including infinite play)

    const int sampleRate = 44100, framesPerBuffer = 128;
    const double duration = 11, masterGain = 0.95;
    
    // time in seconds to start and stop playback
    const double start = 0;
    const double end = 0; // end <= 0 --> no limit other than looping (t/f)
    
    //sampling with TabPlay
    auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    //true for looping, false for a one-shot
    SharedSource oneShot = std::make_shared<TabPlayExperimental>( beat, true, start, end );
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(oneShot);
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    const int channels = 2;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoFM()
{
    const int sampleRate = 44100, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 1, masterGain = 0.30;
    
    // simple FM modulation
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);

    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);
    
    SharedSource carrierFrequency
    = std::make_shared<Constant>(330.0);
    
    const double amp = 1.0, modulationFrequency = 110, depth =340.0;
    
    SharedSource modulator
    = std::make_shared<LookupOscillator>(depth,modulationFrequency,sineTable);
    
    SharedSource modulatedFrequency
    = std::make_shared<Add>(carrierFrequency,modulator);
    
    SharedSource fm
    = std::make_shared<LookupOscillator2>(amp,modulatedFrequency,sineTable);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(fm);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoNoise()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 10, masterGain = 0.40;
    
    //mersenne twister white noise
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    const double cutoffFrequency = 1000;
    
    SharedSource lowpassedWhiteNoise
    = std::make_shared<LowpassFilter>(cutoffFrequency,0.9,whiteNoise);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(lowpassedWhiteNoise);
    
    monoToStereo->PrepareToPlay(sampleRate,framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    audio.RunStreamForDuration(duration);
}
void DemoNoise2()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 10, masterGain = 0.40;
    
    //mersenne twister white noise
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();

    const size_t tableSize = 4096;
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);

    const double lowerCutoff = 200;
    const double higherCutoff = 10000;
    
    const double modulationFrequency = 12;
    
    const double a = (higherCutoff-lowerCutoff)/2.;
    
    SharedSource cosine
    = std::make_shared<LookupOscillator>(a,modulationFrequency,cosineTable);
    
    SharedSource offset
    = std::make_shared<Constant>(lowerCutoff+a);
    
    SharedSource cutoffFrequency
    = std::make_shared<Add>(cosine,offset);
    
    SharedSource lowpassedWhiteNoise
    = std::make_shared<VariableLowpassFilter>(cutoffFrequency,1.0,whiteNoise);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(lowpassedWhiteNoise);
    
    monoToStereo->PrepareToPlay(sampleRate,framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoNoise3()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 10, masterGain = 0.40;
    
    //mersenne twister white noise
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    const size_t tableSize = 4096;
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);
    
    const double lowerCutoff = 200;
    const double higherCutoff = 10000;
    
    const double modulationFrequency = 4;
    
    const double a = (higherCutoff-lowerCutoff)/2.;
    
    SharedSource cosine
    = std::make_shared<LookupOscillator>(a,modulationFrequency,cosineTable);
    
    SharedSource offset
    = std::make_shared<Constant>(lowerCutoff+a);
    
    SharedSource cutoffFrequency
    = std::make_shared<Add>(cosine,offset);
    
    SharedSource highpassedWhiteNoise
    = std::make_shared<VariableHighpassFilter>(cutoffFrequency,1.0,whiteNoise);
    
    SharedSource monoToStereo
    = std::make_shared<MonoToStereo>(highpassedWhiteNoise);
    
    monoToStereo->PrepareToPlay(sampleRate,framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoAM()
{
    const int sampleRate = 44100, channels = 2, 
    framesPerBuffer = 128, tableSize = 400;
    
    const double duration = 2, masterGain = 0.5;   
    
    //mersenne twister white noise
    SharedSource whiteNoise = std::make_shared<WhiteNoise>();
    
    //Tables can be shared by LookupOscillators
    
    //sine table
    auto sineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTableTemp);
    auto sineTable = SharedLookupTable(sineTableTemp);
    
    //cosine table
    auto cosineTableTemp = std::make_shared<WritableTable>(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTableTemp);
    auto cosineTable = SharedLookupTable(cosineTableTemp);
    
    //tone
    SharedSource tone
    = std::make_shared<LookupOscillator>(0.5,330,cosineTable);
    
    //vibrato
    SharedSource envelope
    = std::make_shared<LookupOscillator>(0.5,1.0,sineTable);
    
    SharedSource offset
    = std::make_shared<Constant>(0.5);
    
    SharedSource offsetEnvelope
    = std::make_shared<Add>(envelope,offset);
    
    //taking the address of a stack allocated, but don't worry, it's ok here.
    SharedSource am
    = std::make_shared<Multiply>(tone,offsetEnvelope);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(am);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoDelay()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 2, masterGain = 0.95;
    
    //run a sample through delay and mix with the original
    
    auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    SharedSource oneShot = std::make_shared<TabPlay>(beat,true);
    
    const double delayTime = 0.6; //sec
    
    SharedSource delayed
    = std::make_shared<Delay>(delayTime,oneShot);
    
    SharedSource mix
    = std::make_shared<Add>(oneShot,delayed);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(mix);
    //SharedSource monoToStereo = std::make_shared<MonoToStereo>(mix);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain); 
    audio.RunStreamForDuration(duration);
}
void DemoCombFilter()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 4, masterGain = 0.95;
    
    //run a sample through delay and mix with the original
    
    auto beat = std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
    
    SharedSource oneShot = std::make_shared<TabPlay>(beat,false);
    
    const double delayTime = 1; //sec
    //double delayTime = 0.02; //sec - more typical for a "comb filter"
    
    SharedSource comb
    = std::make_shared<CombFilter>(delayTime,0.85,oneShot);
    
    //SharedSource mix = std::make_shared<Add>(oneShot,delayed);
    
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(comb);
    //SharedSource monoToStereo = std::make_shared<MonoToStereo>(mix);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoAllPass()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 10, masterGain = 0.95;
    
    //run a sample through delay and mix with the original
    
    auto beat = std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
    
    SharedSource oneShot = std::make_shared<TabPlay>(beat,false);
    
    const double delayTime = 1; //sec
    
    SharedSource allPass
    = std::make_shared<AllPass>(delayTime,0.85,oneShot);

    SharedSource monoToStereo = std::make_shared<MonoToStereo>(allPass);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
void DemoFiveSeriesAllPasses()
{
    const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
    const double duration = 10, masterGain = 0.95;
    
    //run a sample through delay and mix with the original
    
    auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
    
    SharedSource oneShot = std::make_shared<TabPlay>(beat,true);

    SharedSource ap1
    = std::make_shared<AllPass>(0.1, 0.7, oneShot);
    
    SharedSource ap2
    = std::make_shared<AllPass>(0.068, -0.7, ap1);
    
    SharedSource ap3
    = std::make_shared<AllPass>(0.06, 0.7, ap2);
    
    SharedSource ap4
    = std::make_shared<AllPass>(0.0197, 0.7, ap3);
    
    SharedSource ap5
    = std::make_shared<AllPass>(0.00585, 0.7, ap4);
    
    auto mixer = std::make_shared<Mixer>();
    
    //Schroeder's diagram doesn't show mixing with the dry signal but I think it sounds better that way
    mixer->AddSource(oneShot, 0.7);
    mixer->AddSource(ap5, 0.3);
    
    auto mixerBase = SharedSource(mixer);
    SharedSource monoToStereo = std::make_shared<MonoToStereo>(mixerBase);
    
    monoToStereo->PrepareToPlay(sampleRate, framesPerBuffer);
    
    Audio audio;
    audio.Initialize(channels);
    audio.OpenStream(sampleRate,framesPerBuffer,monoToStereo,masterGain);
    audio.RunStreamForDuration(duration);
}
