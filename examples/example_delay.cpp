
#include <iostream>
#include <cstddef>
#include "lst/LookupTable.hpp"
#include "lst/TabPlay.hpp"
#include "lst/Delay.hpp"
#include "lst/MultiTapDelay.hpp"
#include "lst/DelayTap.hpp"
#include "lst/Add.hpp"
#include "lst/Gain.hpp"
#include "lst/Mixer.hpp"
#include "lst/MonoToStereo.hpp"
#include "lst/AudioPlayer.hpp"
#include "lst/GraphManager.hpp"

int main()
{
    const auto interpolation = lst::InterpolationStrategy::hermite;
    const unsigned int channels = 2;
    const size_t framesPerBuffer = 128;
    const double masterGain = 1;
    const double outputGain = 0.95;
    const unsigned int repetitions = 4;

    const std::string soundFile = "../soundFiles/noise_pulse_one_second_mono.wav";
    lst::LookupTable noisePulse(soundFile, interpolation);
    const double sampleRate = noisePulse.sampleRate();
    const bool repeat = true;
    lst::TabPlay loop(noisePulse, repeat);
    const double duration = repetitions * noisePulse.size() / sampleRate;
    {
        std::cout << "\n\tDelay: delayed signal added to original\n" << std::endl;

        const double delayTime = 0.3; //sec

        // run a sample through delay and mix with the original
        // slapback delay

        lst::Delay delayedLoop(delayTime, loop, interpolation);
        lst::Add mix(loop, delayedLoop);
        lst::Gain output(outputGain, mix);

        lst::MonoToStereo stereoUpmix(output);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    {
        std::cout << "\n\tMultiTapDelay example\n" << std::endl;

        const std::vector<double> delayTimes
        { 0.0, 0.375, 0.75 };
        const std::vector<double> tapGains
        { 1.0, 0.6, 0.8 };

        lst::MultiTapDelay multiTapDelay(loop, interpolation);

        std::vector<lst::DelayTap> taps;
        for( auto & eachDelay : delayTimes )
            taps.emplace_back(multiTapDelay, eachDelay);

        const double largestDelay = *std::max_element(begin(delayTimes),end(delayTimes));
        multiTapDelay.ReserveMaximumDelayInSeconds(largestDelay);

        lst::Mixer mixer(outputGain);
        for(size_t i = 0; i < taps.size(); ++i)
            mixer.AddSource(taps[i], tapGains[i]);

        lst::MonoToStereo stereoUpmix(mixer);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
