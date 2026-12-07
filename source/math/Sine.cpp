// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Sine.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

Sine::Sine (Source & input_)
:input (input_)
{}

// Source interface
void Sine::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    Buffer const & inputSignal = input.out();

    for (int i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = std::sin (inputSignal[i]);
    }
}
Buffer const & Sine::out() const
{
    return buffer;
}
void Sine::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}
std::vector<Source *> const & Sine::children()
{
    return children_;
}
// end Source

} // namespace lst

