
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
    std::cout << "\n\ttremolo example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 4, masterGain = 0.5;
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;
    
    const double signalAmp = 0.95;
    const double signalFrequency = 330;
    const double tremoloFrequency = 5;
    
    // mersenne twister white noise
    // SharedSource whiteNoise = std::make_shared<WhiteNoise>();

    LookupTable sineTable(tableSize, interpolation);
    GenerateWavetable(WaveShape::SINE,sineTable);
    LookupTable cosineTable(tableSize, interpolation);
    GenerateWavetable(WaveShape::COSINE,cosineTable);
    
    LookupOscillator tone(signalAmp,signalFrequency,cosineTable);
    
    // offset LFO oscillates between 0 and 1 when this equals 0.5.
    // 0 to 2 x LFOamp is the range.
    const double LFOamp = 0.5;

    LookupOscillator LFO(LFOamp,tremoloFrequency,sineTable);

    Constant offset(LFOamp);

    Add offsetEnvelope(LFO,offset);
    
    Multiply tremolo(tone,offsetEnvelope);

    MonoToStereo monoToStereo(tremolo);

    GraphManager graphManager(monoToStereo);
    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

    AudioPlayer audio;
    audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    
    return 0;
}
