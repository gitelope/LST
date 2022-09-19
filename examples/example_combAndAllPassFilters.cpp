
#include <iostream>
#include <vector>
#include <list>
#include <delay/AllPass.hpp>
#include <delay/CombFilter.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/FileIO.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Mixer.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>

// Why not playback at 96kHz? Will need LookupOscillator to resample, yet maintain length.

int main()
{
    const double masterGain = 1;
    const size_t framesPerBuffer = 128;
    const unsigned int channels = 2;

    {
        const double duration = 4;
        const double delayTime = 0.02;
        std::string soundFile("../soundFiles/noise_pulse_one_second_mono.wav");

        auto beat = lst::readFromDisk (soundFile, lst::InterpolationStrategy::hermite);
        const double sampleRate = beat.sampleRate();
        lst::TabPlay impulse(beat,false);
        
        const double filterOutputGain = 0.95;

        {
            std::cout << "\n\tclass CombFilter\n" << std::endl;

            lst::CombFilter combFilter(delayTime, filterOutputGain, impulse, lst::InterpolationStrategy::hermite);
            lst::MonoToStereo stereoUpmix(combFilter);
            lst::GraphManager graphManager(stereoUpmix);
            
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
            audio.Play(graphManager, masterGain, duration);
            // suggestion: mix filter output with original
            // (good for longer inputs and delay times)
            // (you don't have to wait for echoes, you hear
            // the dry sound right away.)
            // Add mix(&impulse,&filter);
            // MonoToStereo monoToStereo(&mix);
        }
        {
            std::cout << "\n\tclass AllPass\n" << std::endl;

            lst::AllPass allpassFilter(delayTime, filterOutputGain, impulse, lst::InterpolationStrategy::linear);
            lst::MonoToStereo stereoUpmix(allpassFilter);
            lst::GraphManager graphManager(stereoUpmix);
            
            graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
            lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
            audio.Play(graphManager, masterGain, duration);
        }
    }
    

    std::cout << "\n\tfive AllPass filters in series (Schroeder)\n" << std::endl;
    {
        std::string soundFile("../soundFiles/rickets_75_mono.wav");
        const double duration = 10;
        const double mixerOutputGain = 1;

        // run a sample through delay and mix with the original
        // Note: mixing in with the original probably results in some coloration for stationary signals. That's not part of the design.
        auto beat = lst::readFromDisk (soundFile, lst::InterpolationStrategy::hermite);
        const double sampleRate = beat.sampleRate();
        lst::TabPlay oneShot(beat,true);

        // adding elements won't invalidate iterators, like vector.
        std::list<lst::AllPass> allpasses;

        // add five allpass filters (connected in series) to list
        allpasses.emplace_back(0.1, 0.7, oneShot, lst::InterpolationStrategy::linear);
        allpasses.emplace_back(0.068, -0.7, allpasses.back(), lst::InterpolationStrategy::linear);
        allpasses.emplace_back(0.06, 0.7, allpasses.back(), lst::InterpolationStrategy::linear);
        allpasses.emplace_back(0.0197, 0.7, allpasses.back(), lst::InterpolationStrategy::linear);
        allpasses.emplace_back(0.00585, 0.7, allpasses.back(), lst::InterpolationStrategy::linear);

        lst::Mixer mixer(mixerOutputGain);

        // Schroeder's diagram doesn't show mixing with the
        // dry signal but I think it sounds better that way.
        mixer.AddSource(oneShot, 0.7);
        mixer.AddSource(allpasses.back(), 0.3);

        lst::MonoToStereo stereoUpmix(mixer);
        lst::GraphManager graphManager(stereoUpmix);
        
        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    
    return 0;
}
