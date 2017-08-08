
#include "QuadChorus.h"

#include <cassert>
#include <memory>
#include <iostream>

#include "LookupTable.hpp"

using std::cout;
using std::endl;

QuadChorus::QuadChorus(Source & input, double masterGain, double baseDelay, double depth, double frequency, double wetDryMix, size_t wavetableSize, InterpolationStrategy interpolationStrategy)
:chorus(masterGain, input, wavetableSize, interpolationStrategy)
{
    chorus.ReserveMaximumDelayInSeconds(baseDelay + depth);

    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?

    if (!(wetDryMix <= 1 && wetDryMix >= 0)) throw std::invalid_argument("mix parameter is out of acceptable range.");

    const double dryGain = 1. - wetDryMix;
    const double wetGain = wetDryMix / numTaps;

    // dry tap
    // gain, baseDelay(s), depth(s), frequency
    chorus.CreateNewTap(dryGain, 0, 0, 0);
    
    //chorus taps
    const std::vector<WaveShape> waveShapes =
    {
        WaveShape::SINE,
        WaveShape::INVERTED_SINE,
        WaveShape::COSINE,
        WaveShape::INVERTED_COSINE
    };

    for(auto eachWaveShape : waveShapes)
    {
        waveforms.emplace_back(wavetableSize, interpolationStrategy);
        GenerateWavetable(eachWaveShape, waveforms.back());
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, frequency, waveforms.back());
    }

    
    //these are old comments but not a bad idea to apply to custom waveforms (default sine with AddNewTap()). same thing with Chorus::AddNewTapWithWaveform()
}

void QuadChorus::Render(long long time)
{
    outputBuffer = chorus.out();
}

std::vector<double> QuadChorus::out() const
{
    return outputBuffer;
}

void QuadChorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    // good place to set sine table size according to lowestFreq (passed into  ctor) and sampleRate (available here) 
    outputBuffer.resize(framesPerBuffer);
}

std::vector<Source *> QuadChorus::children()
{
    return {&chorus};
}
