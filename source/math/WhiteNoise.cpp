// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/math/WhiteNoise.hpp>
#include <cassert>

namespace lst
{

WhiteNoise::WhiteNoise()
:mersenneTwister (std::random_device{}())
,uniformDistribution (-1,1)
{}

void WhiteNoise::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    for (int i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = uniformDistribution (mersenneTwister);
    }
}

Buffer const & WhiteNoise::out() const
{
    return buffer;
}

void WhiteNoise::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}

std::vector<Source *> const & WhiteNoise::children()
{
    return children_;
}

} // namespace lst
