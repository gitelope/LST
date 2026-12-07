// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/DummySource.hpp>
#include <LST/GraphManager.hpp>
#include <LST/delay/Delay.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/delay/VariableDelayTap.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/Add.hpp>
#include <LST/math/Gain.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

#include <cmath>
#include <cstddef>

using namespace lst;

Buffer hold_ramp_hold (double firstValue, double secondValue, double hold1, double rampTime, double time2, double sampleRate);

int main()
{
    Print ("delay effect: Dry sound + delay with feedback");

    //////////////////////////////////
    const double feedbackGain = 0.8;
    const double minDelay = 0.4;
    const double maxDelay = 0.5;
    const double firstValue = maxDelay;
    const double secondValue = minDelay;
    const double rampTime = 1.0;
    const double hold1 = 1;
    const double hold2 = 1;
    const double masterGain = 1;
    //////////////////////////////////

    const auto interpolation = InterpolationStrategy::hermite;

    const auto file {soundFilePath ("C4_very_short.wav")};
    auto noisePulse = readMono (file, interpolation);
    TabPlay input (noisePulse, false /*no repetition*/);

    const double sampleRate = noisePulse.sampleRate();
    // const double sampleDuration (noisePulse.size() / sampleRate);

    const int channels = 2, framesPerBuffer = 128;
    //
    //     ---------------------
    //     |                   |
    //     |                   v
    // in --->[+]-->[delay]---[+]-> out
    //         ^             |
    //         |             |
    //         ----[gain]<----
    //
    //            feedback

    // Components in LST require dependencies to be injected through the constructor,
    // which helps to ensure everything gets connected, but does require hooking up a
    // DummySource to create a feedback cycle which can then be replaced–in this case
    // by calling Add::SetSecondInput()–after the desired source has been constructed,
    // assuming, of course, the component to which you want to add an input has an
    // appropriate setter function defined).
    DummySource dummySource;
    Add inputPlusFeedback (input, dummySource);
    RingBuffer ringBuffer (inputPlusFeedback, interpolation);
    ringBuffer.ReserveMaximumDelayInSeconds (maxDelay);

    const Buffer tapTimes = hold_ramp_hold (firstValue, secondValue, hold1, rampTime, hold2, sampleRate);
    LookupTable tt (std::move(tapTimes), InterpolationStrategy::linear);
    TabPlay variableTapTime (tt, false);
    VariableDelayTap variableDelayTap (ringBuffer, variableTapTime);

    Gain feedback (feedbackGain, variableDelayTap);
    inputPlusFeedback.SetSecondInput (feedback);
    Add output (input, variableDelayTap);

    MonoToStereo stereoUpmix (output);
    GraphManager graphManager (stereoUpmix);

    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    const double duration = hold1 + rampTime + hold2;
    Play (graphManager, masterGain, duration, channels);

    return 0;
}

Buffer hold_ramp_hold (double firstValue, double secondValue, double hold1, double rampTime, double hold2, double sampleRate)
{
    const int N = static_cast<int> (std::ceil (sampleRate * (hold1 + rampTime + hold2)));
    Buffer b (N);

    const double rampEnd = hold1 + rampTime;
    const double difference = secondValue - firstValue;
    for (int i = 0; i < N; ++i)
    {
        const double time = i / sampleRate;
        if (time < hold1)
        {
            b[i] = firstValue;
        }
        else if (time < rampEnd)
        {
            b[i] = firstValue + difference * (time - hold1) / rampTime;
        }
        else
        {
            b[i] = secondValue;
        }
    }

    return b;
}
