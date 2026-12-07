// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_CombFilter_hpp
#define LST_CombFilter_hpp

#include <LST/Source.hpp>
#include <LST/sampling/LookupTable.hpp>

/// A feedback comb filter

// from "Colorless" Artificial Reverberation
// Schroeder and Logan, 1961

// y[n] = x[n] + g * y[n-d]

namespace lst
{

class CombFilter : public Source
{
public:

    CombFilter (double delayTime, double feedbackGain, Source & inputSignal, InterpolationStrategy);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    void ResetHistory();

    double delayTime;
    double delayInSamples {0};
    double feedbackGain;
    Source & inputSignal;
    std::vector<Source *> children_ {&inputSignal};
    LookupTable outputHistory;
    int writeLocation {0}; //location of write head in samples

    Buffer output;
};

} // namespace lst

#endif
