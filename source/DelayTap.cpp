
#include "DelayTap.h"
#include <iostream>
#include <cassert>

void DelayTap::ResetVisitedStatus(){}

DelayTap::DelayTap(SharedMultiTapDelay & multitap,
                   double tapTime)
:
multiTapDelay(multitap),
currentTimeInSamples(-1),
prepared(false),
tapTime(tapTime),
sampleRate(0)
{
    assert(multitap!=nullptr);
}

double DelayTap::tapTimeInSamples() const{
    return tapTime*sampleRate;
}
std::vector<double> DelayTap::out( long long time )
{
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        multiTapDelay->out( tapTimeInSamples(), buffer, time );
    }
    return buffer;
}
void DelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        currentTimeInSamples = -1;
        prepared = true;
    
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
    }
}
