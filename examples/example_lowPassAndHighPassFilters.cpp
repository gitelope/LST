
#include <iostream>
#include <cstddef>
#include <math/WhiteNoise.hpp>
#include <sampling/LookupTable.hpp>
#include <sampling/table lookup/LookupOscillator.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <filters/VariableLowpassFilter.hpp>
#include <filters/VariableHighpassFilter.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>

using namespace lst;
using std::cout, std::endl;

int main()
{
    // low- and high-pass filtered noise with a sinusoidally modulated cutoff frequency
    /////////////////////////////////////////////////
    const double lowCutoff = 200, highCutoff = 10000;
    const double modulationFrequency = 5;
    /////////////////////////////////////////////////

    const double duration = 5, filterOutputGain = 0.40, masterGain = 1;

    const int sampleRate = 96000, channels = 2, framesPerBuffer = 128;

    WhiteNoise whiteNoise;

    // cutoff frequency LFO
    LookupTable cosineTable (8192, InterpolationStrategy::hermite);
    GenerateWavetable (WaveShape::COSINE, cosineTable);
    const double a = (highCutoff - lowCutoff) / 2.;
    LookupOscillator cosine (a, modulationFrequency, cosineTable);
    Constant offset (lowCutoff + a);
    Add cutoffFrequency (cosine, offset);

    {
        // VariableLowpassFilter
        cout << "\n\tlow-pass-filtered white noise\n" << endl;

        VariableLowpassFilter lowpassedWhiteNoise (cutoffFrequency, filterOutputGain, whiteNoise);

        MonoToStereo stereoUpmix (lowpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }

    {
        // VariableHighpassFilter
        cout << "\n\thigh-pass-filtered white noise\n" << endl;

        VariableHighpassFilter highpassedWhiteNoise (cutoffFrequency, filterOutputGain, whiteNoise);

        MonoToStereo stereoUpmix (highpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }

    return 0;
}
