
#include <iostream>
#include <vector>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <math/Multiply.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

int main()
{
    std::cout << "\n\ttremolo example\n" << std::endl;
    
    const int sampleRate = 96000, channels = 2,
    framesPerBuffer = 128, tableSize = 400;
    const double duration = 4, masterGain = 0.5;
    const auto interpolation = lst::InterpolationStrategy::hermite;
    
    const double signalAmp = 0.95;
    const double signalFrequency = 330;
    const double tremoloFrequency = 5;
    
    // mersenne twister white noise
    // SharedSource whiteNoise = std::make_shared<WhiteNoise>();

    lst::LookupTable sineTable(tableSize, interpolation);
    GenerateWavetable(lst::WaveShape::SINE,sineTable);
    lst::LookupTable cosineTable(tableSize, interpolation);
    GenerateWavetable(lst::WaveShape::COSINE,cosineTable);
    
    lst::LookupOscillator tone(signalAmp,signalFrequency,cosineTable);
    
    // offset LFO oscillates between 0 and 1 when this equals 0.5.
    // 0 to 2 x LFOamp is the range.
    const double LFOamp = 0.5;

    lst::LookupOscillator LFO(LFOamp,tremoloFrequency,sineTable);
    lst::Constant offset(LFOamp);
    lst::Add offsetEnvelope(LFO,offset); // oscillates about offset, not 0.

    lst::Multiply tremolo(tone,offsetEnvelope);
    lst::MonoToStereo stereoUpmix(tremolo);
    lst::GraphManager graphManager(stereoUpmix);

    graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
    lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
    audio.Play(graphManager, masterGain, duration);
    
    return 0;
}
