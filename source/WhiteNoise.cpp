
#include "WhiteNoise.h"

void WhiteNoise::ResetVisitedStatus(){}

WhiteNoise::WhiteNoise()
:
mersenneTwister( std::random_device{}() ),
uniformDistribution(-1,1),
currentTimeInSamples(-1)
{}

std::vector<double> WhiteNoise::out( long long time )
{
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        for(auto & eachSample : buffer)
        {
            eachSample = uniformDistribution( mersenneTwister );
        }
    }
    return buffer;
}

void WhiteNoise::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    currentTimeInSamples = -1;
    buffer.resize(framesPerBuffer);
}