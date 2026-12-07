// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/VariableDelayTap.hpp>
#include <cassert>

namespace lst
{

VariableDelayTap::VariableDelayTap (RingBuffer & ringBuffer_, Source & tapTime_)
:ringBuffer (ringBuffer_)
,tapTime (tapTime_)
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
