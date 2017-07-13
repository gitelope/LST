
#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "LookupTableNew.hpp"
#include "TabPlay.h"
#include "Delay.h"
#include "MultiTapDelay.h"
#include "DelayTap.h"
#include "Add.h"
#include "Mixer.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "GraphManager.hpp"

int main()
{
    std::cout << "\nDelay demo: delayed copy added to original.\n" << std::endl;
    {
        const double delayTime = 0.6; //sec
        const double duration = 2, masterGain = 0.95;
        const int channels = 2, framesPerBuffer = 128;

        // run a sample through delay and mix with the original

        LookupTableNew beat("../soundFiles/rickets_75_mono.wav");
        const double sampleRate = beat.sampleRate();
        TabPlay oneShot(&beat,true);
        Delay delayed(delayTime,&oneShot);
        Add mix(&oneShot,&delayed);

        MonoToStereo monoToStereo(&mix);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    std::cout << "\nMultiTapDelay example\n" << std::endl;
    {
        const double duration = 4, masterGain = 0.95;
        const int channels = 2, framesPerBuffer = 128;

        LookupTableNew second("../soundFiles/noise_pulse_one_second_mono.wav");
        const double sampleRate = second.sampleRate();
        TabPlay looper(&second,true); // true for looping, false for a one-shot
        MultiTapDelay multiTapDelay;
        multiTapDelay.RegisterSource(&looper);
        const auto delayTimes = std::vector<double>
        {
            0.0,
            0.1,
            0.4
        };
        const auto tapGains = std::vector<double>
        {
            1.0,
            0.6,
            0.8
        };
        auto taps = std::vector<DelayTap>
        {
            {&multiTapDelay,delayTimes[0]},
            {&multiTapDelay,delayTimes[1]},
            {&multiTapDelay,delayTimes[2]}
        };
        const double largestDelay = *std::max_element(begin(delayTimes),end(delayTimes));
        multiTapDelay.ReserveMaximumDelayInSeconds(largestDelay);

        Mixer mixer;
        mixer.AddSource(&taps[0], tapGains[0]);
        mixer.AddSource(&taps[1], tapGains[1]);
        mixer.AddSource(&taps[2], tapGains[2]);

        MonoToStereo monoToStereo(&mixer);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    return 0;
}
