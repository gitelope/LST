
#include "VariableDelayTap.h"
#include <iostream>
#include <cassert>

void VariableDelayTap::ResetVisitedStatus(){}

VariableDelayTap::VariableDelayTap(SharedMultiTapDelay & multitap, SharedSource & tapTime)
:
multiTapDelay(multitap),
currentTimeInSamples(-1),
prepared(false),
tapTime(tapTime),
sampleRate(0)
{
    assert(multitap!=nullptr);
    assert(tapTime!=nullptr);
}
std::vector<double> VariableDelayTap::out( long long time )
{
    if( time > currentTimeInSamples )
    {
        currentTimeInSamples = time;
        prepared = false;
        assert(multiTapDelay!=nullptr);
        assert(tapTime!=nullptr);
        assert(buffer.size()!=0);
        multiTapDelay->out(tapTime,sampleRate,buffer,time);
    }
    return buffer;
}
void VariableDelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    if(!prepared || sampleRate != this->sampleRate || framesPerBuffer != buffer.size())
    {
        currentTimeInSamples = -1;
        prepared = true;
        this->sampleRate = sampleRate;
        buffer.resize(framesPerBuffer);
        multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
        tapTime->PrepareToPlay(sampleRate,framesPerBuffer);
    }
}
