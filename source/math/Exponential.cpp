// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/Exponential.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

Exponential::Exponential (double base_, Source & exponent_)
:base (base_)
,exponent (exponent_)
{}

void Exponential::Render (long long /*time*/, int samplesRequested)
{
    Buffer const & exp = exponent.out();

    for (int i = 0; i < samplesRequested; ++i)
    {
        output[i] = std::pow (base, exp[i]);
    }
}

Buffer const & Exponential::out() const
{
    return output;
}

void Exponential::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    output.resize (framesPerBuffer);
}

std::vector<Source *> const & Exponential::children()
{
    return children_;
}

} // namespace lst
