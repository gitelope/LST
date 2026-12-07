// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Subtract.hpp>
#include <cassert>

namespace lst
{

Subtract::Subtract (Source & A, Source & B)
:sourceA (A)
,sourceB (B)
{}

// Source interface
void Subtract::Render (long long /*time*/, int samplesRequested)
{
    Buffer const & A = sourceA.out();
    Buffer const & B = sourceB.out();
    assert (A.size() == buffer.size());
    assert (B.size() == buffer.size());

    for (int i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = A[i] - B[i];
    }
}

Buffer const & Subtract::out() const
{
    return buffer;
}

void Subtract::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    sampleRate = sampleRate_;
    buffer.resize (framesPerBuffer);
}

std::vector<Source *> const & Subtract::children()
{
    return children_;
}
// end Source

} // namespace lst
