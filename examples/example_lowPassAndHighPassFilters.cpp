
#include <iostream>
#include <cstddef>
#include <math/WhiteNoise.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <filters/VariableLowpassFilter.hpp>
#include <filters/VariableHighpassFilter.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>

using namespace lst;

int main()
{
    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
    const size_t tableSize = 8192;
    const double lowerCutoff = 200, higherCutoff = 10000;
    const double a = (higherCutoff-lowerCutoff)/2.;
    const double duration = 5;
    const double masterGain = 1;

    const auto interpolation = InterpolationStrategy::hermite;
    {
        std::cout << "\n\tlow-pass-filtered white noise\n" << std::endl;

        const double modulationFrequency = 5;
        const double filterOutputGain = 0.40;

        WhiteNoise whiteNoise; // Mersenne twister white noise
        LookupTable cosineTable(tableSize, interpolation);
        GenerateWavetable(WaveShape::COSINE,cosineTable);
        LookupOscillator cosine(a,modulationFrequency,cosineTable);
        Constant offset(lowerCutoff+a);
        Add cutoffFrequency(cosine,offset);

        VariableLowpassFilter lowpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);
        MonoToStereo stereoUpmix(lowpassedWhiteNoise);
        GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    {
        std::cout << "\n\thigh-pass-filtered white noise\n" << std::endl;

        const double modulationFrequency = 12;
        const double filterOutputGain = 0.40;

        WhiteNoise whiteNoise; // Mersenne twister white noise
        LookupTable cosineTable(tableSize, interpolation);
        GenerateWavetable(WaveShape::COSINE,cosineTable);
        LookupOscillator cosine(a,modulationFrequency,cosineTable);
        Constant offset(lowerCutoff+a);
        Add cutoffFrequency(cosine,offset);

        VariableHighpassFilter highpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);
        MonoToStereo stereoUpmix(highpassedWhiteNoise);
        GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    return 0;
}
