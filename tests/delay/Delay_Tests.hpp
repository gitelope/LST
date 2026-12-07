// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Delay_Tests_hpp
#define Delay_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/Delay.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestDelay (TestLog & log, const double threshold)
{
    const double sampleRate = 1; // arbitrary choice
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;
        const Buffer input {1,0,0,0};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        Delay delay(delayTime,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, input.size());

        log.Record(areEqual(graphManager.out(), input, threshold),"Delay - zero delay");
    }
    {
        //delay input impulse by a sample
        const double delayTime = 1./sampleRate;

        const Buffer input {1,0,0,0};
        const Buffer correctOutput {0,1,0,0};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        Delay delay(delayTime,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Delay - 1-sample delay");
    }
    {
        // delay input impulse by fractional amount.
        // assumes linear interpolation is used.
        const double delayTime = 0.5/sampleRate;

        const Buffer input {1,0,0,0};
        const Buffer correctOutput {0.5,0.5,0,0};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        Delay delay(delayTime,tabPlay, InterpolationStrategy::linear);
        GraphManager graphManager(delay);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"Delay - fractional sample delay. linear interpolation.");
    }
}

#endif
