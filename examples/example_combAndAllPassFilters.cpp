
#include <iostream>
#include <memory>
#include <vector>
#include <list>

#include "Source.hpp"
#include "AllPass.h"
#include "CombFilter.h"
#include "LookupTableNew.hpp"
#include "TabPlay.h"
#include "Mixer.h"
#include "MonoToStereo.h"
#include "Audio.h"
#include "GraphManager.hpp"

// Why not playback at 96kHz? Will need LookupOscillator to resample, yet maintain length.

int main()
{
    std::cout << "\n\tCombFilter\n" << std::endl;
    {
        const double delayTime = 0.02; // sec
        std::string soundFile("../soundFiles/noise_pulse_one_second_mono.wav");
        const double duration = 3, masterGain = 0.95;
        const int channels = 2, framesPerBuffer = 128;

        // run a sample through delay and mix with the original
        LookupTableNew beat(soundFile);
        const double sampleRate = beat.sampleRate();
        TabPlay oneShot(&beat,false);
        CombFilter comb(delayTime,0.96,&oneShot);
        Add mix(&oneShot,&comb);

        MonoToStereo monoToStereo(&mix);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }

    std::cout << "\n\tAllPass filter\n" << std::endl;
    {
        const double delayTime = 0.02; //sec
        std::string soundFile("../soundFiles/noise_pulse_one_second_mono.wav");
        const double duration = 3, masterGain = 0.96;
        const int channels = 2, framesPerBuffer = 128;

        // run a sample through delay and mix with the original
        LookupTableNew beat(soundFile);
        const double sampleRate = beat.sampleRate();
        TabPlay oneShot(&beat,false);
        AllPass allPass(delayTime,0.95,&oneShot);

        MonoToStereo monoToStereo(&allPass);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    std::cout << "\n\tfive AllPass filters in series (Schroeder)\n" << std::endl;
    {
        std::string soundFile("../soundFiles/rickets_75_mono.wav");
        const double duration = 10, masterGain = 0.95;
        const int channels = 2, framesPerBuffer = 128;

        // run a sample through delay and mix with the original
        // Note: mixing in with the original probably results in some coloration for stationary signals. That's not part of the design.
        LookupTableNew beat(soundFile);
        const double sampleRate = beat.sampleRate();
        TabPlay oneShot(&beat,true);
        auto allpasses = std::list<AllPass>(); // adding elements won't invalidate iterators, like vector.
        allpasses.emplace_back(0.1, 0.7, &oneShot);
        allpasses.emplace_back(0.068, -0.7, &allpasses.back());
        allpasses.emplace_back(0.06, 0.7, &allpasses.back());
        allpasses.emplace_back(0.0197, 0.7, &allpasses.back());
        allpasses.emplace_back(0.00585, 0.7, &allpasses.back());
        Mixer mixer;
        // Schroeder's diagram doesn't show mixing with the
        // dry signal but I think it sounds better that way.
        mixer.AddSource(&oneShot, 0.7);
        mixer.AddSource(&allpasses.back(), 0.3);

        MonoToStereo monoToStereo(&mixer);
        GraphManager graphManager(&monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        Audio audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    return 0;
}
