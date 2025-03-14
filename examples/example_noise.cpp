
#include <iostream>
#include <cstddef>
#include <math/WhiteNoise.hpp>
#include <filters/Butterworth/ButterworthLowpass.hpp>
#include <filters/Butterworth/ButterworthHighpass.hpp>
#include <filters/Butterworth/ButterworthBandpass.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include "helper_functions.hpp"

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

    // high-quality white noise using the Mersenne Twister
    WhiteNoise whiteNoise;

    {
        Print ("low-passed white noise");

        ButterworthLowpass lowpassedWhiteNoise (whiteNoise, n, lowCutoff);

        MonoToStereo stereoUpmix (lowpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    {
        Print ("band-passed white noise");

        ButterworthBandpass bandpassedWhiteNoise (whiteNoise, n, lowCutoff, highCutoff);

        MonoToStereo stereoUpmix (bandpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    {
        Print ("high-passed white noise");

        ButterworthHighpass highpassedWhiteNoise (whiteNoise, n, highCutoff);

        MonoToStereo stereoUpmix (highpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    return 0;
}
