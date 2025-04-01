
#include <iostream>
#include <vector>
#include <sampling/LookupTable.hpp>
#include <math/WhiteNoise.hpp>
#include <delay/RingBuffer.hpp>
#include <filters/Butterworth/ButterworthLowpass.hpp>
#include <delay/ChorusTap.hpp>
#include <delay/VariableChorusTap.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>
#include "helper_functions.hpp"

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

    RingBuffer ringBuffer(lowpassedWhiteNoise, interpolation);
    ringBuffer.ReserveMaximumDelayInSeconds(baseDelay + depth);

    {
        Print ("ChorusTap");

        constexpr double modulationFrequency = 5; //Hz
        constexpr int repetitions = 32;
        const double duration = repetitions / modulationFrequency;

        LookupTable sine(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::SINE,sine);

        ChorusTap chorusTap(baseDelay, depth, modulationFrequency, sine, ringBuffer);
        MonoToStereo stereoUpmix(chorusTap);
        GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }
    {
        Print ("VariableChorusTap");

        const double duration = 20;
        const double modulatorRate = 1./duration;
        const double modFreqMin = 5;  // Hz
        const double modFreqMax = 12; // Hz

        Constant constantBaseDelay(baseDelay); //seconds
        Constant constantDepth(depth);

        LookupTable invertedCosine (wavetableSize, interpolation);
        GenerateInvertedCosineTable (invertedCosine, modFreqMin, modFreqMax);
        LookupOscillator modulationRate (1., modulatorRate, invertedCosine);

        LookupTable waveform (wavetableSize, interpolation);
        GenerateWavetable (WaveShape::SINE, waveform);

        VariableChorusTap variableChorusTap (constantBaseDelay, constantDepth, modulationRate, waveform, ringBuffer);
        MonoToStereo stereoUpmix (variableChorusTap);
        GraphManager graphManager (stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
