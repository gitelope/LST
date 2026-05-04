
#include <LST/sampling/table_lookup/LookupOscillator2.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

LookupOscillator2::LookupOscillator2 (double gain, Source & freq, LookupTable & table)
:gain (gain)
,frequency (freq)
,table (table)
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
    phase += frequency_ / sampleRate;
    if (phase >= 1 || phase < 0) phase-= std::floor (phase);
    assert (phase >= 0 && phase < 1);
}
void LookupOscillator2::incrementPhase (double increment)
{
    phase += increment;
    if (phase >= 1 || phase < 0) phase-= std::floor (phase);
    assert (phase>=0 && phase < 1);
}
void LookupOscillator2::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    phase = 0;
    sampleRate = sampleRate_;
    buffer.resize (framesPerBuffer);
}

} // namespace lst
