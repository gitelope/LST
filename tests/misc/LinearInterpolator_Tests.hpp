// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LinearInterpolator_Tests_hpp
#define LinearInterpolator_Tests_hpp

#include "../helper_functions.hpp"
#include <LST/GraphManager.hpp>
#include <LST/misc/LinearInterpolator.hpp>

// test case: the first buffer would finish with the nextValue, which will be the first sample of the next buffer, being the target even though the last sample of the preceding buffer was less than maxChangeInUnitsPerSecond away from it. Basically, it's a test to make sure that the next buffer begins with the last target and does not overshoot it.

void TestLinearInterpolator (TestLog & log, const double threshold)
{
    
    {
        const double startingValue = 0;
        const double targetValue1 = 0.5;
        const double targetValue2 = 0;
        const double scale = 2.;

        const Buffer correctOutput1
        {0.0, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8, 0.9}; // next sample will be 1
        const Buffer correctOutput2
        {1.0, 0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2, 0.1}; // next sample will be 0

        const int framesPerBuffer = correctOutput1.size();
        const double sampleRate = framesPerBuffer; // arbitrary choice

        // give exactly enough (no more no less) time to go from
        // start to target during a buffer
        const double maximumChangeInUnitsPerSecond
        = (targetValue1 - startingValue) * sampleRate / framesPerBuffer;

        LinearInterpolator interpolator (startingValue, maximumChangeInUnitsPerSecond, scale);

        GraphManager graphManager (interpolator);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        bool result = true;
        {
            interpolator.SetTargetValue (targetValue1);
            if(!areEqual (graphManager.out(), correctOutput1, threshold))
                result = false;
        }
        {
            interpolator.SetTargetValue (targetValue2);
            if(!areEqual (graphManager.out(), correctOutput2, threshold))
                result = false;
        }
        log.Record (result, "LinearInterpolator - ramp over one buffer. target changes. ramp over one buffer.");
    }
    {
        const double startingValue = 0;
        const double targetValue1 = 0.5;
        const double scale = 2.;

        const Buffer correctOutput1
        {0.0,0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9}; // next sample will be 1
        const Buffer correctOutput2
        {1.0,1.0,1.0,1.0,1.0,1.0,1.0,1.0,1.0,1.0};

        const int framesPerBuffer = correctOutput1.size();
        const double sampleRate = framesPerBuffer; // arbitrary choice

        // give exactly enough (no more no less) time to go from
        // start to target during a buffer
        const double maximumChangeInUnitsPerSecond
        = (targetValue1 - startingValue) * sampleRate / framesPerBuffer;

        LinearInterpolator interpolator (startingValue, maximumChangeInUnitsPerSecond, scale);

        GraphManager graphManager (interpolator);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        bool result = true;
        {
            interpolator.SetTargetValue (targetValue1);
            if(!areEqual (graphManager.out(), correctOutput1, threshold))
                result = false;
        }
        {
            if(!areEqual (graphManager.out(), correctOutput2, threshold))
                result = false;
        }
        log.Record (result, "LinearInterpolator - ramp over one buffer. another flat buffer at target value.");
    }
    {
        const double startingValue = 0;
        const double targetValue = 0.5;
        const double scale = 4.;

        const Buffer correctOutput1
        {0.0, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8, 0.9}; // next sample will be 1
        const Buffer correctOutput2
        {1.0, 1.1,1.2,1.3,1.4,1.5,1.6,1.7,1.8, 1.9}; // next sample will be 2

        const int framesPerBuffer = correctOutput1.size();
        const double sampleRate = framesPerBuffer; // arbitrary choice

        // give exactly enough (no more no less) time to go from
        // start to target during two buffers
        const double maximumChangeInUnitsPerSecond
        = 0.5 * (targetValue - startingValue) * sampleRate / framesPerBuffer;

        LinearInterpolator interpolator (startingValue, maximumChangeInUnitsPerSecond, scale);

        GraphManager graphManager (interpolator);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        bool result = true;
        {
            interpolator.SetTargetValue (targetValue);
            {
                auto const & output = graphManager.out();
                if (!areEqual (output, correctOutput1, threshold))
                {
                    result = false;
                    PrintBuffer (output);
                }
            }
            {
                auto const & output = graphManager.out();
                if (!areEqual (output, correctOutput2, threshold))
                {
                    result = false;
                    PrintBuffer (output);
                }
            }
        }
        log.Record (result, "LinearInterpolator - ramp over two buffers.");
    }
    {
        // if not for target change ramp would be 0 to 2 over two buffers.
        const double scale = 2.;
        const double startingValue = 0.;
        const double targetValue1 = 1.;
        const double targetValue2 = startingValue;

        const Buffer correctOutput1
        {0.0, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8, 0.9};
        const Buffer correctOutput2
        {1.0, 0.9,0.8,0.7,0.6,0.5,0.4,0.3,0.2, 0.1};

        const int framesPerBuffer = correctOutput1.size();
        const double sampleRate = framesPerBuffer; // arbitrary choice

        // give exactly enough (no more no less) time to go from
        // start to target during two buffers
        const double maximumChangeInUnitsPerSecond
        = 0.5 * (targetValue1 - startingValue) * sampleRate / framesPerBuffer;

        LinearInterpolator interpolator (startingValue, maximumChangeInUnitsPerSecond, scale);

        GraphManager graphManager (interpolator);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        bool result = true;
        {
            interpolator.SetTargetValue (targetValue1);
            if(!areEqual (graphManager.out(), correctOutput1, threshold))
                result = false;
        }
        {
            interpolator.SetTargetValue (targetValue2);
            if(!areEqual (graphManager.out(), correctOutput2, threshold))
                result = false;
        }
        log.Record (result, "LinearInterpolator - ramp halfway up over one buffer. target changes. ramp down over one buffer.");
    }
    {
        // if not for target change ramp would be 0 to 2 over two buffers.
        const double scale = 2.;
        const double startingValue = 0.;
        const double targetValue1 = 1.;
        const double targetValue2 = 1.5;

        const Buffer correctOutput1
        {0.0, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8, 0.9};
        const Buffer correctOutput2
        {1.0, 1.1,1.2,1.3,1.4,1.5,1.6,1.7,1.8, 1.9};
        const Buffer correctOutput3
        {2.0, 2.1,2.2,2.3,2.4,2.5,2.6,2.7,2.8, 2.9};

        const int framesPerBuffer = correctOutput1.size();
        const double sampleRate = framesPerBuffer; // arbitrary choice

        // give exactly enough (no more no less) time to go from
        // start to target during two buffers
        const double maximumChangeInUnitsPerSecond
        = 0.5 * (targetValue1 - startingValue) * sampleRate / framesPerBuffer;

        LinearInterpolator interpolator (startingValue, maximumChangeInUnitsPerSecond, scale);

        GraphManager graphManager (interpolator);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        bool result = true;
        {
            interpolator.SetTargetValue (targetValue1);
            if (!areEqual (graphManager.out(), correctOutput1, threshold))
                result = false;
        }
        {
            interpolator.SetTargetValue (targetValue2);
            if (!areEqual (graphManager.out(), correctOutput2, threshold))
                result = false;
        }
        {
            if (!areEqual (graphManager.out(), correctOutput3, threshold))
                result = false;
        }
        log.Record (result, "LinearInterpolator - ramp halfway up over one buffer. target changes. ramp up over two buffers.");
    }
    {
        constexpr double startingValue {1};
        const double targetValue {startingValue};
        constexpr double scale {1};

        const Buffer correctOutput1 {1,1,1};
        const Buffer correctOutput2 {1,1,1,1,1,1,1,1};

        const int partialBlockSize = correctOutput1.size();
        const int blockSize = correctOutput2.size();

        // somewhat arbitray non-zero choices
        constexpr double maximumChangeInUnitsPerSecond  {1};
        constexpr double sampleRate {48000};

        LinearInterpolator interpolator {startingValue, maximumChangeInUnitsPerSecond, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, blockSize);

        interpolator.SetTargetValue (targetValue);

        log.Record (areEqual (graphManager.out (1, partialBlockSize), // partial block
                              correctOutput1,
                              partialBlockSize,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctOutput2,
                              threshold),

                    "LinearInterpolator - one partial flat block, one full flat block.");
    }
    {
        constexpr double startingValue {0};
        constexpr double targetValue {0.5};
        constexpr double scale {4};

        const Buffer correctOutput1
        {0.0, 0.1, 0.2};
        const Buffer correctOutput2
        {0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9};
        const Buffer correctOutput3
        {1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9};

        const auto partialBlockSize1 {correctOutput1.size()};
        const auto partialBlockSize2 {correctOutput2.size()};
        const auto blockSize {correctOutput3.size()};

        const double sampleRate = blockSize; // arbitrary choice

        // give exactly enough (no more no less) time to go from
        // start to target during two full buffers, or the equivalent in length
        const double maximumChangeInUnitsPerSecond
        = 0.5 * (targetValue - startingValue) * sampleRate / blockSize;

        LinearInterpolator interpolator {startingValue, maximumChangeInUnitsPerSecond, scale};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, blockSize);

        interpolator.SetTargetValue (targetValue);

        log.Record (areEqual (graphManager.out (1, partialBlockSize1), // partial block
                              correctOutput1,
                              partialBlockSize1,
                              threshold)
                    &&
                    areEqual (graphManager.out (1, partialBlockSize2), // partial block
                              correctOutput2,
                              partialBlockSize2,
                              threshold)
                    &&
                    areEqual (graphManager.out(), // full block
                              correctOutput3,
                              threshold),

                    "LinearInterpolator - ramp over two partial blocks and one full block.");
    }
    {
        // Block 1 ramps up, blocks 2 and 3 hold the target, and block 4 ramps down.
        // For block 3, the buffer already holds the right values from block 2, so
        // Render leaves it untouched.
        const double startingValue = 0;
        const double targetValue1 = 0.5;
        const double targetValue2 = 0;
        const double scale = 2.;

        const Buffer correctOutput1
        {0.0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9}; // next sample will be 1
        const Buffer correctOutput2
        {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};
        const Buffer correctOutput3 = correctOutput2; // still holding the target
        const Buffer correctOutput4
        {1.0, 0.9, 0.8, 0.7, 0.6, 0.5, 0.4, 0.3, 0.2, 0.1}; // next sample will be 0

        const int framesPerBuffer = correctOutput1.size();
        const double sampleRate = framesPerBuffer; // arbitrary choice

        // give exactly enough (no more no less) time to go from
        // start to target during a buffer
        const double maximumChangeInUnitsPerSecond
        = (targetValue1 - startingValue) * sampleRate / framesPerBuffer;

        LinearInterpolator interpolator (startingValue, maximumChangeInUnitsPerSecond, scale);

        GraphManager graphManager (interpolator);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        interpolator.SetTargetValue (targetValue1);
        const bool rampUpCorrect = areEqual (graphManager.out(), correctOutput1, threshold);
        const bool firstHoldCorrect = areEqual (graphManager.out(), correctOutput2, threshold);
        const bool secondHoldCorrect = areEqual (graphManager.out(), correctOutput3, threshold);

        interpolator.SetTargetValue (targetValue2);
        const bool rampDownCorrect = areEqual (graphManager.out(), correctOutput4, threshold);

        log.Record (rampUpCorrect && firstHoldCorrect && secondHoldCorrect && rampDownCorrect,
                    "LinearInterpolator - ramp over one buffer. hold the target for two buffers. target changes. ramp over one buffer.");
    }
    {
        // Checks that Render's shortcut for a held target doesn't look at the
        // previous block before there is one. With no target set, the target is the
        // starting value, 0, which equals every sample of the freshly zeroed buffer,
        // so a careless shortcut reads buffer[-1].
        // The values come out right with or without the bug, so they check only that
        // the fix doesn't change the output. The bug itself is caught by a bounds
        // check: the standard library's hardening assertions, AddressSanitizer or
        // UBSan stop the run at the bad read. Builds without one pass either way.
        constexpr double sampleRate {48000};
        constexpr int blockSize {4};

        LinearInterpolator interpolator {0, 1, 1};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, blockSize);

        log.Record (areEqual (graphManager.out(), Buffer {0, 0, 0, 0}, threshold),
                    "LinearInterpolator - first block at a starting value of 0, with no target set.");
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
        constexpr double sampleRate {48000};

        LinearInterpolator interpolator {1, 1, 1};

        GraphManager graphManager {interpolator};
        graphManager.PrepareToPlay (sampleRate, 8);
        graphManager.out();

        graphManager.PrepareToPlay (sampleRate, 4);
        log.Record (areEqual (graphManager.out(), Buffer {1, 1, 1, 1}, threshold),
                    "LinearInterpolator - PrepareToPlay again with a smaller block size.");
    }
}

#endif
