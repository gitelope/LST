
#include "QuadChorus.hpp"
#include <cassert>

namespace lst
{

QuadChorus::QuadChorus (Source & input, double masterGain, double baseDelay, double depth, double frequency, double wetDryMix, int wavetableSize, InterpolationStrategy interpolationStrategy)
:chorus (input, /* dryGain, linear crossfade */ (1-wetDryMix) * masterGain, wavetableSize, interpolationStrategy)
{
    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?

    if (!(wetDryMix <= 1 && wetDryMix >= 0)) throw std::invalid_argument("mix parameter is out of acceptable range.");

    // chorus taps
    const std::vector<WaveShape> waveShapes
    {
        WaveShape::SINE,
        WaveShape::INVERTED_SINE,
        WaveShape::COSINE,
        WaveShape::INVERTED_COSINE
    };

    // constant-power crossfade
    //const double dryGain = cos(wetDryMix * M_PI/2.);
    //const double tapGain = sin(wetDryMix * M_PI/2.) / waveShapes.size();

    // linear crossfade
    const double tapGain = masterGain * wetDryMix / static_cast<double>(waveShapes.size());

    // chorus taps
    // gain, baseDelay(s), depth(s), frequency
    for(auto eachWaveShape : waveShapes)
    {
        waveforms.emplace_back(wavetableSize, interpolationStrategy);
        GenerateWavetable(eachWaveShape, waveforms.back());
        chorus.CreateNewTapWithWaveform(tapGain, baseDelay, depth, frequency, waveforms.back());
    }
}

void QuadChorus::Render (long long /*time*/, int /*samplesRequested*/)
{
    outputBuffer = chorus.out();
}

Buffer const & QuadChorus::out() const
{
    return outputBuffer;
}

void QuadChorus::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    // good place to set sine table size according to lowestFreq (passed into  ctor) and sampleRate (available here) 
    outputBuffer.resize(framesPerBuffer);
}

std::vector<Source *> QuadChorus::children()
{
    return {&chorus};
}

}
