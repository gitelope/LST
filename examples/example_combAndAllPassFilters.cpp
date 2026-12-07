// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/delay/AllPass.hpp>
#include <LST/delay/CombFilter.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/Mixer.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

#include <list>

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

        const auto file {soundFilePath ("noise_pulse_one_second_mono.wav")};
        auto beat = readMono (file, InterpolationStrategy::hermite);
        const double sampleRate = beat.sampleRate();
        TabPlay noisePulse (beat, false /*one-shot*/);

        {
            Print ("CombFilter");

            CombFilter combFilter (delayTime, filterOutputGain, noisePulse, InterpolationStrategy::hermite);
            MonoToStereo stereoUpmix (combFilter);
            GraphManager graphManager (stereoUpmix);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

            Play (graphManager, masterGain, duration, channels);
        }
        {
            Print ("AllPass");

            AllPass allpassFilter (delayTime, filterOutputGain, noisePulse, InterpolationStrategy::linear);
            MonoToStereo stereoUpmix (allpassFilter);
            GraphManager graphManager (stereoUpmix);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            Play (graphManager, masterGain, duration, channels);
        }
    }

    Print ("five AllPass filters in series (Schroeder)");
    {
        const double mixerOutputGain = 1;

        // run a sample through delay and mix with the original
        //
        // Note: mixing in with the original probably results in
        // some coloration for stationary signals. That's not part
        // of Schroeder's design.
        const auto file {soundFilePath ("rickets_75_mono.wav")};
        auto beat = readMono (file, InterpolationStrategy::hermite);
        const double sampleRate = beat.sampleRate();
        const double duration = 3.75 * beat.size() / sampleRate;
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
        Play (graphManager, masterGain, duration, channels);
    }

    return 0;
}
