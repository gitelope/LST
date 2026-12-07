// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/VariableQuadChorus.hpp>
#include <LST/math/constants.hpp>
#include <LST/sampling/GenerateTable.hpp>
#include <cassert>

namespace lst
{

VariableQuadChorus::VariableQuadChorus (Source & input, Source & baseDelay, Source & depth,
                                        Source & frequency, Source & wetDryMix, Source & masterGain,
                                        double maxBaseDelay, double maxDepth, double maxRate,
                                        int wavetableSize, InterpolationStrategy wavetableInterpolation,
                                        InterpolationStrategy inputHistoryInterpolation, bool antiAliasing)
:normalizedMix (pi / 2., wetDryMix)
,dryGain (normalizedMix)
,sine (normalizedMix)
// 1/numTaps leaves the wet signal a bit quiet so I multiply by 2
,wetGain (2./numTaps, sine)
// Construct VariableChorus with (dry) input signal and
// dry gain. We will add taps in the body of this ctor.
,chorus(input, dryGain, masterGain, wavetableSize, wavetableInterpolation /*sets default sine table interp*/, inputHistoryInterpolation, antiAliasing)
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
        lookupTables.emplace_back(wavetableSize, wavetableInterpolation);
        GenerateWavetable(eachWaveShape, lookupTables.back());
        chorus.CreateNewTapWithWaveform(wetGain, baseDelay, depth, frequency, lookupTables.back(), maxBaseDelay, maxDepth, maxRate);
    }
}

void VariableQuadChorus::Render (long long /*time*/, int /*samplesRequested*/)
{}

Buffer const & VariableQuadChorus::out() const
{
    return chorus.out();
}

void VariableQuadChorus::PrepareToPlay (double /*sampleRate*/, int /*framesPerBuffer*/)
{}

std::vector<Source *> const & VariableQuadChorus::children()
{
    return children_;
}

void VariableQuadChorus::SetAntialiasingFilterParameters (double bandedge_attenuation_dB,
                                                          double stopband_attenuation_dB,
                                                          double minimum_f_edge_over_f_stop)
{
    chorus.SetAntialiasingFilterParameters (bandedge_attenuation_dB,
                                            stopband_attenuation_dB,
                                            minimum_f_edge_over_f_stop);
}

} // namespace lst
