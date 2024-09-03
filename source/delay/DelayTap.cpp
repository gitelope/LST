
#include "DelayTap.hpp"

namespace lst
{

DelayTap::DelayTap (MultiTapDelay & multitap, double tapTime)
:multiTapDelay (multitap)
,tapTime (tapTime)
{}

double DelayTap::tapTimeInSamples() const
{
    return tapTimeInSamples_;
}

void DelayTap::Render (long long /*time*/, size_t samplesRequested)
{
    multiTapDelay.out (tapTimeInSamples(), buffer, samplesRequested);
}

std::vector<double> DelayTap::out() const
{
    return buffer;
}
void DelayTap::PrepareToPlay (double sampleRate, int framesPerBuffer)
{
    tapTimeInSamples_ = tapTime * sampleRate;
    buffer.resize (framesPerBuffer);
}
std::vector<Source *> DelayTap::children()
{
    return {&multiTapDelay};
}

} // namespace lst
