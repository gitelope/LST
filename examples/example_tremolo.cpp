
#include <iostream>
#include <vector>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <math/Multiply.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/FileRead.hpp>
#include <io/AudioPlayer.hpp>
#include "helper_functions.hpp"

using namespace lst;

int main()
{
    Print ("tremolo");

    /////////////////////////////////////////////////////
    const double tremoloFrequency = 5;
    const double tremoloDepth = 0.8; // should be in range (0,1]
    const double masterGain = 1.;
    /////////////////////////////////////////////////////

    const int /*sampleRate = 96000, const int*/ channels = 2, framesPerBuffer = 128;

    const int tableSize = 8192;
    const auto interpolation = InterpolationStrategy::hermite;

    // input
    const std::string soundFile("../soundFiles/C4.wav");
    auto sample = readFromDisk (soundFile, interpolation);
    const double sampleRate = sample.sampleRate();
    const double loopDuration = sample.size() / sampleRate;
    TabPlay looper {sample, true}; //true for looping

    // modulator (oscillates between 0 and 1)
    LookupTable cosineTable {tableSize, interpolation};
    GenerateWavetable (WaveShape::COSINE, cosineTable);
    LookupOscillator LFO {tremoloDepth, tremoloFrequency, cosineTable};
    Constant offset {1. - tremoloDepth / 2.};
    Add envelope {LFO, offset};

    // output
    Multiply tremolo {looper, envelope};

    MonoToStereo stereoUpmix {tremolo};
    GraphManager graphManager {stereoUpmix};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    AudioPlayer audio {channels, sampleRate, framesPerBuffer};
    audio.Play (graphManager, masterGain, loopDuration);

    return 0;
}
