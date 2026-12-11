// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ConvolverFFT_Tests_hpp
#define ConvolverFFT_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/GraphManager.hpp>
#include <LST/convolution/ConvolverFFT.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

// partialBlockThreshold is for the partial-block test. The FFT's rounding
// depends on the whole block it transforms, so a block rendered in parts
// rounds a little differently from a full one: by up to about 3e-13 there,
// on outputs of up to about 900.
void TestConvolverFFT (TestLog & log, const double threshold, const double partialBlockThreshold)
{
    {
        // test with impulse

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulse {1};

        const Buffer input {2,7,9,6};

        const Buffer correctOutput {2,7,9,6, 0,0,0,0}; // pull two buffers

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverFFT convolver(impulse, inputTable);
        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out();
        auto const & newOutput = graphManager.out();
        output.append (newOutput);

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - original signal (convolved with impulse)");
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        // m > n-1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulseResponse {1,1,1};

        const Buffer input {1,2,3,4};
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);

        ConvolverFFT convolver(impulseResponse, inputTable);

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,9,  7,4,0,0};

        auto output = graphManager.out();
        auto const & newOutput = graphManager.out();
        output.append (newOutput);

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m > n-1. impulseResponse.size < input.size + 1.");
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        // m = n-1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulseResponse {1,1,1,1,1};

        const Buffer input {1,2,3,4};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverFFT convolver(impulseResponse, inputTable);
        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10,  10,9,7,4,  0,0,0,0};

        int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m = n-1. impulseResponse.size = input.size + 1");
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        // m < n-1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulseResponse {1,1,1,1,1,1};

        const Buffer input {1,2,3,4};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverFFT convolver(impulseResponse, inputTable);
        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10,  10,10,9,7,  4,0,0,0};

        int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold), "ConvolverFFT - m < n-1. impulseResponse.size > input.size + 1");
    }
    {
        // blockSize = 1, IR length = 1:
        // convolution length L = m + n - 1 = 1.
        //
        // (FFT workspace must use N >= 2 for Ooura rdft() so we use 2 instead of 1 for the FFT size,
        // though we can't verify that N = 2 here. We can, however, make sure the outward behavior is
        // correct for this (degenerate) case, which simplifies to scalar/scalar multiplication:
        // output[0] = input[0] * IR[0]

        const double sampleRate = 1;
        const int framesPerBuffer = 1;

        const Buffer impulseResponse {2}; // n = 1
        const Buffer input {3, 5, 7};     // TabPlay will output one sample per buffer so m = 1.

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay inputTable (table, false);
        ConvolverFFT convolver (impulseResponse, inputTable);
        GraphManager graphManager (convolver);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        // 2 * 3 = 6,
        // 2 * 5 = 10,
        // 2 * 7 = 14
        const Buffer correctOutput {6, 10, 14};

        // 3 buffers of one-sample input
        // yield 3 buffers of one sample output:
        auto output = graphManager.out();
        output.append (graphManager.out());
        output.append (graphManager.out());

        log.Record (areEqual (output, correctOutput, threshold), "ConvolverFFT - m = 1, n = 1 (L = 1); minimum FFT size is 2 for Ooura's rdft so must use 2 instead of 1 for the FFT size.");
    }
    {
        // PrepareToPlay again with a convolution size whose FFT is larger than
        // any so far, so rdft() rebuilds its tables over the existing ones.
        const double sampleRate = 1;

        const Buffer IR {1, 1, 1};
        const Buffer input {1, 2, 3, 4};

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay inputTable (table, false);
        ConvolverFFT convolver (IR, inputTable);
        GraphManager graphManager (convolver);

        bool passed {true};

        {
            // m = 64, n = 3
            // convolution length: 66
            // FFT size:           128
            constexpr auto blockSize {64};
            graphManager.PrepareToPlay (sampleRate, blockSize);
            Buffer correctOutput {1, 3, 6, 9, 7, 4};
            correctOutput.append (Buffer (blockSize - correctOutput.size()));
            passed = areEqual (graphManager.out(), correctOutput, threshold) && passed;
        }
        {
            // m = 128, n = 3
            // convolution length: 130
            // FFT size:           256
            constexpr auto blockSize {128};
            graphManager.PrepareToPlay (sampleRate, blockSize);
            Buffer correctOutput {1, 3, 6, 9, 7, 4};
            correctOutput.append (Buffer (blockSize - correctOutput.size()));
            passed = areEqual (graphManager.out(), correctOutput, threshold) && passed;
        }
        log.Record (passed, "ConvolverFFT grow - FFT size 128, then 256");
    }
    {
        // PrepareToPlay again with a convolution size whose FFT is smaller,
        // so rdft() uses the tables it built for the larger FFT.
        const double sampleRate = 1;

        const Buffer IR {1, 1, 1};
        const Buffer input {1, 2, 3, 4};

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay inputTable (table, false);
        ConvolverFFT convolver (IR, inputTable);
        GraphManager graphManager (convolver);

        bool passed {true};

        {
            // m = 128, n = 3
            // convolution length: 130
            // FFT size:           256
            constexpr auto blockSize {128};
            graphManager.PrepareToPlay (sampleRate, blockSize);
            Buffer correctOutput {1, 3, 6, 9, 7, 4};
            correctOutput.append (Buffer (blockSize - correctOutput.size()));
            passed = areEqual (graphManager.out(), correctOutput, threshold) && passed;
        }
        {
            // m = 64, n = 3
            // convolution length: 66
            // FFT size:           128
            constexpr auto blockSize {64};
            graphManager.PrepareToPlay (sampleRate, blockSize);
            Buffer correctOutput {1, 3, 6, 9, 7, 4};
            correctOutput.append (Buffer (blockSize - correctOutput.size()));
            passed = areEqual (graphManager.out(), correctOutput, threshold) && passed;
        }
        log.Record (passed, "ConvolverFFT shrink - FFT size 256, then 128");
    }
    {
        // Regression test. PrepareToPlay used to resize w and ip to fit each FFT size,
        // while ip[0] still described the tables rdft() had built for the largest FFT
        // so far, so rdft() didn't rebuild them.
        // - After a shrink (FFT 256 -> 128), the tables it read lay past w's new end.
        //   They still held the right values, but reading them was undefined
        //   behaviour. This test can't detect that.
        // - After growing again, but not past the largest FFT (128 -> 256), resize
        //   zero-filled those tables, and the output was wrong. The last step catches
        //   this. Growing past the largest FFT would make rdft() rebuild and hide it.
        // The fix: w and ip never shrink.
        // Each PrepareToPlay restarts TabPlay and clears the convolver's ring buffer,
        // so every step convolves the same input from the start.
        const double sampleRate = 1;

        const Buffer IR {1, 1, 1};
        const Buffer input {1, 2, 3, 4};

        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay inputTable (table, false);
        ConvolverFFT convolver (IR, inputTable);
        GraphManager graphManager (convolver);

        bool passed {true};

        {
            // m = 128, n = 3
            // convolution length: 130
            // FFT size:           256
            constexpr auto blockSize {128};
            graphManager.PrepareToPlay (sampleRate, blockSize);
            Buffer correctOutput {1, 3, 6, 9, 7, 4};
            correctOutput.append (Buffer (blockSize - correctOutput.size()));
            passed = areEqual (graphManager.out(), correctOutput, threshold) && passed;
        }
        {
            // m = 64, n = 3
            // convolution length: 66
            // FFT size:           128
            constexpr auto blockSize {64};
            graphManager.PrepareToPlay (sampleRate, blockSize);
            Buffer correctOutput {1, 3, 6, 9, 7, 4};
            correctOutput.append (Buffer (blockSize - correctOutput.size()));
            passed = areEqual (graphManager.out(), correctOutput, threshold) && passed;
        }
        {
            // m = 128, n = 3
            // convolution length: 130
            // FFT size:           256
            constexpr auto blockSize {128};
            graphManager.PrepareToPlay (sampleRate, blockSize);
            Buffer correctOutput {1, 3, 6, 9, 7, 4};
            correctOutput.append (Buffer (blockSize - correctOutput.size()));
            passed = areEqual (graphManager.out(), correctOutput, threshold) && passed;
        }
        log.Record (passed, "ConvolverFFT regression - FFT size 256, then 128, then 256");
    }

    // For the partial block and repeated-PrepareToPlay tests below. The
    // impulse response is longer than a block, so each block's convolution
    // spills over into the next ones.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr int impulseResponseLength {80};

    struct ConvolverFFTGraph
    {
        // length: the most samples the comparison will render.
        explicit ConvolverFFTGraph (int length)
        :table {ramp (length), InterpolationStrategy::linear}
        {}

        // 1, 1/2, 1/3, . . . 1/N
        static Buffer impulseResponse()
        {
            Buffer output (impulseResponseLength);
            for (int i = 0; i < impulseResponseLength; ++i)
            {
                output[i] = 1. / (i + 1);
            }
            return output;
        }

        LookupTable table;
        TabPlay input {table, false};
        ConvolverFFT convolver {impulseResponse(), input};
        GraphManager graphManager {convolver};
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
        const bool result {rendersSameInPartialBlocks<ConvolverFFTGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, partialBlockThreshold)};
        log.Record (result, "ConvolverFFT - partial blocks");
    }

    // Calling PrepareToPlay again with a new sample rate or block size. The
    // sample rate isn't used, so the tests that change both are left out.

    static constexpr int prepareToPlayTestsBlocks {16}; // full blocks rendered before and after PrepareToPlay; at fpb / 4, enough to outlast the impulse response
    {
        // PrepareToPlay again, new sample rate. Nothing is resized, so this
        // checks that the ring buffer is cleared even then.
        const bool result {rendersSameAfterChangingSampleRate<ConvolverFFTGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "ConvolverFFT - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<ConvolverFFTGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "ConvolverFFT - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<ConvolverFFTGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "ConvolverFFT - PrepareToPlay again, smaller block size");
    }
}

#endif
