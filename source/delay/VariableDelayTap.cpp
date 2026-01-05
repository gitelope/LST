
#include <LST/delay/VariableDelayTap.hpp>
#include <cassert>

namespace lst
{

VariableDelayTap::VariableDelayTap(RingBuffer & ringBuffer, Source & tapTime)
:ringBuffer(ringBuffer)
,tapTime(tapTime)
{}

void VariableDelayTap::Render (long long /*time*/, int samplesRequested)
{
    assert (buffer.size() != 0);
    ringBuffer.out (tapTime, buffer, samplesRequested);
}

Buffer const & VariableDelayTap::out() const
{
    return buffer;
}

std::vector<Source *> const & VariableDelayTap::children()
{
    return children_;
}

void VariableDelayTap::PrepareToPlay (double /*sampleRate*/, int framesPerBuffer)
{
    buffer.resize (framesPerBuffer);
}

} // namespace lst
