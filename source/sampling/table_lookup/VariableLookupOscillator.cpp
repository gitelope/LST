
#include <LST/sampling/table_lookup/VariableLookupOscillator.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

VariableLookupOscillator::VariableLookupOscillator (Source & gain, Source & freq, LookupTable & table)
:gain (gain)
,frequency (freq)
,table (table)
{}

void VariableLookupOscillator::Render (long long /*time*/, int samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    Buffer const & freq = frequency.out();
    Buffer const & gain_ = gain.out();

    assert (buffer.size() == gain_.size() && buffer.size() == freq.size());

    for (int i=0; i < samplesRequested; i++)
    {
        if (freq[i] >= 0)
        {
            buffer[i] = gain_[i] * table.amplitudeViaPhase (phase);
        }
        else
        {
            buffer[i] = gain_[i] * table.amplitudeViaPhaseReversePlayback (phase);
        }
        incrementPhaseASample (freq[i]);
    }
}

Buffer const & VariableLookupOscillator::out() const
{
    return buffer;
}

void VariableLookupOscillator::incrementPhaseASample (double frequency_)
{
    assert (sampleRate > 0);
    phase += frequency_ / sampleRate;
    if (phase >= 1 || phase < 0) phase-= std::floor (phase);
    assert (phase >= 0 && phase < 1);
}
void VariableLookupOscillator::PrepareToPlay (double sampleRate_, int framesPerBuffer)
{
    phase = 0;
    sampleRate = sampleRate_;
    buffer.resize (framesPerBuffer);
}
std::vector<Source *> const & VariableLookupOscillator::children()
{
    return children_;
}

} // namespace lst
