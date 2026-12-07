// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Cosine.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

Cosine::Cosine (Source & input_)
:input (input_)
{}

// Source interface
void Cosine::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= output.size());

    Buffer const & inputSignal = input.out();

    for (int i = 0; i < samplesRequested; ++i)
    {
        output [i] = std::cos (inputSignal [i]);
    }
}

Buffer const & Cosine::out() const
{
    return output;
}

void Cosine::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

std::vector<Source *> const & Cosine::children()
{
    return children_;
}
// end Source

} // namespace lst
