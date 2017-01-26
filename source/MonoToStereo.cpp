
#include "MonoToStereo.h"
#include <cassert>

void MonoToStereo::ResetVisitedStatus(){}

MonoToStereo::MonoToStereo( SharedSource & monoSource )
:
source(monoSource),
currentTimeInSamples(-1),
prepared(false),
sampleRate(0)
{}

std::vector<double> MonoToStereo::out( long long time )
{
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        assert(source!=nullptr);
        auto monoBuffer = source->out(time);
        
        int i=0;
        for(auto const & eachSample : monoBuffer)
        {
            interlacedStereoBuffer[2*i+1]
            = interlacedStereoBuffer[2*i]
            = eachSample;
            ++i;
        }
    }
    return interlacedStereoBuffer;
}

void MonoToStereo::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || 2*framesPerBuffer != interlacedStereoBuffer.size())
    {
        prepared = true;
        currentTimeInSamples = -1;
        this->sampleRate = sampleRate;
        interlacedStereoBuffer.resize(2*framesPerBuffer);
        assert(source != nullptr);
        source->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
