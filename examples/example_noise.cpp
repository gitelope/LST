// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/filters/Butterworth/ButterworthBandpass.hpp>
#include <LST/filters/Butterworth/ButterworthHighpass.hpp>
#include <LST/filters/Butterworth/ButterworthLowpass.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/WhiteNoise.hpp>
#include <LST/multichannel/MonoToStereo.hpp>

using namespace lst;

int main()
{
    //////////////////////////////////////////////////////////////////
    const double lowCutoff = 1000;
    const double highCutoff = 2000;
    // This is the order of the prototype filter.
    // LP and HP: order =  n
    // BP:        order = 2n
    const int n = 4;

    const double duration = 3, masterGain = 0.80;
    const int sampleRate = 96000, framesPerBuffer = 256, channels = 2;
    //////////////////////////////////////////////////////////////////

    // High-quality white noise using the Mersenne Twister,
    // passed through a lowpass, bandpass, and then highpass filter.

    Print ("low-passed white noise");
    {
        WhiteNoise whiteNoise;

        ButterworthLowpass lowpassedWhiteNoise (whiteNoise, n, lowCutoff);

        MonoToStereo stereoUpmix (lowpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }

    Print ("band-passed white noise");
    {
        WhiteNoise whiteNoise;

        ButterworthBandpass bandpassedWhiteNoise (whiteNoise, n, lowCutoff, highCutoff);

        MonoToStereo stereoUpmix (bandpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }

    Print ("high-passed white noise");
    {
        WhiteNoise whiteNoise;

        ButterworthHighpass highpassedWhiteNoise (whiteNoise, n, highCutoff);

        MonoToStereo stereoUpmix (highpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }
    return 0;
}
