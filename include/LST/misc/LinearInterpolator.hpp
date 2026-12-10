// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#ifndef LST_LinearInterpolator_hpp
#define LST_LinearInterpolator_hpp

#include <LST/Source.hpp>

namespace lst
{

/// Smooths a control value, such as a GUI knob's, into a signal that moves
/// toward its target at a limited rate.
///
/// Each sample, the output moves toward the target by at most
/// maximumChangeUnitsPerSecond / sample rate, and lands on the target once it
/// is closer than that. A ramp carries on across blocks and can end partway
/// through one. Once at the target, the output holds it.
///
/// SetTargetValue sets a new target, which takes effect at the next render. If
/// it is called several times between renders, only the last value counts. It
/// isn't thread-safe: call it from the thread that renders the graph.
///
/// scale multiplies the starting value, the rate and every target, so values
/// can be passed in one unit (a knob's 0 to 1, say) and come out in another.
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
