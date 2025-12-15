
#include "helper_functions.hpp"
#include <sampling/LookupTable.hpp>
#include <io/file/FileRead.hpp>
#include <sampling/table_lookup/TabPlay.hpp>
#include <delay/Delay.hpp>
#include <delay/RingBuffer.hpp>
#include <delay/DelayTap.hpp>
#include <math/Add.hpp>
#include <math/Gain.hpp>
#include <math/Mixer.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/playback/Play.hpp>
#include <GraphManager.hpp>
#include <iostream>
#include <cstddef>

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
    const auto noisePulse = readMono (soundFile, interpolation);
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

        Delay delayedLoop (delayTime, loop, interpolation);
        Add mix (loop, delayedLoop);
        Gain output (outputGain, mix);

        MonoToStereo stereoUpmix (output);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }

    {
        Print ("RingBuffer: 3:3:2 rhythm");

        ////////////////////////////////////////
        const Buffer delayTimes {0, 3/8., 6/8.};
        const Buffer tapGains {1.0, 0.6, 0.8};
        ////////////////////////////////////////

        RingBuffer ringBuffer (loop, interpolation);

        std::vector<DelayTap> taps;
        for (auto & eachDelay : delayTimes)
            taps.emplace_back (ringBuffer, eachDelay);

        const double largestDelay = * std::max_element (delayTimes.begin(), delayTimes.end());
        ringBuffer.ReserveMaximumDelayInSeconds (largestDelay);

        Mixer mixer (outputGain);

        for(int i = 0; i < tapGains.size(); ++i)
        {
            const auto i_size = static_cast<size_t>(i);
            mixer.AddSource (taps[i_size], tapGains[i]);
        }

        MonoToStereo stereoUpmix (mixer);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }

    return 0;
}
