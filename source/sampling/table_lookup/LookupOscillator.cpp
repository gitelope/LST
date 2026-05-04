
#include <LST/sampling/table_lookup/LookupOscillator.hpp>
#include <cassert>
#include <cmath>

namespace lst
{

LookupOscillator::LookupOscillator (double gain, double frequency, LookupTable & table)
:gain_(gain)
,frequency_(frequency)
,table(table)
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
    phase += frequency_/ sampleRate;
    if (phase >= 1 || phase < 0) phase-= std::floor (phase);
    assert (phase >= 0 && phase < 1);
}
std::vector<Source *> const & LookupOscillator::children()
{
    return children_;
}

} // namespace lst
