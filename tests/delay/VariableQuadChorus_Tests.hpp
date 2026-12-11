// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef VariableQuadChorus_Tests_hpp
#define VariableQuadChorus_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/GraphManager.hpp>
#include <LST/delay/VariableQuadChorus.hpp>
#include <LST/math/Constant.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>
#include <algorithm>

// Tests needed:
// SetAntialiasingFilterParameters()

void TestVariableQuadChorus (TestLog & log, const double threshold)
{
    const double sampleRate = 48000;
    const int wavetableSize = 16384;
    const bool antiAliasing = false;

    const InterpolationStrategy linearInterp = InterpolationStrategy::linear;
    {
        // pass-through, all dry
        Constant masterGain(1);

        Constant baseDelay(0);
        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(0);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable inputTable(input, linearInterp);
        TabPlay inputPlayer(inputTable,false); //one shot

        VariableQuadChorus chorus(inputPlayer, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, linearInterp, linearInterp, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        log.Record(areEqual(graphManager.out(), input, threshold), "VariableQuadChorus - original signal (mix all wet)");
    }
    {
        // pass-through, all wet

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(0.5);

        Constant baseDelay(0);
        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();

        LookupTable table(input, linearInterp);
        TabPlay tabPlay(table,false); //one shot

        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, linearInterp, linearInterp, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold), "VariableQuadChorus - original signal (mix all dry)");
    }
    {
        // constant single-sample delay
        Constant baseDelay(1./sampleRate);

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(0.5);

        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,8,6,7,5,3,0};

        LookupTable table(input, linearInterp);
        TabPlay tabPlay(table,false); //one shot

        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, linearInterp, linearInterp, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableQuadChorus - constant single-sample delay");
    }
    {
        // constant fractional delay
        Constant baseDelay(0.75/sampleRate);

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(0.5);

        Constant depth(0);
        Constant modulationRate(0);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        const Buffer input {8,6,7,5,3,0,9};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {2.,7.5,6.25,6.5,4.5,2.25,2.25};

        LookupTable table(input, linearInterp);
        TabPlay tabPlay(table,false); //one shot

        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, linearInterp, linearInterp, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableQuadChorus - constant fractional delay");
    }
    {
        // offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(2.);

        Constant baseDelay(1./sampleRate);
        Constant depth(1./sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        // delay (in samples)
        // 1,2,1,0,1,2,1,0
        // 1,0,1,2,1,0,1,2
        // 2,1,0,1,2,1,0,1
        // 0,1,2,1,0,1,2,1

        // 0, 0, 7, 5, 5, 5, 3, 1
        // 0, 7, 7, 7, 5, 3, 3, 3
        // 0, 8, 6, 6, 6, 4, 2, 2
        // 8, 8, 8, 6, 4, 4, 4, 2
        //-----------------------
        // 8,23,28,24,20,16,12, 8
        const Buffer correctOutput {8,23,28,24,20,16,12,8};

        LookupTable table(input, linearInterp);
        TabPlay tabPlay(table,false); //one shot

        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, linearInterp, linearInterp, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableQuadChorus - offset sine delay");
    }
    {
        // fractional offset sine delay
        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(2.);

        Constant baseDelay(1./sampleRate);
        Constant depth(0.5/sampleRate);
        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        Constant wetDryMix(1.);

        const double maxBaseDelay = baseDelay.value();
        const double maxDepth = depth.value();
        const double maxRate = modulationRate.value();

        // delay (in samples)
        // 1.0,1.5,1.0,0.5, 1.0,1.5,1.0,0.5
        // 1.0,0.5,1.0,1.5, 1.0,0.5,1.0,1.5
        // 1.5,1.0,0.5,1.0, 1.5,1.0,0.5,1.0
        // 0.5,1.0,1.5,1.0, 0.5,1.0,1.5,1.0

        //   0,   4,   7, 5.5,    5, 4.5,   3,1.5
        //   0, 7.5,   7, 6.5,    5, 3.5,   3,2.5
        //   0,   8, 6.5,   6,  5.5,   4, 2.5,  2
        //   4,   8, 7.5,   6,  4.5,   4, 3.5,  2
        //---------------------------------------
        //   4,27.5,  28,  24,   20,  16,  12,  8

        const Buffer correctOutput {4,27.5,28,24,20,16,12,8};

        LookupTable table(input, linearInterp);
        TabPlay tabPlay(table,false); //one shot

        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, linearInterp, linearInterp, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableQuadChorus - fractional offset sine delay");

    }
    {
        // fractional offset sine delay
        // variable baseDelay
        // variable depth

        const Buffer input {8,7,6,5,4,3,2,1};
        const int framesPerBuffer = input.size();

        // VQC adds taps and then multiplies by 2/4
        // (4 is the number of taps)
        // (multiplication by factor of 2 was added
        // to make chorus mix sound as loud as dry
        // mix in test situations
        Constant masterGain(2.);

        Constant modulationRate(2.*sampleRate/framesPerBuffer);
        Constant wetDryMix(1.);

        const double maxRate = modulationRate.value();

        const Buffer baseDelayValues
        {
            1.0/sampleRate,
            1.1/sampleRate,
            1.2/sampleRate,
            1.3/sampleRate,
            1.4/sampleRate,
            1.5/sampleRate,
            1.6/sampleRate,
            1.7/sampleRate
        };
        const double maxBaseDelay = * std::max_element(std::begin(baseDelayValues), std::end(baseDelayValues));

        LookupTable baseDelayTable(baseDelayValues, linearInterp);
        TabPlay baseDelay(baseDelayTable, false/*one-shot*/);

        // all the depth values at the zero-crossings
        // don't have any effect on the results since
        // depth * 0 = 0
        const Buffer depthValues
        {
            0.7/sampleRate, // zero-crossing
            0.2/sampleRate,
            -0.6/sampleRate, // zero-crossing
            0.9/sampleRate,
            0.4/sampleRate, // zero-crossing
            0.3/sampleRate,
            -0.1/sampleRate, // zero-crossing
            0.5/sampleRate
        };
        const double maxDepth = * std::max_element(std::begin(depthValues), std::end(depthValues));

        LookupTable depthTable(depthValues, linearInterp);
        TabPlay depth(depthTable, false/*one-shot*/);

        // depth
        // 0.7, 0.2,-0.6, 0.9,  0.4, 0.3,-0.1, 0.5
        // *
        //   0,   1,   0,  -1,    0,   1,   0,  -1
        //   0,  -1,   0,   1,    0,  -1,   0,   1
        //   1,   0,  -1,   0,    1,   0,  -1,   0
        //  -1,   0,   1,   0,   -1,   0,   1,   0

        // base delay
        // 1.0, 1.1, 1.2, 1.3,  1.4, 1.5, 1.6, 1.7

        //   0, 0.2,   0,-0.9,    0, 0.3,   0,-0.5
        //   0,-0.2,   0, 0.9,    0,-0.3,   0, 0.5
        // 0.7,   0, 0.6,   0,  0.4,   0, 0.1,   0
        //-0.7,   0,-0.6,   0, -0.4,   0,-0.1,   0

        // delay
        // 1.0, 1.3, 1.2, 0.4,  1.4, 1.8, 1.6, 1.2
        // 1.0, 0.9, 1.2, 2.2,  1.4, 1.2, 1.6, 2.2
        // 1.7, 1.1, 1.8, 1.3,  1.8, 1.5, 1.7, 1.7
        // 0.3, 1.1, 0.6, 1.3,  1.0, 1.5, 1.5, 1.7

        // results
        //   0, 5.6, 7.2, 5.4,  5.4, 4.8, 3.6, 2.2
        //   0, 7.9, 7.2, 7.2,  5.4, 4.2, 3.6, 3.2
        //   0, 7.2, 7.8, 6.3,  5.8, 4.5, 3.7, 2.7
        // 5.6, 7.2, 6.6, 6.3,  5.0, 4.5, 3.5, 2.7
        //----------------------------------------
        // 5.6,27.9,28.8,25.2, 21.6,18.0,14.4,10.8

        const Buffer correctOutput {5.6,27.9,28.8,25.2, 21.6,18.0,14.4,10.8};

        LookupTable table(input, linearInterp);
        TabPlay tabPlay(table,false); //one shot

        VariableQuadChorus chorus(tabPlay, baseDelay, depth, modulationRate, wetDryMix, masterGain, maxBaseDelay, maxDepth, maxRate, wavetableSize, linearInterp, linearInterp, antiAliasing);

        GraphManager graphManager(chorus);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "VariableQuadChorus - fractional offset sine delay. variable base delay and depth.");
    }

    // For the partial block and repeated-PrepareToPlay tests below. The delay
    // sweeps between 7.5 and 22.5 samples at fs.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr double baseDelayInSeconds {0.15};
    static constexpr double depthInSeconds {0.075};
    static constexpr double rateInHz {1.3};
    // The two copies compute the same thing, so their output must match exactly.
    static constexpr double exactly {0};

    // With anti-aliasing on, so its filter is tested too.
    struct VariableQuadChorusGraph
    {
        // length: the most samples the comparison will render.
        explicit VariableQuadChorusGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {}

        LookupTable table;
        TabPlay input {table, false};
        Constant baseDelay {baseDelayInSeconds};
        Constant depth {depthInSeconds};
        Constant rate {rateInHz};
        Constant wetDryMix {0.5};
        Constant masterGain {1};
        VariableQuadChorus quadChorus {input, baseDelay, depth, rate, wetDryMix, masterGain,
                                       baseDelayInSeconds, depthInSeconds, rateInHz,
                                       wavetableSize, InterpolationStrategy::linear,
                                       InterpolationStrategy::linear, true};
        GraphManager graphManager {quadChorus};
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
        const bool result {rendersSameInPartialBlocks<VariableQuadChorusGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, exactly)};
        log.Record (result, "VariableQuadChorus - partial blocks");
    }

    // Calling PrepareToPlay again with new sample rate and/or block size

    static constexpr int prepareToPlayTestsBlocks {4}; // full blocks rendered before and after PrepareToPlay
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<VariableQuadChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableQuadChorus - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<VariableQuadChorusGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableQuadChorus - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<VariableQuadChorusGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableQuadChorus - PrepareToPlay again, smaller block size");
    }
    {
        // PrepareToPlay again, higher sample rate, larger block size.
        // The longest delay and the block both grow, so the ring buffer grows
        // (87 to 173 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableQuadChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableQuadChorus - PrepareToPlay again, higher sample rate, larger block size");
    }
    {
        // PrepareToPlay again, higher sample rate, smaller block size.
        // The longest delay grows but the block shrinks more, so the ring
        // buffer shrinks (87 to 61 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableQuadChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableQuadChorus - PrepareToPlay again, higher sample rate, smaller block size");
    }
    {
        // PrepareToPlay again, lower sample rate, larger block size.
        // The longest delay shrinks but the block grows more, so the ring
        // buffer grows (87 to 140 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableQuadChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableQuadChorus - PrepareToPlay again, lower sample rate, larger block size");
    }
    {
        // PrepareToPlay again, lower sample rate, smaller block size.
        // The longest delay and the block both shrink, so the ring buffer
        // shrinks (87 to 28 samples).
        const bool result {rendersSameAfterChangingSampleRateAndBlockSize<VariableQuadChorusGraph> (
            {.startingSampleRate = fs, .newSampleRate = fs / 2,
             .startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .blocks = prepareToPlayTestsBlocks},
            exactly)};
        log.Record (result, "VariableQuadChorus - PrepareToPlay again, lower sample rate, smaller block size");
    }
}

#endif
