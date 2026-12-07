// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableQuadChorus_hpp
#define LST_VariableQuadChorus_hpp

#include <LST/delay/VariableChorus.hpp>
#include <LST/math/Cosine.hpp>
#include <LST/math/Gain.hpp>
#include <LST/math/Sine.hpp>
#include <list>

namespace lst
{

class VariableQuadChorus : public Source
{
public:

    VariableQuadChorus (Source & input,
                        Source & baseDelay,
                        Source & depth,
                        Source & frequency,
                        Source & wetDryMix,
                        Source & masterGain,
                        double maxBaseDelay,
                        double maxDepth,
                        double maxRate,
                        int wavetableSize,
                        InterpolationStrategy wavetableInterpolation,
                        InterpolationStrategy inputHistoryInterpolation,
                        bool antiAliasing);

    // call before PrepareToPlay() to replace default values
    void SetAntialiasingFilterParameters (double bandedge_attenuation_dB,
                                          double stopband_attenuation_dB,
                                          /* controls transition bandwidth, which will likely end up narrower */
                                          double minimum_f_edge_over_f_stop);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    const int numTaps = 4; //this is quad chorus

    std::list<LookupTable> lookupTables;

    Gain normalizedMix;
    Cosine dryGain;

    Sine sine;
    Gain wetGain;

    VariableChorus chorus; // the only child of this class
    std::vector<Source *> children_ {&chorus};
};

}

#endif
