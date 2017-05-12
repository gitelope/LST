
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
        const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
        const double duration = 2, masterGain = 0.95;
        
        //run a sample through delay and mix with the original
        
        auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
        
        SharedSource oneShot
        = std::make_shared<TabPlay>(beat,true);
        
        SharedSource delayed
        = std::make_shared<Delay>(delayTime,oneShot);
        
        SharedSource mix
        = std::make_shared<Add>(oneShot,delayed);
        
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(mix);

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    std::cout << "\nMultiTapDelay example\n" << std::endl;
    {
        const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
        const double duration = 4, masterGain = 0.95;
        
        //sampling with TabPlay
        auto second =
        std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
        
        //true for looping, false for a one-shot
        SharedSource oneShot = std::make_shared<TabPlay>(second,true);
        
        auto multiTapDelay = std::make_shared<MultiTapDelay>();
        multiTapDelay->RegisterSource(oneShot);
        multiTapDelay->ReportDelayTapInSeconds(1.);//set to 1 at construction
        
        SharedSource tap = std::make_shared<DelayTap>(multiTapDelay,0.0);
        SharedSource tap2 = std::make_shared<DelayTap>(multiTapDelay,0.1);
        SharedSource tap3 = std::make_shared<DelayTap>(multiTapDelay,0.4);
        
        auto mixer = std::make_shared<Mixer>();
        
        mixer->AddSource(tap,1.0);
        mixer->AddSource(tap2,0.6);
        mixer->AddSource(tap3,0.8);
        
        auto mixerBase = SharedSource(mixer);
        
        SharedSource monoToStereo
        = std::make_shared<MonoToStereo>(mixerBase);
        
        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    return 0;
}
