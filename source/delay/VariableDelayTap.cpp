
#include "VariableDelayTap.hpp"
#include <cassert>

namespace lst
{

VariableDelayTap::VariableDelayTap(MultiTapDelay & multitap, Source & tapTime)
:multiTapDelay(multitap)
,tapTime(tapTime)
{}

void VariableDelayTap::Render(long long /*time*/, size_t samplesRequested)
{
    assert (buffer.size() != 0);
    multiTapDelay.out (tapTime, buffer, samplesRequested);
}

std::vector<double> VariableDelayTap::out() const
{
    return buffer;
}

std::vector<Source *> VariableDelayTap::children()
{
    return {&tapTime,&multiTapDelay};
}

void VariableDelayTap::PrepareToPlay (double /*sampleRate*/, std::size_t framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}

} // namespace lst
