
#include <iostream>
#include <cstddef>
#include <sampling/LookupTable.hpp>
#include <sampling/FileIO.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <delay/Delay.hpp>
#include <math/Add.hpp>
#include <math/Gain.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include <DummySource.hpp>

int main()
{
    const auto interpolation = lst::InterpolationStrategy::hermite;
    const unsigned int channels = 2;
    const size_t framesPerBuffer = 128;
    const double masterGain = 1;
    const double feedbackGain = 0.3;
    const unsigned int repetitions = 4;

    const std::string soundFile = "../soundFiles/noise_pulse_one_second_mono.wav";
    auto noisePulse = lst::readFromDisk (soundFile, interpolation);
    const double sampleRate = noisePulse.sampleRate();
    lst::TabPlay input(noisePulse, false /*no repetition*/);
    const double duration = repetitions * noisePulse.size() / sampleRate;

    {
        std::cout << "\n\tsingle feedback cycle\n" << std::endl;
        
        const double delayTime = 1; //sec

        // in -->[+]-->[delay]-----> out
        //        ^             |
        //        |             |
        //        -----[gain]<---
        //
        //            feedback

        // DummySource and Delay::SetInput() make feedback possible.
        // Replace dummy source with input after it is constructed.
        lst::DummySource inputPlaceholder;
        lst::Delay delay (delayTime, inputPlaceholder, interpolation);
        lst::Gain feedback (feedbackGain, delay);
        lst::Add inputPlusFeedback (input, feedback); // input plus feedback
        delay.SetInput (inputPlusFeedback);

        lst::MonoToStereo stereoUpmix(delay);
        lst::GraphManager graphManager(stereoUpmix);
        
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
