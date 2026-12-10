// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef CombFilter_Tests_hpp
#define CombFilter_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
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

    // For the partial block and repeated-PrepareToPlay tests below. The delay
    // is a fractional number of samples, so CombFilter has to interpolate,
    // and longer than a block, so a delay line left at its old size is too
    // short once the sample rate doubles.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double delayInSamples {80.5};
    static constexpr double feedbackGain {0.5};

    struct CombFilterGraph
    {
        // length: the most samples the comparison will render.
        explicit CombFilterGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {}

        LookupTable table;
        TabPlay input {table, false};
        CombFilter combFilter {delayInSamples / fs, feedbackGain, input, InterpolationStrategy::linear};
        GraphManager graphManager {combFilter};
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
        const bool result {rendersSameInPartialBlocks<CombFilterGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold)};
        log.Record (result, "CombFilter - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {16}; // full blocks rendered before and after PrepareToPlay; at fpb / 4, enough to outlast the delay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<CombFilterGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "CombFilter - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<CombFilterGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "CombFilter - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<CombFilterGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "CombFilter - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The delay and the block both grow, so the delay line grows (145 to 289 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<CombFilterGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "CombFilter - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The delay grows more than the block shrinks, so the delay line grows
        // (145 to 177 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<CombFilterGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "CombFilter - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The delay shrinks but the block grows more, so the delay line grows
        // (145 to 169 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<CombFilterGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "CombFilter - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The delay and the block both shrink, so the delay line shrinks (145 to 57 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<CombFilterGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "CombFilter - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
