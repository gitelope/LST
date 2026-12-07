// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef SampleInterleaver_Tests_hpp
#define SampleInterleaver_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/multichannel/SampleInterleaver.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestSampleInterleaver (TestLog & log, const double threshold)
{
    LookupTable table1 {{1,3,5,7}, InterpolationStrategy::linear};
    LookupTable table2 {{2,4,6,8}, InterpolationStrategy::linear};
    const Buffer correctOutput {1,2,3,4,5,6,7,8};

    const double sampleRate = 1; //arbitrary
    const int framesPerBuffer = table1.size();

    TabPlay tabPlay1 {table1, false};
    TabPlay tabPlay2 {table2, false};

    const double gain = 1.;
    SampleInterleaver sampleInterleaver {gain, tabPlay1, tabPlay2};

    GraphManager graphManager {sampleInterleaver};
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    log.Record (areEqual (graphManager.out(), correctOutput, threshold), "SampleInterleaver");
}

#endif
