
#include "VariableQuadChorus.hpp"

#include <cassert>
#include <memory>
#include <iostream>

#include "Source.hpp"
#include "Constant.hpp"
#include "LookupOscillator.hpp"
#include "Add.hpp"
#include "Subtract.hpp"
#include "Multiply.hpp"
#include "MultiTapDelay.hpp"
#include "VariableDelayTap.hpp"
#include "ChorusTap.hpp"
#include "Chorus.hpp"
#include "Sine.hpp"
#include "Cosine.hpp"

using std::cout;
using std::endl;

VariableQuadChorus::VariableQuadChorus(Source & input, Source & baseDelay, Source & depth, Source & frequency, Source & wetDryMix, Source & masterGain, double maxBaseDelay, double maxDepth, double maxRate, size_t wavetableSize, InterpolationStrategy interpolationStrategy, bool antiAliasing)
:piOverTwo(M_PI_2)
,normalizedMix(wetDryMix,piOverTwo)
,dryGain(normalizedMix)
,sine(normalizedMix)
// 1/numTaps leaves the wet signal a bit quiet so I multiply by 2
,multiplier(2./numTaps)
,wetGain(sine, multiplier)
// Construct VariableChorus with (dry) input signal and
// dry gain. We will add taps in the body of this ctor.
,chorus(input, dryGain, masterGain, wavetableSize, interpolationStrategy, antiAliasing)
{
    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?

    // 4 chorus taps
    const std::vector<WaveShape> waveShapes
    {
        WaveShape::SINE,
        WaveShape::INVERTED_SINE,
        WaveShape::COSINE,
        WaveShape::INVERTED_COSINE
    };
    for(auto eachWaveShape : waveShapes)
    {
        // this class needs to own these classes.
        lookupTables.emplace_back(wavetableSize, interpolationStrategy);
        GenerateWavetable(eachWaveShape, lookupTables.back());
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, frequency, lookupTables.back(), maxBaseDelay, maxDepth, maxRate);
    }
}
void VariableQuadChorus::Render( long long time )
{
    outputBuffer = chorus.out();
}
std::vector<double> VariableQuadChorus::out() const
{
    return outputBuffer;
}
void VariableQuadChorus::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    outputBuffer.resize(framesPerBuffer);
}
std::vector<Source *> VariableQuadChorus::children()
{
    return {&chorus};
}
