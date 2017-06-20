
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
    std::cout << "\t\nlow-pass-filtered white noise\n" << std::endl;
    {
        const double modulationFrequency = 5;
        const double lowerCutoff = 200, higherCutoff = 10000;
        const double duration = 5, masterGain = 0.40;
        const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
        const size_t tableSize = 8192;
        const double a = (higherCutoff-lowerCutoff)/2.;

        WhiteNoise whiteNoise; // Mersenne twister white noise
        WritableTable cosineTable(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTable);
        LookupOscillator cosine(a,modulationFrequency,&cosineTable);
        Constant offset(lowerCutoff+a);
        Add cutoffFrequency(&cosine,&offset);
        VariableLowpassFilter lowpassedWhiteNoise(&cutoffFrequency,1.0,&whiteNoise);

        MonoToStereo monoToStereo(&lowpassedWhiteNoise);
        monoToStereo.PrepareToPlay(sampleRate,framesPerBuffer);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    std::cout << "\t\nhigh-pass-filtered white noise\n" << std::endl;
    {
        const double modulationFrequency = 12;
        const double lowerCutoff = 200, higherCutoff = 10000;
        const double duration = 5, masterGain = 0.80;
        const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
        const size_t tableSize = 8192;
        const double a = (higherCutoff-lowerCutoff)/2.;

        WhiteNoise whiteNoise; // Mersenne twister white noise
        WritableTable cosineTable(tableSize);
        WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTable);
        LookupOscillator cosine(a,modulationFrequency,&cosineTable);
        Constant offset(lowerCutoff+a);
        Add cutoffFrequency(&cosine,&offset);
        VariableHighpassFilter highpassedWhiteNoise(&cutoffFrequency,1.0,&whiteNoise);

        MonoToStereo monoToStereo(&highpassedWhiteNoise);
        monoToStereo.PrepareToPlay(sampleRate,framesPerBuffer);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    return 0;
}
