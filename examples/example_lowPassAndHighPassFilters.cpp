
#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "WhiteNoise.hpp"
#include "LookupTable.hpp"
#include "LookupOscillator.hpp"
#include "Constant.hpp"
#include "Add.hpp"
#include "VariableLowpassFilter.hpp
#include "VariableHighpassFilter.hpp
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "WhiteNoise.hpp"
#include "GraphManager.hpp"

int main()
{
    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
    const size_t tableSize = 8192;
    const double lowerCutoff = 200, higherCutoff = 10000;
    const double a = (higherCutoff-lowerCutoff)/2.;
    const double duration = 5;
    const double masterGain = 1;

    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;
    {
        std::cout << "\t\nlow-pass-filtered white noise\n" << std::endl;

        const double modulationFrequency = 5;
        const double filterOutputGain = 0.40;

        WhiteNoise whiteNoise; // Mersenne twister white noise
        LookupTable cosineTable(tableSize, interpolation);
        GenerateWavetable(WaveShape::COSINE,cosineTable);
        LookupOscillator cosine(a,modulationFrequency,cosineTable);
        Constant offset(lowerCutoff+a);
        Add cutoffFrequency(cosine,offset);
        VariableLowpassFilter lowpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);

        MonoToStereo monoToStereo(lowpassedWhiteNoise);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    {
        std::cout << "\t\nhigh-pass-filtered white noise\n" << std::endl;

        const double modulationFrequency = 12;
        const double filterOutputGain = 0.80;

        WhiteNoise whiteNoise; // Mersenne twister white noise
        LookupTable cosineTable(tableSize, interpolation);
        GenerateWavetable(WaveShape::COSINE,cosineTable);
        LookupOscillator cosine(a,modulationFrequency,cosineTable);
        Constant offset(lowerCutoff+a);
        Add cutoffFrequency(cosine,offset);
        VariableHighpassFilter highpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);

        MonoToStereo monoToStereo(highpassedWhiteNoise);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    return 0;
}
