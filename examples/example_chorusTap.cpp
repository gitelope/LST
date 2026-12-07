// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/delay/ChorusTap.hpp>
#include <LST/delay/RingBuffer.hpp>
#include <LST/delay/VariableChorusTap.hpp>
#include <LST/filters/Butterworth/ButterworthLowpass.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/Constant.hpp>
#include <LST/math/WhiteNoise.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>

using namespace lst;

int main()
{
    const int wavetableSize = 16384;
    const double sampleRate = 48000;
    const int framesPerBuffer = 128;
    const int channels = 2;
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;

    const double masterGain = 0.5;

    const double baseDelay = 0.05; //seconds
    const double depth = baseDelay / 2.; //seconds

    // input is lowpassed white noise
    const double cutoffFrequency = 2000;
    const int order = 2;

    WhiteNoise whiteNoise;
    ButterworthLowpass lowpassedWhiteNoise (whiteNoise, order, cutoffFrequency);

    RingBuffer ringBuffer (lowpassedWhiteNoise, interpolation);
    ringBuffer.ReserveMaximumDelayInSeconds (baseDelay + depth);

    {
        Print ("ChorusTap");

        constexpr double modulationFrequency = 5; //Hz
        constexpr int repetitions = 32;
        const double duration = repetitions / modulationFrequency;

        LookupTable sine (wavetableSize, interpolation);
        GenerateWavetable (WaveShape::SINE,sine);

        ChorusTap chorusTap (baseDelay, depth, modulationFrequency, sine, ringBuffer);
        MonoToStereo stereoUpmix (chorusTap);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }
    {
        Print ("VariableChorusTap");

        const double duration = 20;
        const double modulatorRate = 1./duration;
        const double modFreqMin = 5;  // Hz
        const double modFreqMax = 12; // Hz

        Constant constantBaseDelay (baseDelay); //seconds
        Constant constantDepth (depth);

        LookupTable invertedCosine (wavetableSize, interpolation);
        GenerateInvertedCosineTable (invertedCosine, modFreqMin, modFreqMax);
        LookupOscillator modulationRate (1., modulatorRate, invertedCosine);

        LookupTable waveform (wavetableSize, interpolation);
        GenerateWavetable (WaveShape::SINE, waveform);

        VariableChorusTap variableChorusTap (constantBaseDelay, constantDepth, modulationRate, waveform, ringBuffer);
        MonoToStereo stereoUpmix (variableChorusTap);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }

    return 0;
}
