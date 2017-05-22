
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
    std::cout << "\n\ttremolo example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 4, masterGain = 0.5;
    
    const double signalAmp = 0.95;
    const double signalFrequency = 330;
    const double tremoloFrequency = 5;
    
    // mersenne twister white noise
    // SharedSource whiteNoise = std::make_shared<WhiteNoise>();

    WritableTable sineTable(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::SINE,sineTable);
    WritableTable cosineTable(tableSize);
    WaveformGenerator::Generate(WaveformGenerator::Shapes::COSINE,cosineTable);
    
    LookupOscillator tone(signalAmp,signalFrequency,&cosineTable);
    
    // offset LFO oscillates between 0 and 1 when this equals 0.5
    // 0 to 2 x LFOamp is the range
    const double LFOamp = 0.5;

    LookupOscillator LFO(LFOamp,tremoloFrequency,&sineTable);

    Constant offset(LFOamp);

    Add offsetEnvelope(&LFO,&offset);
    
    Multiply tremolo(&tone,&offsetEnvelope);

    MonoToStereo monoToStereo(&tremolo);

    GraphManager graphManager(&monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    Audio audio;
    audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    
    return 0;
}
