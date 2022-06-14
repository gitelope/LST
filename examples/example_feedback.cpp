
#include <iostream>
#include <cstddef>
#include <sampling/LookupTable.hpp>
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
    lst::LookupTable noisePulse(soundFile, interpolation);
    const double sampleRate = noisePulse.sampleRate();
    lst::TabPlay input(noisePulse, false /*no repetition*/);
    const double duration = repetitions * noisePulse.size() / sampleRate;

    {
        std::cout << "\n\tsingle feedback cycle into delay line\n" << std::endl;
        
        const double delayTime = 1; //sec

        // in -->[+]-->[gain]-->[delay]-----> out
        //        ^                      |
        //        |                      |
        //        ------------------------
        //                feedback
        
        // DummySource makes feedback possible.
        // Replace with input once input is constructed.
        lst::DummySource inputPlaceholder;
        lst::Delay delay(delayTime, inputPlaceholder, interpolation);
        lst::Add feedbackPlusInput(delay, input); // feedback plus input
        lst::Gain gain(feedbackGain, feedbackPlusInput);
        delay.SetInput(gain);

        lst::MonoToStereo stereoUpmix(delay);
        lst::GraphManager graphManager(stereoUpmix);
        
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    
    {
        std::cout << "\n\tfeedback and feedforward (so as not to miss first \"hit\")\n" << std::endl;
        
        const double delayTime = 1; //sec

        //                 feedforward
        //      ----------------------------------
        //      |                                |
        //      |                                v
        // in ----->[+]-->[gain]-->[delay]----->[+]--> out
        //           ^                      |
        //           |                      |
        //           ------------------------
        //                  feedback
        
        lst::DummySource inputPlaceholder;
        lst::Delay delay(delayTime, inputPlaceholder, interpolation);
        lst::Add feedbackPlusInput(delay, input); // feedback plus input
        lst::Gain gain(feedbackGain, feedbackPlusInput);
        delay.SetInput(gain);

        // feedforward addition
        lst::Add inputPlusOutput(input, delay);

        lst::MonoToStereo stereoUpmix(inputPlusOutput);
        lst::GraphManager graphManager(stereoUpmix);
        
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
