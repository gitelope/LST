
#include <iostream>
#include <vector>
#include <list>
#include <delay/AllPass.hpp>
#include <delay/CombFilter.hpp>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <math/Mixer.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include "helper_functions.hpp"

using namespace lst;

// Why not playback at 96kHz? Will need LookupOscillator to resample, yet maintain length.

int main()
{
    const double masterGain = 1;
    const int framesPerBuffer = 128, channels = 2;

    {
        const double filterOutputGain = 0.95;
        const double duration = 4;
        const double delayTime = 0.02;

        std::string soundFile("../soundFiles/noise_pulse_one_second_mono.wav");
        auto beat = readFromDisk (soundFile, InterpolationStrategy::hermite);
        const double sampleRate = beat.sampleRate();

        TabPlay noisePulse (beat, false /*one-shot*/);

        {
            Print ("CombFilter");

            CombFilter combFilter (delayTime, filterOutputGain, noisePulse, InterpolationStrategy::hermite);
            MonoToStereo stereoUpmix (combFilter);
            GraphManager graphManager (stereoUpmix);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            AudioPlayer audio (channels, sampleRate, framesPerBuffer);
            audio.Play (graphManager, masterGain, duration);
            // suggestion: mix filter output with original
            // (good for longer inputs and delay times)
            // (you don't have to wait for echoes, you hear
            // the dry sound right away.)
            // Add mix(&impulse,&filter);
            // MonoToStereo monoToStereo(&mix);
        }
        {
            Print ("AllPass");

            AllPass allpassFilter (delayTime, filterOutputGain, noisePulse, InterpolationStrategy::linear);
            MonoToStereo stereoUpmix (allpassFilter);
            GraphManager graphManager (stereoUpmix);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            AudioPlayer audio (channels, sampleRate, framesPerBuffer);
            audio.Play (graphManager, masterGain, duration);
        }
    }

    Print ("five AllPass filters in series (Schroeder)");
    {
        std::string soundFile("../soundFiles/rickets_75_mono.wav");
        const double mixerOutputGain = 1;

        // run a sample through delay and mix with the original
        // Note: mixing in with the original probably results in some coloration for stationary signals. That's not part of the design.
        auto beat = readFromDisk (soundFile, InterpolationStrategy::hermite);
        const double sampleRate = beat.sampleRate();
        const double duration = 4 * beat.size() / sampleRate;
        TabPlay input (beat, true);

        // adding elements won't invalidate iterators, like vector.
        std::list<AllPass> allpasses;

        // add five allpass filters (connected in series) to list
        allpasses.emplace_back (0.1, 0.7, input, InterpolationStrategy::linear);
        allpasses.emplace_back (0.068, -0.7, allpasses.back(), InterpolationStrategy::linear);
        allpasses.emplace_back (0.06, 0.7, allpasses.back(), InterpolationStrategy::linear);
        allpasses.emplace_back (0.0197, 0.7, allpasses.back(), InterpolationStrategy::linear);
        allpasses.emplace_back (0.00585, 0.7, allpasses.back(), InterpolationStrategy::linear);

        Mixer mixer (mixerOutputGain);

        // Schroeder's diagram doesn't show mixing with the
        // dry signal but I think it sounds better that way.
        mixer.AddSource (input, 0.7);
        mixer.AddSource (allpasses.back(), 0.3);

        MonoToStereo stereoUpmix (mixer);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }

    return 0;
}
