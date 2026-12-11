// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ConvolverDirect_Tests_hpp
#define ConvolverDirect_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/GraphManager.hpp>
#include <LST/convolution/ConvolverDirect.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

void TestConvolverDirect (TestLog & log, const double threshold)
{
    {
        // test with impulse (the identity for convolution)

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        Buffer impulseResponse {1};

        Buffer input {1,2,3,4};
        LookupTable table (input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverDirect convolver (impulseResponse, inputTable);

        const Buffer correctOutput {1,2,3,4,  0,0,0,0};

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        auto output = graphManager.out(); // input table
        auto const & output2 = graphManager.out(); // silence after table
        output.append (output2);

        log.Record (areEqual (output, correctOutput, threshold),"ConvolverDirect - original signal (convolved with impulse)");
    }
    {
        // test overlap/add with extra.size() < input.size()
        // impulseResponse.size() < input.size() + 1
        // m > n - 1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulseResponse {1,1,1,1};

        const Buffer input {1,2,3,4};
        LookupTable table(input,InterpolationStrategy::linear);
        TabPlay inputTable(table,false);
        ConvolverDirect convolver(impulseResponse, inputTable);

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10,  9,7,4,0};

        auto output = graphManager.out();
        auto const & output2 = graphManager.out();
        output.append (output2);

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m > n - 1");
    }
    {
        // test overlap/add with extra.size() == input.size()
        // impulseResponse.size() == input.size() + 1
        // m == n - 1

        const double sampleRate = 1; //samples per second
        const int framesPerBuffer = 4;

        const Buffer impulseResponse {1,1,1,1,1};

        const Buffer input {1,2,3,4};
        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);

        ConvolverDirect convolver(impulseResponse, inputTable);

        GraphManager graphManager(convolver);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        const Buffer correctOutput {1,3,6,10, 10,9,7,4,  0,0,0,0};

        int buffers = 3;
        auto output = graphManager.out();
        while(--buffers)
        {
            auto const & newOutput = graphManager.out();
            output.append (newOutput);
        }

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m = n - 1");
    }
    {
        // test overlap/add with extra.size() > input.size()
        // impulseResponse.size() > input.size() + 1
        // m < n - 1

        const double sampleRate = 1; //samples per second
        const Buffer input {1,2,3,4};
        const int framesPerBuffer = input.size();

        const Buffer impulseResponse {1,1,1,1,1,1};

        LookupTable table(input, InterpolationStrategy::linear);
        TabPlay inputTable(table,false);

        ConvolverDirect convolver (impulseResponse, inputTable);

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

        log.Record(areEqual(output, correctOutput, threshold),"ConvolverDirect - m < n - 1");
    }

    // For the partial block and repeated-PrepareToPlay tests below. The
    // impulse response is longer than a block, so each block's convolution
    // spills over into the next ones.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr int impulseResponseLength {80};

    struct ConvolverDirectGraph
    {
        // length: the most samples the comparison will render.
        explicit ConvolverDirectGraph (int length)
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
        ConvolverDirect convolver {impulseResponse(), input};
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
        const bool result {rendersSameInPartialBlocks<ConvolverDirectGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold)};
        log.Record (result, "ConvolverDirect - partial blocks");
    }

    // Calling PrepareToPlay again with a new sample rate or block size. The
    // sample rate isn't used, so the tests that change both are left out.

    static constexpr int prepareToPlayTestsBlocks {16}; // full blocks rendered before and after PrepareToPlay; at fpb / 4, enough to outlast the impulse response
    {
        // PrepareToPlay again, new sample rate. Nothing is resized, so this
        // checks that the ring buffer is cleared even then.
        const bool result {rendersSameAfterChangingSampleRate<ConvolverDirectGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "ConvolverDirect - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<ConvolverDirectGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "ConvolverDirect - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<ConvolverDirectGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold)};
        log.Record (result, "ConvolverDirect - PrepareToPlay again, smaller block size");
    }
}

#endif
