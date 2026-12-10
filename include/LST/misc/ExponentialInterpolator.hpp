// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_ExponentialInterpolator_hpp
#define LST_ExponentialInterpolator_hpp

#include <LST/Source.hpp>

namespace lst
{

/// Smooths a positive control value, such as a frequency or a gain, into a
/// signal that moves toward its target by a limited ratio per sample, so it
/// changes evenly on a logarithmic scale.
///
/// Each sample, the output is multiplied or divided by at most
/// maximumPerSampleRatio, which must be greater than 1, and lands on the
/// target once it is within that ratio. A ramp carries on across blocks and
/// can end partway through one. Once at the target, the output holds it.
///
/// SetTargetValue sets a new target, which takes effect at the next render. If
/// it is called several times between renders, only the last value counts. It
/// isn't thread-safe: call it from the thread that renders the graph.
///
/// scale multiplies the starting value and every target, but not the ratio.
/// After scaling, every value must be greater than 0: the output can never
/// reach or leave 0, and it doesn't ramp between negative values. To fade a
/// gain to silence, use a small floor such as 0.00001 (-100 dB), or a
/// LinearInterpolator.
class ExponentialInterpolator : public Source
{
public:

    ExponentialInterpolator (double startingValue, double maximumPerSampleRatio, double scale);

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
    double maximumPerSampleRatio;

    int lastSamplesRequested {0};

    Buffer buffer;

    std::vector<Source *> children_ {};
};

} // namespace lst

#endif
