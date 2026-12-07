// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableDelayTap_Tests_hpp
#define VariableDelayTap_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/delay/VariableDelayTap.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <algorithm>
#include <cassert>

void TestVariableDelayTap (TestLog & log, const double threshold)
{
    
    //arbitrary
    const double sampleRate = 48000;
    {
        // constant 0 delay
        Constant delayTime(0);

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(ringBuffer,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold), "VariableDelayTap - constant 0 delay");
    }
    {
        // constant single-sample delay
        Constant delayTime(1./sampleRate);

        const Buffer input {5,4,3,2,1};
        const Buffer correctOutput {0,5,4,3,2};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(ringBuffer,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableDelayTap - constant single-sample delay");
    }
    {
        // constant fractional delay (with linear interpolation)
        Constant delayTime(0.5/sampleRate);

        const Buffer input {5,4,3,2,1};
        const int framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        const Buffer correctOutput {2.5,4.5,3.5,2.5,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime.value());
        VariableDelayTap tap(ringBuffer,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableDelayTap - constant fractional delay. linear interp.");
    }
    {
        // ramping delay
        const Buffer delayRamp
        {
            4./sampleRate,
            3./sampleRate,
            2./sampleRate,
            1./sampleRate,
            0./sampleRate
        };
        const double maxDelay = *std::max_element (delayRamp.begin(), delayRamp.end());

        LookupTable delayTable(delayRamp, InterpolationStrategy::linear);
        TabPlay delayTime(delayTable,false/*one-shot*/);
        const Buffer input {5,4,3,2,1};
        const int framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        const Buffer correctOutput {0,0,5,3,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(maxDelay);
        VariableDelayTap tap(ringBuffer,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableDelayTap - ramping delay");
    }
    {
        // ramping fractional delay (with linear interpolation)
        const Buffer delayRamp
        {
            4.5/sampleRate,
            3.5/sampleRate,
            2.5/sampleRate,
            1.5/sampleRate,
            0.5/sampleRate
        };
        const double maxDelay = *std::max_element (delayRamp.begin(), delayRamp.end());

        LookupTable delayTable(delayRamp,InterpolationStrategy::linear);
        TabPlay delayTime(delayTable,false/*one-shot*/);
        const Buffer input {5,4,3,2,1};
        const int framesPerBuffer = input.size();

        // note: assumes linear interpolation is used.
        const Buffer correctOutput {0,0,2.5,3.5,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(maxDelay);
        VariableDelayTap tap(ringBuffer,delayTime);
        GraphManager graphManager(tap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"VariableDelayTap - ramping fractional delay. linear interp.");
    }
    {
        // constant single-sample delay
        Constant delayTime (1./sampleRate);

        const Buffer input          {11,10,9,8,7,6,5,4,3,2,1};
        const Buffer correctOutput1 {0,11,10};
        const Buffer correctOutput2 {9,8,7,6,5,4,3,2};

        const auto partialBlockSize = correctOutput1.size();
        const auto blockSize = correctOutput2.size();
        assert (input.size() == partialBlockSize + blockSize);

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay tabPlay (table,false); //one shot
        RingBuffer ringBuffer (tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds (delayTime.value());
        VariableDelayTap vdt (ringBuffer, delayTime);
        GraphManager graphManager (vdt);
        graphManager.PrepareToPlay (sampleRate, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              correctOutput1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctOutput2,
                              threshold),
                    "VariableDelayTap - partial buffer, full buffer. constant delay.");
    }
    {
        // time-varying delay
        const auto T = 1./sampleRate;
        const Buffer delays {0,0,0, T,T,T,T, 2*T,2*T,2*T,2*T};
        const LookupTable d
        {
            delays,
            InterpolationStrategy::linear

        };
        TabPlay delay {d, false};

        const Buffer input          {11,10,9, 8,7,6,5, 4,3,2,1};
        const Buffer correctOutput1 {11,10,9};
        const Buffer correctOutput2 {9,8,7,6, 6,5,4,3};

        const auto partialBlockSize = correctOutput1.size();
        const auto blockSize = correctOutput2.size();
        assert (input.size() == partialBlockSize + blockSize);

        LookupTable t (input, InterpolationStrategy::linear);
        TabPlay tabPlay (t, false); //one shot
        RingBuffer ringBuffer (tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds (*std::max_element (delays.begin(), delays.end()));
        VariableDelayTap vdt (ringBuffer, delay);
        GraphManager graphManager (vdt);
        graphManager.PrepareToPlay (sampleRate, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              correctOutput1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctOutput2,
                              threshold),
                    "VariableDelayTap - partial buffer, full buffer. variable delay.");
    }
}

#endif
