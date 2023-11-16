
#include "WhiteNoise.hpp"
#include <cassert>

namespace lst
{

WhiteNoise::WhiteNoise()
:mersenneTwister (std::random_device{}())
,uniformDistribution (-1,1)
{}

void WhiteNoise::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    for (size_t i = 0; i < samplesRequested; ++i)
    {
        buffer[i] = uniformDistribution (mersenneTwister);
    }
}

std::vector<double> WhiteNoise::out() const
{
    return buffer;
}

void WhiteNoise::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}

std::vector<Source *> WhiteNoise::children()
{ return {}; }

} // namespace lst
