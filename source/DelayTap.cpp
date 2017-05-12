
#include "DelayTap.h"
#include <iostream>
#include <cassert>

DelayTap::DelayTap(SharedMultiTapDelay & multitap,
                   double tapTime)
:
multiTapDelay(multitap),
tapTime(tapTime),
sampleRate(0)
{
    assert(multitap!=nullptr);
}

double DelayTap::tapTimeInSamples() const{
    return tapTime*sampleRate;
}

void DelayTap::Render(long long time)
{
    multiTapDelay->out( tapTimeInSamples(), buffer, time );
}

std::vector<double> DelayTap::out() const
{
    return buffer;
}
void DelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
    multiTapDelay->PrepareToPlay(sampleRate, framesPerBuffer);
}
std::vector<Source *> DelayTap::children()
{
    return {};
}