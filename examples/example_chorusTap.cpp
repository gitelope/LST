
#include <iostream>
#include <memory>
#include <vector>

#include "Source.hpp"
#include "MonoToStereo.hpp"
#include "AudioPlayer.hpp"
#include "LookupTable.hpp"
#include "WhiteNoise.hpp"
#include "MultiTapDelay.hpp"
#include "LowpassFilter.hpp
#include "ChorusTap.hpp"
#include "VariableChorusTap.hpp"
#include "GraphManager.hpp"

int main()
{
    const size_t wavetableSize = 16384;
    const double sampleRate = 48000;
    const size_t framesPerBuffer = 128;
    const unsigned int channels = 2;
    const InterpolationStrategy interpolation = InterpolationStrategy::hermite;

    const double masterGain = 1;
    
    const double baseDelay = 0.05; //seconds
    const double depth = baseDelay / 2.; //seconds
    
    // input is lowpassed white noise
    const double cutoffFrequency = 2000;
    const double filterOutputGain = 0.9;

    WhiteNoise whiteNoise;
    LowpassFilter lowpassedWhiteNoise(cutoffFrequency,filterOutputGain,whiteNoise);
    
    MultiTapDelay multiTapDelay(lowpassedWhiteNoise, interpolation);
    multiTapDelay.ReserveMaximumDelayInSeconds(baseDelay + depth);

    {
        std::cout << "\n\tChorusTap class\n" << std::endl;

        const double duration = 10;
        const double modulationFrequency = 5; //Hz

        LookupTable sine(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::SINE,sine);

        ChorusTap chorusTap(baseDelay, depth, modulationFrequency, sine, multiTapDelay);

        MonoToStereo monoToStereo(chorusTap);

        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);

        AudioPlayer audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    {
        std::cout << "\n\tVariableChorusTap class\n" << std::endl;

        const double duration = 20;
        const double modulatorRate = 1./duration;
        const double modFreqMin = 5;  // Hz
        const double modFreqMax = 12; // Hz
        
        Constant constantBaseDelay(baseDelay); //seconds
        Constant constantDepth(depth);

        LookupTable invertedCosine(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::INVERTED_COSINE,invertedCosine);

        LookupOscillator modulator((modFreqMax-modFreqMin)/2.,modulatorRate,invertedCosine);
    
        Constant offset((modFreqMax-modFreqMin)/2.+modFreqMin);

        // time-varying
        Add modulationFrequencySource(offset,modulator);
        
        LookupTable sine(wavetableSize, interpolation);
        GenerateWavetable(WaveShape::SINE,sine);

        VariableChorusTap variableChorusTap(constantBaseDelay, constantDepth, modulationFrequencySource, sine, multiTapDelay);

        MonoToStereo monoToStereo(variableChorusTap);
        GraphManager graphManager(monoToStereo);
        graphManager.PrepareToPlay(sampleRate,framesPerBuffer);
        AudioPlayer audio;
        audio.Play( graphManager, masterGain, duration, channels, sampleRate, framesPerBuffer );
    }

    return 0;
}