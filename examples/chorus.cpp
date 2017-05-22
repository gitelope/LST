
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

        SampleTable sample("rickets_75_mono.wav");
        const int sampleRate = 44100;
        
        const size_t framesPerBuffer = 128;
        TabPlay looper(&sample,true); //true for looping
        
        const auto lowestFrequency = 0.5;
        Chorus chorus(lowestFrequency);
        chorus.RegisterInput(&looper);
        //                  gain    baseDelay   depth       frequency
        chorus.CreateNewTap(0.5,   0,          0,          0);     //original
        chorus.CreateNewTap(0.25,  0.01,       0.00151,    1.0);   //0.25,0.05,0.001,5
        chorus.CreateNewTap(0.25,  0.006,      0.001,      0.9);   //0.25,0.03,0.001,4.9

        MonoToStereo monoToStereo(&chorus);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    {
        std::cout << "\n\tchorus assembled from Sources\n" << std::endl;
        SampleTable sample("rickets_75_mono.wav");
        const int sampleRate = 44100;
        //auto sample = std::make_shared<SampleTable>("10_A4_long_9.2s_env_1.wav"); const int sampleRate = 48000;
        const int channels = 2, framesPerBuffer = 128;
        const double duration = 2, masterGain = 0.95;
        
        //const double delayLineLengthInSamples = delayLineLengthInSeconds * sampleRate;
        
        //const double chorusDepth = 0.99; //fraction of delay line length in samples / 2
        
        const size_t tableSize = 4096; //sine table for generating variable tap time
        
        
        TabPlay looper(&sample,true); //true for looping
        MultiTapDelay multiTapDelay;
        multiTapDelay.RegisterSource(&looper);

        Mixer mixer;

        WritableTable sineTable(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

        const auto baseDelay = std::vector<double>{0.05, 0.03}; // seconds
        const auto chorusDepth = std::vector<double>{0.0002, 0.0002}; // seconds
        std::vector<double> delayLineLengthInSeconds(baseDelay.size());
        const auto modulationFrequency = std::vector<double>{4.9, 7.5};
        for(size_t i=0; i < baseDelay.size(); ++i)
        {
            multiTapDelay.ReportDelayTapInSeconds(baseDelay[i]);
            assert(chorusDepth[i]<=baseDelay[i]);
            delayLineLengthInSeconds[i] = 2 * baseDelay[i];
        }

        //
        LookupOscillator tapModulator(chorusDepth,modulationFrequency,&sineTable);
        Constant baseTapLengthInSeconds(baseDelay);
        Add tapTimeInSeconds(&baseTapLengthInSeconds,&tapModulator);
        VariableDelayTap tap(&multiTapDelay, &tapTimeInSeconds);
        mixer.AddSource(&tap,0.25);
        //
        LookupOscillator tapModulator(chorusDepth,modulationFrequency,&sineTable);
        Constant baseTapLengthInSeconds(baseDelay);
        Add tapTimeInSeconds(&baseTapLengthInSeconds,&tapModulator);
        VariableDelayTap tap(&multiTapDelay, &tapTimeInSeconds);
        mixer.AddSource(&tap,0.25);
        //
        mixer.AddSource(&looper,0.5); // dry signal

        MonoToStereo monoToStereo(&mixer);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        
        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    {
        std::cout << "\n\tVariableChorus class\n" << std::endl;
        const int channels = 2;
        const double masterGain = 1;
        const double duration = 10; //seconds
        const double sampleRate = 44100;
        const size_t framesPerBuffer = 128;
        const auto lowestFrequency = 0.5;
        
        WhiteNoise whiteNoise;
        const double cutoffFrequency = 2000;
        LowpassFilter lowpassedWhiteNoise(cutoffFrequency,1.0,&whiteNoise);

        VariableChorus variableChorus(lowestFrequency);
        variableChorus.SetInput(&lowpassedWhiteNoise);

        //dry tap
        Constant dryGain(0); // why is this zeroed out? wa I testing to see if I got vibrato and then commited the changes?
        Constant zero(0);
        variableChorus.CreateNewTap(&dryGain, &zero, &zero, &zero);
        
        //tap 1
        Constant tapGain(0.5);
        const double baseDelayValue = 0.01;
        const double depthValue = baseDelayValue; //100% depth
        Constant baseDelay(baseDelayValue);
        Constant depth(depthValue);
        const double rateMin = 5, rateMax = 12;
        const double modulatorRate = 1./duration;
        
        const std::size_t tableSize = sampleRate / rateMin;
        WritableTable invertedCosineTable(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,invertedCosineTable);

        LookupOscillator modulator((rateMax - rateMin)/2., modulatorRate, &invertedCosineTable);
        Constant offset((rateMax-rateMin)/2. + rateMin);
        Add timeVaryingRate(&offset,&modulator);
        
        variableChorus.CreateNewTap(&tapGain, &baseDelay, &depth, &timeVaryingRate);
        
        //set to largest baseDelay * 2
        variableChorus.RequestDelayLineLength(baseDelayValue + depthValue + framesPerBuffer/sampleRate);

        MonoToStereo monoToStereo(&variableChorus);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }
    return 0;
}
