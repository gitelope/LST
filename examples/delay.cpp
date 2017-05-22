
#include <iostream>
#include <cstddef>
#include <memory>

#include "Source.hpp"
#include "SampleTable.h"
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
        const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;

        // run a sample through delay and mix with the original

        SampleTable beat("rickets_75_mono.wav");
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
        const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;

        SampleTable second("noise_pulse_one_second_mono.wav");
        TabPlay looper(&second,true); // true for looping, false for a one-shot
        MultiTapDelay multiTapDelay;
        multiTapDelay.RegisterSource(&looper);
        multiTapDelay.ReportDelayTapInSeconds(1.);//set to 1 at construction
        auto taps = std::vector<DelayTap>
        {
            {&multiTapDelay,0.0},
            {&multiTapDelay,0.1},
            {&multiTapDelay,0.4}
        };
        Mixer mixer;
        mixer.AddSource(&taps[0], 1.0);
        mixer.AddSource(&taps[1], 0.6);
        mixer.AddSource(&taps[2], 0.8);

        MonoToStereo monoToStereo(&mixer);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    return 0;
}
