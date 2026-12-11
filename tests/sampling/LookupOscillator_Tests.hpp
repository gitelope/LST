// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LookupOscillator_Tests_hpp
#define LookupOscillator_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/GraphManager.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>

// threshold2 is for the partial-block and PrepareToPlay tests,
// which compare two renders of the same graph. The phase is advanced one
// sample at a time, so the two come out exactly the same.
void TestLookupOscillator (TestLog & log, const double threshold, const double threshold2)
{
    {
        // original signal
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), input, threshold), "LookupOscillator - original signal");
    }
    {
        // test gain
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 2.3;
        const double sampleRate = 1;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), input * gain, threshold), "LookupOscillator - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        LookupTable inputTable(input, originalSampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - original playback speed at higher sample rate. linear interp.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const Buffer input {0,3,6,9,12};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,4,8,12,1};

        const double gain = 1;
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        LookupTable inputTable(input, originalSampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(newSampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - original playback speed at lower sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,5,10,15,0};

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,1.25*inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - faster playback at orignal sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,0.6*inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - slower playback at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {20,15,10,5,0};

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);
        LookupOscillator loscil(gain,-1*inputTable.freq(),inputTable);
        GraphManager graphManager(loscil);
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);

        log.Record(areEqual(graphManager.out(), correctOutput, threshold), "LookupOscillator - backwards playback at orignal sample rate.");
    }
    {
        // backwards (-1x) playback at orignal sample rate
        // followed by buffer at 2x playback speed
        // and buffer at -3x
        const Buffer input {0,5,10,15,20};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput1
        {20,15,10,5,0}; // -1x
        const Buffer correctOutput2
        {0,10,20,5,15}; //  2x
        const Buffer correctOutput3
        {20,5,15,0,10}; // -3x

        const double gain = 1;
        const double sampleRate = 48000;

        LookupTable inputTable(input, sampleRate, InterpolationStrategy::linear);

        bool result = true;
        // -1x (backwards, original speed)
        {
            LookupOscillator loscil(gain,-1*inputTable.freq(),inputTable);
            GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            if(!areEqual(graphManager.out(), correctOutput1, threshold)) // -1x
                result = false;
        }
        // 2x
        {
            LookupOscillator loscil(gain,2*inputTable.freq(),inputTable);
            GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            if(!areEqual(graphManager.out(), correctOutput2, threshold))
                result = false;
        }
        // -3x
        {
            LookupOscillator loscil(gain,-3*inputTable.freq(),inputTable);
            GraphManager graphManager(loscil);
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            if(!areEqual(graphManager.out(), correctOutput3, threshold))
                result = false;
        }
        log.Record(result, "LookupOscillator - changing playback speed (between buffers). no LPF.");
    }

    // For the partial block and repeated-PrepareToPlay tests below. The
    // frequency isn't a whole fraction of the sample rate, so the phase lands
    // between table samples and is rounded as it builds up.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr int tableSize {16};
    static constexpr double gain {0.5};
    static constexpr double frequency {7.3};

    struct LookupOscillatorGraph
    {
        // The oscillator has no input to make long enough, so the length the
        // comparison passes is unused.
        explicit LookupOscillatorGraph (int /*length*/)
        {}

        LookupTable table {ramp (tableSize), InterpolationStrategy::linear};
        LookupOscillator oscillator {gain, frequency, table};
        GraphManager graphManager {oscillator};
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
        const bool result {rendersSameInPartialBlocks<LookupOscillatorGraph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold2)};
        log.Record (result, "LookupOscillator - partial blocks");
    }

    // Calling PrepareToPlay again with a new sample rate or block size.
    // Nothing depends on both, so the tests that change both are left out.

    static constexpr int prepareToPlayTestsBlocks {4}; // full blocks rendered before and after PrepareToPlay; at fpb / 4, enough for the phase to wrap several times
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<LookupOscillatorGraph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold2)};
        log.Record (result, "LookupOscillator - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<LookupOscillatorGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold2)};
        log.Record (result, "LookupOscillator - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<LookupOscillatorGraph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold2)};
        log.Record (result, "LookupOscillator - PrepareToPlay again, smaller block size");
    }
}

#endif
