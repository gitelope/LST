// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableChorusTap_Tests_hpp
#define VariableChorusTap_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/VariableChorusTap.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestVariableChorusTap (TestLog & log, const double threshold)
{
    const double sampleRate = 48000;
    {
        // pass-through

        Constant zero(0);

        Constant & baseDelay = zero;
        Constant & depth = zero;
        Constant & frequency = zero;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);

        // base delay, depth, frequency, wavetable, ring buffer
        VariableChorusTap vct(baseDelay, depth, frequency, sineTable, ringBuffer);

        GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), input, threshold), "VariableChorusTap - original signal");

    }
    {
        // single-sample delay
        Constant baseDelay(1./sampleRate);

        Constant zero(0);
        Constant & depth = zero;
        Constant & frequency = zero;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,8,6,7,5,3,0};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);

        VariableChorusTap vct(baseDelay,depth,frequency,sineTable,ringBuffer);

        GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorusTap - single-sample delay");

    }
    {
        // fractional delay
        Constant baseDelay (0.75/sampleRate);

        Constant zero(0);
        Constant & depth = zero;
        Constant & frequency = zero;

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {2.,7.5,6.25,6.5,4.5,2.25,2.25};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);

        VariableChorusTap vct(baseDelay,depth,frequency,sineTable,ringBuffer);

        GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorusTap - constant fractional delay");

    }
    {
        // offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        Constant baseDelay(1./sampleRate);
        Constant depth(1./sampleRate);
        Constant frequency(2.*sampleRate/framesPerBuffer);
        // delay (in samples)
        // 1,2,1,0,1,2,1,0

        const Buffer correctOutput {0,0,7,5,5,5,3,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);

        VariableChorusTap vct(baseDelay,depth,frequency,sineTable,ringBuffer);

        GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorusTap - offset sine delay");

    }
    {
        // fractional offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        Constant baseDelay(1./sampleRate);
        Constant depth(0.5/sampleRate);
        Constant frequency(2.*sampleRate/framesPerBuffer);

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5

        const Buffer correctOutput {0,4,7,5.5, 5,4.5,3,1.5};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(baseDelay.value()+depth.value());

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);

        VariableChorusTap vct(baseDelay,depth,frequency,sineTable,ringBuffer);

        GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorusTap - fractional offset sine delay");

    }
    {
        // fractional offset sine delay
        // variable baseDelay
        // variable depth

        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        const Buffer baseDelayValues
        {
            0.0/sampleRate,
            0.1/sampleRate,
            0.2/sampleRate,
            0.3/sampleRate,
            0.4/sampleRate,
            0.5/sampleRate,
            0.6/sampleRate,
            0.7/sampleRate
        };
        LookupTable baseDelayTable(baseDelayValues, InterpolationStrategy::linear);
        TabPlay baseDelay(baseDelayTable, false/*one-shot*/);

        // all the depth values at the zero-crossings
        // don't have any effect on the results since
        // depth * 0 = 0
        const Buffer depthValues
        {
            9.63/sampleRate, // zero-crossing
            0.2 /sampleRate,
            7.25/sampleRate, // zero-crossing
            0.1 /sampleRate,
            3.11/sampleRate, // zero-crossing
            0.3 /sampleRate,
            4.23/sampleRate, // zero-crossing
            0.5 /sampleRate
        };
        LookupTable depthTable(depthValues, InterpolationStrategy::linear);
        TabPlay depth(depthTable, false/*one-shot*/);

        // modulation (in samples = depth * unit sine)
        // 0, 0.2, 0, -0.1,  0, 0.3, 0, -0.5
        Constant frequency(2.*sampleRate/framesPerBuffer);

        // input 8,7,6,5,4,3,2,1
        // delay (in samples = depth + modulation)
        // 0,0.3,0.2,0.2 0.4,0.8,0.6,0.2
        const double maxDelay = 0.8/sampleRate;
        const Buffer correctOutput {8,7.3,6.2,5.2, 4.4,3.8,2.6,1.2};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay tabPlay(table,false); //one shot

        RingBuffer ringBuffer(tabPlay, InterpolationStrategy::linear);
        ringBuffer.ReserveMaximumDelayInSeconds(maxDelay);

        LookupTable sineTable(framesPerBuffer, InterpolationStrategy::linear);
        GenerateWavetable(WaveShape::SINE,sineTable);

        VariableChorusTap vct(baseDelay,depth,frequency,sineTable,ringBuffer);

        GraphManager graphManager(vct);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableChorusTap - fractional offset sine delay. variable base delay and depth.");
    }

    // For the partial block and repeated-PrepareToPlay tests below. The delay
    // sweeps between 7.5 and 22.5 samples at fs.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double baseDelayInSeconds {0.15};
    static constexpr double depthInSeconds {0.075};
    static constexpr double rateInHz {1.3};
    static constexpr int wavetableSize {512};
    // The two copies compute the same thing, so their output must match exactly.
    static constexpr double exactly {0};

    struct VariableChorusTapGraph
    {
        // length: the most samples the comparison will render.
        explicit VariableChorusTapGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {
            GenerateWavetable (WaveShape::SINE, sineTable);
            chorusTap.SetMaximumDelayInSeconds (baseDelayInSeconds + depthInSeconds);
        }

        LookupTable table;
        TabPlay input {table, false};
        RingBuffer ringBuffer {input, InterpolationStrategy::linear};
        LookupTable sineTable {wavetableSize, InterpolationStrategy::linear};
        Constant baseDelay {baseDelayInSeconds};
        Constant depth {depthInSeconds};
        Constant rate {rateInHz};
        VariableChorusTap chorusTap {baseDelay, depth, rate, sineTable, ringBuffer};
        GraphManager graphManager {chorusTap};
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
        const bool result {rendersSameInPartialBlocks<VariableChorusTapGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, exactly)};
        log.Record (result, "VariableChorusTap - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {4}; // full blocks rendered before and after PrepareToPlay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<VariableChorusTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorusTap - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<VariableChorusTapGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorusTap - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<VariableChorusTapGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorusTap - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The longest delay and the block both grow, so the ring buffer grows
        // (87 to 173 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorusTap - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The longest delay grows but the block shrinks more, so the ring
        // buffer shrinks (87 to 61 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorusTap - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The longest delay shrinks but the block grows more, so the ring
        // buffer grows (87 to 140 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorusTap - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The longest delay and the block both shrink, so the ring buffer
        // shrinks (87 to 28 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableChorusTapGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableChorusTap - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
