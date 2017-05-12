
#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "WhiteNoise.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupOscillator.h"
#include "Constant.h"
#include "Add.h"
#include "VariableLowpassFilter.h"
#include "VariableHighpassFilter.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "WhiteNoise.h"
#include "GraphManager.hpp"

int main()
{
    std::cout << "\t\nlow-pass filter\n" << std::endl;
    {
        const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
        const double duration = 5, masterGain = 0.40;
        
        //mersenne twister white noise
        SharedSource whiteNoise = std::make_shared<WhiteNoise>();
        
        const size_t tableSize = 8192;
        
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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    std::cout << "\t\nhigh-pass filter\n" << std::endl;
    {
        const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
        const double duration = 5, masterGain = 0.40;
        
        //mersenne twister white noise
        SharedSource whiteNoise = std::make_shared<WhiteNoise>();
        
        const size_t tableSize = 8192;
        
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

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate, framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    return 0;
}
