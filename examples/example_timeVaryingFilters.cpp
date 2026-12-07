// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include "helper_functions.hpp"

#include <LST/GraphManager.hpp>
#include <LST/filters/StateVariableFilter.hpp>
#include <LST/filters/VariableBandpassSecondOrder.hpp>
#include <LST/filters/VariableLowpassFirstOrder.hpp>
#include <LST/io/file/FileRead.hpp>
#include <LST/io/playback/Play.hpp>
#include <LST/math/Add.hpp>
#include <LST/math/Constant.hpp>
#include <LST/math/Exponential.hpp>
#include <LST/math/Multiply.hpp>
#include <LST/math/WhiteNoise.hpp>
#include <LST/multichannel/MonoToStereo.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <LST/sampling/LookupTable.hpp>
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/TabPlay.hpp>

#include <cmath>
#include <chrono>
#include <cstddef>
#include <thread>

using namespace std::chrono_literals;
using namespace lst;

int main()
{
    constexpr int sampleRate = 96000;
    constexpr int channels = 2, framesPerBuffer = 128;

    {
        // same white noise input and cutoff frequency LFO used for the next 3 sections

        const double lowCutoff = 100, highCutoff = 5000;
        const double modulationFrequency = 5;
        const double masterGain = 1;

        // cutoff LFO
        LookupTable wavetable (8192, InterpolationStrategy::hermite);
        GenerateInvertedCosineTable (wavetable, lowCutoff, highCutoff);
        LookupOscillator cutoff (1., modulationFrequency, wavetable);

        WhiteNoise input;

        {
            Print ("VariableLowpassFirstOrder: variable cutoff");

            const int repetitions = 8;
            const double duration = repetitions / modulationFrequency;

            VariableLowpassFirstOrder LPF (input, cutoff);

            MonoToStereo stereoUpmix (LPF);
            GraphManager graphManager (stereoUpmix);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            Play (graphManager, masterGain, duration, channels);
        }
        {
            // steeper rolloff

            Print ("StateVariableFilter lowpass: steeper cutoff");

            const int repetitions = 8;
            const double duration = repetitions / modulationFrequency;

            Constant Q (1. / std::sqrt (2.)); // flat passband like a Butterworth

            StateVariableFilter LPF (StateVariableFilter::Type::LOWPASS, input, cutoff, Q);

            MonoToStereo stereoUpmix (LPF);
            GraphManager graphManager (stereoUpmix);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            Play (graphManager, masterGain, duration, channels);
        }
        {
            // Q ramps up twice

            Print ("StateVariableFilter lowpass: variable cutoff and Q, example 1");

            const int repetitions = 16;
            const double duration = repetitions / modulationFrequency;

            LookupTable Q_table (128, InterpolationStrategy::linear);
            GenerateRampTable (Q_table, 1. / std::sqrt (2.), 5.); // won't quite make it to 5 but will get close with 128 points
            const double Q_ramp_frequency = 2./duration;
            LookupOscillator Q (1., Q_ramp_frequency, Q_table);

            StateVariableFilter LPF (StateVariableFilter::Type::LOWPASS, input, cutoff, Q);

            MonoToStereo stereoUpmix (LPF);
            GraphManager graphManager (stereoUpmix);

            graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
            Play (graphManager, masterGain, duration, channels);
        }
    }
    {
        Print ("StateVariableFilter lowpass: variable cutoff and Q, example 2");

        const double lowCutoff = 100, highCutoff = 5000;
        const int repetitions = 4;

        const double masterGain = 1.0;

        const auto interpolation {InterpolationStrategy::hermite};

        const auto file {soundFilePath ("rickets_75_mono.wav")};
        auto sample = readMono (file, interpolation);
        const int loopSampleRate = static_cast<int> (sample.sampleRate());
        const double duration = repetitions * sample.size() / loopSampleRate;
        const double modulationFrequency = 1./duration;
        TabPlay input (sample, true);

        // cutoff LFO
        LookupTable wavetable (8192, interpolation);
        GenerateInvertedCosineTable (wavetable, lowCutoff, highCutoff);
        LookupOscillator cutoff (1., modulationFrequency, wavetable);

        const double Q_start = 1. / std::sqrt (2.);
        const double Q_end = 7.;

        LookupTable Q_table ({Q_start, Q_end}, InterpolationStrategy::linear); // Q_start -> Q_end -> Q_start (almost)
        LookupOscillator Q (1., 1./duration, Q_table);

        StateVariableFilter lowpassedWhiteNoise (StateVariableFilter::Type::LOWPASS, input, cutoff, Q);

        MonoToStereo stereoUpmix (lowpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (loopSampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }
    {
        Print ("VariableBandpassSecondOrder");

        constexpr double center_start = 100;
        constexpr double center_end = 12000;

        constexpr double bandWidthInOctaves = 0.1;

        const double duration = 15.;
        double modulationFrequency = 1. / duration;

        const double masterGain = 2.0;

        WhiteNoise input;

        // normalized center frequency LFO [0, 1]
        LookupTable triangleTable ({0., 1.0}, InterpolationStrategy::linear); // range is [0,1], not [-1,1]. Will go up and then down, almost back to 0.
        LookupOscillator triangleLFO (1., modulationFrequency, triangleTable);

        Exponential r (center_end / center_start, triangleLFO); // oscillates between 1 and center_end/center_start as LFO oscillates between 0 and 1

        // bandwidth is one octave:
        Constant low_start  (center_start / std::sqrt (std::pow (2., bandWidthInOctaves)));
        Constant high_start (center_start * std::sqrt (std::pow (2., bandWidthInOctaves)));

        Multiply lowCutoff  (low_start,  r);
        Multiply highCutoff (high_start, r);
        VariableBandpassSecondOrder BPF (input, lowCutoff, highCutoff);

        MonoToStereo stereoUpmix (BPF);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }
    {
        Print ("StateVariableFilter bandpass: ramping center, oscillating Q");

        std::this_thread::sleep_for (1000ms);

        constexpr double center_start = 200;
        constexpr double center_end = 4000;

        constexpr int pulses = 5;
        constexpr double Q_frequency = 4;

        const double lowQ = 1. / std::sqrt (2.);
        constexpr double highQ = 10.;

        const double duration = pulses / Q_frequency;

        constexpr double masterGain = 0.5;

        WhiteNoise input;

        // will only go halfway, so up from 0 to 1, but not down:
        const double f = 1. / (2.*duration);
        LookupTable triangleTable ({0., 1.0}, InterpolationStrategy::linear); // range is [0,1], not [-1,1].
        LookupOscillator triangleLFO (1., f, triangleTable);

        Exponential r (center_end / center_start, triangleLFO); // oscillates between 1 and center_end/center_start as LFO oscillates between 0 and 1

        Constant start (center_start);
        Multiply center (start, r);

        // Q
        const double midQ = (lowQ + highQ) / 2.;
        LookupTable Qtable ({lowQ, midQ, highQ, midQ}, InterpolationStrategy::linear);
        LookupOscillator Q (1., Q_frequency, Qtable);

        StateVariableFilter BPF (StateVariableFilter::Type::BANDPASS, input, center, Q);

        MonoToStereo stereoUpmix (BPF);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);
        Play (graphManager, masterGain, duration, channels);
    }
    return 0;
}
