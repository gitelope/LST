// LST (Lightweight Sound Toolkit)
// Copyright (c) 2010 David Adams
// SPDX-License-Identifier: MIT

#include <LST/sampling/table_lookup/LookupOscillator2.hpp>
#include <LST/sampling/table_lookup/wrapPhase.hpp>
#include <cassert>

namespace lst
{

LookupOscillator2::LookupOscillator2 (double gain_, Source & freq, LookupTable & table_)
:gain (gain_)
,frequency (freq)
,table (table_)
{}

void LookupOscillator2::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());
    Buffer const & freq = frequency.out();
    for (int i = 0; i < samplesRequested; ++i)
    {
        if (freq[i] >= 0)
        {
            buffer[i] = gain * table.amplitudeViaPhase (phase);
        }
        else
        {
            buffer[i] = gain * table.amplitudeViaPhaseReversePlayback (phase);
        }
        incrementPhaseASample (freq[i]);
    }
}

Buffer const & LookupOscillator2::out() const
{
    return buffer;
}

std::vector<Source *> const & LookupOscillator2::children()
{
    return children_;
}

void LookupOscillator2::incrementPhaseASample (double frequency_)
{
    assert (sampleRate > 0);
    phase = wrapPhase (phase + frequency_ / sampleRate);
}
void LookupOscillator2::incrementPhase (double increment)
{
    phase = wrapPhase (phase + increment);
}
void LookupOscillator2::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    phase = 0;
    sampleRate = sampleRate_;
    buffer.resize (framesPerBuffer);
}

} // namespace lst
