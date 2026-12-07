// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableBandpassSecondOrder_hpp
#define LST_VariableBandpassSecondOrder_hpp

#include <LST/Buffer.hpp>
#include <LST/Source.hpp>

/// A second-order Butterworth bandpass filter derived from
/// a continuous-time model using the bilinear transform.

// Wasn't designed to have a time-varying cutoff but behaves fairly well anyway.

namespace lst
{

class VariableBandpassSecondOrder : public Source
{

public:

    VariableBandpassSecondOrder (Source & input, Source & lowCutoff, Source & highCutoff);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & input;

    Source & lowCutoff;
    Source & highCutoff;

    double fs {0}; // sample rate

    // filter state
    double d1 {0};
    double d2 {0};

    Buffer output;

    std::vector<Source *> children_ {&input, &lowCutoff, &highCutoff};
};

} // end namespace lst

#endif
