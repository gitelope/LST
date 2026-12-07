// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef AllPass_Tests_hpp
#define AllPass_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/AllPass.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestAllPass (TestLog & log, const double threshold)
{
    // arbitrary choice
    const double sampleRate = 48000;
    {
        // pass-through
        // (one sample delay, which is the minimum)
        // (since gain = 0, delay time)
        // (is not important)
        const double delayTime = 1./sampleRate;
        const double feedbackGain = -1;

        // in theory, better to randomize
        const Buffer input {8,1,9,2};

        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        AllPass allPass(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold),"AllPass - original signal");
    }
    {
        // test impulse response with one sample delay
        const double delayTime = 1./sampleRate;
        const double feedbackGain = 0.5;

        // in theory, better to randomize
        const Buffer input {1,0,0,0};
        const Buffer correctOutput {-1/2.,3/4.,3/8.,3/16.};

        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        AllPass allPass(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"AllPass - 1-sample delay");
    }
    {
        // test impulse response with 1.5 sample fractional delay (assuming linear interp)
        const double delayTime = 1.5/sampleRate;
        const double feedbackGain = 0.5;

        // in theory, better to randomize
        const Buffer input {1,0,0,0};
        const Buffer correctOutput {-1/2.,3/8.,15/32.,27/128.};

        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        AllPass allPass(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(allPass);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"AllPass - fractional delay. linear interp.");
    }
}

#endif
