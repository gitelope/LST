
#include "VariableDelayTap.h"
#include <iostream>
#include <cassert>

VariableDelayTap::VariableDelayTap(MultiTapDelay * multitap, Source * tapTime)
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
    multiTapDelay->out(*tapTime,buffer);
}

std::vector<double> VariableDelayTap::out() const
{
    return buffer;
}

std::vector<Source *> VariableDelayTap::children()
{
    return {tapTime,multiTapDelay};
}

void VariableDelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}
