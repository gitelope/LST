
#include <iostream>
#include <memory>
#include <cassert>

#include "Source.hpp"
#include "SampleTable.h"
#include "TabPlay.h"
#include "MultiTapDelay.h"
#include "Mixer.h"
#include "Constant.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupOscillator.h"
#include "VariableDelayTap.h"
#include "Add.h"
#include "MonoToStereo.h"
#include "Audio.h"

#include "Chorus.h"
#include "QuadChorus.h"
#include "VariableQuadChorus.h"

#include "GraphManager.hpp"

int main()
{
    std::cout << "\n\tquad-chorus assembled from Sources (no Choruses used)\n" << std::endl;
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
        
        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    std::cout << "\n\tquad-chorus made from Choruses\n" << std::endl;
    {
        const int channels = 2;
        const double masterGain = 1;
        const double duration = 5; //seconds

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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    std::cout << "\n\tQuadChorus class\n" << std::endl;
    {
        const int channels = 2;
        const double masterGain = 1, duration = 5; // seconds
        const size_t framesPerBuffer = 128;
        const auto lowestFrequency = 0.5;
        
        const double depth = 0.001, baseDelay = 0.01; // seconds, seconds
        const double rate = 1.0; // Hz
        const double wetDryMix = 0.5;

        auto sample =
        std::make_shared<SampleTable>("rickets_75_mono.wav");
        const int sampleRate = 44100;
        SharedSource looper = std::make_shared<TabPlay>(sample,true); //true for looping

        auto quadChorus = std::make_shared<QuadChorus>(lowestFrequency);
        quadChorus->RegisterInput(looper);
        
        assert(depth<=baseDelay);
        
        quadChorus->SetDepth(depth);
        quadChorus->SetBaseDelay(baseDelay);
        quadChorus->SetRate(rate);
        quadChorus->SetWetDryMix(wetDryMix);
        
        auto quadChorusUpcast = SharedSource(quadChorus);
        
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(quadChorusUpcast);

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    std::cout << "\n\tVariableQuadChorus class\n" << std::endl;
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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    return 0;
}
