
#include <iostream>
#include <vector>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <sampling/table lookup/LookupOscillator2.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>
#include "helper_functions.hpp"

using namespace lst;

int main()
{
    Print ("frequency modulation");

    ///////////////////////////////////////////////////////////////
    const double carrierFrequency = 330, amp = 1.0;
    const double modulationFrequency = 110, depth = 340.0;
    ///////////////////////////////////////////////////////////////

    const double duration = 4, masterGain = 0.30;

    const int sampleRate = 96000, channels = 2, framesPerBuffer = 256;

    const int tableSize = 4096;
    const auto interpolation = InterpolationStrategy::hermite;
    LookupTable sineTable (tableSize, interpolation);
    GenerateWavetable (WaveShape::SINE, sineTable);

    Constant Fc (carrierFrequency);
    LookupOscillator modulator (depth, modulationFrequency, sineTable);
    Add modulatedFrequency (Fc, modulator);

    LookupOscillator2 FM (amp, modulatedFrequency, sineTable);

    MonoToStereo stereoUpmix (FM);
    GraphManager graphManager (stereoUpmix);
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    AudioPlayer audio (channels, sampleRate, framesPerBuffer);
    audio.Play (graphManager, masterGain, duration);

    return 0;
}
