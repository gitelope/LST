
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
#include "helper_functions.hpp"

using namespace lst;

int main()
{
    Print ("tremolo");

    /////////////////////////////////////////////////////
    const double tremoloFrequency = 12;
    const double signalAmp = 0.95, signalFrequency = 200;
    const double duration = 4, masterGain = 0.5;
    /////////////////////////////////////////////////////

    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;

    const int tableSize = 8192;
    const auto interpolation = InterpolationStrategy::hermite;

    // signal
    LookupTable sineTable {tableSize, interpolation};
    GenerateWavetable (WaveShape::SINE, sineTable);
    LookupOscillator tone {signalAmp, signalFrequency, sineTable};

    // modulator (oscillates between 0 and 1)
    LookupTable cosineTable {tableSize, interpolation};
    GenerateWavetable (WaveShape::COSINE, cosineTable);
    LookupOscillator LFO {0.5, tremoloFrequency, cosineTable};
    Constant offset {0.5};
    Add envelope {LFO, offset};

    // output
    Multiply tremolo {tone, envelope};

    MonoToStereo stereoUpmix {tremolo};
    GraphManager graphManager {stereoUpmix};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    AudioPlayer audio {channels, sampleRate, framesPerBuffer};
    audio.Play (graphManager, masterGain, duration);

    return 0;
}
