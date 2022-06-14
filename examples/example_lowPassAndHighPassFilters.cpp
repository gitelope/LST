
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

int main()
{
    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;
    const size_t tableSize = 8192;
    const double lowerCutoff = 200, higherCutoff = 10000;
    const double a = (higherCutoff-lowerCutoff)/2.;
    const double duration = 5;
    const double masterGain = 1;

    const auto interpolation = lst::InterpolationStrategy::hermite;
    {
        std::cout << "\n\tlow-pass-filtered white noise\n" << std::endl;

        const double modulationFrequency = 5;
        const double filterOutputGain = 0.40;

        lst::WhiteNoise whiteNoise; // Mersenne twister white noise
        lst::LookupTable cosineTable(tableSize, interpolation);
        GenerateWavetable(lst::WaveShape::COSINE,cosineTable);
        lst::LookupOscillator cosine(a,modulationFrequency,cosineTable);
        lst::Constant offset(lowerCutoff+a);
        lst::Add cutoffFrequency(cosine,offset);

        lst::VariableLowpassFilter lowpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);
        lst::MonoToStereo stereoUpmix(lowpassedWhiteNoise);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    {
        std::cout << "\n\thigh-pass-filtered white noise\n" << std::endl;

        const double modulationFrequency = 12;
        const double filterOutputGain = 0.80;

        lst::WhiteNoise whiteNoise; // Mersenne twister white noise
        lst::LookupTable cosineTable(tableSize, interpolation);
        GenerateWavetable(lst::WaveShape::COSINE,cosineTable);
        lst::LookupOscillator cosine(a,modulationFrequency,cosineTable);
        lst::Constant offset(lowerCutoff+a);
        lst::Add cutoffFrequency(cosine,offset);

        lst::VariableHighpassFilter highpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);
        lst::MonoToStereo stereoUpmix(highpassedWhiteNoise);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    return 0;
}
