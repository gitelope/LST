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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    return 0;
}