
#include <iostream>
#include <cstddef>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <delay/Delay.hpp>
#include <math/Add.hpp>
#include <math/Gain.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include <DummySource.hpp>
#include "helper_functions.hpp"

using namespace lst;

int main()
{
    const auto interpolation = InterpolationStrategy::hermite;
    const int channels = 2;
    const framesPerBuffer = 128;
    const double masterGain = 1;
    const double feedbackGain = 0.7;
    const int repetitions = 8;

    const std::string soundFile = "../soundFiles/noise_pulse_one_second_mono.wav";
    auto noisePulse = readFromDisk (soundFile, interpolation);
    const double sampleRate = noisePulse.sampleRate();
    TabPlay input(noisePulse, false /*no repetition*/);
    const double duration = repetitions * noisePulse.size() / sampleRate;

    {
        Print ("delay effect: Dry sound + delay with feedback");

        const double delayTime = 1; //sec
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
        DummySource inputPlaceholder;
        Delay delay (delayTime, inputPlaceholder, interpolation);
        Gain feedback (feedbackGain, delay);
        Add inputPlusFeedback (input, feedback); // input plus feedback
        delay.SetInput (inputPlusFeedback);
        Add output (input, delay);

        MonoToStereo stereoUpmix (output);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }

    return 0;
}
