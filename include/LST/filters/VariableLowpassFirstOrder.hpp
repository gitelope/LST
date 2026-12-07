// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_VariableLowpassFirstOrder_hpp
#define LST_VariableLowpassFirstOrder_hpp

#include <LST/Buffer.hpp>
#include <LST/Source.hpp>

/// A first-order Butterworth lowpass filter derived from a continuous-time
/// model using the bilinear transform.

// Wasn't designed to have a time-varying cutoff but behaves fairly well anyway.

// For a second-order lowpass with variable cutoff (and Q also) try StateVariableFilter.

namespace lst
{

class VariableLowpassFirstOrder : public Source
{

public:

    VariableLowpassFirstOrder (Source & input, Source & cutoff);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Source & input;
    Source & cutoff;

    double fs {0}; // sample rate

    double d {0};

    Buffer output;

    std::vector<Source *> children_ {&input, &cutoff};
};

} // end namespace lst

#endif
