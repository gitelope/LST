// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef MonoToStereo_Tests_hpp
#define MonoToStereo_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestMonoToStereo (TestLog & log, const double threshold)
{
    const Buffer input {1,2,3,4};
    const Buffer correctOutput {1,1, 2,2, 3,3, 4,4};

    const double sampleRate = 1; // arbitrary choice
    const int framesPerBuffer = input.size();

    LookupTable inputTable {input, InterpolationStrategy::linear};
    TabPlay tabPlay {inputTable, false};

    MonoToStereo monoToStereo {tabPlay};
    GraphManager graphManager {monoToStereo};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    log.Record (areEqual (graphManager.out(), correctOutput, threshold), "MonoToStereo");
}

#endif
