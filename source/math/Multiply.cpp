// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Multiply.hpp>
#include <cassert>

namespace lst
{

Multiply::Multiply (Source & A, Source & B)
:sourceA (A)
,sourceB (B)
{}

void Multiply::Render (long long /*time*/, int samplesRequested)
{
    Buffer const & A = sourceA.out();
    Buffer const & B = sourceB.out();

    assert (A.size() == output.size());
    assert (B.size() == output.size());

    for (int i = 0; i < samplesRequested; ++i)
    {
        output[i] = A[i] * B[i];
    }
}

Buffer const & Multiply::out() const
{
    return output;
}

void Multiply::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

std::vector<Source *> const & Multiply::children()
{
    return children_;
}

} // namespace lst
