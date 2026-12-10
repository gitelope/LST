// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef AllPass_Tests_hpp
#define AllPass_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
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

    // For the partial block and repeated-PrepareToPlay tests below. The delay
    // is a fractional number of samples, so AllPass has to interpolate,
    // and longer than a block, so a delay line left at its old size is too
    // short once the sample rate doubles.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double delayInSamples {80.5};
    static constexpr double feedbackGain {0.5};

    struct AllPassGraph
    {
        // length: the most samples the comparison will render.
        explicit AllPassGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {}

        LookupTable table;
        TabPlay input {table, false};
        AllPass allPass {delayInSamples / fs, feedbackGain, input, InterpolationStrategy::linear};
        GraphManager graphManager {allPass};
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
        const bool result {rendersSameInPartialBlocks<AllPassGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold)};
        log.Record (result, "AllPass - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {16}; // full blocks rendered before and after PrepareToPlay; at fpb / 4, enough to outlast the delay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<AllPassGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "AllPass - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<AllPassGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "AllPass - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<AllPassGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "AllPass - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The delay and the block both grow, so the delay line grows (145 to 289 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<AllPassGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "AllPass - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The delay grows more than the block shrinks, so the delay line grows
        // (145 to 177 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<AllPassGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "AllPass - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The delay shrinks but the block grows more, so the delay line grows
        // (145 to 169 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<AllPassGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "AllPass - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The delay and the block both shrink, so the delay line shrinks (145 to 57 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<AllPassGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "AllPass - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
