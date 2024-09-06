
#include "VariableDelayTap.hpp"
#include <cassert>

namespace lst
{

VariableDelayTap::VariableDelayTap(MultiTapDelay & multitap, Source & tapTime)
:multiTapDelay(multitap)
,tapTime(tapTime)
{}

void VariableDelayTap::Render (long long /*time*/, int samplesRequested)
{
    assert (buffer.size() != 0);
    multiTapDelay.out (tapTime, buffer, samplesRequested);
}

Buffer const & VariableDelayTap::out() const
{
    return buffer;
}

std::vector<Source *> VariableDelayTap::children()
{
    return {&tapTime,&multiTapDelay};
}

void VariableDelayTap::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}

} // namespace lst
