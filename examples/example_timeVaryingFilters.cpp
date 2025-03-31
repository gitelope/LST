
#include <iostream>
#include <cstddef>
#include <math/WhiteNoise.hpp>
#include <sampling/LookupTable.hpp>
#include <io/FileRead.hpp>
#include <sampling/table_lookup/LookupOscillator.hpp>
#include <sampling/table_lookup/TabPlay.hpp>
#include <math/Constant.hpp>
#include <math/Add.hpp>
#include <math/Exponential.hpp>
#include <math/Multiply.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <io/AudioPlayer.hpp>
#include <GraphManager.hpp>
#include "helper_functions.hpp"

#include <filters/VariableLowpassFirstOrder.hpp>
#include <filters/VariableBandpassSecondOrder.hpp>
#include <filters/StateVariableFilter.hpp>

using namespace lst;

int main()
{
    constexpr int sampleRate = 96000;
    constexpr int channels = 2, framesPerBuffer = 128;

    {
        Print ("VariableLowpassFirstOrder: variable cutoff");

        const double lowCutoff = 100, highCutoff = 5000;
        const double modulationFrequency = 5;
        const int repetitions = 8;
        const double masterGain = 1;

        const double duration = repetitions / modulationFrequency;

        WhiteNoise whiteNoise;

        // cutoff frequency LFO
        LookupTable LFO_table (8192, InterpolationStrategy::hermite);
        GenerateWavetable (WaveShape::INVERTED_COSINE, LFO_table);
        const double a = (highCutoff - lowCutoff) / 2.;
        LookupOscillator LFO (a, modulationFrequency, LFO_table);
        Constant offset (lowCutoff + a);
        Add cutoff (LFO, offset);

        VariableLowpassFirstOrder LPF (whiteNoise, cutoff);

        MonoToStereo stereoUpmix (LPF);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    {
        // steeper rolloff

        Print ("StateVariableFilter lowpass: steeper cutoff");

        const double lowCutoff = 100, highCutoff = 5000;
        const double modulationFrequency = 5;
        const int repetitions = 8;
        const double masterGain = 1;

        const double duration = repetitions / modulationFrequency;

        WhiteNoise input;

        // cutoff frequency LFO
        LookupTable LFO_table (8192, InterpolationStrategy::hermite);
        GenerateWavetable (WaveShape::INVERTED_COSINE, LFO_table);
        const double a = (highCutoff - lowCutoff) / 2.;
        LookupOscillator LFO (a, modulationFrequency, LFO_table);
        Constant offset (lowCutoff + a);
        Add cutoff (LFO, offset);

        Constant Q (1./sqrt(2.)); // flat passband like a Butterworth

        StateVariableFilter LPF (StateVariableFilter::Type::LOWPASS, input, cutoff, Q);

        MonoToStereo stereoUpmix (LPF);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    {
        // Q ramps up twice

        Print ("StateVariableFilter lowpass: variable cutoff and Q, example 1");

        const double lowCutoff = 100, highCutoff = 5000;
        const double modulationFrequency = 5;
        const int repetitions = 16;
        const double masterGain = 1;

        const double duration = repetitions / modulationFrequency;

        WhiteNoise input;

        // cutoff frequency LFO
        LookupTable LFO_table (8192, InterpolationStrategy::hermite);
        GenerateWavetable (WaveShape::INVERTED_COSINE, LFO_table);
        const double a = (highCutoff - lowCutoff) / 2.;
        LookupOscillator LFO (a, modulationFrequency, LFO_table);
        Constant offset (lowCutoff + a);
        Add cutoff (LFO, offset);

        LookupTable Q_table (128, InterpolationStrategy::linear);
        GenerateRampTable (Q_table, 1./sqrt(2.), 5.); // won't quite make it to 5 but will get close with 128 points
        const double Q_ramp_frequency = 2./duration;
        LookupOscillator Q (1., Q_ramp_frequency, Q_table);

        StateVariableFilter LPF (StateVariableFilter::Type::LOWPASS, input, cutoff, Q);

        MonoToStereo stereoUpmix (LPF);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    {
        Print ("StateVariableFilter lowpass: variable cutoff and Q, example 2");

        const double lowCutoff = 100, highCutoff = 5000;
        const int repetitions = 4;

        const double masterGain = 1.0;

        std::string soundFile("../soundFiles/rickets_75_mono.wav");
        auto sample = readFromDisk (soundFile, InterpolationStrategy::hermite);
        const int sampleRate = static_cast<int> (sample.sampleRate());
        const double duration = repetitions * sample.size() / sampleRate;
        const double modulationFrequency = 1./duration;
        TabPlay input (sample, true);

        // cutoff frequency LFO
        LookupTable LFO_table (8192, InterpolationStrategy::hermite);
        GenerateWavetable (WaveShape::COSINE, LFO_table);
        const double a = (highCutoff - lowCutoff) / 2.;
        LookupOscillator LFO (a, modulationFrequency, LFO_table);
        Constant offset (lowCutoff + a);
        Add cutoffFrequency (LFO, offset);

        const double Q_start = 1./sqrt(2.);
        const double Q_end = 7.;

        LookupTable Q_table ({Q_start, Q_end}, InterpolationStrategy::linear); // Q_start -> Q_end -> Q_start (almost)
        LookupOscillator Q (1., 1./duration, Q_table);

        StateVariableFilter lowpassedWhiteNoise (StateVariableFilter::Type::LOWPASS, input, cutoffFrequency, Q);

        MonoToStereo stereoUpmix (lowpassedWhiteNoise);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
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
        LookupTable triangleTable ({0., 0.5, 1.0, 0.5}, InterpolationStrategy::linear); // range is [0,1], not [-1,1]
        LookupOscillator triangleLFO (1., modulationFrequency, triangleTable);

        Exponential r {center_end / center_start, triangleLFO}; // oscillates between 1 and center_end/center_start as LFO oscillates between 0 and 1

        // bandwidth is one octave:
        Constant low_start  {center_start / sqrt(pow(2., bandWidthInOctaves))};
        Constant high_start {center_start * sqrt(pow(2., bandWidthInOctaves))};

        Multiply lowCutoff  (low_start,  r);
        Multiply highCutoff (high_start, r);
        VariableBandpassSecondOrder BPF (input, lowCutoff, highCutoff);

        MonoToStereo stereoUpmix (BPF);
        GraphManager graphManager (stereoUpmix);
        graphManager.PrepareToPlay (sampleRate, framesPerBuffer);

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    {
        Print ("StateVariableFilter bandpass: ramping center, oscillating Q");

        constexpr double center_start = 200;
        constexpr double center_end = 4000;

        constexpr int pulses = 5;
        constexpr double Q_frequency = 4;

        const double lowQ = 1./sqrt(2.);
        const double highQ = 10.;

        const double duration = pulses / Q_frequency;

        const double masterGain = 0.5;

        WhiteNoise input;

        // will only go halfway, so up, but not down:
        const double f = 1. / (2.*duration);
        LookupTable triangleTable ({0., 0.5, 1.0, 0.5}, InterpolationStrategy::linear); // range is [0,1], not [-1,1]
        LookupOscillator triangleLFO (1., f, triangleTable);

        Exponential r {center_end / center_start, triangleLFO}; // oscillates between 1 and center_end/center_start as LFO oscillates between 0 and 1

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

        AudioPlayer audio (channels, sampleRate, framesPerBuffer);
        audio.Play (graphManager, masterGain, duration);
    }
    return 0;
}
