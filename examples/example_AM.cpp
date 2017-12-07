
#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
#include "AudioPlayer.hpp"
#include "LookupTable.hpp"
#include "LookupOscillator.hpp"
#include "Constant.hpp"
#include "Add.hpp"
#include "Multiply.hpp"
#include "MonoToStereo.hpp"
#include "GraphManager.hpp"

int main()
{
    std::cout << "\n\tamplitude modulation example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 4096;
    const double duration = 4, masterGain = 0.5;

    const double carrierFrequency = 330;
    const double modulatorFrequency = 30;
    
    // mersenne twister white noise
    // SharedSource whiteNoise = std::make_shared<WhiteNoise>();

    LookupTable sineTable(tableSize, InterpolationStrategy::hermite);
    GenerateWavetable(WaveShape::SINE,sineTable);

    LookupTable cosineTable(tableSize, InterpolationStrategy::hermite);
    GenerateWavetable(WaveShape::COSINE,cosineTable);

    LookupOscillator carrier(0.5,carrierFrequency,cosineTable);

    LookupOscillator modulator(0.5,modulatorFrequency,sineTable);

    // env. ranges 0 to 1
    Multiply tremolo(carrier, modulator);
    
    MonoToStereo monoToStereo(tremolo);

    GraphManager graphManager(monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    AudioPlayer audio;
    audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    
    return 0;
}
