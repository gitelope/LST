
#include <iostream>
#include <memory>
#include <vector>
#include <list>

#include "Source.hpp"
#include "AllPass.hpp"
#include "CombFilter.hpp"
#include "LookupTable.hpp"
#include "TabPlay.hpp"
#include "Mixer.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "GraphManager.hpp"

// Why not playback at 96kHz? Will need LookupOscillator to resample, yet maintain length.

int main()
{
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;
    const double masterGain = 1;
    const size_t framesPerBuffer = 128;
    const unsigned int channels = 2;

    {
        const double duration = 4;
        const double delayTime = 0.02;
        std::string soundFile("../soundFiles/noise_pulse_one_second_mono.wav");

        LookupTable beat(soundFile, interpolation);
        const double sampleRate = beat.sampleRate();
        TabPlay impulse(beat,false);
        
        const double filterOutputGain = 0.95;

        {
            std::cout << "\n\tclass CombFilter\n" << std::endl;

            CombFilter filter(delayTime, filterOutputGain, impulse, interpolation);

            // mix filter output with original
            // (good for longer inputs and delay times)
            // (you don't have to wait for echoes, you hear
            // the dry sound right away.)
            // Add mix(&impulse,&filter);
            // MonoToStereo monoToStereo(&mix);

            MonoToStereo monoToStereo(filter);
            GraphManager graphManager(monoToStereo);
            graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
            AudioPlayer audio;
            audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
        }
        {
            std::cout << "\n\tclass AllPass\n" << std::endl;

            AllPass filter(delayTime, filterOutputGain, impulse, interpolation);
            
            MonoToStereo monoToStereo(filter);
            GraphManager graphManager(monoToStereo);
            graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
            AudioPlayer audio;
            audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
        }
    }
    

    std::cout << "\n\tfive AllPass filters in series (Schroeder)\n" << std::endl;
    {
        std::string soundFile("../soundFiles/rickets_75_mono.wav");
        const double duration = 10;
        const double mixerOutputGain = 1;

        // run a sample through delay and mix with the original
        // Note: mixing in with the original probably results in some coloration for stationary signals. That's not part of the design.
        LookupTable beat(soundFile, interpolation);
        const double sampleRate = beat.sampleRate();
        TabPlay oneShot(beat,true);

        // adding elements won't invalidate iterators, like vector.
        std::list<AllPass> allpasses;

        // five allpass filters in series
        allpasses.emplace_back(0.1, 0.7, oneShot, interpolation);
        allpasses.emplace_back(0.068, -0.7, allpasses.back(), interpolation);
        allpasses.emplace_back(0.06, 0.7, allpasses.back(), interpolation);
        allpasses.emplace_back(0.0197, 0.7, allpasses.back(), interpolation);
        allpasses.emplace_back(0.00585, 0.7, allpasses.back(), interpolation);

        Mixer mixer(mixerOutputGain);

        // Schroeder's diagram doesn't show mixing with the
        // dry signal but I think it sounds better that way.
        mixer.AddSource(oneShot, 0.7);
        mixer.AddSource(allpasses.back(), 0.3);

        MonoToStereo monoToStereo(mixer);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        AudioPlayer audio;
        audio.Play(graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer);
    }
    
    return 0;
}
