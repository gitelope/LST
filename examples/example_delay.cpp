
#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "LookupTable.hpp"
#include "TabPlay.hpp"
#include "Delay.hpp"
#include "MultiTapDelay.hpp"
#include "DelayTap.hpp"
#include "Add.hpp"
#include "Gain.hpp"
#include "Mixer.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "GraphManager.hpp"

int main()
{
    InterpolationStrategy interpolation = InterpolationStrategy::hermite;
    const unsigned int channels = 2;
    const size_t framesPerBuffer = 128;
    const double masterGain = 1;
    const double outputGain = 0.95;
    {
        std::cout << "\nDelay demo: delayed copy added to original.\n" << std::endl;

        const double delayTime = 0.6; //sec
        const double duration = 2;

        const std::string soundFile = "../soundFiles/rickets_75_mono.wav";

        // run a sample through delay and mix with the original
        // slapback delay

        LookupTable beat(soundFile, interpolation);
        const double sampleRate = beat.sampleRate();
        TabPlay oneShot(beat,true);
        Delay delayed(delayTime, oneShot, interpolation);
        Add mix(oneShot,delayed);
        Gain output(outputGain, mix);

        MonoToStereo monoToStereo(output);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        AudioPlayer audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    {
        std::cout << "\nMultiTapDelay example\n" << std::endl;

        const std::vector<double> delayTimes
        { 0.0, 0.1, 0.4 };
        const std::vector<double> tapGains
        { 1.0, 0.6, 0.8 };

        const double duration = 4;
        const std::string soundFile = "../soundFiles/noise_pulse_one_second_mono.wav";

        LookupTable second(soundFile, interpolation);
        const double sampleRate = second.sampleRate();
        TabPlay looper(second,true); // true for looping, false for a one-shot
        MultiTapDelay multiTapDelay(looper, interpolation);

        std::vector<DelayTap> taps;
        for( auto & eachDelay : delayTimes )
            taps.emplace_back(multiTapDelay, eachDelay);

        const double largestDelay = *std::max_element(begin(delayTimes),end(delayTimes));
        multiTapDelay.ReserveMaximumDelayInSeconds(largestDelay);

        Mixer mixer(outputGain);
        for(size_t i = 0; i < taps.size(); ++i)
            mixer.AddSource(taps[i], tapGains[i]);

        MonoToStereo monoToStereo(mixer);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        AudioPlayer audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    return 0;
}
