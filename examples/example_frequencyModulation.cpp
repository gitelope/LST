// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/Add.hpp>
#include <LST/math/Constant.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/LookupOscillator2.hpp>

using namespace lst;

int main()
{

    Print ("frequency modulation");

    ///////////////////////////////////////////////////////////////
    const double carrierFrequency = 330, amp = 1.0;
    const double modulationFrequency = 110, depth = 340.0;
    ///////////////////////////////////////////////////////////////

    const double duration = 2.5, masterGain = 0.30;

    const int sampleRate = 96000, channels = 2, framesPerBuffer = 256;

    const int tableSize = 4096;
    const auto interpolation = InterpolationStrategy::hermite;

    LookupTable freqTable (tableSize, interpolation);
    GenerateSineTable (freqTable, carrierFrequency - depth, carrierFrequency + depth);
    LookupOscillator modulatedFrequency (1., modulationFrequency, freqTable);

    LookupTable waveform (tableSize, interpolation);
    GenerateWavetable (WaveShape::SINE, waveform);

    LookupOscillator2 FM (amp, modulatedFrequency, waveform);

    MonoToStereo stereoUpmix (FM);
    GraphManager graphManager (stereoUpmix);

    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    Play (graphManager, masterGain, duration, channels);

    return 0;
}
