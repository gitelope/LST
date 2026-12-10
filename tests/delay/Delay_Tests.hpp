// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef Delay_Tests_hpp
#define Delay_Tests_hpp

#include "../partial_block_and_prepare_checks.hpp"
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

    // For the partial block and repeated-PrepareToPlay tests below. The delay
    // is a fractional number of samples, so Delay has to interpolate.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double delayInSamples {10.5};

    struct DelayGraph
    {
        // length: the most samples the comparison will render.
        explicit DelayGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {}

        LookupTable table;
        TabPlay input {table, false};
        Delay delay {delayInSamples / fs, input, InterpolationStrategy::linear};
        GraphManager graphManager {delay};
    };

    // Calling GraphManager::out with partial block sizes
    {
        // Partial blocks
        const std::vector<int> partialBlockSizes
        {
            fpb / 3,  // part of a block
            fpb,      // a full block between partial ones
            fpb / 9,  // a smaller part
            1,        // a single sample
            fpb - 1   // one short of a full block
        };
        const bool partialBlocks {rendersSameInPartialBlocks<DelayGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold)};
        log.Record (partialBlocks, "Delay - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {4}; // full blocks rendered before and after PrepareToPlay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<DelayGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
             threshold)};
        log.Record (result, "Delay - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<DelayGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "Delay - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<DelayGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "Delay - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The delay and the block both grow, so the delay line grows (75 to 149 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "Delay - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The delay grows but the block shrinks more, so the delay line shrinks
        // (75 to 37 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "Delay - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The delay shrinks but the block grows more, so the delay line grows
        // (75 to 134 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "Delay - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The delay and the block both shrink, so the delay line shrinks (75 to 22 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<DelayGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "Delay - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
