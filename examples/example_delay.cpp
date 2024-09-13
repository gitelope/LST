
#include <iostream>
#include <cstddef>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table lookup/TabPlay.hpp>
#include <delay/Delay.hpp>
#include <delay/MultiTapDelay.hpp>
#include <delay/DelayTap.hpp>
#include <math/Add.hpp>
#include <math/Gain.hpp>
#include <math/Mixer.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include "helper_functions.hpp"

using namespace lst;

int main()
{
    //////////////////////////
    const int repetitions = 4;
    //////////////////////////

    const double masterGain = 1, outputGain = 0.95;

    const auto interpolation = InterpolationStrategy::hermite;
    const int channels = 2, framesPerBuffer = 128;

    const std::string soundFile = "../soundFiles/noise_pulse_one_second_mono.wav";
    auto noisePulse = readFromDisk (soundFile, interpolation);
    const double sampleRate = noisePulse.sampleRate();
    const double loopDuration = noisePulse.size() / sampleRate;
    const double duration = repetitions * loopDuration;

    TabPlay loop (noisePulse, true /*repeat*/);

    {
        Print ("Delay: slapback");

        ////////////////////////////////////////
        const double delayTime = loopDuration/8;
        ////////////////////////////////////////

        // run a sample through delay and mix with the original
        // slapback delay

        Delay delayedLoop( delayTime, loop, interpolation);
        Add mix (loop, delayedLoop);
        Gain output (outputGain, mix);

        MonoToStereo stereoUpmix (output);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }

    {
        Print ("MultiTapDelay: 3:3:2 rhythm");

        ////////////////////////////////////////
        const Buffer delayTimes {0, 3/8., 6/8.};
        const Buffer tapGains {1.0, 0.6, 0.8};
        ////////////////////////////////////////

        MultiTapDelay multiTapDelay (loop, interpolation);

        std::vector<DelayTap> taps;
        for (auto & eachDelay : delayTimes)
            taps.emplace_back (multiTapDelay, eachDelay);

        const double largestDelay = * std::max_element (delayTimes.begin(), delayTimes.end());
        multiTapDelay.ReserveMaximumDelayInSeconds (largestDelay);

        Mixer mixer (outputGain);

        for(int i = 0; i < tapGains.size(); ++i)
        {
            const auto i_size = static_cast<size_t>(i);
            mixer.AddSource (taps[i_size], tapGains[i]);
        }

        MonoToStereo stereoUpmix (mixer);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
