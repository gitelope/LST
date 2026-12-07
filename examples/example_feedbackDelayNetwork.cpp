// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/delay/FeedbackDelayNetwork.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

#include <cmath>
#include <vector>

using namespace lst;

int main()
{
    Print ("FeedbackDelayNetwork");

    const auto file {soundFilePath ("noise_pulse_one_second_mono.wav")};
    auto beat = readMono (file, InterpolationStrategy::hermite);
    const double sampleRate = beat.sampleRate();
    const double duration = 4 * beat.size() / sampleRate;
    TabPlay noisePulse (beat, true /*looping*/);


    ////////////////////////////////////////////////////////
    const double wetDryMix = 0.2;
    const lst::Buffer delayTimes {0.029,0.037,0.057,0.0051};
    const double feedbackGain = 0.90;

    const Buffer inputGains {1,1,1,1};
    const double FDN_masterGain = 1.;
    const Buffer delayMixdownGains {1,1,1,1};

    // https://ccrma.stanford.edu/~jos/pasp/History_FDNs_Artificial_Reverberation.html
    const double c = 1. / std::sqrt (2.) * feedbackGain;
    const std::vector<Buffer> feedbackMatrix
    {
        { 0, c, c, 0},
        {-c, 0, 0,-c},
        { c, 0, 0,-c},
        { 0, c,-c, 0}
    };

    const double masterGain = 1;
    ////////////////////////////////////////////////////////

    /*
     const double c = 1./delayTimes.size();
     std::vector<Buffer> feedbackMatrix
     {
     {c, c, c},
     {c, c, c},
     {c, c, c}
     };

     // a Hadamard matrix (H4)
     const double h = 0.5;
     std::vector<Buffer> feedbackMatrix
     {
     {h, h, h, h},
     {h,-h, h,-h},
     {h, h,-h,-h},
     {h,-h,-h, h}
     };
     */

    auto interpolation = InterpolationStrategy::hermite;

    const int channels = 2, framesPerBuffer = 128;

    FeedbackDelayNetwork fdn (noisePulse, inputGains, delayTimes, feedbackMatrix,
                              delayMixdownGains, wetDryMix, FDN_masterGain, interpolation);

    MonoToStereo stereoUpmix (fdn);
    GraphManager graphManager (stereoUpmix);

    graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
    Play (graphManager, masterGain, duration, channels);
}
