// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LookupOscillator2_Tests_hpp
#define LookupOscillator2_Tests_hpp

#include "../equality_tests.hpp"
#include "../partial_block_and_prepare_checks.hpp"
#include <LST/GraphManager.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator2.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

// threshold2 is for the partial-block and PrepareToPlay tests,
// which compare two renders of the same graph. The phase is advanced one
// sample at a time, so the two come out exactly the same.
void TestLookupOscillator2 (TestLog & log, const double threshold, const double threshold2)
{
    {
        // original signal
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 1;
        const double sampleRate = 1;

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (input, graphManager.out(), threshold), "LookupOscillator2 - original signal");
    }
    {
        // test gain
        const Buffer input {0,1,2,3};
        const int framesPerBuffer = input.size();

        const double gain = 2.3;
        const double sampleRate = 1;

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        log.Record (areEqual (graphManager.out(), input * gain, threshold), "LookupOscillator2 - test gain");
    }
    {
        // 1x playback speed at 4/3 orignal sample rate
        const Buffer input {0,4,8,12,16};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double originalSampleRate = 3;
        const double newSampleRate = 4;

        LookupTable inputTable {input, originalSampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (newSampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - original speed at higher sample rate. linear interp.");
    }
    {
        // 1x playback speed at 3/4 orignal sample rate
        const Buffer input {0,3,6,9,12};
        const int framesPerBuffer = input.size();
        const Buffer correctOutput {0,4,8,12,1};

        const double gain = 1;
        const double originalSampleRate = 4;
        const double newSampleRate = 3;

        LookupTable inputTable {input, originalSampleRate, InterpolationStrategy::linear};
        Constant frequency {inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (newSampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - original speed at lower sample rate. linear interp.");
    }
    {
        // 5/4x playback speed at orignal sample rate
        const double relativeFrequency = 1.25;
        const Buffer input {0,4,8,12,16};
        const Buffer correctOutput {0,5,10,15,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {relativeFrequency * inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - faster playback at orignal sample rate. linear interp. no LPF.");
    }
    {
        // 3/5x playback speed at orignal sample rate
        const double relativeFrequency = 0.6;
        const Buffer input {0,5,10,15,20};
        const Buffer correctOutput {0,3,6,9,12};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {relativeFrequency * inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - slower playback at orignal sample rate. linear interp.");
    }
    {
        // backwards (-1x) playback speed at orignal sample rate
        const double relativeFrequency = -1;
        const Buffer input {0,5,10,15,20};
        const Buffer correctOutput {20,15,10,5,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Constant frequency {relativeFrequency * inputTable.freq()};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - backwards playback at original speed and sample rate.");
    }
    {
        // variable speed playback
        const Buffer motionInSamples {1,2,-1,-2,0};
        const Buffer input {0,1,2,3,4};
        const Buffer correctOutput {0,1,2,1,0};

        const double gain = 1;
        const double sampleRate = 48000;
        const int framesPerBuffer = input.size();

        LookupTable inputTable {input, sampleRate, InterpolationStrategy::linear};
        Buffer frequencies {motionInSamples * inputTable.freq()};
        LookupTable frequencyTable {frequencies, InterpolationStrategy::linear};
        TabPlay frequency {frequencyTable, false};
        LookupOscillator2 loscil {gain, frequency, inputTable};

        GraphManager graphManager {loscil};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold), "LookupOscillator2 - variable speed playback. no LPF.");
    }

    // For the partial block and repeated-PrepareToPlay tests below. The
    // frequencies aren't whole fractions of the sample rate, so the phase
    // lands between table samples and is rounded as it builds up.
    static constexpr double fs {100}; // sample rate or starting sample rate
    static constexpr int fpb {64}; // framesPerBuffer or startingFramesPerBuffer
    static constexpr int tableSize {16};
    static constexpr double gain {0.5};
    static constexpr double startingFrequency {7.3};
    static constexpr double frequencyStep {0.13}; // per sample

    struct LookupOscillator2Graph
    {
        // length: the most samples the comparison will render.
        explicit LookupOscillator2Graph (int length)
        :frequencyTable {frequencies (length), InterpolationStrategy::linear}
        {}

        // Falls steadily from startingFrequency, through 0 at about sample 56,
        // so the oscillator plays the table backwards too, and every sample's
        // frequency differs.
        static Buffer frequencies (int length)
        {
            Buffer output (length);
            for (int i = 0; i < length; ++i)
            {
                output[i] = startingFrequency - frequencyStep * i;
            }
            return output;
        }

        LookupTable frequencyTable;
        TabPlay frequency {frequencyTable, false};
        LookupTable table {ramp (tableSize), InterpolationStrategy::linear};
        LookupOscillator2 oscillator {gain, frequency, table};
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
        const bool result {rendersSameInPartialBlocks<LookupOscillator2Graph> (
            {.partialBlockSizes = partialBlockSizes,
             .framesPerBuffer = fpb, .sampleRate = fs}, threshold2)};
        log.Record (result, "LookupOscillator2 - partial blocks");
    }

    // Calling PrepareToPlay again with a new sample rate or block size.
    // Nothing depends on both, so the tests that change both are left out.

    static constexpr int prepareToPlayTestsBlocks {4}; // full blocks rendered before and after PrepareToPlay; at fpb / 4, enough for the phase to wrap several times and the frequency to go negative
    {
        // PrepareToPlay again, new sample rate
        const bool result {rendersSameAfterChangingSampleRate<LookupOscillator2Graph> (
            {.startingSampleRate = fs, .newSampleRate = 2 * fs,
             .framesPerBuffer = fpb, .blocks = prepareToPlayTestsBlocks},
            threshold2)};
        log.Record (result, "LookupOscillator2 - PrepareToPlay again, new sample rate");
    }
    {
        // PrepareToPlay again, larger block size
        const bool result {rendersSameAfterChangingBlockSize<LookupOscillator2Graph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = 2 * fpb,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold2)};
        log.Record (result, "LookupOscillator2 - PrepareToPlay again, larger block size");
    }
    {
        // PrepareToPlay again, smaller block size
        const bool result {rendersSameAfterChangingBlockSize<LookupOscillator2Graph> (
            {.startingFramesPerBuffer = fpb, .newFramesPerBuffer = fpb / 4,
             .sampleRate = fs, .blocks = prepareToPlayTestsBlocks},
            threshold2)};
        log.Record (result, "LookupOscillator2 - PrepareToPlay again, smaller block size");
    }
}

#endif
