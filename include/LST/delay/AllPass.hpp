// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_AllPass_hpp
#define LST_AllPass_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>

/// An All-pass filter from
// "Colorless" Artificial Reverberation
// Schroeder and Logan, 1961

// From figure 2, we can derive this system of
// difference equations:

// y[n] = -g x[n] + (1-g^2) a[n-d]
// a[n] =    x[n] +       g a[n-d]
// where a[n] is the nth sample coming from
// the add that is part of the feedback loop
// (comb filter), g is the feedback gain,
// and d is the delay in samples.

// We can solve for y[n] in terms of y and x only:

// y[n] = -g x[n] + x[n-d] + g y[n-d]

namespace lst
{

class AllPass : public Source
{
public:

    AllPass(double delayTime, double feedbackGain, Source & inputSignal, InterpolationStrategy);

    void ResetHistory();

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    double delayTime, feedbackGain;
    double tapLengthInSamples {0};
    Source & inputSignal;
    std::vector<Source *> children_ {&inputSignal};

    LookupTable outputHistory;
    int writeLocation {0};

    InterpolationStrategy interpolationStrategy;

    Buffer output;
};

} // namespace lst

#endif
