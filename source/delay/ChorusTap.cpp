// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/delay/ChorusTap.hpp>
#include <string>
#include <cassert>

//make use of gain in chorus tap

namespace lst
{

ChorusTap::ChorusTap (double baseDelay_, double chorusDepth, double modulationFrequency,
                      LookupTable & waveform, RingBuffer & ringBuffer_)
:baseDelay (baseDelay_)
,ringBuffer (ringBuffer_)
,modulator (chorusDepth, modulationFrequency, waveform)
,modulatedTapLengthInSeconds (modulator, baseDelay)
,variableDelayTap (ringBuffer, modulatedTapLengthInSeconds)
{
    assert (chorusDepth <= baseDelay);
    ringBuffer.ReserveMaximumDelayInSeconds (baseDelay + chorusDepth);
}
void ChorusTap::Render (long long /*time*/, int /*samplesRequested*/)
{}

Buffer const & ChorusTap::out() const
{
    return variableDelayTap.out();
}
void ChorusTap::PrepareToPlay (double /*sampleRate*/, int /*framesPerBuffer*/)
{
    // max delay = base delay + chorus depth
    ringBuffer.ReserveMaximumDelayInSeconds (baseDelay + modulator.gain());
}
std::vector<Source *> const & ChorusTap::children()
{
    return children_;
}

std::string ChorusTap::serialized() const
{
    using std::to_string;
    std::string output = "ChorusTap:";
    output.append (" depth = ");
    output.append (to_string (modulator.gain()));
    output.append (" base delay = ");
    output.append (to_string (baseDelay));
    output.append (" freq = ");
    output.append (to_string (modulator.frequency()));
    output.append ("\n");
    return output;
}

} // namespace lst
