
#include <iostream>
#include <vector>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/Multiply.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

int main()
{
    std::cout << "\n\tamplitude modulation example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 4096;
    const double duration = 4, masterGain = 0.5;

    const double carrierFrequency = 330;
    const double modulatorFrequency = 30;

    // WhiteNoise whiteNoise();

    lst::LookupTable sineTable(tableSize, lst::InterpolationStrategy::hermite);
    GenerateWavetable(lst::WaveShape::SINE,sineTable);

    lst::LookupTable cosineTable(tableSize, lst::InterpolationStrategy::hermite);
    GenerateWavetable(lst::WaveShape::COSINE,cosineTable);

    lst::LookupOscillator carrier(0.5,carrierFrequency,cosineTable);

    lst::LookupOscillator modulator(0.5,modulatorFrequency,sineTable);

    lst::Multiply AM(carrier, modulator);
    lst::MonoToStereo stereoUpmix(AM);
    lst::GraphManager graphManager(stereoUpmix);

    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
    audio.Play(graphManager, masterGain, duration);
    
    return 0;
}
