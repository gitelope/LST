// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/Add.hpp>
#include <LST/math/Constant.hpp>
#include <LST/math/Multiply.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

using namespace lst;

int main()
{
    Print ("tremolo");

    /////////////////////////////////////////////////////
    const double tremoloFrequency = 5;
    // depth should be in the range [0,1].
    // 0 is no tremolo and 1 is full tremolo.
    const double tremoloDepth = 0.8;
    const double masterGain = 1.;
    /////////////////////////////////////////////////////

    const int /*sampleRate = 96000, const int*/ channels = 2, framesPerBuffer = 128;

    const int tableSize = 8192;
    const auto interpolation = InterpolationStrategy::hermite;

    // input
    const auto file {soundFilePath ("C4.wav")};
    auto sample = readMono (file, interpolation);
    const double sampleRate = sample.sampleRate();
    const double loopDuration = sample.size() / sampleRate;
    TabPlay looper (sample, true); //true for looping

    // modulator (oscillates between 0 and 1)
    LookupTable cosineTable (tableSize, interpolation);
    GenerateCosineTable (cosineTable, 1. - tremoloDepth, 1.);
    LookupOscillator envelope (1., tremoloFrequency, cosineTable);

    // output
    Multiply tremolo (looper, envelope);

    MonoToStereo stereoUpmix (tremolo);
    GraphManager graphManager (stereoUpmix);

    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    Play (graphManager, masterGain, loopDuration, channels);

    return 0;
}
