// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/SquareRoot.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

SquareRoot::SquareRoot (Source & input_)
:input (input_)
{}

// Source interface
void SquareRoot::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    Buffer const & inputSignal = input.out();
    for (int i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = std::sqrt (inputSignal[i]);
    }
}
Buffer const & SquareRoot::out() const
{
    return buffer;
}
void SquareRoot::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer, 0);
}
std::vector<Source *> const & SquareRoot::children()
{
    return children_;
}
// end Source

} // namespace lst
