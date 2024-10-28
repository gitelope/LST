
#include <iostream>
#include <cstddef>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <delay/Delay.hpp>
#include <delay/MultiTapDelay.hpp>
#include <delay/VariableDelayTap.hpp>
#include <math/Add.hpp>
#include <math/Gain.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include <DummySource.hpp>
#include "helper_functions.hpp"

using namespace lst;

Buffer hold_ramp_hold (double firstValue, double secondValue, double hold1, double rampTime, double time2, double sampleRate);

int main()
{
    Print ("delay effect: Dry sound + delay with feedback");

    //////////////////////////////////
    const double feedbackGain = 0.8;
    const double minDelay {0.4};
    const double maxDelay {0.5};
    const double firstValue {maxDelay};
    const double secondValue {minDelay};
    const double rampTime = 1.0;
    const double hold1 = 1;
    const double hold2 = 1;
    const double masterGain = 1;
    //////////////////////////////////

    const std::string soundFile = "../SoundFiles/C4_very_short.wav";
    const auto interpolation = InterpolationStrategy::hermite;
    auto noisePulse = readFromDisk (soundFile, interpolation);
    TabPlay input (noisePulse, false /*no repetition*/);

    const double sampleRate = noisePulse.sampleRate();
    // const double sampleDuration {noisePulse.size() / sampleRate};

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
    // by calling Delay::SetInput()–after the desired source has been constructed,
    // assuming, of course, the component to which you want to add an input has an
    // appropriate setter function defined).
    DummySource dummySource;
    Add inputPlusFeedback (dummySource, dummySource);
    MultiTapDelay multiTapDelay (inputPlusFeedback, interpolation);
    multiTapDelay.ReserveMaximumDelayInSeconds (maxDelay);

    const Buffer tapTimes = hold_ramp_hold (firstValue, secondValue, hold1, rampTime, hold2, sampleRate);
    LookupTable tt (std::move(tapTimes), InterpolationStrategy::linear);
    TabPlay variableTapTime (tt, false);
    VariableDelayTap variableDelayTap (multiTapDelay, variableTapTime);

    //LookupTable tapTimeShape ({minDelay, minDelay, maxDelay, maxDelay}, InterpolationStrategy::linear);
    //LookupTable tapTimeShape ({maxDelay, maxDelay, maxDelay, minDelay, minDelay, minDelay, minDelay}, InterpolationStrategy::linear);



    Gain feedback (feedbackGain, variableDelayTap);
    inputPlusFeedback.SetInputs (input, feedback); // input plus feedback
    Add output (input, variableDelayTap);

    MonoToStereo stereoUpmix (output);
    GraphManager graphManager (stereoUpmix);
    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

    const double duration = hold1 + rampTime + hold2;
    AudioPlayer audio (channels, sampleRate, framesPerBuffer);
    audio.Play (graphManager, masterGain, duration);

    return 0;
}

Buffer hold_ramp_hold (double firstValue, double secondValue, double hold1, double rampTime, double hold2, double sampleRate)
{
    const int N = static_cast<int> (ceil (sampleRate * (hold1 + rampTime + hold2)));
    Buffer b (N);

    const double rampEnd {hold1 + rampTime};
    const double difference {secondValue - firstValue};
    for (int i = 0; i < N; ++i)
    {
        const double time {i / sampleRate};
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
