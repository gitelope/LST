// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/VariableChorusTap.hpp>
#include <cassert>

namespace lst
{

//pass in max delay time in seconds?
VariableChorusTap::VariableChorusTap (Source & baseDelay, Source & depth, Source & modulationRate, LookupTable & waveform, RingBuffer & ringBuffer_)
:modulator (depth, modulationRate, waveform)
,ringBuffer (ringBuffer_)
,modulatedTapLengthInSeconds (baseDelay, modulator)
,variableDelayTap (ringBuffer, modulatedTapLengthInSeconds)
{}

void VariableChorusTap::Render (long long /*time*/, int /*samplesRequested*/)
{}

Buffer const & VariableChorusTap::out() const
{
    return variableDelayTap.out();
}

std::vector<Source *> const & VariableChorusTap::children()
{
    return children_;
}

void VariableChorusTap::PrepareToPlay (double /*sampleRate*/, int /*framesPerBuffer*/)
{}

void VariableChorusTap::SetMaximumDelayInSeconds(double delayTime)
{
    ringBuffer.ReserveMaximumDelayInSeconds (delayTime);
}

// in order to implement serialized for this,
// would probably need to put it in Source.

/*
std::string VariableChorusTap::serialized() const
{
    // these values are not known
    using std::to_string;
    std::string output = "VariableChorusTap";
    output.append(" depth = ");
    output.append(to_string(depth()));
    output.append(" delay = ");
    output.append(to_string(delay()));
    output.append(" freq = ");
    //output.append(to_string(frequency()));
    output.append("\n");
    return output;
}
 */

} // namespace lst
