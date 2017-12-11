
#include "WhiteNoise.hpp"

WhiteNoise::WhiteNoise()
:mersenneTwister( std::random_device{}() )
,uniformDistribution(-1,1)
{}

void WhiteNoise::Render(long long time)
{
    for(auto & eachSample : buffer)
    {
        eachSample = uniformDistribution( mersenneTwister );
    }
}

std::vector<double> WhiteNoise::out() const
{
    return buffer;
}

void WhiteNoise::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    buffer.resize(framesPerBuffer);
}

std::vector<lst::Source *> WhiteNoise::children()
{ return {}; }