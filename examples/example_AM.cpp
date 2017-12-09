
#include <iostream>
#include <vector>
#include "lst/LookupTable.hpp"
#include "lst/LookupOscillator.hpp"
#include "lst/Multiply.hpp"
#include "lst/MonoToStereo.hpp"
#include "lst/GraphManager.hpp"
#include "lst/AudioPlayer.hpp"

int main()
{
    std::cout << "\n\tamplitude modulation example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 4096;
    const double duration = 4, masterGain = 0.5;

    const double carrierFrequency = 330;
    const double modulatorFrequency = 30;

    // WhiteNoise whiteNoise();

    LookupTable sineTable(tableSize, InterpolationStrategy::hermite);
    GenerateWavetable(WaveShape::SINE,sineTable);

    LookupTable cosineTable(tableSize, InterpolationStrategy::hermite);
    GenerateWavetable(WaveShape::COSINE,cosineTable);

    LookupOscillator carrier(0.5,carrierFrequency,cosineTable);

    LookupOscillator modulator(0.5,modulatorFrequency,sineTable);

    Multiply AM(carrier, modulator);
    MonoToStereo stereoUpmix(AM);
    GraphManager graphManager(stereoUpmix);

    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    AudioPlayer audio(channels, sampleRate, framesPerBuffer);
    audio.Play(graphManager, masterGain, duration);
    
    return 0;
}
