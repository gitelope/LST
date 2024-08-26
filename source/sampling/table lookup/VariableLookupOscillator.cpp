
#include "VariableLookupOscillator.hpp"
#include <cassert>

namespace lst
{

VariableLookupOscillator::VariableLookupOscillator (Source & gain, Source & freq, LookupTable & table)
:gain (gain)
,frequency (freq)
,table (table)
{}

void VariableLookupOscillator::Render (long long /*time*/, size_t samplesRequested)
{
    assert (samplesRequested <= buffer.size());

    const auto freq = frequency.out();
    const auto gain_ = gain.out();

    assert (buffer.size() == gain_.size() && buffer.size() == freq.size());

    for (std::size_t i=0; i < samplesRequested; i++)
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

std::vector<double> VariableLookupOscillator::out() const
{
    return buffer;
}

void VariableLookupOscillator::incrementPhaseASample (double frequency_)
{
    assert (sampleRate > 0);
    phase += frequency_ / sampleRate;
    if (phase >= 1) phase--;
    else if (phase < 0) phase++;
}
void VariableLookupOscillator::PrepareToPlay (double sampleRate_, std::size_t framesPerBuffer)
{
    phase = 0;
    sampleRate = sampleRate_;
    buffer.resize (framesPerBuffer);
}
std::vector<Source *> VariableLookupOscillator::children()
{
    return {&gain, &frequency};
}

} // namespace lst
