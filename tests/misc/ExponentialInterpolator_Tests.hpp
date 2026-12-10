// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef ExponentialInterpolator_Tests_hpp
#define ExponentialInterpolator_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/misc/ExponentialInterpolator.hpp>

// Every test uses a maximum per-sample ratio of 2 and powers of two where it can,
// so the expected values are exact.

void TestExponentialInterpolator (TestLog & log, const double threshold)
{
    constexpr double sampleRate {48000};
    constexpr int framesPerBuffer {4};
    constexpr double ratio {2};

    {
        const double startingValue {1};
        const double targetValue {16};
        const double scale {1};

        const Buffer correctOutput1 {1, 2, 4, 8}; // next sample will be 16
        const Buffer correctOutput2 {16, 16, 16, 16};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue);
        const bool rampUpCorrect = areEqual (graphManager.out(), correctOutput1, threshold);
        const bool holdCorrect = areEqual (graphManager.out(), correctOutput2, threshold);

        log.Record (rampUpCorrect && holdCorrect,
                    "ExponentialInterpolator - ramp up over one block, then hold the target");
    }
    {
        const double startingValue {1};
        const double targetValue1 {16};
        const double targetValue2 {1};
        const double scale {1};

        const Buffer correctOutput1 {1, 2, 4, 8};  // next sample will be 16
        const Buffer correctOutput2 {16, 8, 4, 2}; // next sample will be 1
        const Buffer correctOutput3 {1, 1, 1, 1};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue1);
        const bool rampUpCorrect = areEqual (graphManager.out(), correctOutput1, threshold);

        interpolator.SetTargetValue (targetValue2);
        const bool rampDownCorrect = areEqual (graphManager.out(), correctOutput2, threshold);
        const bool holdCorrect = areEqual (graphManager.out(), correctOutput3, threshold);

        log.Record (rampUpCorrect && rampDownCorrect && holdCorrect,
                    "ExponentialInterpolator - ramp up, target changes, ramp down, then hold the target");
    }
    {
        const double startingValue {1};
        const double targetValue {256};
        const double scale {1};

        const Buffer correctOutput1 {1, 2, 4, 8};       // next sample will be 16
        const Buffer correctOutput2 {16, 32, 64, 128};  // next sample will be 256
        const Buffer correctOutput3 {256, 256, 256, 256};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue);
        const bool firstBlockCorrect = areEqual (graphManager.out(), correctOutput1, threshold);
        const bool secondBlockCorrect = areEqual (graphManager.out(), correctOutput2, threshold);
        const bool holdCorrect = areEqual (graphManager.out(), correctOutput3, threshold);

        log.Record (firstBlockCorrect && secondBlockCorrect && holdCorrect,
                    "ExponentialInterpolator - ramp up over two blocks, then hold the target");
    }
    {
        // The target drops while the ramp toward the first target is still under way.
        const double startingValue {1};
        const double targetValue1 {256};
        const double targetValue2 {4};
        const double scale {1};

        const Buffer correctOutput1 {1, 2, 4, 8};  // next sample will be 16
        const Buffer correctOutput2 {16, 8, 4, 4};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue1);
        const bool rampUpCorrect = areEqual (graphManager.out(), correctOutput1, threshold);

        interpolator.SetTargetValue (targetValue2);
        const bool rampDownCorrect = areEqual (graphManager.out(), correctOutput2, threshold);

        log.Record (rampUpCorrect && rampDownCorrect,
                    "ExponentialInterpolator - target changes partway through a ramp");
    }
    {
        // Going up, 3 is within a factor of 2 of 2, so the sample after 2 is 3.
        // Going down, 1 is within a factor of 2 of 1.5, so the sample after 1.5 is 1.
        const double startingValue {1};
        const double targetValue1 {3};
        const double targetValue2 {1};
        const double scale {1};

        const Buffer correctOutput1 {1, 2, 3, 3};
        const Buffer correctOutput2 {3, 1.5, 1, 1};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue1);
        const bool rampUpCorrect = areEqual (graphManager.out(), correctOutput1, threshold);

        interpolator.SetTargetValue (targetValue2);
        const bool rampDownCorrect = areEqual (graphManager.out(), correctOutput2, threshold);

        log.Record (rampUpCorrect && rampDownCorrect,
                    "ExponentialInterpolator - a step smaller than the ratio goes straight to the target");
    }
    {
        // With a scale of 2, the output starts at 2 and ramps to 16.
        const double startingValue {1};
        const double targetValue {8};
        const double scale {2};

        const Buffer correctOutput {2, 4, 8, 16};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue);

        log.Record (areEqual (graphManager.out(), correctOutput, threshold),
                    "ExponentialInterpolator - scale applies to the starting value and the target");
    }
    {
        // Block 1 ramps up, blocks 2 and 3 hold the target, and block 4 ramps to a
        // new target. For block 3, the buffer already holds the right values from
        // block 2, so Render leaves it untouched.
        const double startingValue {1};
        const double targetValue1 {2};
        const double targetValue2 {8};
        const double scale {1};

        const Buffer correctOutput1 {1, 2, 2, 2};
        const Buffer correctOutput2 {2, 2, 2, 2};
        const Buffer correctOutput3 = correctOutput2; // still holding the target
        const Buffer correctOutput4 {2, 4, 8, 8};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue1);
        const bool rampUpCorrect = areEqual (graphManager.out(), correctOutput1, threshold);
        const bool firstHoldCorrect = areEqual (graphManager.out(), correctOutput2, threshold);
        const bool secondHoldCorrect = areEqual (graphManager.out(), correctOutput3, threshold);

        interpolator.SetTargetValue (targetValue2);
        const bool secondRampCorrect = areEqual (graphManager.out(), correctOutput4, threshold);

        log.Record (rampUpCorrect && firstHoldCorrect && secondHoldCorrect && secondRampCorrect,
                    "ExponentialInterpolator - hold the target for several blocks, then ramp to a new one");
    }
    {
        const double startingValue {1};
        const double targetValue {16};
        const double scale {1};
        constexpr int partialBlockSize {2};

        const Buffer correctOutput1 {1, 2};          // next sample will be 4
        const Buffer correctOutput2 {4, 8, 16, 16};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue);
        const bool partialBlockCorrect
            = areEqual (graphManager.out (1, partialBlockSize), correctOutput1, partialBlockSize, threshold);
        const bool fullBlockCorrect
            = areEqual (graphManager.out(), correctOutput2, threshold);

        log.Record (partialBlockCorrect && fullBlockCorrect,
                    "ExponentialInterpolator - partial block, full block");
    }
    {
        // Checks that PrepareToPlay with a smaller block size leaves nothing behind
        // that Render's shortcut for a held target still uses. If the shortcut used
        // the previous block's size as an index, it would read past the end of the
        // buffer.
        // The values come out right with or without the bug, so they check only that
        // the fix doesn't change the output. The bug itself is caught by a bounds
        // check: the standard library's hardening assertions, AddressSanitizer or
        // UBSan stop the run at the bad read. Builds without one pass either way.
        const double startingValue {1};
        const double scale {1};
        constexpr int largerBlockSize {8};

        const Buffer correctOutput {1, 1, 1, 1};

        ExponentialInterpolator interpolator {startingValue, ratio, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, largerBlockSize);
        graphManager.out();

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        log.Record (areEqual (graphManager.out(), correctOutput, threshold),
                    "ExponentialInterpolator - PrepareToPlay again with a smaller block size");
    }
}

#endif
