// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <LST/sampling/table_lookup/wrapPhase.hpp>
#include <cassert>

namespace lst
{

LookupOscillator::LookupOscillator (double gain, double frequency, LookupTable & table_)
:gain_ (gain)
,frequency_ (frequency)
,table (table_)
{}

void LookupOscillator::Render (long long /*time*/, int samplesRequested)
{
    assert (table.size() != 0);
    assert (samplesRequested <= buffer.size());

    for (int i = 0; i < samplesRequested; ++i)
    {
        if (frequency_ >= 0)
        {
            buffer[i] = gain_ * table.amplitudeViaPhase (phase);
        }
        else
        {
            buffer[i] = gain_ * table.amplitudeViaPhaseReversePlayback (phase);
        }
        incrementPhaseASample();
    }
}
Buffer const & LookupOscillator::out() const
{
    return buffer;
}
void LookupOscillator::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    phase = 0;
    sampleRate = sampleRate_;
    buffer.resize (framesPerBuffer);
}
double LookupOscillator::frequency() const
{
    return frequency_;
}
double LookupOscillator::gain() const
{
    return gain_;
}
void LookupOscillator::incrementPhaseASample()
{
    assert (sampleRate > 0);
    phase = wrapPhase (phase + frequency_ / sampleRate);
}
std::vector<Source *> const & LookupOscillator::children()
{
    return children_;
}

} // namespace lst
