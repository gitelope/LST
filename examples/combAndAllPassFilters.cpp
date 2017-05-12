
#include <iostream>
#include <memory>

#include "Source.hpp"
#include "AllPass.h"
#include "CombFilter.h"
#include "SampleTable.h"
#include "TabPlay.h"
#include "Mixer.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "GraphManager.hpp"

#ifdef __APPLE__
#include "CoreFoundation/CoreFoundation.h"
#endif

int main()
{
    std::cout << "\n\tCombFilter\n" << std::endl;
    {
        const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
        const double duration = 4, masterGain = 0.95;
        
        //run a sample through delay and mix with the original
        
        auto beat = std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
        
        SharedSource oneShot = std::make_shared<TabPlay>(beat,false);
        
        const double delayTime = 1; //sec
        //double delayTime = 0.02; //sec - more typical for a "comb filter"
        
        SharedSource comb
        = std::make_shared<CombFilter>(delayTime,0.85,oneShot);
        
        //SharedSource mix = std::make_shared<Add>(oneShot,delayed);
        
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(comb);
        //SharedSource monoToStereo = std::make_shared<MonoToStereo>(mix);

        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    std::cout << "\n\tAllPass filter\n" << std::endl;
    {
        const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
        const double duration = 10, masterGain = 0.95;
        
        //run a sample through delay and mix with the original
        
        auto beat = std::make_shared<SampleTable>("noise_pulse_one_second_mono.wav");
        
        SharedSource oneShot = std::make_shared<TabPlay>(beat,false);
        
        const double delayTime = 1; //sec

        SharedSource allPass
        = std::make_shared<AllPass>(delayTime,0.85,oneShot);
        
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(allPass);
        
        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play( gm, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    std::cout << "\n\tfive AllPass filters in series (Schroeder)\n" << std::endl;
    {
        const int sampleRate = 44100, channels = 2, framesPerBuffer = 128;
        const double duration = 10, masterGain = 0.95;
        
        //run a sample through delay and mix with the original
        
        auto beat = std::make_shared<SampleTable>("rickets_75_mono.wav");
        
        SharedSource oneShot = std::make_shared<TabPlay>(beat,true);
        
        SharedSource ap1
        = std::make_shared<AllPass>(0.1, 0.7, oneShot);
        
        SharedSource ap2
        = std::make_shared<AllPass>(0.068, -0.7, ap1);
        
        SharedSource ap3
        = std::make_shared<AllPass>(0.06, 0.7, ap2);
        
        SharedSource ap4
        = std::make_shared<AllPass>(0.0197, 0.7, ap3);
        
        SharedSource ap5
        = std::make_shared<AllPass>(0.00585, 0.7, ap4);
        
        auto mixer = std::make_shared<Mixer>();
        
        //Schroeder's diagram doesn't show mixing with the dry signal but I think it sounds better that way
        mixer->AddSource(oneShot, 0.7);
        mixer->AddSource(ap5, 0.3);
        
        auto mixerBase = SharedSource(mixer);
        SharedSource monoToStereo = std::make_shared<MonoToStereo>(mixerBase);
        
        GraphManager gm;
        gm.Schedule(monoToStereo);
        gm.PrepareToPlay(sampleRate,framesPerBuffer);

        Audio audio;
        audio.Play(gm, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    return 0;
}
