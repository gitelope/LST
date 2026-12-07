// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef CombFilter_Tests_hpp
#define CombFilter_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/CombFilter.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestCombFilter (TestLog & log, const double threshold)
{
    // arbitrary choice
    const double sampleRate = 48000;
    {
        // pass-through
        // (arbitrary one sample delay, which is the minimum)
        // (since gain = 0, delay time is not important)
        const double delayTime = 1./sampleRate;
        const double feedbackGain = 0;

        // in theory, better to randomize
        const Buffer input {8,1,9,2};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold),"CombFilter - original signal");
    }
    {
        // loop (3 times) without decay
        // integer sample delay
        const Buffer input {1,2,3};
        const int framesPerBuffer = input.size();

        const Buffer correctOutput {1,2,3, 1,2,3, 1,2,3};
        int buffers = 3;

        const double delayTime = framesPerBuffer/sampleRate;
        const double feedbackGain = 1.;

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        while (--buffers) output.append (graphManager.out());
        log.Record(areEqual(output, correctOutput, threshold),"CombFilter - loop without decay");
    }
    {
        // delay input impulse by fractional amount.
        // assumes linear interpolation is used.
        const double delayTime = 1.5/sampleRate;
        const double feedbackGain = 1.;

        // y[n] = x[n] + y[n-1.5]

        const Buffer input {1,0,0,0};
        const Buffer correctOutput {1,0.5,0.75,0.625};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, correctOutput.size());

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"CombFilter - fractional delay. linear interp.");
    }
    {
        // decaying echoes
        const double feedbackGain = 0.5;
        const Buffer input {12,8,4,0};
        const int framesPerBuffer = input.size();

        const Buffer correctOutput {12,8,4,0,  6,4,2,0,  3,2,1,0};
        int buffers = 3;

        const double delayTime = framesPerBuffer/sampleRate;

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        while (--buffers) output.append (graphManager.out());
        log.Record(areEqual(output, correctOutput, threshold),"CombFilter - exponentially decaying echoes");
    }
    {
        // single-sample delay of an impulse
        // (exponential decay curve)
        // one sample is the minimum delay amount
        // possible
        const double feedbackGain = 0.5;
        const double delayTime = 1./sampleRate;

        const Buffer input {1,0,0,0};
        const Buffer correctOutput {1,1/2.,1/4.,1/8.,   1/16.,1/32.,1/64.,1/128.};

        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        CombFilter combFilter(delayTime,feedbackGain,tabPlay,InterpolationStrategy::linear);
        GraphManager graphManager(combFilter);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);
        log.Record(areEqual(output, correctOutput, threshold),"CombFilter - exponentially decaying impluse with 1-sample delay");
    }
}

#endif
