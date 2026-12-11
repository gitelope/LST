// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef DelayTap_Tests_hpp
#define DelayTap_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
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

    // For the partial block and repeated-PrepareToPlay tests below. The delay
    // is a fractional number of samples, so DelayTap has to interpolate. The
    // fraction isn't a half: a half is exact in binary, so the read position
    // is never rounded, but 0.3 isn't, so it is. The partial-block test then
    // checks that the rounding comes out the same however the render is
    // partitioned into blocks.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double delayInSamples {10.3};
    static constexpr double delayInSeconds {delayInSamples / fs};

    struct DelayTapGraph
    {
        // length: the most samples the comparison will render.
        explicit DelayTapGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {
            ringBuffer.ReserveMaximumDelayInSeconds (delayInSeconds);
        }

        LookupTable table;
        TabPlay input {table, false};
        RingBuffer ringBuffer {input, InterpolationStrategy::linear};
        DelayTap delayTap {ringBuffer, delayInSeconds};
        GraphManager graphManager {delayTap};
    };

    // Calling GraphManager::out with partial block sizes
    {
        const std::vector<int> partialBlockSizes
        {
            fpb / 3,  // part of a block
            fpb,      // a full block between partial ones
            fpb / 9,  // a smaller part
            1,        // a single sample
            fpb - 1   // one short of a full block
        };
        const bool result {rendersSameInPartialBlocks<DelayTapGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold)};
        log.Record (result, "DelayTap - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {4}; // full blocks rendered before and after PrepareToPlay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<DelayTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "DelayTap - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<DelayTapGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "DelayTap - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<DelayTapGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "DelayTap - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The delay and the block both grow, so the ring buffer grows
        // (75 to 149 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "DelayTap - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The delay grows but the block shrinks more, so the ring buffer
        // shrinks (75 to 37 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "DelayTap - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The delay shrinks but the block grows more, so the ring buffer
        // grows (75 to 134 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "DelayTap - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The delay and the block both shrink, so the ring buffer shrinks
        // (75 to 22 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "DelayTap - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
