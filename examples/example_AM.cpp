
#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
#include "Audio.h"
#include "WritableTable.h"
#include "WaveformGenerator.h"
#include "LookupTable.h"
#include "LookupOscillator.h"
#include "Constant.h"
#include "Add.h"
#include "Multiply.h"
#include "MonoToStereo.h"
#include "GraphManager.hpp"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

int main()
{
    std::cout << "\n\tamplitude modulation example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 4, masterGain = 0.5;

    const double carrierFrequency = 330;
    const double modulatorFrequency = 30;
    
    // mersenne twister white noise
    // SharedSource whiteNoise = std::make_shared<WhiteNoise>();

    WritableTable sineTable(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);

    WritableTable cosineTable(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTable);

    LookupOscillator carrier(0.5,carrierFrequency,&cosineTable);

    LookupOscillator modulator(0.5,modulatorFrequency,&sineTable);

    // env. ranges 0 to 1
    Multiply tremolo(&carrier, &modulator);
    
    MonoToStereo monoToStereo(&tremolo);

    GraphManager graphManager(&monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    Audio audio;
    audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    
    return 0;
}
