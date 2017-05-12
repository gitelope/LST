
#include <iostream>
#include <memory>
#include <vector>

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

#include "Source.hpp"
#include "MonoToStereo.h"
#include "Audio.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "MultiTapDelay.h"
#include "Mixer.h"
#include "WaveformGenerator.h"
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "Constant.h"
#include "VariableDelayTap.h"
#include "Chorus.h"
#include "VariableChorus.h"
#include "WhiteNoise.h"
#include "LowpassFilter.h"
#include "GraphManager.hpp"

int main()
{
    {
        std::cout << "\n\tChorus class\n" << std::endl;
        const int channels = 2;
        const double masterGain = 1;
        const double duration = 10; //seconds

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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    {
        std::cout << "\n\tchorus assembled from Sources\n" << std::endl;
        auto sample = std::make_shared<SampleTable>("rickets_75_mono.wav"); const int sampleRate = 44100;
        //auto sample = std::make_shared<SampleTable>("10_A4_long_9.2s_env_1.wav"); const int sampleRate = 48000;
        const int channels = 2, framesPerBuffer = 128;
        const double duration = 2, masterGain = 0.95;
        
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
        
        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);
        
        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    {
        std::cout << "\n\tVariableChorus class\n" << std::endl;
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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    return 0;
}
