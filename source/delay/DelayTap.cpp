
#include "DelayTap.hpp"

namespace lst
{

DelayTap::DelayTap(MultiTapDelay & multitap, double tapTime)
:multiTapDelay(multitap)
,tapTime(tapTime)
,sampleRate(0)
{}

double DelayTap::tapTimeInSamples() const
{
    return tapTime*sampleRate;
}

void DelayTap::Render(long long /*time*/, size_t /*uniqueTaskNumber*/)
{
    multiTapDelay.out( tapTimeInSamples(), buffer );
}

std::vector<double> DelayTap::out() const
{
    return buffer;
}
void DelayTap::PrepareToPlay(double sampleRate, std::size_t framesPerBuffer)
{
    this->sampleRate = sampleRate;
    buffer.resize(framesPerBuffer);
}
std::vector<Source *> DelayTap::children()
{
    return {&multiTapDelay};
}

} // namespace lst
