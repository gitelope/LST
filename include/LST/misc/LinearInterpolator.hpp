// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_LinearInterpolator_hpp
#define LST_LinearInterpolator_hpp

#include <LST/Source.hpp>

// THIS NEEDS REVISION:

// Every time say a slider changes, it sends
// its value here.
// That becomes the new target value.
// This value may be set multiple times between
// calls to out(), but only the last is retained.

// When out() is called, a linear ramp is
// generated from the last target value to the
// current target value. Then the current target
// value is stored as the last target value and
// will be used as the *beginning* of the next
// ramp.

// The ramp starts at the starting value.
// Its last value is endingValue - increment.
// It's assumed the next starting value will be
// equal to the current ending value at the start
// of the next frame.

namespace lst
{

class LinearInterpolator : public Source
{
public:

    LinearInterpolator (double startingValue, double maximumChangeUnitsPerSecond, double scale);

    void SetTargetValue (double value);

    // Source interface
    void Render (long long time, int samplesRequested) override;
    Buffer const & out() const override;
    void PrepareToPlay (double frameRate, int framesPerBuffer) override;
    std::vector<Source *> const & children() override;
    //

private:

    double scale;
    double nextValue, targetValue;
    double maximumChangeUnitsPerSecond;
    double maximumChangeUnitsPerSample;

    int lastSamplesRequested {0};

    Buffer buffer;

    std::vector<Source *> children_ {};
};

} // namespace lst

#endif
