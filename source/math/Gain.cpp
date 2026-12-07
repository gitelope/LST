// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Gain.hpp>
#include <cassert>

namespace lst
{

Gain::Gain (double gain_, Source & input_)
:input (input_)
,gain (gain_)
{}

void Gain::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    Buffer const & inputSignal = input.out();
    for (int i = 0; i < samplesRequested; ++i)
    {
        buffer [i] = inputSignal [i] * gain;
    }
}

Buffer const & Gain::out() const
{
    return buffer;
}

void Gain::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}

std::vector<Source *> const & Gain::children()
{
    return children_;
}

} // namespace lst
