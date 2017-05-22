#include <iostream>
#include <memory>
#include <vector>

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

#include "Source.hpp"
#include "MonoToStereo.h"
#include "Audio.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupTable.h"
#include "WhiteNoise.h"
#include "MultiTapDelay.h"
#include "LowpassFilter.h"
#include "ChorusTap.h"
#include "VariableChorusTap.h"
#include "GraphManager.hpp"

int main()
{
    std::cout << "\n\tChorusTap class\n" << std::endl;
    {
        const int sampleRate = 44100;
        const size_t framesPerBuffer = 128;
        const int channels = 2;
        const double duration = 10; //seconds
        const double masterGain = 1;
        
        const double modulationFrequency = 5; //Hz
        const double baseDelay = 0.05; //seconds
        const double modulationDepth = baseDelay / 2.; //seconds
        
        std::size_t tableSize = sampleRate / modulationFrequency;
        
        WritableTable sine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sine);
        
        //    //sampling with TabPlay
        //    auto second =
        //    std::make_shared<SampleTable>("rickets_75_mono.wav");
        //
        //    //true for looping, false for a one-shot
        //    SharedSource oneShot = std::make_shared<TabPlay>(second,true);
        WhiteNoise whiteNoise;
        
        const double cutoffFrequency = 2000;
        
        LowpassFilter lowpassedWhiteNoise(cutoffFrequency,0.9,&whiteNoise);
        
        MultiTapDelay multiTapDelay;
        multiTapDelay.RegisterSource(&lowpassedWhiteNoise);
        multiTapDelay.ReportDelayTapInSeconds(baseDelay + modulationDepth);
        
        ChorusTap chorusTap(baseDelay, modulationDepth, modulationFrequency, &sine, &multiTapDelay);

        MonoToStereo monoToStereo(&chorusTap);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    std::cout << "\n\tVariableChorusTap class\n" << std::endl;
    {
        const int sampleRate = 44100;
        const size_t framesPerBuffer = 128;
        const int channels = 2;
        const double duration = 10; //seconds
        const double masterGain = 1;
        
        const double baseDelay = 0.05; //seconds
        const double modulationDepth = baseDelay / 2.; //seconds
        const double modFreqMax = 12; //Hz
        const double modFreqMin = 5; //Hz
        
        Constant baseDelaySource(baseDelay); //seconds
        Constant modulationDepthSource(modulationDepth);
        
        const std::size_t tableSize = sampleRate / modFreqMin;
        WritableTable invertedCosine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::INVERTED_COSINE,invertedCosine); // any reason for inverted cosine instead of sine (as used in last example)?
        
        const double modulatorRate = 1./duration;
        
        LookupOscillator modulator((modFreqMax-modFreqMin)/2.,modulatorRate,&invertedCosine);
        
        Constant offset((modFreqMax-modFreqMin)/2.+modFreqMin);

        // time-varying
        Add modulationFrequencySource(&offset,&modulator);
        
        WritableTable sine(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sine);
        
        WhiteNoise whiteNoise;

        const double cutoffFrequency = 2000;

        LowpassFilter lowpassedWhiteNoise(cutoffFrequency,0.9,&whiteNoise);
        
        MultiTapDelay multiTapDelay;
        multiTapDelay.RegisterSource(&lowpassedWhiteNoise);

        multiTapDelay.ReportDelayTapInSeconds(baseDelay * 2.); //assuming depth = 1
        //multiTapDelay->ReportDelayTapInSeconds(5.);

        VariableChorusTap variableChorusTap(&baseDelaySource, &modulationDepthSource, &modulationFrequencySource, &sine, &multiTapDelay);

        MonoToStereo monoToStereo(&variableChorusTap);

        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    return 0;
}