
#include "VariableDelayTap.h"
#include <iostream>
#include <cassert>

VariableDelayTap::VariableDelayTap(SharedMultiTapDelay & multitap, SharedSource & tapTime)
:
multiTapDelay(multitap),
tapTime(tapTime),
sampleRate(0)
{
    assert(multitap!=nullptr);
    assert(tapTime!=nullptr);
}

void VariableDelayTap::Render(long long time)
{
    assert(multiTapDelay!=nullptr);
    assert(tapTime!=nullptr);
    assert(buffer.size()!=0);
    multiTapDelay->out(tapTime,sampleRate,buffer,time);
}

std::vector<double> VariableDelayTap::out() const
{
    return buffer;
}

std::vector<Source *> VariableDelayTap::children()
{
    return {tapTime.get()};
}

void VariableDelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
    multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
}
