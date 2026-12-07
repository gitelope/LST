// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/DelayTap.hpp>

namespace lst
{

DelayTap::DelayTap (RingBuffer & ringBuffer_, double tapTime_)
:ringBuffer (ringBuffer_)
,tapTime (tapTime_)
{}

double DelayTap::tapTimeInSamples() const
{
    return tapTimeInSamples_;
}

void DelayTap::Render (long long /*time*/, int samplesRequested)
{
    ringBuffer.out (tapTimeInSamples(), buffer, samplesRequested);
}

Buffer const & DelayTap::out() const
{
    return buffer;
}
void DelayTap::PrepareToPlay (double sampleRate, int framesPerBuffer)
{
    tapTimeInSamples_ = tapTime * sampleRate;
    buffer.resize (framesPerBuffer);
}
std::vector<Source *> const & DelayTap::children()
{
    return children_;
}

} // namespace lst
