// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef DelayTap_Tests_hpp
#define DelayTap_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/DelayTap.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestDelayTap (TestLog & log, const double threshold)
{

    //arbitrary choice
    const double sampleRate = 48000;
    {
        // ideally 0 delay is same as pass-through
        const double delayTime = 0;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime);
        DelayTap delayTap(ringBuffer,delayTime);
        GraphManager graphManager(delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold),"DelayTap - original signal");
    }
    {
        // single-sample delay
        const double delayTime = 1./sampleRate;
        const Buffer input {5,4,3,2,1};
        const Buffer correctOutput {0,5,4,3,2};

        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime);
        DelayTap delayTap(ringBuffer,delayTime);
        GraphManager graphManager(delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"DelayTap - 1-sample delay");
    }
    {
        // fractional delay with linear interpolation
        const double delayTime = 0.5/sampleRate;
        const Buffer input {5,4,3,2,1};

        const Buffer correctOutput {2.5,4.5,3.5,2.5,1.5};

        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot
        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(delayTime);
        DelayTap delayTap(ringBuffer,delayTime);

        GraphManager graphManager(delayTap);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold),"DelayTap - fractional delay. linear interp.");
    }
    {
        // single-sample delay
        const double delayTime = 1./sampleRate;
        const Buffer input {11,10,9,8,7,6,5,4,3,2,1};
        const Buffer correctOutput1 {0,11,10};
        const Buffer correctOutput2 {9,8,7,6,5,4,3,2};

        const auto blockSize = correctOutput2.size();
        const auto partialBlockSize = correctOutput1.size();

        LookupTable table {input, InterpolationStrategy::linear};
        TabPlay tabPlay {table, false}; //one shot
        RingBuffer ringBuffer {tabPlay, InterpolationStrategy::linear};
        ringBuffer.ReserveMaximumDelayInSeconds (delayTime);
        DelayTap delayTap {ringBuffer, delayTime};
        GraphManager graphManager {delayTap};

        graphManager.PrepareToPlay (sampleRate, blockSize);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              correctOutput1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctOutput2,
                              threshold),
                    "DelayTap - partial buffer, full buffer. 1-sample delay");
    }
}

#endif
