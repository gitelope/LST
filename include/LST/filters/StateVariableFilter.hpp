// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_StateVariableFilter_hpp
#define LST_StateVariableFilter_hpp

#include <LST/Buffer.hpp>
#include <LST/Source.hpp>

namespace lst
{

/// A second-order state-variable filter that can function as a lowpass, highpass, bandpass, notch, peaking, or allpass filter.

class StateVariableFilter : public Source
{

public:

    enum class Type {LOWPASS, HIGHPASS, BANDPASS, PEAK, NOTCH, ALLPASS};
    StateVariableFilter (Type type, Source & input, Source & cutoff, Source & Q);

    //Source
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double sampleRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    // end Source

private:

    Type type;
    Source & input;
    Source & cutoff;
    Source & Q;

    double fs {0}; // sample rate

    double A {0};
    double B {0};

    Buffer output;

    std::vector<Source *> children_ {&input, &cutoff, &Q};
};

} // end namespace lst

#endif
