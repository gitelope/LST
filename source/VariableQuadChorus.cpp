
#include "VariableQuadChorus.h"

#include <cassert>
#include <memory>
#include <iostream>

#include "Source.hpp"
#include "Constant.h"
#include "LookupOscillator.h"
#include "Add.h"
#include "Subtract.h"
#include "Multiply.h"
#include "MultiTapDelay.h"
#include "VariableDelayTap.h"
#include "ChorusTap.h"
#include "Chorus.h"
#include "Sine.hpp"
#include "Cosine.hpp"

using std::cout;
using std::endl;

VariableQuadChorus::VariableQuadChorus(Source & input, Source & baseDelay, Source & depth, Source & frequency, Source & wetDryMix, Source & masterGain, size_t wavetableSize)
:
piOverTwo(M_PI_2),
dryGain(&normalizedMix),

sine(&normalizedMix),
// 1/numTaps leaves the wet signal a bit quiet so I multiply by 2
multiplier(2./numTaps),
wetGain(&sine, &multiplier),

// Construct VariableChorus with (dry) input signal and
// dry gain. We will add taps in the body of this ctor.
chorus(input, dryGain, masterGain, wavetableSize)
{
    //why not make delay time be exactly double the
    //depth so that i never set delay time,
    //instead it is automatically set according to the depth?

    SetWetDryMix(wetDryMix);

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
        lookupTables.emplace_back(wavetableSize);
        GenerateWavetable(eachWaveShape, lookupTables.back());
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, frequency, lookupTables.back());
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
/*
void VariableQuadChorus::SetMasterGain(Source & gain)
{
    chorus.SetMasterGain(gain);
}
 */
void VariableQuadChorus::SetWetDryMix(Source & mix)
{
    // constant-power crossfade:
    normalizedMix = Multiply(&mix,&piOverTwo);

}
/*
void VariableQuadChorus::SetDepth(Source & depth)
{
    for(int n = 0; n < numTaps; n++)
    {
        chorus.SetTapDepth(n, depth);
    }
}
void VariableQuadChorus::SetRate(Source & frequency)
{
    for(int n = 0; n < numTaps; n++)
    {
        chorus.SetTapFrequency(n, frequency);
    }
}
void VariableQuadChorus::SetBaseDelay(Source & delay)
{
    for(int n = 0; n < numTaps; n++)
    {
        chorus.SetTapDelay(n, delay);
    }
}
 */
void VariableQuadChorus::ReserveMaximumDelayInSeconds(double seconds)
{
    chorus.ReserveMaximumDelayInSeconds(seconds);
}
/*
void VariableQuadChorus::Set(Source & masterGain, Source & baseDelay, Source & depth, Source & frequency, Source & wetDryMix)
{
    SetMasterGain(masterGain);
    SetBaseDelay(baseDelay);
    SetDepth(depth);
    SetRate(frequency);
    SetWetDryMix(wetDryMix);
}
 */

//void VariableQuadChorus::ResetHistory()
//{
//    currentTimeInSamples = -1;
//}
