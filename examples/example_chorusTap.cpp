
#include <iostream>
#include <vector>
#include <sampling/LookupTable.hpp>
#include <math/WhiteNoise.hpp>
#include <delay/MultiTapDelay.hpp>
#include <filters/LowpassFilter.hpp>
#include <delay/ChorusTap.hpp>
#include <delay/VariableChorusTap.hpp>
#include <multichannel/MonoToStereo.hpp>
#include <GraphManager.hpp>
#include <io/AudioPlayer.hpp>

int main()
{
    const size_t wavetableSize = 16384;
    const double sampleRate = 48000;
    const size_t framesPerBuffer = 128;
    const unsigned int channels = 2;
    const lst::InterpolationStrategy interpolation = lst::InterpolationStrategy::hermite;

    const double masterGain = 1;
    
    const double baseDelay = 0.05; //seconds
    const double depth = baseDelay / 2.; //seconds
    
    // input is lowpassed white noise
    const double cutoffFrequency = 2000;
    const double filterOutputGain = 0.9;

    lst::WhiteNoise whiteNoise;
    lst::LowpassFilter lowpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);
    
    lst::MultiTapDelay multiTapDelay(lowpassedWhiteNoise, interpolation);
    multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay + depth);

    {
        std::cout << "\n\tChorusTap class\n" << std::endl;

        const double duration = 10;
        const double modulationFrequency = 5; //Hz

        lst::LookupTable sine(wavetableSize, interpolation);
        GenerateWavetable(lst::WaveShape::SINE,sine);

        lst::ChorusTap chorusTap(baseDelay, depth, modulationFrequency, sine, multiTapDelay);
        lst::MonoToStereo stereoUpmix(chorusTap);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    {
        std::cout << "\n\tVariableChorusTap class\n" << std::endl;

        const double duration = 20;
        const double modulatorRate = 1./duration;
        const double modFreqMin = 5;  // Hz
        const double modFreqMax = 12; // Hz
        
        lst::Constant constantBaseDelay(baseDelay); //seconds
        lst::Constant constantDepth(depth);

        lst::LookupTable invertedCosine(wavetableSize, interpolation);
        GenerateWavetable(lst::WaveShape::INVERTED_COSINE,invertedCosine);

        lst::LookupOscillator modulator((modFreqMax-modFreqMin)/2.,modulatorRate,invertedCosine);
    
        lst::Constant offset((modFreqMax-modFreqMin)/2.+modFreqMin);

        // time-varying
        lst::Add modulationFrequencySource(offset,modulator);
        
        lst::LookupTable sine(wavetableSize, interpolation);
        GenerateWavetable(lst::WaveShape::SINE,sine);

        lst::VariableChorusTap variableChorusTap(constantBaseDelay, constantDepth, modulationFrequencySource, sine, multiTapDelay);
        lst::MonoToStereo stereoUpmix(variableChorusTap);
        lst::GraphManager graphManager(stereoUpmix);

        graphManager.PrepareToPlay(sampleRate, framesPerBuffer);
        lst::AudioPlayer audio(channels, sampleRate, framesPerBuffer);
        audio.Play(graphManager, masterGain, duration);
    }

    return 0;
}
